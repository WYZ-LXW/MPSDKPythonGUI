import sys

import numpy as np
import cv2 as cv
import PyMps as mps
import PyMpMeasure as mpme
import PyMpCv as mpcv

import ctypes as ct
import time
import weakref
from PyQt5.QtWidgets import (QWidget, QVBoxLayout, QPushButton,
                             QFileDialog, QApplication, QMessageBox)
from PyQt5.QtGui import QWindow
from PyQt5.QtCore import QTimer
import open3d as o3d
import win32gui


import pyqtgraph.opengl as gl
import numpy as np
from PyQt5.QtWidgets import QApplication
import sys


class Mpscameramanager():
    manager = None
    EmployerList = []  # 相机列表
    EmployerNameList = []  # 相机名称列表

    def __init__(self) -> None:
        self.manager = mps.CreateSensor(0, 1)

    def Find_Employer(self):
        Mpscameramanager.EmployerNameList = []
        mps.SensorUpdateDeviceList(self.manager)
        mpsdevicenum = mps.SensorGetDeviceCount(self.manager)  # 获取找到的设备数量
        for i in range(mpsdevicenum):
            self.EmployerList.append(mps.SensorGetDeviceInfo(self.manager, i))
            self.EmployerNameList.append(self.EmployerList[i].DeviceNumber)

    @classmethod
    def KeepCheckingWork(cls, worker, deline, state, checkinterval=0.2):
        """监控相机状态函数"""
        tic = time.time()
        while (time.time() - tic) < deline and (not worker.state == state):
            time.sleep(checkinterval)
        if worker.state == state:
            return True
        else:
            print('Error:状态超时')
            return False


class Mpscameraworker():
    """
    ct.CFUNCTYPE(...) 是 “C 函数类型工厂”，它返回的 self.DataCallBack_Handle 是类型对象
    self.DataCallBack_Handle(self._data_callback) 才是关键：把 Python 的 _data_callback 方法，
    转换成C 语言能识别的函数指针（赋值给 self.MpDataCB1）；
    ct.CFUNCTYPE 不是函数，是创建 C 函数类型的工厂；
    """
    def __init__(self, workerinfo, state_callback=None, log_callback=None) -> None:
        self.lastwork = None
        self.state = -1
        self.name = workerinfo.DeviceName         # DeviceNumber不对
        self.worker = mps.CreateSensor(3, 1)        # 相机实例
        self.info = workerinfo

        # 定义回调类型
        # self.DataCallBack_Handle 是ctypes 包装后的 C 风格函数指针（供 C SDK 调用）
        # 第一步：定义C回调函数的签名（返回值void，参数：int + 结构体指针）
        self.DataCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int, mps.MPSizectorS_DataFrameUndefinedStruct)
        # （指针传递）：  20260116 不太行，后面每个函数都自己把值传递改成了指针传递，如果这里改会比较麻烦
        # self.DataCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int, ct.POINTER(mps.MPSizectorS_DataFrameUndefinedStruct))

        self.StateCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int)
        self.SensorLogCallBack_Handle = ct.CFUNCTYPE(None, ct.c_char_p)

        # 设置数据回调为实例方法
        # 第二步：把Python实例方法 _data_callback 包装成C函数指针
        self.MpDataCB1 = self.DataCallBack_Handle(self._data_callback)

        # 设置状态和日志回调
        self.MpStateCB1 = self.StateCallBack_Handle(state_callback) if state_callback else None
        self.MpLogCB1 = self.SensorLogCallBack_Handle(log_callback) if log_callback else None

        # 注册回调
        # 把这个 C 函数指针注册到 SDK 中——SDK 会记住这个指针，后续有数据时自动调用。
        mps.SensorSetDataCallBack(self.worker, self.MpDataCB1)
        if self.MpStateCB1:
            mps.SensorSetStateCallBack(self.worker, self.MpStateCB1)
        if self.MpLogCB1:
            mps.SensorSetLogCallBack(self.worker, self.MpLogCB1)

    def _data_callback(self, datatype, mpdat):
        """内部数据回调方法"""
        self.lastwork = mpdat
        # 20260116 指针传递版本，需要解引用，还是使用值传递版本比较方便，后续都是在转换的时候转
        # print(mpdat[0].FrameInfo.DataInfo.XPixResolution, " 000")     # 纯结构体，值传递的结果，不能索引，需要指针才可以，其他地方也转了
        print(mpdat.FrameInfo.DataInfo.XPixResolution, " 000")
        self.state = 2  # standby 假设2表示数据就绪状态


    def Employed(self):
        """打开相机"""
        mps.SensorOpen(self.worker, self.info)
        self.state = 1  #UnderInit  假设1表示已连接状态

    def Fired(self):
        """关闭相机"""
        mps.SensorClose(self.worker)
        mps.SensorDelete(self.worker)  # 删除相机实例

    def TakeImage(self):
        """采图,将相机状态置为未知"""
        # if self.state == 1:  # 只有在已连接状态才允许采集
        self.lastwork = None
        self.state = -1
        mps.SensorSetHoldState(self.worker, False)  # 确保不在保持状态
        mps.SensorSoftTrigger(self.worker)



    # 20250801
    def is_connected(self):
        """检查相机是否已连接"""
        return self.state == 1  # 假设1表示已连接状态

    # 20250801
    def wait_for_data(self, timeout=5):
        """等待数据到达"""
        wait_time = 0
        while self.lastwork is None and wait_time < timeout:
            time.sleep(0.1)
            wait_time += 0.1
        return self.lastwork is not None
    # def wait_for_data(self, timeout=5):
    #     """等待数据到达"""
    #     wait_time = 0
    #     while (self.lastwork is None or self.state != 2) and wait_time < timeout:
    #         time.sleep(0.1)
    #         wait_time += 0.1
    #     return self.lastwork is not None and self.state == 2

def state_callback(state):
    """状态回调示例"""
    print(f"相机状态变化: {state}")


def log_callback(msg):
    """日志回调示例"""
    print(f"相机日志: {msg.decode('utf-8')}")




# 20250801更新
# class Mpscameraworker():
#     def __init__(self, workerinfo, state_callback=None, log_callback=None) -> None:
#     # def __init__(self, workerinfo) -> None:
#         self.lastwork = None
#         self.state = -1
#         self.name = workerinfo.DeviceNumber
#         self.worker = mps.CreateSensor(3, 1)
#         self.info = workerinfo
#
#         self.external_state_cb = state_callback
#         self.external_log_cb = log_callback
#
#         # 定义回调类型
#         self.DataCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int, mps.MPSizectorS_DataFrameUndefinedStruct)
#         self.StateCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int)
#         self.SensorLogCallBack_Handle = ct.CFUNCTYPE(None, ct.c_char_p)
#
#         # 定义回调类型 - 注意这里添加了额外的ct.c_void_p参数
#         self.DataCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int, mps.MPSizectorS_DataFrameUndefinedStruct, ct.c_void_p)
#         self.StateCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int, ct.c_void_p)
#         self.SensorLogCallBack_Handle = ct.CFUNCTYPE(None, ct.c_char_p, ct.c_void_p)
#
#         # 设置数据回调为实例方法
#         self.MpDataCB1 = self.DataCallBack_Handle(self._data_callback)
#         self.MpStateCB1 = self.DataCallBack_Handle(self._state_callback)        # 20250801
#         self.MpLogCB1 = self.DataCallBack_Handle(self._log_callback)            # 20250801
#
#         # 注册回调
#         mps.SensorSetDataCallBack(self.worker, self.MpDataCB1)
#         mps.SensorSetStateCallBack(self.worker, self.MpStateCB1)            # 20250801
#         mps.SensorSetLogCallBack(self.worker, self.MpLogCB1)            # 20250801
#
#         # # 注册回调
#         # mps.SensorSetDataCallBack(self.worker, self.MpDataCB1, ct.c_void_p(id(self)))
#         # mps.SensorSetStateCallBack(self.worker, self.MpStateCB1, ct.c_void_p(id(self)))
#         # mps.SensorSetLogCallBack(self.worker, self.MpLogCB1, ct.c_void_p(id(self)))
#
#
#     def _data_callback(self, datatype, mpdat):
#         """内部数据回调方法"""
#         self.lastwork = mpdat
#         self.state = 2  # 假设2表示数据就绪状态
#
#     def _state_callback(self, state):
#         """内部状态回调方法"""
#         self.state = state
#         if self.external_state_cb:
#             self.external_state_cb(state)
#
#     def _log_callback(self, msg):
#         """内部日志回调方法"""
#         if self.external_log_cb:
#             self.external_log_cb(msg)
#
#
#     def Employed(self):
#         """打开相机"""
#         mps.SensorOpen(self.worker, self.info)
#         self.state = 1  # 假设1表示已连接状态
#
#     def Fired(self):
#         """关闭相机"""
#         mps.SensorClose(self.worker)
#         self.state = 0  # 假设0表示已关闭状态
#
#     def TakeImage(self):
#         """采图,将相机状态置为未知"""
#         self.lastwork = None
#         mps.SensorSoftTrigger(self.worker)
#         self.state = -1



# 定义有实际功能的鼠标回调函数
def my_mouse_callback(event, x, y, flags, param):
    # 1. 检测左键点击事件
    if event == cv.EVENT_LBUTTONDOWN:
        print(f"左键点击：坐标({x}, {y})")
        # 还可以获取点击位置的像素值（如果img是参数传入的话）
        if param is not None:
            pixel_value = param[y, x]
            print(f"点击位置像素值：{pixel_value}")
    # 2. 检测鼠标移动事件
    elif event == cv.EVENT_MOUSEMOVE:
        # 实时显示鼠标坐标（注释掉避免输出刷屏）
        # print(f"鼠标移动：坐标({x}, {y})", end='\r')
        pass


def show_depth_image(mpdat_handle, zmax=10.0, zmin=-10.0):
    """显示深度图像
    Args:
        mpdat_handle: 相机数据句柄
        zmax: 最大深度值
        zmin: 最小深度值
    """
    # 使用NpZmap类获取深度图像
    zmap = mpme.NpZmap(mpdat_handle[0])             # [0]是解引用，拿到结构体实例

    # 获取彩色深度图, 做了范围限制的，并且没有判断出来那些是重构失败的点或者过曝点
    color_depth_img = zmap.Get_ColorDepthMap(zmin, zmax)

    # 显示图像
    # mpcv.Show_Img(color_depth_img, lambda event, x, y, flags, param: None)
    mpcv.Show_Img(color_depth_img, lambda event, x, y, flags,
                                          param: my_mouse_callback(event, x, y, flags, color_depth_img))


# 20260123 使用转换格式转为深度图做颜色映射并显示
def show_convert_depth_image(mpdat_handle, zmax=10.0, zmin=-10.0):
    """显示深度图像
    Args:
        mpdat_handle: 相机数据句柄
        zmax: 最大深度值
        zmin: 最小深度值
    """
    # 使用转换格式获取深度图像
    convert_dat = mps.Utils_ConvertTFixZMapFrame(mpdat_handle[0])             # [0]是解引用，拿到结构体实例
    print("convert_dat ", convert_dat)

    from Py_MpMeasure import NpFixDepthZmap
    zmap_obj = NpFixDepthZmap(convert_dat)
    # zmap_obj = NpFixDepthZmap(mpdat_handle[0])

    color_depth_img = zmap_obj.Get_Color_FixZ_DepthMap(zmax, zmin)


    # 显示图像
    # mpcv.Show_Img(color_depth_img, lambda event, x, y, flags, param: None)
    mpcv.Show_Img(color_depth_img, lambda event, x, y, flags,
                                          param: my_mouse_callback(event, x, y, flags, color_depth_img))


from vispy import app, scene


class PointCloudCanvas(scene.SceneCanvas):
    def __init__(self, points):
        super().__init__(keys='interactive')
        self.unfreeze()
        self.view = self.central_widget.add_view()
        self.view.camera = 'turntable'  # 支持旋转/缩放

        # 过滤 NaN
        valid = np.isnan(points).any(axis=1)
        clean_points = points[valid]

        # 创建点云
        self.scatter = scene.Markers()
        self.scatter.set_data(clean_points, face_color='red', size=2)
        self.view.add(self.scatter)
        self.freeze()


# 使用
# canvas = PointCloudCanvas(nppc)
# canvas.show()
# app.run()

def show_point_cloud(mpdat_handle):
    """显示点云数据
    Args:
        mpdat_handle: 相机数据句柄
    """
    # 获取点云数据
    nppc = mpme.Nppc_Create(mpdat_handle)

    # 显示点云
    # mpcv.Show_Nppc(nppc, False)  # True表示使用颜色显示

    canvas = PointCloudCanvas(nppc)
    canvas.show()
    # app.run()

# state_callback = None
# log_callback = None

def main():

    # from PyMps import MPSizectorS_DataPointFloat3DStruct
    # offset_gray = ct.offsetof(mps.MPSizectorS_DataPointFloat3DStruct, 'Gray')
    # offset_mask = ct.offsetof(mps.MPSizectorS_DataPointFloat3DStruct, 'Mask')
    # offset_x = ct.offsetof(mps.MPSizectorS_DataPointFloat3DStruct, 'X')
    # offset_y = ct.offsetof(mps.MPSizectorS_DataPointFloat3DStruct, 'Y')
    # offset_z = ct.offsetof(mps.MPSizectorS_DataPointFloat3DStruct, 'Z')
    #
    # print('Offsets -> Gray:', offset_gray, 'Mask:', offset_mask,
    #       'X:', offset_x, 'Y:', offset_y, 'Z:', offset_z)

    """
    将其转化为方法的任务留给读者
    20260121 直接打印偏移量
    """
    print("Gray.offset", mps.MPSizectorS_DataPointFloat3DStruct.Gray.offset)
    print("Mask.offset", mps.MPSizectorS_DataPointFloat3DStruct.Mask.offset)
    print("X.offset", mps.MPSizectorS_DataPointFloat3DStruct.X.offset)
    print("Y.offset", mps.MPSizectorS_DataPointFloat3DStruct.Y.offset)
    print("Z.offset", mps.MPSizectorS_DataPointFloat3DStruct.Z.offset)


    # 1. 创建管理器并查找设备
    acmanager = Mpscameramanager()
    acmanager.Find_Employer()
    if not acmanager.EmployerList:
        print("未找到相机设备")
        return

    # 2. 创建 worker
    camera = Mpscameraworker(
        acmanager.EmployerList[0],
        state_callback,
        log_callback
    )
    # camera = Mpscameraworker(
    #     acmanager.EmployerList[0]
    # )

    # print(camera.name, "相机已创建")


    # 3. 打开相机
    camera.Employed()
    print("相机已打开")

    time.sleep(1)

    # 4. 采集一帧
    camera.TakeImage()
    print("已发送采集指令，等待数据...")

    # 5. 等待数据回调，最多5秒
    if not Mpscameramanager.KeepCheckingWork(camera, 5, 2):
        print("获取数据超时")
        camera.Fired()
        return
    #
    # # 6. 保存数据
    # if camera.lastwork is not None:
    #     colormax = 10.0
    #     colormin = -10.0
    #     save_path = b"output111.mpdat"
    #     mps.Utils_SaveLocalMpdat(camera.lastwork, save_path, colormax, colormin)
    #     print("数据已保存到 output.mpdat")
    # else:
    #     print("未获取到拍摄数据，保存失败")

    # # 5. 等待数据回调，最多5秒
    # wait_time = 0
    # while camera.lastwork is None and wait_time < 10:       # 条件不对 todo
    #     time.sleep(0.1)
    #     wait_time += 0.1

    # 6. 显示和保存数据
    if camera.lastwork is not None:
        # 显示深度图像
        # show_depth_image(ct.pointer(camera.lastwork))

        # 测试成功，使用转换格式显示深度图，但是没多大意义，目前只是写了深度图的转换函数, 最好还是按照类型来写，这种统一转为深度图再调用的方式好像不行
        # show_convert_depth_image(ct.pointer(camera.lastwork))

        # 显示点云数据
        show_point_cloud(ct.pointer(camera.lastwork))

        # 保存数据
        colormax = 10.0
        colormin = -10.0
        save_path = b"output23.mpdat"
        # depth_save_path = b"output56.mpdat"
        # mpme.mps.Utils_SaveLocalMpdat(camera.lastwork, save_path, colormax, colormin)
        mps.Utils_SaveLocalMpdat(camera.lastwork, save_path, colormax, colormin)
        print("数据已保存到 output223.mpdat")
    else:
        print("未获取到拍摄数据，保存失败")



    # 7. 关闭相机
    camera.Fired()
    print("相机已关闭")


if __name__ == "__main__":
    app = QApplication(sys.argv)
    # 创建OpenGL窗口
    w = gl.GLViewWidget()


    main()


