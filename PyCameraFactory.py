import PyMps as mps
import PyMpCv as mpcv
import PyMpMeasure as mpme
import PyMpFileOpter as mpfo
import ctypes as ct
import numpy as np
import cv2 as cv
import time
import os


class Mpscameramanager():
    manager = None
    EmployerList = []       # 相机列表
    EmployerNameList = []       # 相机名称列表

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
    def KeepCheckingWork(self, worker, deline, state, checkinterval=0.2):
        """监控相机状态函数,为相机设置一个目标状态，如果相机在限定时间内，不能达到目标状态，则返回失败。
        Args:
            worker (_type_): 相机
            deline (_type_): 时间
            state (_type_): 目标状态
            checkinterval (_type_): 检查间隔,默认0.2
        Returns:
            _type_: 相机是否达到目标状态
        """
        tic = time.time()
        while (time.time() - tic) < deline and (not worker.state == state):
            time.sleep(checkinterval)
        if worker.state == state:
            return True
        else:
            print('Error:状态超时')
            return False


class Mpscameraworker():
    def __init__(self, workerinfo, dc, sc, lc) -> None:
        self.lastwork = None
        self.state = -1
        self.name = workerinfo.DeviceNumber
        self.worker = mps.CreateSensor(3, 1)  # ..
        self.info = workerinfo
        self.DataCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int, mps.MPSizectorS_DataFrameUndefinedStruct)
        self.StateCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int)
        self.SensorLogCallBack_Handle = ct.CFUNCTYPE(None, ct.c_char_p)
        self.MpdataCB1 = self.DataCallBack_Handle(dc)
        self.MpStateCB1 = self.StateCallBack_Handle(sc)
        self.MpLogCB1 = self.SensorLogCallBack_Handle(lc)
        mps.SensorSetDataCallBack(self.worker, self.MpdataCB1)
        mps.SensorSetStateCallBack(self.worker, self.MpStateCB1)
        mps.SensorSetLogCallBack(self.worker, self.MpLogCB1)

    def Employed(self):
        mps.SensorOpen(self.worker, self.info)

    def Fired(self):
        mps.SensorClose(self.worker)

    def TakeImage(self):
        """采图,将相机状态置为未知
        """
        self.lastwork = None
        mps.SensorSoftTrigger(self.worker)
        self.state = -1


# 原本的代码
# if __name__=='__d__':
#     acmanager=Mpscameramanager()
#     acmanager.Find_Employer()
#     acworker=Mpscameraworker(acmanager.EmployerList[0])
#     acworker.Employed()
#     time.sleep(1)
#     acworker.TakeImage()
#     Mpscameramanager.KeepCheckingWork(acworker,3,2)
#     mpcv.Show_Img(mps.Uitls_GetColorDepthImage(ct.pointer(acworker.lastwork)))
#     acworker.Fired()



import time
# from PyMps import Mpscameramanager, Mpscameraworker

# 示例回调函数
def data_callback(datatype, mpdat):
    # print("数据回调")
    camera.lastwork = mpdat

def state_callback(state):
    # print("状态回调", state)
    # camera.state = state
    pass

def log_callback(msg):
    # print("日志回调", msg)
    pass

def main():
    # 1. 创建管理器并查找设备
    acmanager = Mpscameramanager()
    acmanager.Find_Employer()
    if not acmanager.EmployerList:
        print("未找到相机设备")
        return

    # 2. 创建 worker 并注册回调
    global camera
    camera = Mpscameraworker(
        acmanager.EmployerList[0],
        data_callback,
        state_callback,
        log_callback
    )

    # 3. 打开相机
    camera.Employed()
    print("相机已打开")

    time.sleep(1)

    # 4. 采集一帧
    camera.TakeImage()
    print("已发送采集指令，等待数据...")

    # 5. 等待数据回调，最多5秒
    wait_time = 0
    while camera.lastwork is None and wait_time < 10:
        time.sleep(0.1)
        wait_time += 0.1

    # 6. 保存数据
    if camera.lastwork is not None:
        colormax = 10.0
        colormin = -10.0
        save_path = b"output22.mpdat"
        # mpme.mps.Utils_SaveLocalMpdat(camera.lastwork, save_path, colormax, colormin)
        mps.Utils_SaveLocalMpdat(camera.lastwork, save_path, colormax, colormin)
        print("数据已保存到 output222.mpdat")
    else:
        print("未获取到拍摄数据，保存失败")

    # 7. 关闭相机
    camera.Fired()
    print("相机已关闭")

if __name__ == "__main__":
    main()