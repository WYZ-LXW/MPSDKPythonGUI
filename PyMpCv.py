import cv2 as cv
import numpy as np
import PyMps as mps
# import MpSizectorS as mps
import os
import ctypes as ct
import open3d as o3d
from threading import Thread
from matplotlib import cm
import matplotlib.pyplot as plt
import xml.dom.minidom
from scipy import signal


def Uitls_GetBinImg(nppc, w, h, zmax=float('inf'), zmin=-float('inf')):
    pointcloud_numpy_z = nppc[:, 2]
    pointcloud_numpy_z_rangecheck = np.where(((pointcloud_numpy_z > zmin) & (pointcloud_numpy_z < zmax)), 255, 0)
    return (pointcloud_numpy_z_rangecheck.astype(np.uint8)).reshape((h, w))


def Utils_GetZDepthColorImg(nppc, w, h, zmax=float('inf'), zmin=-float('inf')):
    pointcloud_numpy_z = nppc[:, 2]
    pointcloud_numpy_z_rangecheck = np.where(((pointcloud_numpy_z > zmin) & (pointcloud_numpy_z < zmax)),
                                             pointcloud_numpy_z, np.nan)
    pointcloud_numpy_z_rangecheck_colors = Uitls_GetColors(pointcloud_numpy_z_rangecheck)
    return pointcloud_numpy_z_rangecheck_colors.reshape((h, w, 3))


def Utils_GetZDepthGrayImg(nppc, w, h, zmax=float('inf'), zmin=-float('inf')):
    pointcloud_numpy_z = nppc[:, 2]
    pointcloud_numpy_z_rangecheck = np.where(((pointcloud_numpy_z > zmin) & (pointcloud_numpy_z < zmax)),
                                             pointcloud_numpy_z, np.nan)
    pointcloud_numpy_z_rangecheck_gray = Uitls_GetGray(pointcloud_numpy_z_rangecheck)
    return pointcloud_numpy_z_rangecheck_gray.reshape((h, w))


def Uitls_GetColorsFromPointsZ(pointsarray):    # 20260228 补充注释，该函数接收的是一个N*3的
    """提取Numpy3D数组的Z值，并利用matpolit的cm模块进行颜色映射，返回一个归一化的颜色数组
    
    Args:
        pointsarray (_type_): 3D点数组numpy

    Returns:
        _type_: 颜色数组
    """
    pointsz = pointsarray[:, 2]
    colors = cm.nipy_spectral((pointsz - np.min(pointsz)) / (np.max(pointsz) - np.min(pointsz)))
    return np.delete(colors, -1, 1)


def Uitls_GetColors(pointsz):       # 20260228 补充注释，该函数接收的是一个N*1的
    """提取Numpy3D数组的Z值，并利用matpolit的cm模块进行颜色映射，返回一个归一化的颜色数组

    Args:
        pointsarray (_type_): 3D点数组numpy

    Returns:
        _type_: 颜色数组
    """
    pointsarray = np.delete(pointsz, (np.where(np.isnan(pointsz)))[0], 0)
    colors = cm.nipy_spectral((pointsz - np.min(pointsarray)) / (np.max(pointsarray) - np.min(pointsarray)))
    return np.delete(colors, -1, 1)






def Uitls_GetGray(pointsz):
    """提取Numpy3D数组的Z值，并利用matpolit的cm模块进行灰度映射，返回一个归一化的灰度数组

    Args:
        pointsarray (_type_): 3D点数组numpy

    Returns:
        _type_: 颜色数组
    """
    pointsarray = np.delete(pointsz, (np.where(np.isnan(pointsz)))[0], 0)
    colors = ((pointsz - np.min(pointsarray)) / (np.max(pointsarray) - np.min(pointsarray))) * 255
    return colors.astype(np.uint8)


def async_call(fn):
    def wrapper(*args, **kwargs):
        Thread(target=fn, args=args, kwargs=kwargs).start()

    return wrapper


def Show_Img(img, mousecallback):
    # def TrackBarCallBack(param):
    #     pass
    cv.namedWindow('Mpdat', cv.WINDOW_NORMAL)
    cv.resizeWindow('Mpdat', 800, 600)
    cv.setMouseCallback('Mpdat', mousecallback)
    cv.imshow('Mpdat', img)
    # cv.createTrackbar('trabar', 'Mpdat', 0 ,1, TrackBarCallBack)
    # cv.setTrackbarMax('trabar','Mpdat',img.shape[0])
    # cv.setTrackbarMin('trabar','Mpdat',0)
    # cv.setTrackbarMin
    # plt.show()
    cv.waitKey(0)
    cv.destroyAllWindows()  # 关闭窗口并释放资源


def Show_Nppc(nppc, Setcolors=False):
    pointsarray = np.delete(nppc, (np.where(np.isnan(nppc)))[0], 0)
    print(pointsarray, "output")
    # 创建一个 Open3D 的点云几何对象。o3d.utility.Vector3dVector 是 Open3D 用来包装 NumPy 数组的标准方式，它会高效地将数据传递给 C++ 后端。
    pc = o3d.geometry.PointCloud()  # open3d可视化
    pc.points = o3d.utility.Vector3dVector(pointsarray)     # 20260228 补充:不确定是否必须传一个不含nan的数组
    if Setcolors:
        pc.colors = o3d.utility.Vector3dVector(Uitls_GetColorsFromPointsZ(pointsarray))
    # draw_geometries : Open3D 提供的简单但功能强大的 3D 可视化窗口。它可以让你旋转、缩放、平移点云，是调试和展示的理想工具。
    o3d.visualization.draw_geometries([pc], mesh_show_back_face=True, width=800, height=600)


def Show_Odpc(odpc):
    o3d.visualization.draw_geometries(odpc, mesh_show_back_face=True)


def Show_PlaneFit(A, Nppc):
    xyz = np.split(Nppc, 3, 1)
    fig1 = plt.figure()
    # ax1 = fig1.add_subplot(111, projection='3d')
    ax1 = plt.axes(projection='3d')
    ax1.set_xlabel("x")
    ax1.set_ylabel("y")
    ax1.set_zlabel("z")
    ax1.grid(False)  # 关闭网格

    x_p = [np.min(xyz[0]), np.max(xyz[0])]
    y_p = [np.min(xyz[1]), np.max(xyz[1])]
    x_p, y_p = np.meshgrid(x_p, y_p)
    z_p = A[0] * x_p + A[1] * y_p + A[2]
    xx = [(np.min(xyz[0]) + np.max(xyz[0])) / 2, (np.min(xyz[0]) + np.max(xyz[0])) / 2 + A[0]]
    yy = [(np.min(xyz[1]) + np.max(xyz[1])) / 2, (np.min(xyz[1]) + np.max(xyz[1])) / 2 + A[1]]
    zz = [(np.min(xyz[2]) + np.max(xyz[2])) / 2, (np.min(xyz[2]) + np.max(xyz[2])) / 2 - 1]
    map_vir = cm.get_cmap(name='hsv')
    ax1.scatter(xyz[0], xyz[1], xyz[2], c=map_vir((xyz[2] - np.min(xyz[2])) / (np.max(xyz[2]) - np.min(xyz[2]))),
                marker='o')  # 散点图
    ax1.plot_wireframe(x_p, y_p, z_p, rstride=10, cstride=10)  # 线框图
    ax1.plot3D(xx, yy, zz, c='b', linestyle='--')
    # plt.savefig('%s'%(savepath)+'\FitPlane.png',
    #         bbox_inches ="tight",
    #         pad_inches = 1,
    #         transparent = True,
    #         facecolor ="g",
    #         edgecolor ='w',
    #         orientation ='landscape')
    plt.show()


def Nppc_Find_StrightSideEdge(nppc, w, h, edgezmax, edgezmin):
    nppc_binimg = Uitls_GetBinImg(nppc, w, h, edgezmax, edgezmin)
    kernel = np.ones((3, 3), dtype=np.uint8)
    nppc_binimg_erode = cv.erode(nppc_binimg, kernel, iterations=1)
    nppc_binimg_erode_canny = cv.Canny(nppc_binimg_erode, 200, 400)
    return nppc_binimg_erode_canny
    # return np.where(nppc_binimg_erode_canny==255)


def Cv_Erode(img, winsize1=5, winsize2=5, iteration=3):
    kernel = np.ones((winsize1, winsize2), np.uint8)  # 设置kenenel大小
    return cv.erode(img, kernel, iterations=3)  # 腐蚀去除白噪点


def Cv_Dilate(img, winsize1=5, winsize2=5, iteration=3):
    kernel = np.ones((winsize1, winsize2), np.uint8)  # 设置kenenel大小
    return cv.dilate(img, kernel, iterations=3)  # 膨胀还原图形

# 闭运算
def Cv_MorphologyEx(img, winsize1, winsize2, wintype=cv.MORPH_ELLIPSE, morph=cv.MORPH_CLOSE):
    kernel = cv.getStructuringElement(wintype, (winsize1, winsize2))
    return cv.morphologyEx(img, morph, kernel)


def Cv_MatchShapes(winsize1, winsize2, img1, img2):
    img1_closed = Cv_MorphologyEx(img1, winsize1, winsize2, 0)
    img2_closed = Cv_MorphologyEx(img2, winsize1, winsize2, 0)
    cs1, hy1 = cv.findContours(img1_closed, cv.RETR_TREE, cv.CHAIN_APPROX_SIMPLE)
    cs2, hy2 = cv.findContours(img2_closed, cv.RETR_TREE, cv.CHAIN_APPROX_SIMPLE)
    cs1 = cs1[np.argmax([len(x) for x in cs1])]
    cs2 = cs2[np.argmax([len(x) for x in cs2])]
    return cv.matchShapes(cs1, cs2, 1, 0.0)


def Cv_MatchOrb(img1_closed, img2_closed, distthr=30):
    orb = cv.ORB_create()
    kp1 = orb.detect(img1_closed)
    kp2 = orb.detect(img2_closed)

    kp1, des1 = orb.compute(img1_closed, kp1)
    kp2, des2 = orb.compute(img2_closed, kp2)
    # outimg1 = cv.drawKeypoints(img1_closed, keypoints=kp1, outImage=None)
    # outimg2 = cv.drawKeypoints(img2_closed, keypoints=kp2, outImage=None)

    bf = cv.BFMatcher(cv.NORM_HAMMING)
    matches = bf.match(des1, des2)
    min_distance = matches[0].distance
    max_distance = matches[0].distance
    for x in matches:
        if x.distance < min_distance:
            min_distance = x.distance
        if x.distance > max_distance:
            max_distance = x.distance

    # 筛选匹配点
    '''
        当描述子之间的距离大于两倍的最小距离时，认为匹配有误。
        但有时候最小距离会非常小，所以设置一个经验值30作为下限。
    '''
    good_match = []
    for x in matches:
        if x.distance <= max(2 * min_distance, distthr):
            good_match.append(x)

    # 绘制匹配结果
    return cv.drawMatches(img1_closed, kp1, img2_closed, kp2, good_match, outImg=None)


def Cv_FindContours(img, eps=50):
    """找到图像中的最大轮廓

    Args:
        img (_type_): 图像
        eps (int, optional): 外轮廓最大多边形拟合，越大多边形顶点越少. Defaults to 50.

    Returns:
        _type_: _description_
    """
    cts, hs = cv.findContours(img, cv.RETR_EXTERNAL, cv.CHAIN_APPROX_NONE)
    cs1 = cts[np.argmax([len(x) for x in cts])]
    cs1_fit = cv.approxPolyDP(cs1, eps, True)

    return cs1_fit


def Cv_FindEdgeByCanny(img, offset, thr=100):
    img_canny = cv.Canny(img, 200, 400)
    cdst = cv.cvtColor(img_canny, cv.COLOR_GRAY2BGR)
    lines = cv.HoughLines(img_canny, 1, np.pi / 180, thr)
    params = []
    if lines is not None:
        for i in range(0, len(lines)):
            rho = lines[i][0][0]
            theta = lines[i][0][1]
            try:
                params.append([-mps.math.cos(theta) / mps.math.sin(theta),
                               rho / mps.math.sin(theta) + mps.math.cos(theta) / mps.math.sin(theta) * offset[0] +
                               offset[1]])
            except Exception as e:
                print(e)
                params.append(rho + offset[0])
    return params


def Cv_Draw(img, drawobject, color, thickness):
    return cv.drawContours(img, drawobject[1], -1, color, thickness)


class PyCvWindow2D:
    rawdata_colordepthimg = None
    rawdata = None

    def __init__(self, mpdat=mps.MPSizectorS_DataFrameUndefinedStruct()) -> None:
        PyCvWindow2D.rawdata = mpdat
        PyCvWindow2D.rawdata_colordepthimg = mps.Uitls_GetColorDepthImage(ct.pointer(mpdat), True)
        pass

    def MouseCallBack(event, x, y, flags, param):
        if event == cv.EVENT_MOUSEMOVE and flags == cv.EVENT_FLAG_CTRLKEY:
            dp = mps.Uitls_GetDataPointStr(ct.pointer(PyCvWindow2D.rawdata), x, y)
            os.system('cls')
            print(x, ',', y, "DataInfo:", dp)

    def ShowMpdat(mpdat=mps.MPSizectorS_DataFrameUndefinedStruct()):
        if mpdat != None:
            PyCvWindow2D.__init__(self=PyCvWindow2D(), mpdat=mpdat)
            PyCvWindow2D.inicvwindow(PyCvWindow2D.rawdata_colordepthimg)
        else:
            PyCvWindow2D.inicvwindow(PyCvWindow2D.rawdata_colordepthimg)

    def inicvwindow(img):
        cv.namedWindow('Mpdat', cv.WINDOW_NORMAL)
        cv.resizeWindow('Mpdat', 800, 600)
        cv.setMouseCallback('Mpdat', PyCvWindow2D.MouseCallBack)
        cv.imshow('Mpdat', img)
        cv.waitKey(0)
