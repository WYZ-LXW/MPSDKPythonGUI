import xml
import matplotlib.pyplot as plt
import numpy as np
import open3d as o3d
import time
import ctypes as ct
import cv2 as cv
import PyMpCv as mcv
import Py_MpCv as m_cv
import copy
import PyMps as mps
# import MpSizectorS as mps
import math
from PyMps import MPSizectorS_DataFormatTypeEnum
# from MpSizectorS import MPSizectorS_DataFormatTypeEnum
from numpy.lib.recfunctions import structured_to_unstructured
from numpy.lib.recfunctions import unstructured_to_structured


class Profile:
    def __init__(self) -> None:
        self.Points = None
        pass


class Contours2D:
    """从 OpenCV 轮廓中计算几何特征。"""
    m00 = 0
    m01 = 0
    m10 = 0
    m02 = 0
    m20 = 0
    m11 = 0
    center_pt = None
    direction = None

    def __init__(self, contour) -> None:
        ctrm = cv.moments(contour)
        self.m00 = ctrm['m00']
        self.m01 = ctrm['m01']
        self.m10 = ctrm['m10']
        self.m20 = ctrm['m20']
        self.m02 = ctrm['m02']
        self.m11 = ctrm['m11']
        Contours2D.Ctr_Moments_Center(self)
        Contours2D.Ctr_Moments_Dirction(self)
        pass

    def Ctr_Moments_Center(self):
        # 计算轮廓质心（基于图像矩）。
        self.center_pt = [self.m10 / self.m00, self.m01 / self.m00]

    def Ctr_Moments_Dirction(self):
        # 计算主方向（通过二阶中心矩，计算最小惯性轴角度）。
        if Contours2D.center_pt == None:
            Contours2D.Ctr_Moments_Center(self)
        a = self.m20 / self.m00 - self.center_pt[0] ** 2
        b = 2 * (self.m11 / self.m00 - self.center_pt[0] * self.center_pt[1])
        c = self.m02 / self.m00 - self.center_pt[1] ** 2
        t = math.atan2(b, (a - c)) / 2
        self.direction = math.degrees(t)

    def Ctr_CreateTranslateMartix(self, target_pt):
        # 生成平移矩阵，将轮廓中心移动到目标点。
        translate_v = (np.asarray(target_pt) - np.asarray(self.center_pt))
        return np.asarray([[1, 0, translate_v[0]], [0, 1, translate_v[1]]], dtype=np.float32)

    def Ctr_CreateRotateMartix(self, center_pt, sacl=1):
        # 生成旋转矩阵，使轮廓主方向对齐坐标轴。
        return cv.getRotationMatrix2D(center_pt, self.direction, sacl)


class NpZmap:
    """将原始 MPSizectorS 数据帧（mppc）转换为 NumPy 格式的 Z-map（高度图）。"""
    rawmppc = None      # 指向原始 MPSizectorS 数据帧的指针；看起来没有使用 todo
    data = None      # 指向原始二进制数据的 void* 指针；
    width = None
    height = None

    def __init__(self, mppc=mps.MPSizectorS_DataFrameUndefinedStruct()) -> None:
        self.rawmppc = mppc
        self.width = mppc.FrameInfo.DataInfo.XPixResolution
        self.height = mppc.FrameInfo.DataInfo.YPixResolution
        print("self.width ", self.width)
        print("self.height ", self.height)
        print("mppc ", mppc)
        # 'f4' 字节小端浮点数，等于float32
        self.data = (np.array(Npzmap_Create(ct.pointer(mppc)), dtype='f4').view(np.float32))
        print("self.data dimession", self.data.shape)
        for i in range(10):
            print("self.data sample ", self.data[i])
        pass

    def Get_MartixData(self):
        # 返回(H, W)高度矩阵。
        return self.data.reshape(self.height, self.width)

    def Get_ColorDepthMap(self, zmin, zmax):
        # 生成伪彩色深度图（带NaN处理）。
        # 这里做了范围限制，后面的颜色映射是基于范围过滤后的数据进行的，对于无效点只是超出范围的点会被设置为NaN
        pointcloud_numpy_z_rangecheck = np.where(((self.data > zmin) & (self.data < zmax)), self.data, np.nan)  # 范围过滤
        # pointcloud_numpy_z_rangecheck_colors = mcv.Uitls_GetColors(pointcloud_numpy_z_rangecheck)       # 使用PyMpCv模块中的颜色映射函数
        pointcloud_numpy_z_rangecheck_colors = m_cv.Uitls_GetColors(pointcloud_numpy_z_rangecheck, False)       # 使用Py_MpCv模块中的颜色映射函数
        return pointcloud_numpy_z_rangecheck_colors.reshape((self.height, self.width, 3))

    def Get_HeightBinMap(self, zmin, zmax):
        # 生成二值化高度掩码（用于轮廓提取）。
        pointcloud_numpy_z_rangecheck = np.where(((self.data > zmin) & (self.data < zmax)), 255, 0)
        return (pointcloud_numpy_z_rangecheck.astype(np.uint8)).reshape((self.height, self.width))

    def Get_RoiZmap(self, roiinfo):
        cv.minAreaRect(roiinfo)


def Fit_2d_Line(linepixels, offset):
    """拟合一条直线

    Args:
        linepixels (_type_): 参与拟合的点坐标
        offset (_type_): 对所有参与拟合的点坐标做偏移
    """
    np.poly1d(np.polyfit(linepixels[1] + offset[0], linepixels[0] + offset[1], 1))


def Fit_ContourCenterImg(mpdat_handle, zmax, zmin, eps=5):
    """找到图像中的最大轮廓，并将轮廓中心与图像中心对齐

    Args:
        mpdat_handle (_type_): Mp点云数据
        zmax (_type_): 高度阈值1
        zmin (_type_): 高度阈值2
        eps (int, optional): 最大轮廓拟合多边形参数,值越大拟合的多边形顶点越少. Defaults to 5.

    Returns:
        _type_: 返回拟合对齐后的图像
    """
    width = mpdat_handle[0].FrameInfo.DataInfo.XPixResultion
    height = mpdat_handle[0].FrameInfo.DataInfo.YPixResultion
    img_color = mps.Uitls_GetColorDepthImage(mpdat_handle, False, zmax, zmin)
    img1_closed = mcv.Cv_Dilate(mcv.Cv_Erode(NpZmap(mpdat_handle[0]).Get_HeightBinMap(zmin, zmax), 5, 5, 3), 15, 15, 3)
    cs1_fit = mcv.Cv_FindContours(img1_closed, eps)
    img1_closed = cv.cvtColor(img1_closed, cv.COLOR_GRAY2BGR)
    cv.polylines(img1_closed, [cs1_fit], True, [0, 0, 255], 3)
    cm = Contours2D(cs1_fit)
    translate_img = cv.warpAffine(img_color, cm.Ctr_CreateTranslateMartix([width / 2, height / 2]), (width, height))
    rotate_img = cv.warpAffine(translate_img, cm.Ctr_CreateRotateMartix([width / 2, height / 2]), (width, height))
    return rotate_img


def Npgmap_Create(Mpdat=ct.POINTER(mps.MPSizectorS_DataFrameUndefinedStruct)):
    w = Mpdat[0].FrameInfo.DataInfo.XPixResolution
    # 指针变量[0]的作用是：把 “内存地址”（指针）转换成 “地址指向的结构体实例”， 指针.contents = 和 指针[0] 等价
    h = Mpdat[0].FrameInfo.DataInfo.YPixResolution
    pointsnum = w * h
    if Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FloatPointCloud.value:
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Z values'], 'itemsize': 16})
        barray = bytearray(pointsnum * 16)
        ptr1 = (ct.c_ubyte * (pointsnum * 16)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 16)
        gs = np.frombuffer(ptr1, dtg, pointsnum)
        gs = np.array(gs, dtype=np.ubyte)
        gs.resize(h, w)
    elif Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixPointCloud.value:
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Z values'], 'itemsize': 8})
        barray = bytearray(pointsnum * 8)
        ptr1 = (ct.c_ubyte * (pointsnum * 8)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 8)
        gs = np.frombuffer(ptr1, dtg, pointsnum)
        gs = np.array(gs, dtype=np.ubyte)
        gs.resize(h, w)
    elif Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMap.value:
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Z values'], 'itemsize': 4})
        barray = bytearray(pointsnum * 4)
        ptr1 = (ct.c_ubyte * (pointsnum * 4)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 4)
        gs = np.frombuffer(ptr1, dtg, pointsnum)
        gs = np.array(gs, dtype=np.ubyte)
        gs.resize(h, w)
    elif Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMapSimple.value:
        gs = None
    elif Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_Image2D.value:
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Gray values'], 'itemsize': 1})
        barray = bytearray(pointsnum)
        ptr1 = (ct.c_ubyte * (pointsnum)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum)
        gs = np.frombuffer(ptr1, dtg, pointsnum)
        gs = np.array(gs, dtype=np.ubyte)
        gs.resize(h, w)
    return gs.view(np.uint8)


# def Npzmap_Create(Mpdat=ct.POINTER(mps.MPSizectorS_DataFrameUndefinedStruct)):
def Npzmap_Create(Mpdat=ct.POINTER(mps.MPSizectorS_DataFrameFixZMapStruct)):
    """
    'names': 给字段起的别名。
    'formats':
        'B' = unsigned byte (uint8)
        'f4' = 4-byte float (float32)
    'offsets': 最关键的部分！ 它明确指定了每个字段在结构体中的字节偏移量。
        M (Mask) 在偏移 1
        Z 在偏移 12
    'itemsize': 整个结构体的大小是 16 字节。
    """
    w = Mpdat[0].FrameInfo.DataInfo.XPixResolution
    h = Mpdat[0].FrameInfo.DataInfo.YPixResolution
    pointsnum = w * h

    """
    ct.addressof() 只能用于 “ctypes 原生标量”（c_byte、c_float、Structure…） 类型的实例，不能直接用于 NumPy 数组或其他非 ctypes 类型。
    """

    if Mpdat[0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FloatPointCloud.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['f4'], 'offsets': [12], 'titles': ['Z values'], 'itemsize': 16})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 16})
        # 创建一个 Python bytearray，大小 = 点数 × 16 字节，用于 临时存储原始数据的副本。
        barray = bytearray(pointsnum * 16)
        # 将 bytearray 转换为一个 ctypes 数组对象（c_ubyte * N），这样它就有一个稳定的内存地址，可以被 memmove 写入，现在 barray 完整包含了这一帧的所有点数据
        ptr1 = (ct.c_ubyte * (pointsnum * 16)).from_buffer(barray)      # 创建一个指向 bytearray 的指针  from_buffer以共享内存的方式创建ctypes对象（数组）
        # 使用 C 风格的内存拷贝（高效），将原始数据从 Mpdat[0].Data 指针复制到 ptr1 指向的内存区域
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 16)         # pdat[0].Data是一个指针
        # 用之前定义的 dtz dtype，从 ptr1 的内存中 解析出所有 Z 值
        # 返回一个结构化数组，形如 [('Z', z0), ('Z', z1), ...]
        # 可以通过 zs['Z'] 获取纯 Z 值的一维数组（float32）
        zs = np.frombuffer(ptr1, dtz, pointsnum)        # np.frombuffer将内存数据转换为可数值计算的 NumPy 数组
        # ms 是一个长度为 pointsnum 的数组，包含每个点的掩码值, 每个元素是一个字节大小
        ms = np.frombuffer(ptr1, dtm, pointsnum)
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵

        # mmasks[0] 是 无效点的索引数组
        print("mmasks ", mmasks)        # todo 研究下这里 无效点到底是什么

        zs[mmasks[0]] = np.nan  # 将无效点转为NAN
        res = zs
    elif Mpdat[0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixPointCloud.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [6], 'titles': ['Zv'], 'itemsize': 8})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 8})
        barray = bytearray(pointsnum * 8)
        ptr1 = (ct.c_ubyte * (pointsnum * 8)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 8)
        zs = np.frombuffer(ptr1, dtz, pointsnum)
        zs = np.array(zs, dtype='u2')
        ss = zs.view(np.uint16)
        zs = ss * Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement + Mpdat[
            0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos
        ms = np.frombuffer(ptr1, dtm, pointsnum)
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        zs[mmasks[0]] = np.nan  # 将无效点转为NAN
        res = zs
    elif Mpdat[0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMap.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [2], 'titles': ['Z values'], 'itemsize': 4})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 4})
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Gray values'], 'itemsize': 4})
        barray = bytearray(pointsnum * 4)
        ptr1 = (ct.c_ubyte * (pointsnum * 4)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 4)
        zs = np.frombuffer(ptr1, dtz, pointsnum).astype(np.float64) * Mpdat[
            0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement + Mpdat[
                 0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos
        ms = np.frombuffer(ptr1, dtm, pointsnum)
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        zs[mmasks[0]] = np.nan  # 将无效点转为NAN
        print("进入了这里")
        res = zs
    elif Mpdat[0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMapSimple.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [0], 'titles': ['Z values'], 'itemsize': 2})
        barray = bytearray(pointsnum * 2)
        ptr1 = (ct.c_ubyte * (pointsnum * 2)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 2)
        zs_uint16 = (np.frombuffer(ptr1, dtz, pointsnum)).astype(np.uint16)
        mmasks = np.where(((zs_uint16 == 0) | (zs_uint16 == 65535)))  # 建立有效点掩码矩阵
        zs = zs_uint16.astype(np.float64) * Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement + Mpdat[
            0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos
        zs[mmasks[0]] = np.nan  # 将无效点转为NAN
        res = zs
    elif Mpdat[0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_Image2D.value:
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Gray values'], 'itemsize': 1})
        barray = bytearray(pointsnum)
        ptr1 = (ct.c_ubyte * (pointsnum)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum)
        res = np.frombuffer(ptr1, dtg, pointsnum)
    return res


def Nppc_Fit_Plane(nppc=None):
    xyz = np.split(nppc, 3, 1)
    if nppc is None:
        nppc = [[1, 0, 1], [1, 1, 1], [0, 1, 1], [0, 0, 1]]
    R = []
    for i in range(len(xyz[0])):
        R.append([xyz[0][i], xyz[1][i], 1])
    R = np.mat(R)
    A = np.dot(np.dot(np.linalg.inv(np.dot(R.T, R).astype(np.float64)), (R.T)), xyz[2])
    A = np.array(A, dtype='float32').flatten()
    # Theta_XOY = np.degrees(np.arcsin(np.abs(-1) / np.sqrt(np.power(A[0], 2) + np.power(A[1], 2) + np.power(-1, 2))))
    # Theta_YOZ = np.degrees(np.arcsin(np.abs(A[0]) / np.sqrt(np.power(A[0], 2) + np.power(A[1], 2) + np.power(-1, 2))))
    # Theta_XOZ = np.degrees(np.arcsin(np.abs(A[1]) / np.sqrt(np.power(A[0], 2) + np.power(A[1], 2) + np.power(-1, 2))))
    # print('法向量为：（%.3f, %.3f, -1）' % (A[0], A[1]))
    # print('平面法向量与XOY平面夹角为：%.3f' % Theta_XOY)
    # print('平面法向量与YOZ平面夹角为：%.3f' % Theta_YOZ)
    # print('平面法向量与XOZ平面夹角为：%.3f' % Theta_XOZ)
    # ('平面拟合结果为：z = %.3f * x + %.3f * y + %.3f' % (A[0], A[1], A[2]))   
    return A


def Nppc_CreateFromNppc_Bool(nppc, w, h, cd=True):
    validarea = np.where(cd)
    validareamask = validarea[0] * w + validarea[1]
    return nppc[validareamask]


def Nppc_Rangecheck(nppc, xmin=-float('inf'), xmax=float('inf'), ymin=-float('inf'), ymax=float('inf'),
                    zmin=-float('inf'), zmax=float('inf')):
    nppc[:, 0] = np.where(((nppc[:, 0] > xmin) & (nppc[:, 0] < xmax)), nppc[:, 0], np.nan)
    nppc[:, 1] = np.where(((nppc[:, 1] > ymin) & (nppc[:, 1] < ymax)), nppc[:, 1], np.nan)
    nppc[:, 2] = np.where(((nppc[:, 2] > zmin) & (nppc[:, 2] < zmax)), nppc[:, 2], np.nan)


def Nppc_CreateFromNppc_RangeCheck(nppc, xmax=float("inf"), xmin=float("-inf"), ymax=float("inf"), ymin=float("-inf"),
                                   zmax=float("inf"), zmin=float("-inf")):
    """利用BOX从Nppc创建一个新的Nppc,注意新创建的Nppc是无序的

    Args:
        nppc (_type_): _description_
        xmax (_type_, optional): _description_. Defaults to float("inf").
        xmin (_type_, optional): _description_. Defaults to float("-inf").
        ymax (_type_, optional): _description_. Defaults to float("inf").
        ymin (_type_, optional): _description_. Defaults to float("-inf").
        zmax (_type_, optional): _description_. Defaults to float("inf").
        zmin (_type_, optional): _description_. Defaults to float("-inf").

    Returns:
        _type_: _description_
    """
    if zmin != float("-inf") and zmax != float("inf"):
        zmasks = np.where((nppc < zmin) | (nppc > zmax))
        new_pointsarray = np.delete(nppc, zmasks[0][(zmasks[1] == 2)], 0)
    if xmax != float("inf") and xmin != float("-inf"):
        xmasks = np.where((new_pointsarray < xmin) | (new_pointsarray > xmax))
        new_pointsarray = np.delete(new_pointsarray, xmasks[0][(xmasks[1] == 0)], 0)
    if ymax != float("inf") and ymin != float("-inf"):
        ymasks = np.where((new_pointsarray < ymin) | (new_pointsarray > ymax))
        new_pointsarray = np.delete(new_pointsarray, ymasks[0][(ymasks[1] == 1)], 0)
    return new_pointsarray


def Np_MatPoints_Create_MpFpc(data_ptr, w, h):
    pointsnum = w * h
    dt = np.dtype({'names': ['G', 'M', 'R1', 'R2', 'X', 'Y', 'Z'], 'formats': ['B', 'B', 'B', 'B', 'f4', 'f4', 'f4'],
                   'offsets': [0, 1, 2, 3, 4, 8, 12], 'titles': ['Gv', 'Mv', 'Rv1', 'Rv2', 'Xv', 'Yv', 'Zv'],
                   'itemsize': 16})
    barray = bytearray(pointsnum * 16)
    ptr1 = (ct.c_ubyte * (pointsnum * 16)).from_buffer(barray)
    ct.memmove(ptr1, data_ptr, pointsnum * 16)
    matpoints = np.frombuffer(ptr1, dt, pointsnum)
    matpoints.resize(h, w)
    return structured_to_unstructured(matpoints[['G', 'M', 'R1', 'R2', 'X', 'Y', 'Z']], dtype=np.float32)


def GetPixelInfo(matpoints, x, y):
    return matpoints[y, x, [0, 1, 4, 5, 6]]


def Np_MatPoints_Create(Mpdat: ct.POINTER(mps.MPSizectorS_DataFrameUndefinedStruct)):
    w = Mpdat[0].FrameInfo.DataInfo.XPixResolution
    h = Mpdat[0].FrameInfo.DataInfo.YPixResolution
    pointsnum = w * h
    if Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FloatPointCloud.value:
        dt = np.dtype(
            {'names': ['G', 'M', 'R1', 'R2', 'X', 'Y', 'Z'], 'formats': ['B', 'B', 'B', 'B', 'f4', 'f4', 'f4'],
             'offsets': [0, 1, 2, 3, 4, 8, 12], 'titles': ['Gv', 'Mv', 'Rv1', 'Rv2', 'Xv', 'Yv', 'Zv'], 'itemsize': 16})
        barray = bytearray(pointsnum * 16)
        ptr1 = (ct.c_ubyte * (pointsnum * 16)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 16)
        matpoints = np.frombuffer(ptr1, dt, pointsnum)
        matpoints.resize(h, w)
        res = structured_to_unstructured(matpoints[['G', 'M', 'R1', 'R2', 'X', 'Y', 'Z']], dtype=np.float32)

    elif Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixPointCloud.value:
        dtxyz = np.dtype({'names': ['X', 'Y', 'Z'], 'formats': ['u2', 'u2', 'u2'], 'offsets': [2, 4, 6],
                          'titles': ['Xv', 'Yv', 'Zv'], 'itemsize': 8})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 8})
        barray = bytearray(pointsnum * 8)
        ptr1 = (ct.c_ubyte * (pointsnum * 8)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 8)
        xyzs = np.frombuffer(ptr1, dtxyz, pointsnum)
        xyzs = np.array(xyzs, dtype='u2,u2,u2')
        ss = xyzs.view(np.uint16).reshape(pointsnum, 3)
        xyzs = np.add(np.multiply(ss, [Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.XIncrement,
                                       Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.YIncrement,
                                       Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement]),
                      [Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.X0Pos,
                       Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.Y0Pos,
                       Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos])
        ms = np.frombuffer(ptr1, dtm, pointsnum)
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        xyzs[mmasks[0], ...] = np.nan  # 将无效点转为NAN
        res = xyzs
    elif Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMap.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [2], 'titles': ['Z values'], 'itemsize': 4})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 4})
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Gray values'], 'itemsize': 4})
        barray = bytearray(pointsnum * 4)
        ptr1 = (ct.c_ubyte * (pointsnum * 4)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 4)
        fov_W = Mpdat[0].FrameInfo.DeviceInfo.XMax / 1.5 * 2.0
        fov_H = Mpdat[0].FrameInfo.DeviceInfo.YMax / 1.5 * 2.0
        X_accuracy = fov_W / Mpdat[0].FrameInfo.DeviceInfo.SensorWidth
        Y_accuracy = fov_H / Mpdat[0].FrameInfo.DeviceInfo.SensorHeight
        x_axise = np.linspace(start=0, stop=X_accuracy * w, num=w)
        y_axise = (np.linspace(start=0, stop=Y_accuracy * h, num=h)).reshape((h, 1))
        xmap = np.tile(x_axise, (h, 1))
        ymap = np.tile(y_axise, (1, w))
        ys = ymap.reshape((pointsnum))
        xs = xmap.reshape((pointsnum))
        zs = np.frombuffer(ptr1, dtz, pointsnum).astype(np.float64) * Mpdat[
            0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement + Mpdat[
                 0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos
        ms = np.frombuffer(ptr1, dtm, pointsnum)
        res = np.array([xs, ys, zs]).T
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        res[mmasks[0]] = np.nan  # 将无效点转为NAN
    elif Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMapSimple.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [0], 'titles': ['Z values'], 'itemsize': 2})
        barray = bytearray(pointsnum * 2)
        ptr1 = (ct.c_ubyte * (pointsnum * 2)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 2)
        fov_W = Mpdat[0].FrameInfo.DeviceInfo.XMax / 1.5 * 2.0
        fov_H = Mpdat[0].FrameInfo.DeviceInfo.YMax / 1.5 * 2.0
        X_accuracy = fov_W / Mpdat[0].FrameInfo.DeviceInfo.SensorWidth
        Y_accuracy = fov_H / Mpdat[0].FrameInfo.DeviceInfo.SensorHeight
        x_axise = np.linspace(start=0, stop=X_accuracy * w, num=w)
        y_axise = (np.linspace(start=0, stop=Y_accuracy * h, num=h)).reshape((h, 1))
        xmap = np.tile(x_axise, (h, 1))
        ymap = np.tile(y_axise, (1, w))
        ys = ymap.reshape((pointsnum))
        xs = xmap.reshape((pointsnum))
        zs_uint16 = (np.frombuffer(ptr1, dtz, pointsnum)).astype(np.uint16)
        mmasks = np.where(((zs_uint16 == 0) | (zs_uint16 == 65535)))  # 建立有效点掩码矩阵
        zs = zs_uint16.astype(np.float64) * Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement + Mpdat[
            0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos
        res = np.array([xs, ys, zs]).T
        res[mmasks[0]] = np.nan  # 将无效点转为NAN
    elif Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_Image2D.value:
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Gray values'], 'itemsize': 1})
        barray = bytearray(pointsnum)
        ptr1 = (ct.c_ubyte * (pointsnum)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum)
        gb = np.frombuffer(ptr1, dtg, pointsnum)
        gb = np.array(gb, dtype='B')
        res = gb.view(np.uint8).reshape(h, w)
    return res


def Nppc_Create(Mpdat=ct.POINTER(mps.MPSizectorS_DataFrameUndefinedStruct)):
    """创建Nppc点云数据"""
    w = Mpdat[0].FrameInfo.DataInfo.XPixResolution
    h = Mpdat[0].FrameInfo.DataInfo.YPixResolution
    pointsnum = w * h
    if Mpdat[0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FloatPointCloud.value:
        dtxyz = np.dtype({'names': ['X', 'Y', 'Z'], 'formats': ['f4', 'f4', 'f4'], 'offsets': [4, 8, 12],
                          'titles': ['Xv', 'Yv', 'Zv'], 'itemsize': 16})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 16})
        barray = bytearray(pointsnum * 16)
        ptr1 = (ct.c_ubyte * (pointsnum * 16)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 16)
        xyzs = np.frombuffer(ptr1, dtxyz, pointsnum)
        ms = np.frombuffer(ptr1, dtm, pointsnum)
        xyzs = np.array(xyzs, dtype='f4,f4,f4')
        xyzs = xyzs.view(np.float32).reshape(pointsnum, 3)
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        xyzs[mmasks[0], ...] = np.nan  # 将无效点转为NAN
        res = xyzs
    elif Mpdat[0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixPointCloud.value:
        dtxyz = np.dtype({'names': ['X', 'Y', 'Z'], 'formats': ['u2', 'u2', 'u2'], 'offsets': [2, 4, 6],
                          'titles': ['Xv', 'Yv', 'Zv'], 'itemsize': 8})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 8})
        barray = bytearray(pointsnum * 8)
        ptr1 = (ct.c_ubyte * (pointsnum * 8)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 8)
        xyzs = np.frombuffer(ptr1, dtxyz, pointsnum)
        xyzs = np.array(xyzs, dtype='u2,u2,u2')
        ss = xyzs.view(np.uint16).reshape(pointsnum, 3)
        xyzs = np.add(np.multiply(ss, [Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.XIncrement,
                                       Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.YIncrement,
                                       Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement]),
                      [Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.X0Pos,
                       Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.Y0Pos,
                       Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos])
        ms = np.frombuffer(ptr1, dtm, pointsnum)
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        xyzs[mmasks[0], ...] = np.nan  # 将无效点转为NAN
        res = xyzs
    elif Mpdat[0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMap.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [2], 'titles': ['Z values'], 'itemsize': 4})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 4})
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Gray values'], 'itemsize': 4})
        barray = bytearray(pointsnum * 4)
        ptr1 = (ct.c_ubyte * (pointsnum * 4)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 4)
        fov_W = Mpdat[0].FrameInfo.DeviceInfo.XMax / 1.5 * 2.0          # 这里的计算是相机出厂设置如此
        fov_H = Mpdat[0].FrameInfo.DeviceInfo.YMax / 1.5 * 2.0
        X_accuracy = fov_W / Mpdat[0].FrameInfo.DeviceInfo.SensorWidth
        Y_accuracy = fov_H / Mpdat[0].FrameInfo.DeviceInfo.SensorHeight
        x_axise = np.linspace(start=0, stop=X_accuracy * w, num=w)
        y_axise = (np.linspace(start=0, stop=Y_accuracy * h, num=h)).reshape((h, 1))
        xmap = np.tile(x_axise, (h, 1))
        ymap = np.tile(y_axise, (1, w))
        ys = ymap.reshape((pointsnum))
        xs = xmap.reshape((pointsnum))
        zs = np.frombuffer(ptr1, dtz, pointsnum).astype(np.float64) * Mpdat[
            0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement + Mpdat[
                 0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos
        ms = np.frombuffer(ptr1, dtm, pointsnum)
        res = np.array([xs, ys, zs]).T
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        res[mmasks[0]] = np.nan  # 将无效点转为NAN
    elif Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMapSimple.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [0], 'titles': ['Z values'], 'itemsize': 2})
        barray = bytearray(pointsnum * 2)
        ptr1 = (ct.c_ubyte * (pointsnum * 2)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum * 2)
        fov_W = Mpdat[0].FrameInfo.DeviceInfo.XMax / 1.5 * 2.0
        fov_H = Mpdat[0].FrameInfo.DeviceInfo.YMax / 1.5 * 2.0
        # X_accuracy / Y_accuracy：每个像素在X / Y方向上代表的实际物理距离（mm / pixel）
        X_accuracy = fov_W / Mpdat[0].FrameInfo.DeviceInfo.SensorWidth          # 20260225 修正四个拼写错误
        Y_accuracy = fov_H / Mpdat[0].FrameInfo.DeviceInfo.SensorHeight
        x_axise = np.linspace(start=0, stop=X_accuracy * w, num=w)
        y_axise = (np.linspace(start=0, stop=Y_accuracy * h, num=h)).reshape((h, 1))
        xmap = np.tile(x_axise, (h, 1))
        ymap = np.tile(y_axise, (1, w))
        ys = ymap.reshape((pointsnum))
        xs = xmap.reshape((pointsnum))
        zs_uint16 = (np.frombuffer(ptr1, dtz, pointsnum)).astype(np.uint16)
        mmasks = np.where(((zs_uint16 == 0) | (zs_uint16 == 65535)))  # 建立有效点掩码矩阵
        zs = zs_uint16.astype(np.float64) * Mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement + Mpdat[
            0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos
        res = np.array([xs, ys, zs]).T
        res[mmasks[0]] = np.nan  # 将无效点转为NAN
    elif Mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_Image2D.value:
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Gray values'], 'itemsize': 1})
        barray = bytearray(pointsnum)
        ptr1 = (ct.c_ubyte * (pointsnum)).from_buffer(barray)
        ct.memmove(ptr1, Mpdat[0].Data, pointsnum)
        gb = np.frombuffer(ptr1, dtg, pointsnum)
        gb = np.array(gb, dtype='B')
        res = gb.view(np.uint8).reshape(h, w)
    return res


def Nppc_GetTrisindex(w, h):
    triangleinds = np.zeros((w, h, 3), dtype=np.int32)
    for y in range(h - 1):
        for x in range(w - 1):
            i1 = x + y * w
            i2 = x + (y + 1) * w
            ind = (x + y * (w - 1)) * 2
            triangleinds[ind, 0] = i1
            triangleinds[ind, 1] = i1 + 1
            triangleinds[ind, 2] = i2
            triangleinds[ind + 1, 0] = i1 + 1
            triangleinds[ind + 1, 1] = i2
            triangleinds[ind + 1, 2] = i2 + 1
    return triangleinds


def Nppc_GetCenter(nppc):
    nppc_nonan = np.delete(nppc, (np.where(np.isnan(nppc)))[0], 0)
    return np.mean(nppc_nonan, 0)


def Nppc_DeleteNan(nppc):
    return np.delete(nppc, (np.where(np.isnan(nppc)))[0], 0)


def Odpc_CreateFromNppc(nppc):
    pc = o3d.geometry.PointCloud()  # open3d可视化
    pc.points = o3d.utility.Vector3dVector(nppc)
    return pc


def Regs_GetRegistrationResult(mpdat1_handle, mpdat2_handle, zmax, zmin, roiinfos, loopinter=32, inter=1, thrs=0.01,
                               debug=False):
    """利用ROI对两个MP点云进行配准,配准流程:
    高度二值化->拟合外轮廓->仿射变换->取仿射变换后的ROI内点云->配准粗定位->配准
    Args:
        mpdat1_handle (_type_): Mp点云1
        mpdat2_handle (_type_): Mp点云2
        zmax (_type_): 高度阈值1
        zmin (_type_): 高度阈值2
        roiinfos (_type_): ROI信息
        loopinter (int, optional): 配准外部迭代次数,用于可视化调试. Defaults to 32.
        inter (int, optional): 配准内部最大迭代次数. Defaults to 1.
        thrs (float, optional): ICP阈值. Defaults to 0.01.

    Returns:
        _type_: _description_
    """
    width = mpdat2_handle[0].FrameInfo.DataInfo.XPixResolution
    height = mpdat2_handle[0].FrameInfo.DataInfo.YPixResolution
    nppc1 = Nppc_Create(mpdat1_handle)
    img1 = mcv.Uitls_GetBinImg(nppc1, width, height, zmax, zmin)
    nppc2 = Nppc_Create(mpdat2_handle)
    img2 = mcv.Uitls_GetBinImg(nppc2, width, height, zmax, zmin)
    if debug:
        img2_color = mps.Uitls_GetColorDepthImage(mpdat2_handle, False, zmax, zmin)
        img1_color = mps.Uitls_GetColorDepthImage(mpdat1_handle, False, zmax, zmin)

    # todo 20260227 根据imgproc.hpp源码可知，MORPH_CLOSE    = 3，所以这里传0应该是不对
    img1_closed = mcv.Cv_MorphologyEx(img1, 25, 25, 0)
    img2_closed = mcv.Cv_MorphologyEx(img2, 25, 25, 0)

    cs1, hy1 = cv.findContours(img1_closed, cv.RETR_TREE, cv.CHAIN_APPROX_SIMPLE)
    cs2, hy2 = cv.findContours(img2_closed, cv.RETR_TREE, cv.CHAIN_APPROX_SIMPLE)
    cs1 = cs1[np.argmax([len(x) for x in cs1])]
    cs2 = cs2[np.argmax([len(x) for x in cs2])]
    cs1_fit = cv.approxPolyDP(cs1, 50, True)
    cs2_fit = cv.approxPolyDP(cs2, 50, True)
    img1_copy = cv.cvtColor(np.copy(img1_closed), cv.COLOR_GRAY2BGR)
    img2_copy = cv.cvtColor(np.copy(img2_closed), cv.COLOR_GRAY2BGR)

    cv.polylines(img1_copy, [cs1_fit], True, [0, 0, 255], 3)
    cv.polylines(img2_copy, [cs2_fit], True, [0, 0, 255], 3)

    img1_plylines_triangle = cv.minEnclosingTriangle(cs1_fit)
    img2_plylines_triangle = cv.minEnclosingTriangle(cs2_fit)

    img1_tris_dist = []
    img2_tris_dist = []

    for i in range(3):
        cv.line(img1_copy, (img1_plylines_triangle[1][i][0]).astype(np.int32),
                (img1_plylines_triangle[1][(i + 1) % 3][0]).astype(np.int32), (255, 255, 0), 5, cv.LINE_AA)
        img1_tris_dist.append(img1_plylines_triangle[1][i][0][0] ** 2 + img1_plylines_triangle[1][i][0][1] ** 2)
    for i in range(3):
        cv.line(img2_copy, (img2_plylines_triangle[1][i][0]).astype(np.int32),
                (img2_plylines_triangle[1][(i + 1) % 3][0]).astype(np.int32), (255, 255, 0), 5, cv.LINE_AA)
        img2_tris_dist.append(img2_plylines_triangle[1][i][0][0] ** 2 + img2_plylines_triangle[1][i][0][1] ** 2)

    img1_tris_dist_maxid = img1_tris_dist.index(max(img1_tris_dist))
    img1_tris_dist_minid = img1_tris_dist.index(min(img1_tris_dist))
    new_img1_tris = copy.deepcopy(img1_plylines_triangle)
    new_img1_tris[1][0] = img1_plylines_triangle[1][img1_tris_dist_minid]
    new_img1_tris[1][1] = img1_plylines_triangle[1][3 - img1_tris_dist_minid - img1_tris_dist_maxid]
    new_img1_tris[1][2] = img1_plylines_triangle[1][img1_tris_dist_maxid]

    img2_tris_dist_maxid = img2_tris_dist.index(max(img2_tris_dist))
    img2_tris_dist_minid = img2_tris_dist.index(min(img2_tris_dist))
    new_img2_tris = copy.deepcopy(img2_plylines_triangle)
    new_img2_tris[1][0] = img2_plylines_triangle[1][img2_tris_dist_minid]
    new_img2_tris[1][1] = img2_plylines_triangle[1][3 - img2_tris_dist_minid - img2_tris_dist_maxid]
    new_img2_tris[1][2] = img2_plylines_triangle[1][img2_tris_dist_maxid]
    if debug:
        print(new_img1_tris)
        print(new_img2_tris)
        mcv.Show_Img(img1_copy, lambda event, x, y, flags, param: None)     # 20260228补全第二个参数
        am21 = cv.getAffineTransform(new_img2_tris[1], new_img1_tris[1])
        img2_Aff = cv.warpAffine(img2_copy, am21, (img2.shape[1], img2.shape[0]))
    am12 = cv.getAffineTransform(new_img1_tris[1], new_img2_tris[1])

    roi_mask_img2 = np.zeros(img2_closed.shape, dtype=np.uint8)
    roi_mask_img1 = np.zeros(img1_closed.shape, dtype=np.uint8)
    for rect in roiinfos[1][1]:
        rp1 = (np.array([rect[1], rect[2], 1])).astype(np.int32)
        rp2 = (np.array([rect[1] + rect[3], rect[2], 1])).astype(np.int32)
        rp3 = (np.array([rect[1] + rect[3], rect[2] + rect[4], 1])).astype(np.int32)
        rp4 = (np.array([rect[1], rect[2] + rect[4], 1])).astype(np.int32)
        p1 = (np.dot(am12, rp1)).astype(np.int32)
        p2 = (np.dot(am12, rp2)).astype(np.int32)
        p3 = (np.dot(am12, rp3)).astype(np.int32)
        p4 = (np.dot(am12, rp4)).astype(np.int32)
        cv.fillPoly(roi_mask_img2, [np.array([p1, p2, p3, p4])], 255)
        cv.fillPoly(roi_mask_img1, [np.array([rp1[0:2], rp2[0:2], rp3[0:2], rp4[0:2]])], 255)
        if debug:
            cv.rectangle(img2_closed, p1.astype(np.int32), p3.astype(np.int32), [0, 0, 0], 3)
            cv.line(img2_color, p1, p2, [255, 0, 0], 1, cv.LINE_AA)
            cv.line(img2_color, p2, p3, [255, 0, 0], 1, cv.LINE_AA)
            cv.line(img2_color, p3, p4, [255, 0, 0], 1, cv.LINE_AA)
            cv.line(img2_color, p4, p1, [255, 0, 0], 1, cv.LINE_AA)
            cv.rectangle(img1_color, rp1[0:2], rp3[0:2], [0, 0, 255], 3)
    if debug:
        vs1 = np.hstack((img2_color, img2_Aff))  # 水平堆叠
        mcv.Show_Img(img2_copy, lambda event, x, y, flags, param: None)     # 20260228补全第二个参数
        mcv.Show_Img(vs1, lambda event, x, y, flags, param: None)     # 20260228补全第二个参数
    aoi_mask_img1_ind = np.where(roi_mask_img1 == 255)
    aoi_mask_img2_ind = np.where(roi_mask_img2 == 255)
    nppc1_aoi_mask = nppc1[aoi_mask_img1_ind[0] * width + aoi_mask_img1_ind[1]]
    nppc2_aoi_mask = nppc2[aoi_mask_img2_ind[0] * width + aoi_mask_img2_ind[1]]
    if debug:
        mcv.Show_Nppc(nppc1_aoi_mask)
        mcv.Show_Nppc(nppc2_aoi_mask)
    print(np.where(np.isnan(nppc1_aoi_mask)), "nan point")
    odpc1 = Odpc_CreateFromNppc(nppc1_aoi_mask)
    odpc2 = Odpc_CreateFromNppc(nppc2_aoi_mask)
    odpc1.remove_non_finite_points()
    odpc2.remove_non_finite_points()
    odpc1.normals = o3d.utility.Vector3dVector(np.zeros((1, 3)))
    odpc2.normals = o3d.utility.Vector3dVector(np.zeros((1, 3)))
    odpc2.estimate_normals()
    odpc1.estimate_normals()
    c1 = (odpc1.get_center())
    c2 = (odpc2.get_center())
    odpc2.translate(c1 - c2)
    if debug:
        vis = o3d.visualization.Visualizer()
        vis.create_window()
        vis.add_geometry(odpc1)
        vis.add_geometry(odpc2)
    if debug:
        save_image = False
    for i in range(loopinter):
        reg_p2l = o3d.pipelines.registration.registration_icp(
            odpc2, odpc1, thrs, np.identity(4),
            # o3d.pipelines.registration.TransformationEstimationPointToPoint()
            o3d.pipelines.registration.TransformationEstimationPointToPlane(),
            o3d.pipelines.registration.ICPConvergenceCriteria(max_iteration=inter)
        )
        if debug:
            time.sleep(0.5)
            odpc2.transform(reg_p2l.transformation)
            vis.update_geometry(odpc2)
            vis.poll_events()
            vis.update_renderer()
            if save_image:
                vis.capture_screen_image("temp_%04d.jpg" % i)
        vis.destroy_window()
        o3d.utility.set_verbosity_level(o3d.utility.VerbosityLevel.Info)
    return reg_p2l, c1 - c2
