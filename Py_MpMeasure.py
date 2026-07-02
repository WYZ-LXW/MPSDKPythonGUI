import xml

# import cv2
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


class NpFixDepthZmap:
    """
    Numpy Z图像处理类,这里传入的是深度图，源项目是直接传一个MPSizectorS_DataFrameUndefinedStruct进来处理的
    为验证转换效果，所以直接使用convert之后的深度图来转换为array数组
    """
    rawmppc = None  # 指向原始 MPSizectorS 数据帧的指针；看起来没有使用 todo
    data = None  # 指向原始二进制数据的 void* 指针；
    width = None
    height = None

    # 好像用哪个构造类型无关 todo
    # def __init__(self, mppc=mps.MPSizectorS_DataFrameFixZMapStruct()):
    def __init__(self, mppc=mps.MPSizectorS_DataFrameUndefinedStruct()):
        print("mppc ", mppc)
        self.rawmppc = mppc
        self.width = mppc.FrameInfo.DataInfo.XPixResolution
        self.height = mppc.FrameInfo.DataInfo.YPixResolution
        print("self.width ", self.width)
        # self.data = (np.array(Npzmap_FixZ_Create(ct.pointer(mppc)), dtype='u2').view(np.uint16))
        # self.data = np.array(Npzmap_FixZ_Create(ct.pointer(mppc)), dtype='u2')      # 这里不能再转array，小数截断是灰图
        # self.data = Npzmap_FixZ_Create(ct.pointer(mppc))
        self.data = (np.array(Npzmap_FixZ_Create(ct.pointer(mppc)), dtype='f4').view(np.float32))

        print("self.data dimession", self.data.shape)
        for i in range(5):
            print("self.data sample ", self.data[i])

    def Get_Matrix_HW_Data(self):
        return self.data.reshape(self.height, self.width)

    def Get_Color_FixZ_DepthMap(self, zmax, zmin):
        pointCloud_Narray_Z_RangeCheck = np.where(((self.data > zmin) & (self.data < zmax)), self.data, np.nan)
        pointCloud_Narray_Z_RangeCheck_Colors = m_cv.Uitls_GetColors(pointCloud_Narray_Z_RangeCheck, False)
        # return pointCloud_Narray_Z_RangeCheck_Colors
        return pointCloud_Narray_Z_RangeCheck_Colors.reshape((self.height, self.width, 3))


def Npzmap_FixZ_Create(mpdat=ct.POINTER(mps.MPSizectorS_DataFrameFixZMapStruct)):
    """
    创建Z图的Numpy数组
        'names': 给字段起的别名。
    'formats':
        'B' = unsigned byte (uint8)
        'f4' = 4-byte float (float32)
    'offsets': 最关键的部分！ 它明确指定了每个字段在结构体中的字节偏移量。
        M (Mask) 在偏移 1
        Z 在偏移 12
    'itemsize': 整个结构体的大小是 16 字节。

    ctypes.c_ubyte 是 ctypes 模块提供的一个基本数据类型，它映射到 C 语言中的 unsigned char 类型。
    经常用于表示原始字节数据、颜色分量（如 RGB 中的 R、G、B）、或作为结构体中的单个字节字段。 使用 ctypes.c_ubyte 时，最常见的麻烦通常与类型转换和数组/结构体的使用有关。
    """
    w = mpdat.contents.FrameInfo.DataInfo.XPixResolution
    h = mpdat.contents.FrameInfo.DataInfo.YPixResolution
    pointsNum = w * h
    print("pointsNum: ", pointsNum)
    mpdatForamt = mpdat.contents.FrameInfo.DataInfo.DataFormat
    print("mpdatForamt ", mpdatForamt)

    # 初始化res为默认值，避免未定义
    res = None

    if mpdatForamt == mps.MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FloatPointCloud.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['f4'], 'offsets': [12], 'titles': ['Z values'], 'itemsize': 16})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 16})
        barray = bytearray(pointsNum * 16)
        ptr1 = (ct.c_ubyte * (pointsNum * 16)).from_buffer(barray)
        ct.memmove(ptr1, mpdat[0].Data, pointsNum * 16)
        zs = np.frombuffer(ptr1, dtz, pointsNum)
        ms = np.frombuffer(ptr1, dtm, pointsNum)
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        # mmasks[0] 是 无效点的索引数组
        zs[mmasks[0]] = np.nan  # 将无效点转为NAN
        res = zs

    elif mpdatForamt == mps.MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixPointCloud.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['H'], 'offsets': [6], 'titles': ['Zv'], 'itemsize': 8})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 8})
        barray = bytearray(pointsNum * 8)
        ptr1 = (ct.c_ubyte * (pointsNum * 8)).from_buffer(barray)
        ct.memmove(ptr1, mpdat.contents.Data, pointsNum * 8)
        zs = np.frombuffer(ptr1, dtz, pointsNum)
        zs = np.array(zs, dtype='H')  # u2=H
        ss = zs.view(np.uint16)
        zs = (ss * mpdat.contents.FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement +
              mpdat.contents.FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos)
        ms = np.frombuffer(ptr1, dtm, pointsNum)
        mmasks = np.where(ms.astype(np.ubyte) & 0x07 != 0x00)
        zs[mmasks[0]] = np.nan
        res = zs

    # 由于转换前后的格式不变（*****只是改变了结构体和读取的方式*****），所以这里直接处理FixZMap格式
    elif mpdatForamt == mps.MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMap.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [2],
                        'titles': ['Z values'], 'itemsize': 4})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1],
                        'titles': ['M values'], 'itemsize': 4})
        barray = bytearray(pointsNum * 4)
        ptr1 = (ct.c_ubyte * (pointsNum * 4)).from_buffer(barray)
        # 往缓冲区拷贝数据
        ct.memmove(ptr1, mpdat.contents.Data, pointsNum * 4)
        # zs = np.frombuffer(ptr1, dtz, pointsNum).astype(np.float64) *\
        #                     mpdat.contents.FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement + \
        #                     mpdat.contents.FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos

        # 提取并转换为实际高度值（float64，支持nan）

        # 这里取['Z']是直接取结构体的Z字段，返回一个列表，不去列表里面是多个元组
        # zs_uint16 = np.frombuffer(ptr1, dtz, pointsNum)['Z']  # 提取Z字段，uint16
        zs_uint16 = np.frombuffer(ptr1, dtz, pointsNum)  # 提取Z字段，uint16
        scale = mpdat.contents.FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement
        offset = mpdat.contents.FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos
        zs = zs_uint16.astype(np.float64) * scale + offset

        # ms = np.frombuffer(ptr1, dtm, pointsNum)
        # ms = np.frombuffer(ptr1, dtm, pointsNum)['M']
        ms = np.frombuffer(ptr1, dtm, pointsNum)

        # 建立有效点掩码矩阵
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)
        print("mmasks[0].shape ", mmasks[0].shape)
        print("mmasks[0] ", mmasks[0])
        zs[mmasks[0]] = np.nan
        # zs[mmasks[0]] = 0
        res = zs

    elif mpdatForamt == mps.MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMapSimple.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [0], 'titles': ['Z values'], 'itemsize': 2})
        barray = bytearray(pointsNum * 2)
        ptr1 = (ct.c_ubyte * (pointsNum * 2)).from_buffer(barray)
        ct.memmove(ptr1, mpdat.contents.Data, pointsNum * 2)
        zs_uint16 = np.frombuffer(ptr1, dtz, pointsNum).astype(np.uint16)
        mmasks = np.where(((zs_uint16 == 0) | (zs_uint16 == 65535)))  # 建立有效点掩码矩阵
        scale = mpdat.contents.FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement
        offset = mpdat.contents.FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos
        zs = zs_uint16.astype(np.float64) * scale + offset
        zs[mmasks[0]] = np.nan
        res = zs

    elif mpdatForamt == mps.MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_Image2D.value:
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Gray values'], 'itemsize': 1})
        barray = bytearray(pointsNum)
        ptr1 = (ct.c_ubyte * pointsNum).from_buffer(barray)
        ct.memmove(ptr1, mpdat.contents.Data, pointsNum)
        res = np.frombuffer(ptr1, dtg, pointsNum)
    return res


def Nppc_PointCloud_Create(mpdat=ct.POINTER(mps.MPSizectorS_DataFrameUndefinedStruct)):
    """创建Nppc点云数据"""
    w = mpdat.contents.FrameInfo.DataInfo.XPixResolution
    h = mpdat.contents.FrameInfo.DataInfo.YPixResolution
    pointsNum = w * h
    mpdatForamt = mpdat.contents.FrameInfo.DataInfo.DataFormat

    if mpdatForamt == mps.MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FloatPointCloud.value:
        dtxyz = np.dtype({'names': ['X', 'y', 'Z'], 'formats': ['f4', 'f4', 'f4'], 'offsets': [4, 8, 12],
                          'titles': ['Xv', 'Yv', 'Zv'], 'itemsize': 16})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 16})
        barray = bytearray(pointsNum * 16)
        ptr1 = (ct.c_ubyte * (pointsNum * 16)).from_buffer(barray)
        ct.memmove(ptr1, mpdat[0].Data, pointsNum * 16)
        xyzs = np.frombuffer(ptr1, dtxyz, pointsNum)
        ms = np.frombuffer(ptr1, dtm, pointsNum)
        xyzs = np.array(xyzs, dtype='f4, f4, f4')
        xyzs = xyzs.view(np.float32).reshape(pointsNum, 3)
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        # mmasks[0] 是 无效点的索引数组
        # 在处理多维数组（如 Numpy 的 ndarray）时，... 可以替代任意数量的冒号 :，简化多维切片的写法，代表 “剩下的所有维度”。
        xyzs[mmasks[0], ...] = np.nan  # 将无效点转为NAN
        res = xyzs
    elif mpdatForamt == mps.MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixPointCloud.value:
        dtxyz = np.dtype({'names': ['X', 'y', 'Z'], 'formats': ['u2', 'u2', 'u2'], 'offsets': [2, 4, 6],
                          'titles': ['Xv', 'Yv', 'Zv'], 'itemsize': 8})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 16})
        barray = bytearray(pointsNum * 8)
        ptr1 = (ct.c_ubyte * (pointsNum * 8)).from_buffer(barray)
        ct.memmove(ptr1, mpdat[0].Data, pointsNum * 8)
        xyzs = np.frombuffer(ptr1, dtxyz, pointsNum)
        xyzs = np.array(xyzs, dtype='u2, u2, u2')
        ss = xyzs.view(np.float32).reshape(pointsNum, 3)
        xyzs = np.add(np.multiply(ss, [mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.XIncrement,
                                       mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.YIncrement,
                                       mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement]),
                      [mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.X0Pos,
                       mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.Y0Pos,
                       mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos])
        ms = np.frombuffer(ptr1, dtm, pointsNum)
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        xyzs[mmasks[0], ...] = np.nan  # 将无效点转为NAN
        res = xyzs
    elif mpdatForamt == mps.MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMap.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [2], 'titles': ['Xv', 'Yv', 'Zv'], 'itemsize': 4})
        dtm = np.dtype({'names': ['M'], 'formats': ['B'], 'offsets': [1], 'titles': ['Mask values'], 'itemsize': 4})
        barray = bytearray(pointsNum * 4)
        ptr1 = (ct.c_ubyte * (pointsNum * 4)).from_buffer(barray)
        ct.memmove(ptr1, mpdat[0].Data, pointsNum * 4)
        fov_W = mpdat.contents.FrameInfo.DeviceInfo.XMax / 1.5 * 2.0
        fov_H = mpdat.contents.FrameInfo.DeviceInfo.YMax / 1.5 * 2.0
        # X_accuracy / Y_accuracy：每个像素在X / Y方向上代表的实际物理距离（mm / pixel），也就是像素间距
        X_accuracy = fov_W / mpdat.contents.FrameInfo.DeviceInfo.SensorWidth
        Y_accuracy = fov_H / mpdat.contents.FrameInfo.DeviceInfo.SensorHeight
        # 由于SensorWidth和w也就是XPixResolution是相同的，所以其实这行的计算有点多余，stop的值是可以直接fov的值
        x_axis = np.linspace(start=0, stop=X_accuracy * w, num=w)  # X轴坐标数组 # 形状: (w,)  一维行向量
        y_axis = np.linspace(start=0, stop=Y_accuracy * h, num=h).reshape(
            (h, 1))  # 这是为了后续广播机制做准备。 # 形状: (h, 1)  二维列向量（注意reshape成了h行1列）
        # np.tile(A, reps)，reps 是一个元组，表示在每个维度上重复的次数。
        xmap = np.tile(x_axis, (h, 1))  # 复制成 (h, w) 的X坐标矩阵
        ymap = np.tile(y_axis, (1, w))
        # 等价简化写法
        # xmap, ymap = np.meshgrid(x_axis, y_axis)  # 直接生成 (h, w) 的网格

        ys = ymap.reshape((pointsNum))  # 形状从 (h, w) → (h*w,)
        xs = xmap.reshape((pointsNum))
        zs = ((np.frombuffer(ptr1, dtz, pointsNum).astype(np.float64) *
               mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement) +
              mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos)
        ms = np.frombuffer(ptr1, dtm, pointsNum)
        res = np.array([xs, ys, zs]).T  # 形状: (pointsnum, 3)
        mmasks = np.where((ms.astype(np.ubyte) & 0x07) != 0x00)  # 建立有效点掩码矩阵
        res[mmasks[0], ...] = np.nan  # 将无效点转为NAN
        res = res

    elif mpdatForamt == mps.MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMapSimple.value:
        dtz = np.dtype({'names': ['Z'], 'formats': ['u2'], 'offsets': [0], 'titles': ['Z values'], 'itemsize': 2})
        barray = bytearray(pointsNum * 2)
        ptr1 = (ct.c_ubyte * (pointsNum * 2)).from_buffer(barray)
        ct.memmove(ptr1, mpdat[0].Data, pointsNum * 2)
        fov_W = mpdat.contents.FrameInfo.DeviceInfo.XMax / 1.5 * 2.0
        fov_H = mpdat.contents.FrameInfo.DeviceInfo.YMax / 1.5 * 2.0
        X_accuracy = fov_W / mpdat.contents.FrameInfo.DeviceInfo.SensorWidth
        Y_accuracy = fov_H / mpdat.contents.FrameInfo.DeviceInfo.SensorHeight
        x_axis = np.linspace(start=0, stop=X_accuracy * w, num=w)  # X轴坐标数组 # 形状: (w,)  一维行向量
        y_axis = np.linspace(start=0, stop=Y_accuracy * h, num=h).reshape(
            (h, 1))  # 这是为了后续广播机制做准备。 # 形状: (h, 1)  二维列向量（注意reshape成了h行1列）
        xmap, ymap = np.meshgrid(x_axis, y_axis)  # 直接生成 (h, w) 的网格
        ys = ymap.reshape((pointsNum))  # 形状从 (h, w) → (h*w,)
        xs = xmap.reshape((pointsNum))
        zs_uint16 = np.frombuffer(ptr1, dtz, pointsNum).astype(np.float16)
        mmasks = np.where(((zs_uint16 == 0) | (zs_uint16 == 65535)))  # 建立有效点掩码矩阵
        zs = (zs_uint16.astype(np.float64) *
              mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.ZIncrement +
              mpdat[0].FrameInfo.PostProcessSettings.PointScaleSetting.Z0Pos)
        res = np.array([xs, ys, zs]).T  # 形状: (pointsnum, 3)
        res[mmasks[0]] = np.nan  # 将无效点转为NAN
    elif mpdatForamt == mps.MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_Image2D.value:
        dtg = np.dtype({'names': ['G'], 'formats': ['B'], 'offsets': [0], 'titles': ['Gray values'], 'itemsize': 1})
        barray = bytearray(pointsNum)
        ptr1 = (ct.c_ubyte * pointsNum).from_buffer(barray)
        ct.memmove(ptr1, mpdat.contents.Data, pointsNum)
        gb = np.frombuffer(ptr1, dtg, pointsNum)
        gb = np.array(gb, dtype='B')
        res = gb.view(np.uint8).reshape(h, w)
    return res


def odpc_create_from_nppc(nppc):
    pc = o3d.geometry.PointCloud()      # open3d可视化
    pc.points = o3d.utility.Vector3dVector(nppc)
    return pc

# 点云配准
def Regs_GetRegistraionResult(mpdat1_handle, mpdat2_handle, zmax, zmin, roiinfos, loopinter=32, inter=1, thrs=0.01,
                              debug=False):
    """
    利用ROI对两个MP点云进行配准,配准流程:
    高度二值化->拟合外轮廓->仿射变换->取仿射变换后的ROI内点云->配准粗定位->配准
    Args:
        mpdat1_handle: 参考点云（目标）的MP数据句柄，配准后mpdat2将对齐到mpdat1
        mpdat2_handle: 待配准点云（源）的MP数据句柄
        zmax: 高度阈值上限，用于二值化提取有效高度区域
        zmin: 高度阈值下限，用于二值化提取有效高度区域
        roiinfos: ROI区域信息，包含需要关注的感兴趣区域坐标
        loopinter: 配准外部迭代次数，用于可视化调试，默认32次
        inter: 配准内部最大迭代次数（ICP单次最大迭代），默认1次
        thrs: ICP对应点距离阈值，默认0.01米，超过此距离的点对不参与计算
        debug: 是否开启调试可视化模式，默认False

    Returns:
        reg_p2l: ICP配准结果对象，包含变换矩阵、fitness等信息
        c1 - c2: 初始平移向量（质心对齐的偏移量）
    """

    # ============================================================
    # 步骤1: 获取图像尺寸并创建二值化高度图
    # ============================================================
    # 从mpdat2获取图像分辨率（假设两个点云分辨率相同）
    width = mpdat2_handle[0].FrameInfo.DataInfo.XPixResolution
    height = mpdat2_handle[0].FrameInfo.DataInfo.YPixResolution
    # 将MP格式点云转换为Numpy点云数组 (N, 3) - 包含x,y,z坐标
    nppc1 = Nppc_PointCloud_Create(mpdat1_handle)
    nppc2 = Nppc_PointCloud_Create(mpdat2_handle)
    # 根据高度阈值生成二值图像：zmin <= z <= zmax 的区域为255，其余为0
    # 这样可以提取出物体轮廓，排除背景和噪声
    img1 = m_cv.utils_get_bin_img(nppc1, width, height, zmax, zmin)
    img2 = m_cv.utils_get_bin_img(nppc2, width, height, zmax, zmin)

    # 调试模式：生成彩色深度图用于可视化
    if debug:  # 后头试试true 自动获取颜色范围
        img1_color = mps.Uitls_GetColorDepthImage(mpdat1_handle, False, zmax, zmin)
        img2_color = mps.Uitls_GetColorDepthImage(mpdat2_handle, False, zmax, zmin)

    # ============================================================
    # 步骤2: 形态学处理 - 闭运算填充轮廓内部空洞
    # ============================================================
    # 使用25x25的核进行形态学闭运算（先膨胀后腐蚀）
    # 作用：连接断裂的轮廓线，填充小的空洞，使轮廓更完整
    # 0: 矩形 (cv2.MORPH_RECT)
    # 1: 十字形 (cv2.MORPH_CROSS)
    # 2: 椭圆 (cv2.MORPH_ELLIPSE)
    img1_closed = m_cv.Cv_MorphologyEx(img1, 25, 25, 0)
    img2_closed = m_cv.Cv_MorphologyEx(img2, 25, 25, 0)

    # ============================================================
    # 步骤3: 提取外轮廓并拟合多边形
    # ============================================================
    # 查找轮廓：轮廓检索模式 RETR_TREE模式提取所有轮廓的层级关系
    # 轮廓逼近方法 CHAIN_APPROX_SIMPLE：压缩水平、垂直、对角线段，只保留端点
    cs1, hy1 = cv.findContours(img1_closed, cv.RETR_LIST, cv.CHAIN_APPROX_SIMPLE)
    cs2, hy2 = cv.findContours(img2_closed, cv.RETR_LIST, cv.CHAIN_APPROX_SIMPLE)

    # 选择最长的轮廓（假设为物体外轮廓，排除小噪声轮廓）
    cs1 = cs1[np.argmax([len(i) for i in cs1])]
    cs2 = cs2[np.argmax([len(i) for i in cs2])]

    # 多边形逼近：用epsilon=50的精度拟合轮廓，True表示闭合曲线
    # 将复杂轮廓简化为多边形，减少顶点数量，提高后续处理稳定性
    # 用于轮廓多边形逼近, epsilon是原始轮廓与逼近轮廓之间的最大允许距离，值越小逼近越精确（顶点越多），值越大轮廓越简化（顶点越少）
    # 逼近后的多边形顶点集（格式和输入 curve 一致，N×1×2 的 numpy 数组）。
    cs1_fit = cv.approxPolyDP(cs1, 50, True)
    cs2_fit = cv.approxPolyDP(cs2, 50, True)

    # 创建可视化图像副本 np.copy() 对纯数值 NumPy 数组是完全的深拷贝
    img1_copy = cv.cvtColor(np.copy(img1_closed), cv.COLOR_GRAY2BGR)
    img2_copy = cv.cvtColor(np.copy(img2_closed), cv.COLOR_GRAY2BGR)

    # 在图像上绘制拟合的多边形轮廓（红色，线宽3）
    cv.polylines(img1_copy, [cs1_fit], True, (0, 0, 255), 3)
    cv.polylines(img2_copy, [cs2_fit], True, (0, 0, 255), 3)

    # ============================================================
    # 步骤4: 计算最小外接三角形（用于粗配准的关键几何特征）
    # ============================================================
    # 最小外接三角形：包含整个轮廓的最小面积三角形
    # 返回值为 (area, triangle_vertices)，triangle_vertices是3x1x2的数组
    img1_plylines_triangle = cv.minEnclosingTriangle(cs1_fit)
    img2_plylines_triangle = cv.minEnclosingTriangle(cs2_fit)

    # 计算三角形三个顶点到原点的距离平方（用于确定顶点顺序）
    img1_tris_dist = []
    img2_tris_dist = []

    # 绘制三角形边（黄色，线宽5）并计算距离
    for i in range(3):
        # 绘制边：顶点i到顶点(i+1)%3
        cv.line(img1_copy, img1_plylines_triangle[1][i][0].astype(np.int32),
                img1_plylines_triangle[1][(i + 1) % 3][0].astype(np.int32),
                (255, 255, 0), 5, cv.LINE_AA)  # 黄色，抗锯齿
        # 计算到原点(0,0)的距离平方：x² + y²
        img1_tris_dist.append(
            np.square(img1_plylines_triangle[1][i][0][0]) + np.square(img1_plylines_triangle[1][i][0][1]))

    for i in range(3):
        # 绘制边：顶点i到顶点(i+1)%3
        cv.line(img2_copy, img2_plylines_triangle[1][i][0].astype(np.int32),
                img2_plylines_triangle[1][(i + 1) % 3][0].astype(np.int32),
                (255, 255, 0), 5, cv.LINE_AA)  # 黄色，抗锯齿
        # 计算到原点(0,0)的距离平方：x² + y²
        img2_tris_dist.append(
            np.square(img2_plylines_triangle[1][i][0][0]) + np.square(img2_plylines_triangle[1][i][0][1]))

    # ============================================================
    # 步骤5: 统一三角形顶点顺序（关键！确保两个三角形对应关系正确）
    # ============================================================
    # 策略：按到原点的距离排序，最近点为0号，最远点为2号，中间点为1号
    # 这样可以保证两个三角形的顶点一一对应，不受旋转影响

    # 对参考图像三角形重新排序
    img1_tris_dist_maxid = img1_tris_dist.index(max(img1_tris_dist))
    img1_tris_dist_minid = img1_tris_dist.index(min(img1_tris_dist))
    new_img1_tris = copy.deepcopy(img1_plylines_triangle)
    new_img1_tris[1][0] = img1_plylines_triangle[1][img1_tris_dist_minid]  # 最近点 -> 0号
    new_img1_tris[1][1] = img1_plylines_triangle[1][3 - img1_tris_dist_minid - img1_tris_dist_maxid]
    new_img1_tris[1][2] = img1_plylines_triangle[1][img1_tris_dist_maxid]  # 最远点 -> 2号

    # 对待配准图像三角形进行同样的排序
    img2_tris_dist_maxid = img2_tris_dist.index(max(img2_tris_dist))
    img2_tris_dist_minid = img2_tris_dist.index(min(img2_tris_dist))
    new_img2_tris = copy.deepcopy(img2_plylines_triangle)
    new_img2_tris[1][0] = img2_plylines_triangle[1][img2_tris_dist_minid]  # 最近点 -> 0号
    new_img2_tris[1][1] = img2_plylines_triangle[1][3 - img2_tris_dist_minid - img2_tris_dist_maxid]
    new_img2_tris[1][2] = img2_plylines_triangle[1][img2_tris_dist_maxid]  # 最远点 -> 2号

    # 调试输出
    if debug:
        print(new_img1_tris)
        print(new_img2_tris)
        m_cv.show_img(img1_copy, lambda event, x, y, flags, param: None)
        # 计算从img2到img1的仿射变换（调试用）
        am21 = cv.getAffineTransform(new_img2_tris[1], new_img1_tris[1])  # 计算仿射变换矩阵
        img2_AFF = cv.warpAffine(img2_copy, am21, dsize=(img2.shape[1], img2.shape[0]))

    # 计算从img1到img2的仿射变换矩阵（2x3矩阵）
    # 这是粗配准的核心：通过三角形对应关系计算旋转+缩放+平移
    am12 = cv.getAffineTransform(new_img1_tris[1], new_img1_tris[1])

    # ============================================================
    # 步骤6: 根据ROI信息创建掩码，并应用仿射变换
    # ============================================================
    # 创建空的ROI掩码图像（0表示非ROI区域，255表示ROI区域）
    roi_mask_img1 = np.zeros(img1_closed.shape, dtype=np.uint8)  # 参考图像空间
    roi_mask_img2 = np.zeros(img2_closed.shape, dtype=np.uint8)  # 待配准图像空间

    # 遍历所有ROI矩形区域
    # roiinfos[1][1] 包含多个矩形信息 [label, x, y, width, height, ...]
    for rect in roiinfos[1][1]:
        # 在参考图像(img1)空间中定义矩形的四个角点（齐次坐标）
        rp1 = np.array([rect[1], rect[2], 1]).astype(np.int32)  # 左上
        rp2 = np.array([rect[1] + rect[3], rect[2], 1]).astype(np.int32)  # 右上
        rp3 = np.array([rect[1] + rect[3], rect[2] + rect[4], 1]).astype(np.int32)  # 右下
        rp4 = np.array([rect[1], rect[2] + rect[4], 1]).astype(np.int32)  # 左下

        # 使用仿射变换将ROI从img1空间映射到img2空间
        # 注意：am12是2x3矩阵，需要与3x1向量相乘
        p1 = np.dot(am12, rp1).astype(np.int32)  # 变换后的左上
        p2 = np.dot(am12, rp2).astype(np.int32)
        p3 = np.dot(am12, rp3).astype(np.int32)
        p4 = np.dot(am12, rp4).astype(np.int32)

        # 在img1的掩码上填充原始多边形
        cv.fillPoly(roi_mask_img1, [np.array([rp1[0:2], rp2[0:2], rp3[0:2], rp4[0:2]])], 255)
        # 在img2的掩码上填充变换后的多边形（255表示ROI区域）
        cv.fillPoly(roi_mask_img2, [np.array([p1[0:2], p2[0:2], p3[0:2], p4[0:2]])], 255)

        # 调试可视化-----不理解为什么一定要做类型转换
        if debug:
            print(type(p1))
            print(p1.astype(np.int32))
            cv.rectangle(img2_closed, p1.astype(np.int32), p3.astype(np.int32), [0, 0, 0], 3)
            cv.line(img2_color, p1, p2, (255, 0, 0), 1, cv.LINE_AA)
            cv.line(img2_color, p2, p3, (255, 0, 0), 1, cv.LINE_AA)
            cv.line(img2_color, p3, p4, (255, 0, 0), 1, cv.LINE_AA)
            cv.line(img2_color, p4, p1, (255, 0, 0), 1, cv.LINE_AA)
            cv.rectangle(img1_color, rp1[0:2], rp3[0:2], [0, 0, 255], 3)

    # 调试：显示ROI变换结果对比
    if debug:
        vs1 = np.hstack((img2_color, img2_AFF))  # 水平堆叠原始和仿射变换结果
        m_cv.show_img(img2_copy, lambda event, x, y, flags, param: None)
        m_cv.show_img(vs1, lambda event, x, y, flags, param: None)

    # ============================================================
    # 步骤7: 提取ROI区域内的点云数据
    # ============================================================
    # 获取掩码中非零像素的索引（即ROI区域的像素坐标）
    aoi_mask_img1_ind = np.where(roi_mask_img1 == 255)  # 参考图像ROI像素索引
    aoi_mask_img2_ind = np.where(roi_mask_img2 == 255)  # 待配准图像ROI像素索引

    # 将2D像素索引转换为1D点云数组索引，提取对应的3D点
    # 点云数组是按行优先存储的：index = y * width + x
    nppc1_aoi_mask = nppc1[aoi_mask_img1_ind[0] * width + aoi_mask_img1_ind[1]]
    nppc2_aoi_mask = nppc2[aoi_mask_img2_ind[0] * width + aoi_mask_img2_ind[1]]

    if debug:
        m_cv.show_nppc(nppc1_aoi_mask)
        m_cv.show_nppc(nppc2_aoi_mask)

    # ============================================================
    # 步骤8: 转换为Open3D点云格式并预处理
    # ============================================================
    # 将numpy数组转换为Open3D点云对象
    # FIXME 20260228 这里传入的数组是包含nan的，理论上需要删除
    odpc1 = odpc_create_from_nppc(nppc1_aoi_mask)
    odpc2 = odpc_create_from_nppc(nppc2_aoi_mask)

    # 移除无效点（NaN或Inf坐标）
    odpc1.remove_non_finite_points()        # 这个函数的位置很奇怪，.pyd翻译后的存根文件
    odpc2.remove_non_finite_points()

    # 初始化法向量（先置零，后面重新估计）
    odpc1.normals = o3d.utility.Vector3dVector(np.zeros((1,3)))
    odpc2.normals = o3d.utility.Vector3dVector(np.zeros((1,3)))

    # 估计点云法向量（Point-to-Plane ICP需要法向量信息）
    odpc2.estimate_normals()
    odpc1.estimate_normals()

    # 计算质心（用于初始对齐）
    c1 = odpc1.get_center()    # 参考点云质心
    c2 = odpc2.get_center()    # 待配准点云质心

    # 初始对齐：将odpc2平移，使其质心与odpc1重合
    # 这是ICP的良好初始值，避免陷入局部最优
    odpc2.translate(c1-c2)

    # 调试：创建Open3D可视化窗口
    if debug:
        vis = o3d.visualization.Visualizer()
        vis.create_window(width=800,  # 窗口宽度
                          height=600,)  # 窗口高度
        vis.add_geometry(odpc1)
        vis.add_geometry(odpc2)
        save_image = True    # 是否保存每一帧图像

    # ============================================================
    # 步骤9: ICP精配准（核心算法）
    # ============================================================

    for i in range(loopinter):
        # 执行Point-to-Plane ICP配准
        reg_p2l = o3d.pipelines.registration.registration_icp(
            odpc2,          # 源点云（待配准）
            odpc1,          # 目标点云（参考）
            thrs,           # 最大对应点距离阈值，超过此距离的点对不考虑
            np.identity(4),         # 初始变换矩阵（4x4单位矩阵，因为已经质心对齐）
            o3d.pipelines.registration.TransformationEstimationPointToPlane(),        # 点到平面ICP，更精确
            o3d.pipelines.registration.ICPConvergenceCriteria(max_iteration=inter)      # 收敛条件
        )

        # 调试：可视化迭代过程
        if debug:
            time.sleep(0.5)
            odpc2.transform(reg_p2l.transformation)     # 应用本次迭代的变换
            vis.update_geometry(odpc2)      # 更新显示
            vis.poll_events()       # 处理窗口事件
            vis.update_renderer()       # 刷新渲染器
            if save_image:
                vis.capture_screen_image("temp_%04d.jpg" % i)  # 保存截图

    # 清理可视化资源
    if debug:
        vis.destroy_window()
        o3d.utility.set_verbosity_level(o3d.utility.VerbosityLevel.Info)
    print("=====输出结果=====")
    print(reg_p2l.transformation)
    print(reg_p2l.fitness)
    print(reg_p2l.inlier_rmse)

    # 返回配准结果和初始平移向量
    return reg_p2l, c1 - c2

