import ctypes as ct
from ctypes.util import find_library
import enum
import cv2 as cv
from struct import unpack
import math
import numpy as np
from matplotlib import cm
import time
import sys
from pathlib import Path
from numpy.lib.recfunctions import structured_to_unstructured

sys.path.append(str(Path(__file__).resolve().parents[1]))  # 将父级目录加入执行目录列表

# 两个都可以
Mpsapi = ct.CDLL(r"./MP_dll/MPSizectorS_API.dll")
# Mpsapi = ct.WinDLL(r"./MP_dll/MPSizectorS_API.dll")


# //// MPSizectorS API Types


# /*************Consts***********/

MPSIZECTORS_PRODUCT_NAME_MAX_LEN = 32
MPSIZECTORS_PRODUCT_SERIAL_NUMBER_MAX_LEN = 32
MPSIZECTORS_DEBUG_STATES_SIZE = 32


# /*************Enumerations***********/


# 日志输出媒介枚举。
class MPSizectorS_LogMediaTypeEnum(enum.Enum):
    """
    日志输出媒介枚举。作为设备类的构造函数参数
    """
    MPSizectorS_LogMediaType_Off = 0
    MPSizectorS_LogMediaType_Console = 1
    MPSizectorS_LogMediaType_File = 2
    MPSizectorS_LogMediaType_CallBack = 3


MPSizectorS_LogMediaType = ct.c_int


class MPSizectorS_DeviceStateTypeEnum(enum.Enum):
    """
    设备状态枚举。
    """
    MPSizectorS_DeviceStateType_Disconnected = 0
    MPSizectorS_DeviceStateType_UnderInit = 1
    MPSizectorS_DeviceStateType_StandBy = 2
    MPSizectorS_DeviceStateType_UnderExposure = 3
    MPSizectorS_DeviceStateType_UnderTransfer = 4


MPSizectorS_DeviceStateType = ct.c_int


class MPSizectorS_MultiHeadConfigTypeEnum(enum.Enum):
    """
    多头配置枚举。
    """
    MPSizectorS_HeadConfigType_SingleHead = 0
    MPSizectorS_HeadConfigType_TwoHead = 1
    MPSizectorS_HeadConfigType_FourHead = 2


MPSizectorS_MultiHeadConfigType = ct.c_int


class MPSizectorS_InterfaceTypeEnum(enum.Enum):
    """
    设备连接接口类型枚举。
    """
    MPSizectorS_InterfaceType_NULL = 0
    MPSizectorS_InterfaceType_U2 = 1
    MPSizectorS_InterfaceType_U3 = 2


MPSizectorS_InterfaceType = ct.c_int


# 数据格式枚举。
class MPSizectorS_DataFormatTypeEnum(enum.Enum):
    """
    数据格式枚举。
    """
    MPSizectorS_DataFormatType_FloatPointCloud = 0
    MPSizectorS_DataFormatType_FixPointCloud = 1
    MPSizectorS_DataFormatType_FixZMap = 3
    MPSizectorS_DataFormatType_FixZMapSimple = 5
    MPSizectorS_DataFormatType_Image2D = 8


MPSizectorS_DataFormatType = ct.c_int


# 1. 枚举：用于语义（Python 层面）
class MPSizectorS_TSNSourceTypeEnum(enum.Enum):
    """
    触发信号来源枚举
    """
    # MPSizectorS_TSNSourceType_SoftTrigger = ct.c_int(0)         # 软件触发 这里不转也可以
    # MPSizectorS_TSNSourceType_AutoTrigger = ct.c_int(1)
    # MPSizectorS_TSNSourceType_HardTrigger = ct.c_int(2)
    MPSizectorS_TSNSourceType_SoftTrigger = 0
    MPSizectorS_TSNSourceType_AutoTrigger = 1
    MPSizectorS_TSNSourceType_HardTrigger = 2


# 2. 类型别名：用于 ctypes 布局（C 层面）
MPSizectorS_TSNSourceType = ct.c_int


class MPSizectorS_WorkingModeTypeEnum(enum.Enum):
    """
    设备工作模式枚举。
    """
    MPSizectorS_WorkingModeType_3D_Fast = 0
    MPSizectorS_WorkingModeType_3D_Standard = 1
    MPSizectorS_WorkingModeType_3D_Precise = 2
    MPSizectorS_WorkingModeType_3D_SuperPrecise = 3
    MPSizectorS_WorkingModeType_2D_White = 4
    MPSizectorS_WorkingModeType_2D_Black = 5
    MPSizectorS_WorkingModeType_2D_Grid = 6
    MPSizectorS_WorkingModeType_2D_ExposurePrediction = 7
    MPSizectorS_WorkingModeType_3D_SuperFast = 8
    MPSizectorS_WorkingModeType_3D_FastPrecision = 9
    MPSizectorS_WorkingModeType_3D_SuperDynamic = 10


MPSizectorS_WorkingModeType = ct.c_int


# 触发源枚举。
class MPSizectorS_TriggerSourceTypeEnum(enum.Enum):
    """
    触发源枚举。
    """
    MPSizectorS_TriggerSourceType_SoftTriggerOnly = 0
    MPSizectorS_TriggerSourceType_KeepRunning = 1
    MPSizectorS_TriggerSourceType_HardTrigger_I0 = 2
    MPSizectorS_TriggerSourceType_HardTrigger_I1 = 3


MPSizectorS_TriggerSourceType = ct.c_int


# 曝光模式枚举。
class MPSizectorS_ExposureModeTypeEnum(enum.Enum):
    """
    曝光模式枚举。
    """
    MPSizectorS_ExposureModeType_Manual = 0  # 手动曝光模式。采用固定的曝光次数和曝光强度。在3D工作模式下，当曝光次数大于1，3D数据为HDR融合的结果。
    MPSizectorS_ExposureModeType_ManualRepeat = 1  # 手动重复曝光模式。采用曝光强度1进行指定次数的重复拍摄。最终输出的3D数据为多次拍摄得到的多个3D数据的平均值。2D工作模式下不适用。
    MPSizectorS_ExposureModeType_AutoNHDR = 2  # 自动NHDR曝光模式。设备根据指定的曝光次数自动决定曝光强度。2D工作模式下不适用。
    MPSizectorS_ExposureModeType_AutoPHDR = 3  # 自动PHDR曝光模式。设备根据指定的3D成像质量阈值


MPSizectorS_ExposureModeType = ct.c_int


# 3D数据输出模式枚举。
class MPSizectorS_DataOutModeTypeEnum(enum.Enum):
    """
    3D数据输出模式枚举。
    """
    MPSizectorS_DataOutModeType_FloatPointCloud = 0
    MPSizectorS_DataOutModeType_FixPointCloud = 1
    MPSizectorS_DataOutModeType_FixZMap = 3  # 定点数深度图数据模式。没有X,Y的信息，Z通过16位定点数表示。#
    MPSizectorS_DataOutModeType_FixZMapSimple = 5  # 简化的定点数深度图数据模式。没有X,Y以及灰度和掩码的信息，Z通过16位定点数表示。


MPSizectorS_DataOutModeType = ct.c_int


# 输出引脚模式枚举。
class MPSizectorS_OutputPinModeTypeEnum(enum.Enum):
    """
    输出引脚模式枚举。
    """
    MPSizectorS_OutputPinModeType_UserControlled = 0,  # 由用户控制。输出值由用户控制的寄存器决定。
    MPSizectorS_OutputPinModeType_InitDone = 1,  # 输出信号为初始化状态。对于正极性，1表示初始化完成。
    MPSizectorS_OutputPinModeType_UnderExposure = 2,  # 输出信号为正在曝光状态。对于正极性，1表示正在曝光。
    MPSizectorS_OutputPinModeType_Busy = 3,  # 输出信号为忙状态。对于正极性，1表示设备正忙。与正在曝光不同，当设备正在传输数据时，忙状态也为1。
    MPSizectorS_OutputPinModeType_TriggerExternalExposure = 4  # 输出触发外部光源的信号。取决于外部曝光的使能设置：如果使能了白光，将输出相应一个曝光触发信号；如果使能RGB，则输出相应连续3个曝光触发信号；如果同时使能白光和RGB，则输出相应连续4个曝光触发信号； 如果没有使能任何外部曝光，则无输出。


MPSizectorS_OutputPinModeType = ct.c_int


# 温度反馈状态枚举。
class MPSizectorS_TemperatureFeedBackStateTypeEnum(enum.Enum):
    """
    温度反馈状态枚举。
    """
    MPSizectorS_TemperatureFeedBackStateType_InRange = 0
    MPSizectorS_TemperatureFeedBackStateType_TooHigh = 1
    MPSizectorS_TemperatureFeedBackStateType_TooLow = 2


MPSizectorS_TemperatureFeedBackStateType = ct.c_int


# 20250724 新增-------------------------------开始
# 曝光区域形状枚举。
class MPSizectorS_ExpROIShapeTypeEnum(enum.Enum):
    """曝光区域形状枚举。"""
    Rect = 0,
    Circle = 1


MPSizectorS_ExpROIShapeType = ct.c_int


# 曝光区域极性枚举。
class MPSizectorS_ExpROIPolarityTypeEnum(enum.Enum):
    """曝光区域极性枚举。"""
    Negative = 0,
    Positive = 1


MPSizectorS_ExpROIPolarityType = ct.c_int


# 抗频闪模式枚举。
class MPSizectorS_AntiLampFlickerModeTypeEnum(enum.Enum):
    """抗频闪模式枚举。"""
    Off = 0,
    Hz50 = 1,
    Hz60 = 2


MPSizectorS_AntiLampFlickerModeType = ct.c_int


# 后处理类型枚举。
class MPSizectorS_PostProcessTypeEnum(enum.Enum):
    """后处理类型枚举。"""
    MPSizectorS_PostProcessType_RangeCheck = 0,
    MPSizectorS_PostProcessType_RemoveBurrs = 1,
    MPSizectorS_PostProcessType_Mend = 2,
    MPSizectorS_PostProcessType_Filtrate = 3


MPSizectorS_PostProcessType = ct.c_int


# 软件预处理类型枚举。
class MPSizectorS_SoftwarePreprocessTypeEnum(enum.Enum):
    """软件预处理类型枚举。"""
    MPSizectorS_SoftwareProcessType_Invalid = 255,
    MPSizectorS_SoftwareProcessType_RangeCheck = 0,
    MPSizectorS_SoftwareProcessType_RemoveBurrs = 1,
    MPSizectorS_SoftwareProcessType_Mend = 2,
    MPSizectorS_SoftwareProcessType_Filtrate = 3,
    MPSizectorS_SoftwareProcessType_MedianFilter = 4,


MPSizectorS_SoftwarePreprocessType = ct.c_int


# 软件预处理参数类型枚举。
class MPSizectorS_SoftwarePreprocessModeTypeEnum(enum.Enum):
    """软件预处理参数类型枚举。"""
    MPSizectorS_SoftwarePreprocessModeType_Off = 0,
    MPSizectorS_SoftwarePreprocessModeType_Weak = 1,
    MPSizectorS_SoftwarePreprocessModeType_Normal = 2,
    MPSizectorS_SoftwarePreprocessModeType_Strong = 3,
    MPSizectorS_SoftwarePreprocessModeType_Custom = 4


MPSizectorS_SoftwarePreprocessModeType = ct.c_int


# 硬件预处理参数类型枚举。
class MPSizectorS_HardwarePreprocessModeTypeEnum(enum.Enum):
    """硬件预处理参数类型枚举。"""
    MPSizectorS_HardwarePreprocessModeType_Weak = 0,
    MPSizectorS_HardwarePreprocessModeType_Normal = 1,
    MPSizectorS_HardwarePreprocessModeType_Strong = 2,
    MPSizectorS_HardwarePreprocessModeType_Custom = 3


MPSizectorS_HardwarePreprocessModeType = ct.c_int


# 20250724 新增-------------------------------结束


# Dump存储内容类型枚举。
class MPSizectorS_DumpContentTypeEnum(enum.Enum):
    """Dump存储内容类型枚举。"""
    MPSizectorS_DumpContentType_Basic = 0,
    MPSizectorS_DumpContentType_Normal = 1,
    MPSizectorS_DumpContentType_Expert = 2,


MPSizectorS_DumpContentType = ct.c_int


# Bayer转换排序类型枚举。。
class MPSizectorS_BayerTransferTypeEnum(enum.Enum):
    """Bayer转换排序类型枚举。。"""
    RGGB = 0,
    GBRG = 1,


MPSizectorS_BayerTransferType = ct.c_int


#
class MPSizectorS_UserLogTypeEnum(enum.Enum):
    """ """
    InfoLog = 0,
    NoticeLog = 1,
    SuccessLog = 2,
    FailureLog = 3,


MPSizectorS_UserLogType = ct.c_int


# /*************Structures***********/

# region Setting Inner Structures

# 用于存储设备信息。
class MPSizectorS_DeviceInfoStructType(ct.Structure):
    """
    用于存储设备信息的结构体
    """
    # _fields_ = [("DeviceName", ct.c_wchar * 32),
    #             ("DeviceNumber", ct.c_wchar * 32),
    # _fields_ = [("DeviceName", ct.c_wchar * MPSIZECTORS_PRODUCT_NAME_MAX_LEN),      # windows下使用c_wchar
    #             ("DeviceNumber", ct.c_wchar * MPSIZECTORS_PRODUCT_SERIAL_NUMBER_MAX_LEN),
    _fields_ = [("DeviceName", ct.c_uint16 * MPSIZECTORS_PRODUCT_NAME_MAX_LEN),
                ("DeviceNumber", ct.c_uint16 * MPSIZECTORS_PRODUCT_SERIAL_NUMBER_MAX_LEN),
                ("IsActive", ct.c_bool),
                ("HWVersion", ct.c_float),
                ("FWVersion", ct.c_float),
                ("MinSdkVersion", ct.c_float),
                # ("SensorWidht", ct.c_uint),           # 拼写错误 20260225修改如下 L
                ("SensorWidth", ct.c_uint),
                ("SensorHeight", ct.c_uint),
                ("SensorResloution", ct.c_uint),
                ("BinningPossibility", ct.c_bool),
                ("ExtenExporsurePossibility", ct.c_bool),  # 设备是否支持外部光源曝光的2D拍摄。
                ("MultiHeadConfig", MPSizectorS_MultiHeadConfigType),
                ("SensorBinningWidth", ct.c_uint),
                ("SensorBinningHeight", ct.c_uint),
                ("SensorBinningResolution", ct.c_uint),
                ("XMax", ct.c_float),
                ("YMax", ct.c_float),
                ("ZMax", ct.c_float),
                ("InterfaceType", MPSizectorS_InterfaceType)]


# TSN信息结构体。标示了一个有效的触发信号的信号来源，及其序列号。
class MPSizectorS_TSNStructType(ct.Structure):
    """TSN信息结构体。标示了一个有效的触发信号的信号来源，及其序列号。"""
    _fields_ = [("Source", MPSizectorS_TSNSourceType),
                ("SN", ct.c_uint)]

    def __init__(self, source=MPSizectorS_TSNSourceTypeEnum.MPSizectorS_TSNSourceType_SoftTrigger, sn=0):
        super().__init__()
        # 允许传入枚举成员或整数
        if isinstance(source, MPSizectorS_TSNSourceTypeEnum):
            self.Source = source.value
        else:
            self.Source = int(source)
        self.SN = sn

    # TODO 这里不知道有没有影响，后续看情况再说
    def __eq__(self, other):
        if not isinstance(other, MPSizectorS_TSNStructType):
            return False
        return (self.Source == other.Source) and (self.SN == other.SN)

    def __ne__(self, other):
        return not self.__eq__(other)

    def __repr__(self):
        source_names = {
            MPSizectorS_TSNSourceTypeEnum.MPSizectorS_TSNSourceType_SoftTrigger: "SoftTrigger",
            MPSizectorS_TSNSourceTypeEnum.MPSizectorS_TSNSourceType_AutoTrigger: "AutoTrigger",
            MPSizectorS_TSNSourceTypeEnum.MPSizectorS_TSNSourceType_HardTrigger: "HardTrigger",
        }
        source_str = source_names.get(self.Source, f"UNKNOWN_VALUE({self.Source})")
        return f"MPSizectorS_TSNStructType(Source={source_str}, SN={self.SN})"


# 数据信息结构体，在head pack中使用。
class MPSizectorS_HeadPackDataInfoStructType(ct.Structure):
    """数据信息结构体，在head pack中使用。"""
    _fields_ = [("DataFormat", MPSizectorS_DataFormatType),
                ("DataNumber", ct.c_ubyte),  # 在此数据帧中包含的图像数量。对于3D数据帧，0表示仅包含1幅3D信息。
                ("DataTag", ct.c_ushort),  # 数据标签。该变量由客户设置，用于在触发时标记不同的拍摄目的，并在回调中识别。
                ("XPixResolution", ct.c_ushort),
                ("YPixResolution", ct.c_ushort),
                ("DeviceTimeStamp", ct.c_uint),
                ("PCTimeStamp", ct.c_longlong),
                ("TSN", MPSizectorS_TSNStructType)]


# 基础设置结构体。
class MPSizectorS_BasicSettingsStructType(ct.Structure):
    """基础设置结构体。"""
    _fields_ = [("WorkingMode", MPSizectorS_WorkingModeType),
                ("HoldState", ct.c_bool),
                ("BinningState", ct.c_bool),
                ("RoiX0Rodio", ct.c_ubyte),
                ("RoiY0Rodio", ct.c_ubyte),
                ("RoiWidhtRodio", ct.c_ubyte),
                ("RoiHeightRodio", ct.c_ubyte),
                ("TriggerSource", MPSizectorS_TriggerSourceType)]


# 基础曝光设置。
class MPSizectorS_ExposureBasicSettingStructType(ct.Structure):
    """基础曝光设置。"""
    _fields_ = [("ExposureMode", MPSizectorS_ExposureModeType),
                ("ExposureNum", ct.c_ubyte),
                ("AutoHDRPriority", ct.c_ubyte),  # 自动HDR优先级，有效范围为[0, 7]。0表示以完整性为最高优先级，7表示以重复精度为最高优先级。
                ("AutoPHDRQuility", ct.c_ubyte)]  # 自动PHDR质量，有效范围为[0, 100]。0表示最低的质量要求，100表示最高的质量要求。


# 曝光设置结构体。
class MPSizectorS_ExposureSettingsStructType(ct.Structure):
    """曝光设置结构体。"""
    _fields_ = [("ExposureBasicSetting", MPSizectorS_ExposureBasicSettingStructType),
                ("UserGain", ct.c_ubyte),  # 用户增益（仅对3D有效）。有效范围为[0, 3]。更高的用户增益将缩短曝光时间，但降低重复精度。
                ("ExposureIntensity3D_1st", ct.c_float),
                ("ExposureIntensity3D_2st", ct.c_float),
                ("ExposureIntensity3D_3st", ct.c_float),
                ("ExposureIntensity2D", ct.c_float),
                ("MultiHeadExpoVarMode", ct.c_ubyte),  # 3D工作模式的四头曝光模式，有效范围为[0, 15]。
                ("MultiHeadExpoVarRatio", ct.c_ubyte)]  # 3D工作模式的四头曝光差异，有效范围为[0, 15]。


# 外部光源的曝光设置结构体。
class MPSizectorS_ExternalExposureSettingsStructType(ct.Structure):
    """外部光源的曝光设置结构体。"""
    _fields_ = [("ExternalExposureEnable", ct.c_ubyte),  # 外部光源使能。Bit 0设置白光使能；Bit 1设置RGB使能；1为开启，0为关闭。
                ("ExternalExposureGain", ct.c_ushort),
                # 外部光源增益。Bit 0 ~ Bit 3设置白光增益；Bit 4 ~ Bit 7设置红光增益；Bit 8 ~ Bit 11设置绿光增益；Bit 12 ~ Bit 15设置蓝光增益。有效范围[0, 4]。
                ("ExternalExposureTimeWhite_us", ct.c_ushort),
                ("ExternalExposureTimeRed_us", ct.c_ushort),
                ("ExternalExposureTimeGreen_us", ct.c_ushort),
                ("ExternalExposureTimeBlue_us", ct.c_ushort)]


# 自动HDR的计算结果反馈结构体。该结构体的信息由设备产生，并通过head pack发回至用户端。
class MPSizectorS_AutoHDRResultStructType(ct.Structure):
    """自动HDR的计算结果反馈结构体。该结构体的信息由设备产生，并通过head pack发回至用户端。"""
    _fields_ = [("IsUsingAutoHDRResult", ct.c_bool),  # 自动HDR结果是否被运用到当前拍摄。
                ("ExposureNum", ct.c_ubyte),
                ("AutoHDR_ExposureIntensity3D_1st", ct.c_float),
                ("AutoHDR_ExposureIntensity3D_2st", ct.c_float),
                ("AutoHDR_ExposureIntensity3D_3st", ct.c_float),
                ("Score", ct.c_ubyte)]  # 自动HDR得到的曝光设置的预估得分。有效范围为[0, 100]。


# 重构设置结构体。
class MPSizectorS_ReconstructionSettingsStructType(ct.Structure):
    """重构设置结构体。"""
    """ 
    OverExposureFilterThreshold
    /// 过曝滤除阈值，有效范围为[0, 16]和254。
    /// 值为0时，允许任何程度的过曝，不剔除任何过曝点。
    /// 值为16时，不允许任何成都的过曝，剔除所有过曝点。
    /// 值为254时，设备根据不同的3D工作模式，自动设置过曝滤除阈值。
    """
    _fields_ = [("OverExposureFilterThreshold", ct.c_ubyte),
                ("ValidPointThreshold0", ct.c_byte),  # 有效点阈值0。有效范围为[0, 100]。0为最宽松，100为最严格。
                ("ValidPointThreshold1", ct.c_byte),
                ("BurrFilterThreshold0", ct.c_byte),
                ("BurrFilterThreshold1", ct.c_byte),
                ("PreProcessLoopNum", ct.c_byte),  # 预处理迭代次数。有效范围为[0, 5]。设置为0时，预处理功能关闭。更高的迭代次数将带来更平滑的表面，但损失更多图像细节。
                ("PreProcessThreshold", ct.c_byte)]  # 预处理阈值。有效范围为[0, 100]。更大的值将更大程度地减少预处理对台阶边缘的变形。


# 多头重构设置结构体。
class MPSizectorS_MultiHeadSettingsStructType(ct.Structure):
    """多头重构设置结构体。"""
    _fields_ = [("ProjectionMode", ct.c_byte),
                # 投影模式。Bit 0设置投影0的使能；Bit 1设置投影1的使能；Bit 2设置投影2的使能；Bit 3设置投影3的使能；1为开启，0为关闭。
                ("MergeParam0", ct.c_ubyte),  # 融合参数0。有效范围为[0, 7]。更大的值将增大该因素的影响。
                ("MergeParam1", ct.c_ubyte),  # 融合参数1。有效范围为[0, 7]。更大的值将增大该因素的影响。
                ("MergeParam2", ct.c_ubyte),  # 融合参数2。有效范围为[0, 4]。更大的值将增大该因素的影响。
                ("MergeParamThresold", ct.c_ubyte)]  # 融合阈值。有效范围为[0, 7]。更大的值将减少参与融合的头的数量。


# region PostProcess Settings Structures


# 旋转平移矩阵结构体。
class MPSizectorS_RTMatrixStructType(ct.Structure):
    """旋转平移矩阵结构体。"""
    _fields_ = [("R00", ct.c_float),
                ("R01", ct.c_float),
                ("R02", ct.c_float),
                ("R10", ct.c_float),
                ("R11", ct.c_float),
                ("R12", ct.c_float),
                ("R20", ct.c_float),
                ("R21", ct.c_float),
                ("R22", ct.c_float),
                ("T0", ct.c_float),
                ("T1", ct.c_float),
                ("T2", ct.c_float)]


class MPSizectorS_CorrectDistortionParamStructType(ct.Structure):
    _fields_ = [("p1", ct.c_double),
                ("p2", ct.c_double),
                ("p3", ct.c_double),
                ("p4", ct.c_double),
                ("p5", ct.c_double),
                ("p6", ct.c_double),
                ("p7", ct.c_double),
                ("p8", ct.c_double),
                ("p9", ct.c_double)]


# /// 定点数映射设置结构体。用于在浮点数和定点数点云之间转换。\n
class MPSizectorS_PointScaleSettingStructType(ct.Structure):
    """
    /// 定点数映射设置结构体。用于在浮点数和定点数点云之间转换。\n
    /// 例：浮点数和定点数格式的X值关系如下：XFloat = XIncrement * XFixedPoint + X0Pos
    """
    _fields_ = [("X0Pos", ct.c_float),  # 当定点数数据为0时，所表示的X轴坐标值。
                ("XIncrement", ct.c_float),  # 当定点数数据增加1时，所表示的X轴坐标值的增量。
                ("XReserved", ct.c_float),  # 保留。
                ("Y0Pos", ct.c_float),
                ("YIncrement", ct.c_float),
                ("YReserved", ct.c_float),
                ("Z0Pos", ct.c_float),  # 当定点数数据为0时，所表示的Z轴坐标值。
                ("ZIncrement", ct.c_float)]  # 当定点数数据增加1时，所表示的Z轴坐标值的增量。


# 由用户指定的范围检查设置结构体。包含了X, Y, Z轴的有效范围信息。
class MPSizectorS_RangeCheckSettingStructType(ct.Structure):
    """由用户指定的范围检查设置结构体。包含了X, Y, Z轴的有效范围信息。"""
    _fields_ = [("UXMax", ct.c_float),
                ("UXMin", ct.c_float),
                ("UYMax", ct.c_float),
                ("UYMin", ct.c_float),
                ("UZMax", ct.c_float),
                ("UZMin", ct.c_float)]


# 后处理设置结构体。
class MPSizectorS_PostProcessSettingsStructType(ct.Structure):
    """后处理设置结构体。"""
    _fields_ = [("DataOutMode", MPSizectorS_DataOutModeType),  # 3D数据输出模式。
                ("UserRTMatrixEnableState", ct.c_bool),
                ("RTMatrix", MPSizectorS_RTMatrixStructType),
                ("PointScaleSetting", MPSizectorS_PointScaleSettingStructType),
                ("RangeCheckEnableState", ct.c_bool),
                ("RangeCheckSetting", MPSizectorS_RangeCheckSettingStructType)]


# endregion


class MPSizectorS_RangeImage(ct.Structure):
    _fields_ = [("ZRawData", ct.POINTER(ct.c_float)),
                ("RangeData", ct.POINTER(ct.c_ushort)),
                ("Textures", ct.POINTER(ct.c_ubyte)),
                ("Mask", ct.POINTER(ct.c_bool)),
                ("Width", ct.c_uint),
                ("Height", ct.c_uint),
                ("Xoffset", ct.c_float),
                ("Yoffset", ct.c_float),
                ("Zoffset", ct.c_float),
                ("PixelInterval", ct.c_float),
                ("ZInterval", ct.c_float)]


def mpsrtmat2string(mpsrt):
    return str(mpsrt.R00) + ',' + str(mpsrt.R01) + ',' + str(mpsrt.R02) + ',' + str(mpsrt.R10) + ',' + str(
        mpsrt.R11) + ',' + str(mpsrt.R12) + ',' + str(mpsrt.R20) + ',' + str(mpsrt.R21) + ',' + str(mpsrt.R22) + str(
        mpsrt.T0) + ',' + str(mpsrt.T1) + ',' + str(mpsrt.T2)


# 该函数将点尺度设置转换为字符串格式，保留三位小数
def mpspointscale2str(mpsps):
    return str(round(mpsps.X0Pos, 3)) + ',' + str(round(mpsps.XIncrement, 3)) + ',' + str(
        round(mpsps.Y0Pos, 3)) + ',' + str(round(mpsps.YIncrement, 3)) + ',' + str(round(mpsps.Z0Pos, 3)) + ',' + str(
        round(mpsps.ZIncrement, 3))


def mpsrange2str(mpsrange):
    return str(mpsrange.UXMax) + ',' + str(mpsrange.UXMin) + ',' + str(mpsrange.UYMax) + ',' + str(
        mpsrange.UYMin) + ',' + str(mpsrange.UZMax) + ',' + str(mpsrange.UZMin)


# ////General Settings Structures

# 通用设置结构体。
class MPSizectorS_GeneralSettingsStructType(ct.Structure):
    """通用设置结构体。"""
    _fields_ = [("AutoSleepEnableState", ct.c_bool),  # 自动休眠功能的使能状态。
                ("AutoSleepDelayMS", ct.c_ushort)]


# ////Debug Info Structures

# region Debug Info Structures

# 温度反馈信息结构体。
class MPSizectorS_TemperatureFeedbackStructType(ct.Structure):
    """温度反馈信息结构体。"""
    _fields_ = [("SensorValid", ct.c_bool),
                ("TempValueC", ct.c_byte),
                ("TemperatureFeedBacKState", MPSizectorS_TemperatureFeedBackStateType)  # 温度状态判断。指示该传感器的读数是否在范围之内。
                ]


# 调试信息结构体，由设备产生并通过head pack发送至PC。该结构体是StatesStructType的简略版本。
class MPSizectorS_HeadDebugInfoStructType(ct.Structure):
    """调试信息结构体，由设备产生并通过head pack发送至PC。该结构体是StatesStructType的简略版本。"""
    _fields_ = [("ConnectionTimeMS", ct.c_uint),
                ("SnapCnt", ct.c_uint),  # 设备拍摄计数，包括2D拍摄与3D拍摄。
                ("TotalTransferRetryNum", ct.c_ushort),  # 传输重试总次数。
                ("CurrentTransferRetryNum", ct.c_ushort),  # 当前帧的传输重试次数。
                ("TotalCaptureRetryNum", ct.c_ushort),  # 拍摄重试总计数。
                ("TempCore", MPSizectorS_TemperatureFeedbackStructType),
                ("Temp0", MPSizectorS_TemperatureFeedbackStructType),
                ("Temp1", MPSizectorS_TemperatureFeedbackStructType),
                ("Temp2", MPSizectorS_TemperatureFeedbackStructType),
                ("InitStates", ct.c_uint),  # 设备初始化状态寄存器。byte 0: 0x00 表示正在初始化， 0x01 表示初始化完成且未进入睡眠模式。 0x02 表示正在睡眠模式。\n
                ("EXTIOInput", ct.c_ubyte),
                # 硬件输入引脚状态。由于head pack被频繁且规律地发送回PC，用户可以通过读取head pack中的该变量来刷新输入引脚状态，而不是直接读取寄存器。
                ("SettingValidation", ct.c_bool)  # 当前设备的设置是否有效，0时无效，其他时有效。设置无效时无法触发拍摄。
                ]


# endregion


# ////Expert Settings Structures

# region Expert Settings Structures

# 20250724 新增------------------------------开始
# 曝光区域的结构体。
class MPSizectorS_ExpROIStructType(ct.Structure):
    """曝光区域的结构体。"""
    _fields_ = [("ExpROIXCenter", ct.c_ushort),
                ("ExpROIYCenter", ct.c_ushort),
                ("ExpROIWidth", ct.c_ushort),
                ("ExpROIHeight", ct.c_ushort),
                # ("ShapeType", MPSizectorS_ExpROIShapeTypeEnum),       # 这么写会报错
                ("ShapeType", ct.c_int),
                ("IsBase", ct.c_bool),  # 曝光区域的是否为基准区域。
                # ("Polarity", MPSizectorS_ExpROIPolarityTypeEnum)
                ("Polarity", ct.c_int)
                ]
    # ("Polarity", ct.c_int)]


# 抗过曝使能的结构体。
class MPSizectorS_SuppressExpoEnableStructType(ct.Structure):
    """抗过曝使能的结构体。"""
    _fields_ = [("SuppressExpo1Enable", ct.c_bool),  # 曝光抑制参数1。
                ("SuppressExpo2Enable", ct.c_bool),
                ("SuppressExpo3Enable", ct.c_bool)]


# 翻转使能的结构体。
class MPSizectorS_FlipEnableStructType(ct.Structure):
    """翻转使能的结构体。"""
    _fields_ = [("FlipXEnable", ct.c_bool),
                ("FlipYEnable", ct.c_bool)]


# 多头高度监控位置的结构体。
class MPSizectorS_MonitorPositionStructType(ct.Structure):
    """多头高度监控位置的结构体。"""
    _fields_ = [("MonitorPositionX", ct.c_ushort),
                ("MonitorPositionY", ct.c_ushort)]


# 多头监控Z值的结构体。
class MPSizectorS_MonitorZStructType(ct.Structure):
    """多头监控Z值的结构体。"""
    _fields_ = [("Z0", ct.c_float),
                ("Z1", ct.c_float),
                ("Z2", ct.c_float),
                ("Z3", ct.c_float)]


# 专业设置的结构体。
class MPSizectorS_ExpertSettingsStructType(ct.Structure):
    """专业设置的结构体。"""
    _fields_ = [("ExpROINum", ct.c_ubyte),
                ("ExpROI", MPSizectorS_ExpROIStructType * 4),
                ("Reserved", ct.c_ubyte),
                ("SuppressExpoEnable", MPSizectorS_SuppressExpoEnableStructType),
                ("FlipEnableStructType", MPSizectorS_FlipEnableStructType),
                # ("AntiLampFlickerMode", MPSizectorS_AntiLampFlickerModeTypeEnum),         # 这么写会报错
                ("AntiLampFlickerMode", ct.c_int),
                ("MonitorPosition", MPSizectorS_MonitorPositionStructType * 4),
                ("MonitorZArr", MPSizectorS_MonitorZStructType * 4)]


# 自动HDR高级设置结构体。
class MPSizectorS_AutoHDRAdvanceSettingsStructType(ct.Structure):
    """自动HDR高级设置结构体。"""
    _fields_ = [("AutoHDRAdvanceSettingsEnable", ct.c_bool),
                ("DiffPrejudgePatternEnable", ct.c_bool),  # 是否启用差分预测图。
                ("PrejudgePatternGain", ct.c_ubyte)  # 预测图增益。
                ]


# 曝光系数设置结构体。
class MPSizectorS_ExpICoefSettingsStructType(ct.Structure):
    """曝光系数设置结构体。"""
    _fields_ = [("ExpICoef", ct.c_float),  # 20260113修改
                ("ExpICoefMax", ct.c_float)]


# 标定参数结构体,将工作坐标转换到相机和投影坐标系,坐标系的单位是毫米。
class MPSizectorS_CalibParamStructType(ct.Structure):
    """标定参数结构体,将工作坐标转换到相机和投影坐标系,坐标系的单位是毫米。"""
    _fields_ = [("CalibDate", ct.c_uint),
                ("CF1", ct.c_float),  # 相机侧焦距除以Sx,单位毫米。
                ("CF2", ct.c_float),  # 相机侧焦距除以Sy,单位毫米。
                ("CC1", ct.c_float),  # 相机侧图像中主点的X坐标。
                ("CC2", ct.c_float),  # 相机侧图像中主点的Y坐标。
                ("CSx", ct.c_float),  # 相机侧传感器上两个相邻单元之间的水平距离。
                ("CSY", ct.c_float),  # 相机侧传感器上两个相邻单元之间的垂直距离。
                ("CKappa", ct.c_float),  # 相机侧畸变系数，用于模拟径向镜头的畸变。
                ("CR00", ct.c_float),
                ("CR01", ct.c_float),
                ("CR02", ct.c_float),
                ("CR10", ct.c_float),
                ("CR11", ct.c_float),
                ("CR12", ct.c_float),
                ("CR20", ct.c_float),
                ("CR21", ct.c_float),
                ("CR22", ct.c_float),  # 相机侧旋转矩阵参数
                ("CT0", ct.c_float),
                ("CT1", ct.c_float),
                ("CT2", ct.c_float),  # 相机侧Z方向偏移量
                ("PF1", ct.c_float * 4),  # 投影侧焦距除以Sx,单位毫米。
                ("PF2", ct.c_float * 4),  # 投影侧焦距除以Sy,单位毫米。
                ("PC1", ct.c_float * 4),  # 投影侧图像中主点的X坐标。
                ("PC2", ct.c_float * 4),  # 投影侧图像中主点的Y坐标。
                ("PSx", ct.c_float * 4),  # 投影侧传感器上两个相邻单元之间的水平距离。
                ("PSY", ct.c_float * 4),  # 投影侧传感器上两个相邻单元之间的垂直距离。
                ("PKappa", ct.c_float * 4),  # 投影侧畸变系数，用于模拟径向镜头的畸变。
                ("PR00", ct.c_float * 4),
                ("PR01", ct.c_float * 4),
                ("PR02", ct.c_float * 4),
                ("PR10", ct.c_float * 4),
                ("PR11", ct.c_float * 4),
                ("PR12", ct.c_float * 4),
                ("PR20", ct.c_float * 4),
                ("PR21", ct.c_float * 4),
                ("PR22", ct.c_float * 4),  # 投影侧旋转矩阵参数
                ("PT0", ct.c_float * 4),
                ("PT1", ct.c_float * 4),
                ("PT2", ct.c_float * 4)  # 投影侧Z方向偏移量
                ]


class PreprocessPresetRemoveBurrsStructType(ct.Structure):
    _fields_ = [
        ("ParamWinSize", ct.c_ubyte),
        ("ParamWinSize2", ct.c_ubyte),
        ("ParamSlopeLevel", ct.c_ubyte),
        ("ParamNeighborCloseLevel", ct.c_ubyte),
        ("ParamNeighborNumLevel", ct.c_ubyte),
        ("ParamEdgeSuppressLevel", ct.c_ubyte),
        ("Reserved", ct.c_ubyte * 2)  # 2字节的保留字段
    ]


class PreprocessPresetMendStructType(ct.Structure):
    _fields_ = [
        ("ParamWinSize", ct.c_ubyte),
        ("ParamWinSize2", ct.c_ubyte),
        ("Method", ct.c_ubyte),
        ("Reserved", ct.c_ubyte)  # 1字节的保留字段
    ]


class PreprocessPresetFiltrateStructType(ct.Structure):
    _fields_ = [
        ("ParamWinSize", ct.c_ubyte),
        ("ParamNeighborCloseLevel", ct.c_ubyte),
        ("ParamNeighborNumLevel", ct.c_ubyte),
        ("filtrateMendPointOnly", ct.c_bool)
    ]


class PreprocessPresetMedianFilterStructType(ct.Structure):
    _fields_ = [
        ("FilterWinSize", ct.c_ubyte),
        ("Reserved", ct.c_ubyte * 3)  # 3字节的保留字段
    ]


class PreprocessPresetStructType(ct.Structure):
    _fields_ = [
        ("RemoveBurrsPreset", PreprocessPresetRemoveBurrsStructType),
        ("MendPreset", PreprocessPresetMendStructType),
        ("FiltratePreset", PreprocessPresetFiltrateStructType),
        ("MedianFilterPreset", PreprocessPresetMedianFilterStructType)
    ]


# 软件预处理预设参数列表结构体。
class SoftwarePreprocessPresetParamListStructType(ct.Structure):
    """软件预处理预设参数列表结构体。"""
    _fields_ = [
        ("Version", ct.c_ushort * 4),  # 4个unsigned short的数组
        ("MinZ", ct.c_float),
        ("MaxZ", ct.c_float),
        ("ZPrecision", ct.c_float),
        ("PresetParam", PreprocessPresetStructType * 3)  # 3个PreprocessPresetStructType的数组
    ]


class PrProcess_PresetStructType(ct.Structure):
    _fields_ = [
        ("PreProcessLoopNum", ct.c_ubyte),
        ("PreProcessThreshold", ct.c_ubyte)
    ]


class BurrFilter_PresetStructType(ct.Structure):
    _fields_ = [
        ("BurrFilterThreshold0", ct.c_ubyte),
        ("BurrFilterThreshold1", ct.c_ubyte)
    ]


class ValidPointThreshold_PresetStructType(ct.Structure):
    _fields_ = [
        ("ValidPointThreshold0", ct.c_ubyte),
        ("ValidPointThreshold1", ct.c_ubyte)
    ]


class HardwarePreprocessPresetParamStructType(ct.Structure):
    _fields_ = [
        ("PreProcess_PresetParam", PrProcess_PresetStructType),
        ("BurrFilter_PresetParam", BurrFilter_PresetStructType),
        ("ValidPointThreshold_PresetParam", ValidPointThreshold_PresetStructType)
    ]


class HardwarePreprocessPresetParamListStructType(ct.Structure):
    _fields_ = [
        ("HardwarePreprocessParams", HardwarePreprocessPresetParamStructType * 3)
    ]


class FactorySettingStructType(ct.Structure):
    _fields_ = [("DeviceName", ct.c_uint16 * MPSIZECTORS_PRODUCT_NAME_MAX_LEN),
                ("AbsoluteXmax", ct.c_float),
                ("AbsoluteYmax", ct.c_float),
                ("AbsoluteZmax", ct.c_float),
                ("SensorType", ct.c_uint),
                ("SensorWidth", ct.c_uint),
                ("SensorHeight", ct.c_uint),
                ("SensorResol", ct.c_uint),
                ("BinningPossibility", ct.c_uint),
                ("ExternalExposurePossibility", ct.c_uint),
                ("MultiHeadConfig", ct.c_uint),
                ("LogoConfig", ct.c_uint),
                ("SensorBinningWidth", ct.c_uint),
                ("SensorBinningHeight", ct.c_uint),
                ("SensorBinningResol", ct.c_uint),
                ("MinimumSDKVersion", ct.c_float),
                ("HWVersion", ct.c_float),
                ("LEDPWM", ct.c_ubyte),
                ("SensorSetting", ct.c_ubyte),
                ("ProjectorType", ct.c_ubyte),
                ("ExpICoef", ct.c_float),
                ("ExpICoefMax", ct.c_float),
                ("LED0Coef", ct.c_float),
                ("LED1Coef", ct.c_float),
                ("LED2Coef", ct.c_float),
                ("LED3Coef", ct.c_float),
                ("LEDCoefEN", ct.c_float),
                ("PreJudgeExpI_0", ct.c_float),
                ("PreJudgeExpI_1", ct.c_float),
                ("PreJudgeExpI_2", ct.c_float),
                ("PreJudge_AmpTH", ct.c_ubyte),
                ("PreJudge_AmpRatioTH", ct.c_ubyte),
                ("PreJudge_IdealGray", ct.c_float),
                ("PreJudge_RSideWidth_Standard", ct.c_ubyte),
                ("PreJudge_RSideWidth_Precise", ct.c_ubyte),
                ("PreJudge_RSideWidth_SuperPrecise", ct.c_ubyte),
                ("PreJudge_LSideWidth_Standard", ct.c_ubyte),
                ("PreJudge_LSideWidth_Precise", ct.c_ubyte),
                ("PreJudge_LSideWidth_SuperPrecise", ct.c_ubyte),
                ("TempProTCore", ct.c_uint),
                ("TempProT1", ct.c_uint),
                ("TempProT2", ct.c_uint),
                ("TempProT3", ct.c_uint),
                ("TempProT4", ct.c_uint),
                ("TempProT5", ct.c_uint),
                ("TempProT6", ct.c_uint),
                ("TempProT7", ct.c_uint),
                ("TempHYRange", ct.c_uint),
                # 是否启用RGB转W
                ("BtoG_Enable", ct.c_ubyte),
                ("BtoG_Recon_Weight_R", ct.c_float),
                ("BtoG_Recon_Weight_G", ct.c_float),
                ("BtoG_Recon_Weight_B", ct.c_float),
                # 是否启用W转RGB
                ("BtoC_Enable", ct.c_ubyte),
                ("BtoC_2D_Weight_R", ct.c_float),
                ("BtoC_2D_Weight_G", ct.c_float),
                ("BtoC_2D_Weight_B", ct.c_float),

                ("SoftwarePresetParam", SoftwarePreprocessPresetParamListStructType),
                ("HardwarePresetParam", HardwarePreprocessPresetParamListStructType),
                ]


class PreprocessStructType(ct.Structure):
    _fields_ = [
        ("Size", ct.c_ubyte),
        ("Address", ct.c_ubyte),
        ("VersionAndMode", ct.c_ubyte),
        ("Type", ct.c_ubyte)
    ]


# 软件预处理列表结构体。
class SoftwarePreprocessListRegisters(ct.Structure):
    """软件预处理列表结构体。将这些函数作为独立的 DLL 函数绑定 TODO"""
    _fields_ = [
        ("Number", ct.c_ubyte),
        ("Enable", ct.c_bool),
        ("Reserved", ct.c_ubyte * 2),  # 2字节的保留字段
        ("Preprocess", PreprocessStructType * 15),  # 15个PreprocessStructType数组
        ("Parameters", ct.c_uint * 32)  # 32个无符号整型参数数组
    ]


# 硬件预处理模式列表结构体。
class HardwarePreprocessModeListStructType(ct.Structure):
    """硬件预处理模式列表结构体。"""
    _fields_ = [
        ("PreProcess_PresetMode", MPSizectorS_HardwarePreprocessModeType),
        ("BurrFilter_PresetMode", MPSizectorS_HardwarePreprocessModeType),
        ("ValidPointThreshold_PresetMode", MPSizectorS_HardwarePreprocessModeType)
    ]


# 线性温漂补偿参数结构体。
class MPSizectorS_LinearTemperatureDriftCompensationStructType(ct.Structure):
    """线性温漂补偿参数结构体。"""
    _fields_ = [
        ("Enable", ct.c_ubyte),
        ("K", ct.c_float)
    ]


# 补偿结构体。
class MPSizectorS_CompensationStructType(ct.Structure):
    """补偿结构体。"""
    _fields_ = [
        ("LinearTemperatureDriftCompensationParam", MPSizectorS_LinearTemperatureDriftCompensationStructType)
    ]


# 极线校正参数结构体。
class MPSizectorS_EpipolarRectificationParamStructType(ct.Structure):
    """极线校正参数结构体。"""
    _fields_ = [
        ("Enable", ct.c_ubyte),  # unsigned char
        ("Valid", ct.c_ubyte),  # unsigned char
        ("Reserved1", ct.c_ubyte),  # unsigned char
        ("Reserved2", ct.c_ubyte),  # unsigned char
        # 校正相机需要做的旋转变换
        ("CR00", ct.c_float),  # float
        ("CR01", ct.c_float),  # float
        ("CR02", ct.c_float),  # float
        ("CR10", ct.c_float),  # float
        ("CR11", ct.c_float),  # float
        ("CR12", ct.c_float),  # float
        ("CR20", ct.c_float),  # float
        ("CR21", ct.c_float),  # float
        ("CR22", ct.c_float),  # float
        # 新相机xy方向焦距(像素单位)，相机图像主点xy坐标
        ("CF1", ct.c_float),  # float
        ("CF2", ct.c_float),  # float
        ("CC1", ct.c_float),  # float
        ("CC2", ct.c_float)  # float
    ]


# 亮度统一参数结构体。
class MPSizectorS_BrightUnifyParamStructType(ct.Structure):
    """亮度统一参数结构体。"""
    _fields_ = [
        ("BrightUnifyEnable", ct.c_ubyte),
        ("BrightUnifyParam", ct.c_float * 36)
    ]


# 部分工厂设置结构体。
class MPSizectorS_PartialFactorySettingsStructType(ct.Structure):
    """部分工厂设置结构体。"""
    _fields_ = [
        ("MultiHeadConfig", ct.c_uint),  # unsigned int
        ("ExpICoef", ct.c_float),  # float
        ("ExpICoefMax", ct.c_float),  # float
        ("LED0Coef", ct.c_float),  # float
        ("LED1Coef", ct.c_float),  # float
        ("LED2Coef", ct.c_float),  # float
        ("LED3Coef", ct.c_float),  # float
        ("LEDCoefEN", ct.c_uint),  # unsigned int
        ("PreJudgeExpI_0", ct.c_float),  # float
        ("PreJudgeExpI_1", ct.c_float),  # float
        ("PreJudgeExpI_2", ct.c_float),  # float
        ("PreJudge_AmpTH", ct.c_ubyte),  # unsigned char
        ("PreJudge_AmpRatioTH", ct.c_ubyte),  # unsigned char
        ("PreJudge_IdealGray", ct.c_float),  # float
        ("PreJudge_RSideWidth_Standard", ct.c_ubyte),  # unsigned char
        ("PreJudge_RSideWidth_Precise", ct.c_ubyte),  # unsigned char
        ("PreJudge_RSideWidth_SuperPrecise", ct.c_ubyte),  # unsigned char
        ("PreJudge_LSideWidth_Standard", ct.c_ubyte),  # unsigned char
        ("PreJudge_LSideWidth_Precise", ct.c_ubyte),  # unsigned char
        ("PreJudge_LSideWidth_SuperPrecise", ct.c_ubyte),  # unsigned char
        # 是否启用RGB转W
        ("BtoG_Enable", ct.c_ubyte),  # unsigned char
        ("BtoG_Recon_Weight_R", ct.c_float),  # float
        ("BtoG_Recon_Weight_G", ct.c_float),  # float
        ("BtoG_Recon_Weight_B", ct.c_float),  # float
        # 是否启用W转RGB
        ("BtoC_Enable", ct.c_ubyte),  # unsigned char
        ("BtoC_2D_Weight_R", ct.c_float),  # float
        ("BtoC_2D_Weight_G", ct.c_float),  # float
        ("BtoC_2D_Weight_B", ct.c_float),  # float
        ("SensorType", ct.c_ubyte),  # unsigned char
        ("ProjectorType", ct.c_ubyte),  # unsigned char
        ("LEDPWM", ct.c_ubyte),  # unsigned char
        ("Reserve", ct.c_ubyte * 96)  # unsigned char[96]
    ]


# endregion


# ////IO Settings Structures
# region IO Settings Structures


# 输出引脚设置结构体（单个PIN脚的设置）。
class MPSizectorS_OutputPinSettingStructType(ct.Structure):
    """输出引脚设置结构体（单个PIN脚的设置）。"""
    _fields_ = [
        # ("PinMode", MPSizectorS_OutputPinModeTypeEnum),
        ("PinMode", ct.c_int),  # 输出引脚模式
        ("IsReversedForSpecialFunction", ct.c_bool)  # 特殊功能输出信号的极性是否反转。
    ]


# 硬件触发设置结构体。
class MPSizectorS_HWTriggerSettingStructType(ct.Structure):
    """硬件触发设置结构体。"""
    _fields_ = [("IsReversed", ct.c_bool),  # 硬件触发的信号极性是否反转。值为true时上升沿触发，值为false时下降沿触发。
                ("DelayIn100us", ct.c_ushort)  # 硬件触发的延迟时间，以100us为单位。
                ]


# IO设置结构个体
class MPSizectorS_IOSettingsStructType(ct.Structure):
    """IO设置结构个体"""
    _fields_ = [("EXTIOOutput", ct.c_ubyte),  # 硬件输出引脚的寄存器值。每个Bit表示一个Pin
                ("EXTIOO0Setting", MPSizectorS_OutputPinSettingStructType),  # 输出引脚0的设置
                ("EXTIOO1Setting", MPSizectorS_OutputPinSettingStructType),
                ("HWTriggerSeting", MPSizectorS_HWTriggerSettingStructType)  # 硬件触发设置
                ]


# endregion


# ////Settings Structure Type


# 所有设置的结构体。
class MPSizectorS_SettingsStructType(ct.Structure):
    """MPSizectorS_SettingsStructType"""
    _fields_ = [
        ("BasicSettings", MPSizectorS_BasicSettingsStructType),
        ("ExposureSettings", MPSizectorS_ExposureSettingsStructType),
        ("ExternalExposureSettings", MPSizectorS_ExternalExposureSettingsStructType),
        ("ReconstructionSettings", MPSizectorS_ReconstructionSettingsStructType),
        ("MultiHeadSettings", MPSizectorS_MultiHeadSettingsStructType),
        ("PostProcessSettings", MPSizectorS_PostProcessSettingsStructType),
        ("IOSettings", MPSizectorS_IOSettingsStructType),
        ("GeneralSettings", MPSizectorS_GeneralSettingsStructType),
        ("CorrectDistortionEnable", ct.c_bool),
        ("ExpertSettings", MPSizectorS_ExpertSettingsStructType),
        ("AutoHDRAdvanceSettings", MPSizectorS_AutoHDRAdvanceSettingsStructType),
        ("SoftwarePreprocessList", SoftwarePreprocessListRegisters),
        ("HardwarePreprocessModeList", HardwarePreprocessModeListStructType),
        ("SoftwarePreprocessPresetParamList", SoftwarePreprocessPresetParamListStructType),
        ("CompensationParams", MPSizectorS_CompensationStructType),
        ("SDKVersion", ct.c_float),
        ("SettingVersion", ct.c_float),
    ]


# 修改 head pack结构体。它被频繁且规律地发送回PC，并且被包含在每一个数据帧之中。
class MPSizectorS_HeadPackStructType(ct.Structure):
    """head pack结构体。它被频繁且规律地发送回PC，并且被包含在每一个数据帧之中。"""
    _fields_ = [("DeviceInfo", MPSizectorS_DeviceInfoStructType),
                ("DataInfo", MPSizectorS_HeadPackDataInfoStructType),
                ("BasicSetttings", MPSizectorS_BasicSettingsStructType),
                ("ExposureSetting", MPSizectorS_ExposureSettingsStructType),
                ("ExternalExposureSetting", MPSizectorS_ExternalExposureSettingsStructType),
                ("AutoHDRResult", MPSizectorS_AutoHDRResultStructType),
                ("ReconstructionSetting", MPSizectorS_ReconstructionSettingsStructType),
                ("MultiHeadSettings", MPSizectorS_MultiHeadSettingsStructType),
                ("PostProcessSettings", MPSizectorS_PostProcessSettingsStructType),
                ("GeneralSetting", MPSizectorS_GeneralSettingsStructType),
                ("DebugInfo", MPSizectorS_HeadDebugInfoStructType),
                ("ExpertSettings", MPSizectorS_ExpertSettingsStructType),
                ("IOSettings", MPSizectorS_IOSettingsStructType),
                ("AutoHDRAdvanceSettings", MPSizectorS_AutoHDRAdvanceSettingsStructType),
                ("ExpICoefSettings", MPSizectorS_ExpICoefSettingsStructType),
                ("CorrectDistortionEnable", ct.c_bool),
                ("LEDPWM_User_En", ct.c_bool),
                ("LEDPWM_User", ct.c_ubyte),
                ("CalibParamCoordinateMode", ct.c_ubyte),  # 标定参数坐标系模式。
                ("Reserved1", ct.c_ubyte * 56),
                ("SettingsVersion", ct.c_float),
                ("CalibParam", MPSizectorS_CalibParamStructType),
                #  前面的字节长度有些没有补齐
                ("SoftwarePreprocessList", SoftwarePreprocessListRegisters),
                ("HardwarePreprocessModeList", HardwarePreprocessModeListStructType),
                ("SoftwarePreprocessPresetParamList", SoftwarePreprocessPresetParamListStructType),
                ("CompensationParams", MPSizectorS_CompensationStructType),  # 补偿参数。
                ("EpipolarRectificationParam", MPSizectorS_EpipolarRectificationParamStructType),  # 极线校正参数结构体。
                ("BrightUnifyParams", MPSizectorS_BrightUnifyParamStructType),
                ("Reserved2", ct.c_ubyte * 204),
                ("FrameInfoLengthValid", ct.c_uint),
                ("FrameInfoLength", ct.c_uint),
                ("PartialFactorySettings", MPSizectorS_PartialFactorySettingsStructType)  # 部分工厂设置。
                ]


# 所有设备状态信息的结构体
class MPSizectorS_StatesStructType(ct.Structure):
    """所有设备状态信息的结构体"""
    _fields_ = [("EXTIOInput", ct.c_ubyte),
                ("TempCore", MPSizectorS_TemperatureFeedbackStructType),
                ('Temp0', MPSizectorS_TemperatureFeedbackStructType),
                ('Temp1', MPSizectorS_TemperatureFeedbackStructType),
                ("Temp2", MPSizectorS_TemperatureFeedbackStructType),
                ("StartUpTimeMS", ct.c_uint),
                ("ConnectionTimeMS", ct.c_uint),
                ("SnapCnt", ct.c_uint),
                ("TotalTransferRetryNum", ct.c_ushort),
                ("CurrentTransferRetryNum", ct.c_ushort),
                ("TotalCaptureRetryNum", ct.c_ushort),
                ("CurrentTSN", MPSizectorS_TSNStructType),
                ("SoftwareTSN", MPSizectorS_TSNStructType),
                ("AutoTSN", MPSizectorS_TSNStructType),
                ("HardwareTSN", MPSizectorS_TSNStructType),
                ("DebugRegisters", ct.c_uint * MPSIZECTORS_DEBUG_STATES_SIZE)
                ]


# ////Data Structures


# region Data Structures


# 浮点数格式3D数据点结构体。
class MPSizectorS_DataPointFloat3DStruct(ct.Structure):
    """浮点数格式3D数据点结构体。"""
    _fields_ = [("Gray", ct.c_ubyte),
                ("Mask", ct.c_ubyte),
                # ('Reserved1', ct.c_ubyte),            #        好像没了20260113,,0120补充，结构体自动对齐了
                # ('Reserved2', ct.c_ubyte),
                ("X", ct.c_float),
                ("Y", ct.c_float),
                ("Z", ct.c_float)]


# 数据帧信息。
class MPSizectorS_DataFrameFloat3DStruct(ct.Structure):
    """数据帧信息。"""
    _fields_ = [("FrameInfo", MPSizectorS_HeadPackStructType),
                ("Data", ct.POINTER(MPSizectorS_DataPointFloat3DStruct)),
                ("AuxiliaryWhite", ct.POINTER(ct.c_ubyte)),  # 外部白光曝光时拍摄的2D辅助图像。如果没有启用外部白光曝光，则为null。
                ("AuxiliaryRGB", ct.POINTER(ct.c_ubyte))  # 外部RGB曝光时拍摄的3张2D辅助图像。如果没有启用外部RGB曝光，则为null。
                ]


# 定点数格式3D数据点结构体。
class MPSizectorS_DataPointFix3DStruct(ct.Structure):
    """定点数格式3D数据点结构体。"""
    _fields_ = [("Gray", ct.c_ubyte),
                ("Mask", ct.c_ubyte),
                ("X", ct.c_ushort),
                ("Y", ct.c_ushort),
                ("Z", ct.c_ushort)]


# 定点数格式的3D数据帧结构体。
class MPSizectorS_DataFrameFix3DStruct(ct.Structure):
    """定点数格式的3D数据帧结构体。"""
    _fields_ = [("FrameInfo", MPSizectorS_HeadPackStructType),
                ("Data", ct.POINTER(MPSizectorS_DataPointFix3DStruct)),
                ("AuxiliaryWhite", ct.POINTER(ct.c_ubyte)),
                ("AuxiliaryRGB", ct.POINTER(ct.c_ubyte))]


# 定点数深度图格式3D数据点结构体。
class MPSizectorS_DataPointFixZMapStruct(ct.Structure):
    """定点数深度图格式3D数据点结构体。"""
    _fields_ = [("Gray", ct.c_ubyte),
                ("Mask", ct.c_ubyte),
                ("Z", ct.c_ushort)]


# 定点数深度图的3D数据帧结构体。
class MPSizectorS_DataFrameFixZMapStruct(ct.Structure):
    """定点数深度图的3D数据帧结构体。"""
    _fields_ = [("FrameInfo", MPSizectorS_HeadPackStructType),
                ("Data", ct.POINTER(MPSizectorS_DataPointFixZMapStruct)),
                ("AuxiliaryWhite", ct.POINTER(ct.c_ubyte)),
                ("AuxiliaryRGB", ct.POINTER(ct.c_ubyte))]


class MPSizectorS_DataFrameFixZMapSimpleStruct(ct.Structure):
    _fields_ = [("FrameInfo", MPSizectorS_HeadPackStructType),
                ("Data", ct.POINTER(ct.c_ushort)),
                ("AuxiliaryWhite", ct.POINTER(ct.c_ubyte)),
                ("AuxiliaryRGB", ct.POINTER(ct.c_ubyte))]


# 2D数据帧结构体。
class MPSizectorS_DataFrame2DStruct(ct.Structure):
    """2D数据帧结构体。"""
    _fields_ = [("FrameInfo", MPSizectorS_HeadPackStructType),
                ("Data", ct.POINTER(ct.c_ubyte))]


# class MPSizectorS_DataFrameUndefinedStruct(ct.Structure):
#     _fields_ = [("FrameInfo", MPSizectorS_HeadPackStructType),
#                 ("Data", ct.POINTER(ct.c_ubyte))]

# 未定义格式数据帧结构体。该类型为数据回调提供的唯一数据类型，它是一种中间数据格式，用于避免采用多个回调函数传递不同格式的数据。
# 20240724修改-------------------------开始
class MPSizectorS_DataFrameUndefinedStruct(ct.Structure):
    """未定义格式数据帧结构体。该类型为数据回调提供的唯一数据类型，它是一种中间数据格式，用于避免采用多个回调函数传递不同格式的数据。"""
    _fields_ = [
        ("FrameInfo", MPSizectorS_HeadPackStructType),  # 数据帧信息
        ("Data", ct.POINTER(ct.c_ubyte))  # 数据指针(unsigned char*)
    ]

    # def __init__(self):
    #     super().__init__()
    #     self.Data = None  # 初始化数据指针为None，对应C++中的NULL


# endregion


# region Others Structure


# 硬件时间戳的结构体。
class MPSizectorS_HardwareTimeStampsStructType(ct.Structure):
    """硬件时间戳的结构体。"""
    _fields_ = [("TriggerTimeMs", ct.c_uint),
                ("ExpStartTimeMs", ct.c_uint),
                ("ExpEndTimeMs", ct.c_uint),
                ("TransEndTimeMs", ct.c_uint),
                ]


# 深度色谱范围设置。
class MPSizectorS_ColorDepthRangeStruct(ct.Structure):
    """深度色谱范围设置。"""
    _fields_ = [("Min", ct.c_float),
                ("Max", ct.c_float)]


# 软件后处理结构体。
class MPSizectorS_SoftwarePostProcessStructType(ct.Structure):
    """软件后处理结构体。"""
    _fields_ = [("Type", MPSizectorS_PostProcessType),
                ("param", ct.c_float * 50)
                ]


# 范围图像结构体
class MPSizectorS_RangeImageStructType(ct.Structure):
    """
    范围图像结构体。

    /// 深度图像结构体, 数据以一维数组存储。任意像素点(i, j)对应三维坐标为：\n
    /// X = XOffset + i * PixelInterval \n
    /// Y = YOffset + j * PixelInterval \n
    /// Z = ZOffset + RangeData[i + j * Width] * ZInterval = ZRawData[i + j * Width]
    /// </summary>
    /// \~english
    /// <summary>
    /// Range image struct, data is stored as 1-dimensional array. 3D coordinates of any pixel(i, j) is：\n
    /// X = XOffset + i * PixelInterval \n
    /// Y = YOffset + j * PixelInterval \n
    /// Z = ZOffset + RangeData[i + j * Width] * ZInterval = ZRawData[i + j * Width]

    """
    _fields_ = [("ZRawData", ct.POINTER(ct.c_float)),
                ("RangeData", ct.POINTER(ct.c_ushort)),
                ("Textures", ct.POINTER(ct.c_bool)),
                ("Mask", ct.POINTER(ct.c_ubyte)),
                ("Width", ct.c_uint),
                ("Height", ct.c_uint),
                ("XOffset", ct.c_float),
                ("YOffset", ct.c_float),
                ("ZOffset", ct.c_float),
                ("PixelInterval", ct.c_float),  # 图像的X和Y方向像素间隔(mm)。
                ("ZInterval", ct.c_float),  # 图像的Z方向像素间隔(mm)。
                ]


# endregion


# Callback Types


# 设备状态改变回调函数类型。
MPSizectorS_DeviceStateChangeCallBackType = ct.CFUNCTYPE(
    None,  # 返回值 void → None
    MPSizectorS_DeviceStateType  # 参数 DeviceState
)

# 日志回调函数类型。
MPSizectorS_LogCallBackType = ct.CFUNCTYPE(
    None,  # 返回值 void
    ct.c_char_p  # const char* → c_char_p
)

# 数据回调函数类型。
MPSizectorS_DataCallBackType = ct.CFUNCTYPE(
    None,  # 返回值 void
    MPSizectorS_DataFormatType,
    MPSizectorS_DataFrameUndefinedStruct
)

# head pack回调函数类型
MPSizectorS_HeadPackCallBackType = ct.CFUNCTYPE(
    None,  # 返回值 void
    MPSizectorS_HeadPackStructType
)





# Mpsapi=ct.CDLL('C:\Program Files (x86)\MPSizectorS SDK V2.47\\06_Demo\Bin\MPSizectorS_API.dll') #修改为当前MPSizectorS_API.dll文件所在路径
# Mpsapi=ct.CDLL(r"D:\megaphase\api\Development\MPSizectorS_API.dll")
# Mpsapi = ct.CDLL(r"./MPSizectorS_API.dll")
# Mpsapi = ct.CDLL(r"C:\Program Files (x86)\MPSizectorS SDK V2.758\06_Demo\Bin\x64\MPSizectorS_API.dll")


def ConvertUnmanaData(mpf3dpc: MPSizectorS_DataFrameFloat3DStruct):
    undata = MPSizectorS_DataFrameUndefinedStruct()
    undata.FrameInfo = mpf3dpc.FrameInfo
    undata.Data = ct.cast(mpf3dpc.Data, ct.POINTER(ct.c_ubyte))
    return undata


def CreateSensor(logtype=ct.c_int, buffsize=ct.c_int):
    Mpsapi.MPSizectorS_Create.argtypes = [ct.c_int, ct.c_int]
    Mpsapi.MPSizectorS_Create.restype = ct.POINTER(ct.c_ubyte)
    sensor = Mpsapi.MPSizectorS_Create(ct.c_int(logtype), ct.c_int(buffsize))
    return sensor


def SensorSetDataCallBack(sensor, mpsdatacb):
    Mpsapi.MPSizectorS_SetDataCallBack(sensor, mpsdatacb)


def SensorSetStateCallBack(sensor, mpsstatecb):
    Mpsapi.MPSizectorS_SetDeviceStateChangeCallBack(sensor, mpsstatecb)


def SensorSetLogCallBack(sensor, mplogcb):
    Mpsapi.MPSizectorS_SetLogCallBack(sensor, mplogcb)


# 20250805
def SensorDelete(sensor):
    Mpsapi.MPSizectorS_Delete.argtypes = [ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_Delete.restype = None
    return Mpsapi.MPSizectorS_Delete(sensor)


def SensorUpdateDeviceList(sensor):
    Mpsapi.MPSizectorS_UpdateDeviceList.argtypes = [ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_UpdateDeviceList.restype = ct.c_bool
    return Mpsapi.MPSizectorS_UpdateDeviceList(sensor)


def SensorGetDeviceCount(sensor):
    Mpsapi.MPSizectorS_GetDeviceCount.argtypes = [ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_GetDeviceCount.restype = ct.c_int
    return Mpsapi.MPSizectorS_GetDeviceCount(sensor)


# def SensorGetDeviceInfo(sensor, index=type(ct.c_int())):
#     Mpsapi.MPSizectorS_GetDeviceInfo.argtypes = [ct.POINTER(ct.c_ubyte), ct.POINTER(MPSizectorS_DeviceInfoStructType),
#                                                  ct.c_int]
#     Mpsapi.MPSizectorS_GetDeviceInfo.restype = None
#     DeviceInfo = ct.pointer(MPSizectorS_DeviceInfoStructType())
#     Mpsapi.MPSizectorS_GetDeviceInfo(sensor, DeviceInfo, index)
#     return DeviceInfo[0]

def SensorGetDeviceInfo(sensor, index=type(ct.c_int())):  # 使用者只需传2个参数
    # 1. ctypes声明：严格对应C函数的3个参数类型
    Mpsapi.MPSizectorS_GetDeviceInfo.argtypes = [
        ct.POINTER(ct.c_ubyte),  # 对应C的参数1：IMPSizectorS*（设备指针）
        ct.POINTER(MPSizectorS_DeviceInfoStructType),  # 对应C的参数2：输出参数指针
        ct.c_int  # 对应C的参数3：int Index
    ]
    Mpsapi.MPSizectorS_GetDeviceInfo.restype = None  # C函数无返回值

    # 2. 内部创建C的第二个参数（输出参数），不需要使用者传
    DeviceInfo = ct.pointer(MPSizectorS_DeviceInfoStructType())

    # 3. 调用C函数：传入3个参数（sensor=参数1，DeviceInfo=参数2，index=参数3）
    # C函数的参数如果是「指针」，就能修改指针指向的内存里的数据 —— 这就是 “输出参数” 的底层逻辑，和函数有没有返回值无关。
    Mpsapi.MPSizectorS_GetDeviceInfo(sensor, DeviceInfo, index)

    # 4. 解析输出参数，返回给使用者（隐藏指针细节）# 解引用指针，读取被C函数修改后的结构体实例
    return DeviceInfo[0]

def SensorGetCurrentDeviceInfo(sensor):
    Mpsapi.MPSizectorS_GetCurrentDeviceInfo.argtypes = [ct.POINTER(ct.c_ubyte),
                                                        ct.POINTER(MPSizectorS_DeviceInfoStructType)]
    Mpsapi.MPSizectorS_GetCurrentDeviceInfo.restype = None
    DeviceInfo = ct.pointer(MPSizectorS_DeviceInfoStructType())
    Mpsapi.MPSizectorS_GetCurrentDeviceInfo(sensor, DeviceInfo)
    return DeviceInfo[0]


def SensorGetBasicSettings(sensor):
    Mpsapi.MPSizectorS_GetBasicSettings.argtypes = [ct.POINTER(ct.c_ubyte),
                                                    ct.POINTER(MPSizectorS_BasicSettingsStructType)]
    Mpsapi.MPSizectorS_GetBasicSettings.restype = None
    BasiceSettingInfo_handle = ct.pointer(MPSizectorS_BasicSettingsStructType())
    Mpsapi.MPSizectorS_GetBasicSettings(sensor, BasiceSettingInfo_handle)
    return BasiceSettingInfo_handle[0]


def SensorGetExposureBasicSetting(sensor):
    Mpsapi.MPSizectorS_GetExposureBasicSetting.argtypes = [ct.POINTER(ct.c_ubyte),
                                                           ct.POINTER(MPSizectorS_ExposureBasicSettingStructType)]
    Mpsapi.MPSizectorS_GetExposureBasicSetting.restype = None
    BasiceEpSettingInfo_handle = ct.pointer(MPSizectorS_ExposureBasicSettingStructType())
    Mpsapi.MPSizectorS_GetExposureBasicSetting(sensor, BasiceEpSettingInfo_handle)
    return BasiceEpSettingInfo_handle[0]


def SensorGetExposureSetting(sensor):
    Mpsapi.MPSizectorS_GetExposureSettings.argtypes = [ct.POINTER(ct.c_ubyte),
                                                       ct.POINTER(MPSizectorS_ExposureSettingsStructType)]
    Mpsapi.MPSizectorS_GetExposureSettings.restype = None
    ExpSettingInfo_handle = ct.pointer(MPSizectorS_ExposureSettingsStructType())
    Mpsapi.MPSizectorS_GetExposureSettings(sensor, ExpSettingInfo_handle)
    return ExpSettingInfo_handle[0]


def SensorGetReconstructionSettings(sensor):
    Mpsapi.MPSizectorS_GetReconstructionSettings.argtypes = [ct.POINTER(ct.c_ubyte),
                                                             ct.POINTER(MPSizectorS_ReconstructionSettingsStructType)]
    Mpsapi.MPSizectorS_GetReconstructionSettings.restype = None
    ReconstructSettingInfo_handle = ct.pointer(MPSizectorS_ReconstructionSettingsStructType())
    Mpsapi.MPSizectorS_GetReconstructionSettings(sensor, ReconstructSettingInfo_handle)
    return ReconstructSettingInfo_handle[0]


def SensorGetPostProcessSettings(sensor):
    Mpsapi.MPSizectorS_GetPostProcessSettings.argtypes = [ct.POINTER(ct.c_ubyte),
                                                          ct.POINTER(MPSizectorS_PostProcessSettingsStructType)]
    Mpsapi.MPSizectorS_GetPostProcessSettings.restype = None
    MPSizectorS_PostProcessSettings_handle = ct.pointer(MPSizectorS_PostProcessSettingsStructType())
    Mpsapi.MPSizectorS_GetPostProcessSettings(sensor, MPSizectorS_PostProcessSettings_handle)
    return MPSizectorS_PostProcessSettings_handle[0]


def SensorSetAutoReconnect(sensor, AutoConnectEnable):
    Mpsapi.MPSizectorS_SetAutoReconnect.argtypes = [ct.POINTER(ct.c_ubyte), ct.c_bool]
    Mpsapi.MPSizectorS_SetAutoReconnect.restype = None
    Mpsapi.MPSizectorS_SetAutoReconnect(sensor, ct.c_bool(AutoConnectEnable))


def SensorGetDeviceState(sensor):
    Mpsapi.MPSizectorS_GetDeviceState.argtypes = [ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_GetDeviceState.restype = ct.c_int
    return Mpsapi.MPSizectorS_GetDeviceState(sensor)


def SensorOpen(sensor, sensorinfo=MPSizectorS_DeviceInfoStructType):
    Mpsapi.MPSizectorS_Open.argtypes = [ct.POINTER(ct.c_ubyte), MPSizectorS_DeviceInfoStructType]
    Mpsapi.MPSizectorS_Open.restype = ct.c_bool
    return Mpsapi.MPSizectorS_Open(sensor, sensorinfo)


def SensorReconnect(sensor):
    Mpsapi.MPSizectorS_Reconnect.argtypes = [ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_Reconnect.restype = ct.c_bool
    return Mpsapi.MPSizectorS_Reconnect(sensor)


def SensorClose(sensor):
    Mpsapi.MPSizectorS_Close.argtypes = [ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_Close.restype = None
    Mpsapi.MPSizectorS_Close(sensor)


def SensorPhyReconnect(sensor):
    Mpsapi.MPSizectorS_PhyReconnect.argtypes = [ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_PhyReconnect.restype = ct.c_bool
    return Mpsapi.MPSizectorS_PhyReconnect(sensor)


def SensorSetHoldState(sensor, holdstate=ct.c_bool):
    Mpsapi.MPSizectorS_SetHoldState.argtypes = [ct.POINTER(ct.c_ubyte), ct.c_bool]
    Mpsapi.MPSizectorS_SetHoldState.restype = ct.c_bool
    return Mpsapi.MPSizectorS_SetHoldState(sensor, holdstate)


def SensorGetHoldState(sensor):
    Mpsapi.MPSizectorS_GetHoldState.argtypes = [ct.POINTER(ct.c_ubyte), ct.POINTER(ct.c_bool)]
    Mpsapi.MPSizectorS_GetHoldState.restype = ct.c_bool
    res = ct.c_bool()
    Mpsapi.MPSizectorS_GetHoldState(sensor, ct.pointer(res))
    return res


# 20250814 新增binning模式的获取和设置
def SensorSetBinningState(sensor, binningstate=ct.c_bool):
    Mpsapi.MPSizectorS_SetBinningState.argtypes = [ct.POINTER(ct.c_ubyte), ct.c_bool]
    Mpsapi.MPSizectorS_SetBinningState.restype = ct.c_bool
    return Mpsapi.MPSizectorS_SetBinningState(sensor, binningstate)


def SensorGetBinningState(sensor):
    Mpsapi.MPSizectorS_GetBinningState.argtypes = [ct.POINTER(ct.c_ubyte), ct.POINTER(ct.c_bool)]
    Mpsapi.MPSizectorS_GetBinningState.restype = ct.c_bool
    res = ct.c_bool()
    Mpsapi.MPSizectorS_GetBinningState(sensor, ct.pointer(res))
    return res


# 20250815 新增ROI区域的获取和设置-start
def SensorGetROIX0Ratio(sensor):
    Mpsapi.MPSizectorS_GetROIX0Ratio.argtypes = [ct.POINTER(ct.c_ubyte), ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_GetROIX0Ratio.restype = ct.c_bool
    res = ct.c_bool()
    Mpsapi.MPSizectorS_GetROIX0Ratio(sensor, ct.pointer(res))
    return res


def SensorSetROIX0Ratio(sensor, roix0ratio=ct.c_ubyte):
    Mpsapi.MPSizectorS_SetROIX0Ratio.argtypes = [ct.POINTER(ct.c_ubyte), ct.c_ubyte]
    Mpsapi.MPSizectorS_SetROIX0Ratio.restype = ct.c_bool
    return Mpsapi.MPSizectorS_SetROIX0Ratio(sensor, roix0ratio)


def SensorGetROIY0Ratio(sensor):
    Mpsapi.MPSizectorS_GetROIY0Ratio.argtypes = [ct.POINTER(ct.c_ubyte), ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_GetROIY0Ratio.restype = ct.c_bool
    res = ct.c_bool()
    Mpsapi.MPSizectorS_GetROIY0Ratio(sensor, ct.pointer(res))
    return res


def SensorSetROIY0Ratio(sensor, roiy0ratio=ct.c_ubyte):
    Mpsapi.MPSizectorS_SetROIY0Ratio.argtypes = [ct.POINTER(ct.c_ubyte), ct.c_ubyte]
    Mpsapi.MPSizectorS_SetROIY0Ratio.restype = ct.c_bool
    return Mpsapi.MPSizectorS_SetROIY0Ratio(sensor, roiy0ratio)


def SensorGetROIWidthRatio(sensor):
    Mpsapi.MPSizectorS_GetROIWidthRatio.argtypes = [ct.POINTER(ct.c_ubyte), ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_GetROIWidthRatio.restype = ct.c_bool
    res = ct.c_bool()
    Mpsapi.MPSizectorS_GetROIWidthRatio(sensor, ct.pointer(res))
    return res


def SensorSetROIWidthRatio(sensor, roiwidthratio=ct.c_ubyte):
    Mpsapi.MPSizectorS_SetROIWidthRatio.argtypes = [ct.POINTER(ct.c_ubyte), ct.c_ubyte]
    Mpsapi.MPSizectorS_SetROIWidthRatio.restype = ct.c_bool
    return Mpsapi.MPSizectorS_SetROIWidthRatio(sensor, roiwidthratio)


def SensorGetROIHeightRatio(sensor):
    Mpsapi.MPSizectorS_GetROIHeightRatio.argtypes = [ct.POINTER(ct.c_ubyte), ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_GetROIHeightRatio.restype = ct.c_bool
    res = ct.c_bool()
    Mpsapi.MPSizectorS_GetROIHeightRatio(sensor, ct.pointer(res))
    return res


def SensorSetROIHeightRatio(sensor, roiheightratio=ct.c_ubyte):
    Mpsapi.MPSizectorS_SetROIHeightRatio.argtypes = [ct.POINTER(ct.c_ubyte), ct.c_ubyte]
    Mpsapi.MPSizectorS_SetROIHeightRatio.restype = ct.c_bool
    return Mpsapi.MPSizectorS_SetROIHeightRatio(sensor, roiheightratio)


# 20250815 新增ROI区域的获取和设置-end

def SensorGetClibparam(sensor):
    Mpsapi.MPSizectorS_GetCalibParam.argtypes = [ct.POINTER(ct.c_ubyte), ct.POINTER(ct.c_float), ct.c_int]
    Mpsapi.MPSizectorS_GetCalibParam.restype = ct.c_bool
    Clibparamlist = []
    for i in range(37):
        p = ct.c_float(0)
        Mpsapi.MPSizectorS_GetCalibParam(sensor, ct.pointer(p), ct.c_int(i))
        Clibparamlist.append(p.value)
    return Clibparamlist


def SensorSetUserRtMatrixEnableState(sensor, ISEnable):
    Mpsapi.MPSizectorS_SetUserRTMatrixEnableState.argtypes = [ct.POINTER(ct.c_ubyte), ct.c_bool]
    Mpsapi.MPSizectorS_SetUserRTMatrixEnableState.res = ct.c_bool
    return Mpsapi.MPSizectorS_SetUserRTMatrixEnableState(sensor, ISEnable)


def SensorGetPostProcessSetting(sensor):
    Mpsapi.MPSizectorS_GetPostProcessSettings.argtypes = [ct.POINTER(ct.c_ubyte),
                                                          ct.POINTER(MPSizectorS_PostProcessSettingsStructType)]
    Mpsapi.MPSizectorS_GetPostProcessSettings.restype = ct.c_bool
    postprocessetting = MPSizectorS_PostProcessSettingsStructType()
    Mpsapi.MPSizectorS_GetPostProcessSettings(sensor, ct.pointer(postprocessetting))
    return postprocessetting


def SensorSetPostProcessSetting(sensor, postprocessetting=MPSizectorS_PostProcessSettingsStructType):
    Mpsapi.MPSizectorS_SetPostProcessSettings.argtypes = [ct.POINTER(ct.c_ubyte),
                                                          MPSizectorS_PostProcessSettingsStructType]
    Mpsapi.MPSizectorS_SetPostProcessSettings.restype = ct.c_bool
    return Mpsapi.MPSizectorS_SetPostProcessSettings(sensor, postprocessetting)


def SensorGetPhyFWVersion(sensor):
    Mpsapi.MPSizectorS_GetPhyFWVersion.argtypes = [ct.POINTER(ct.c_ubyte), ct.POINTER(ct.c_float)]
    Mpsapi.MPSizectorS_GetPhyFWVersion.restype = ct.c_bool
    phyfwversion = ct.pointer(ct.c_float())
    Mpsapi.MPSizectorS_GetPhyFWVersion(sensor, phyfwversion)
    return phyfwversion[0]


def SensorGetPhyInstanceID(sensor):
    Mpsapi.MPSizectorS_GetPhyInstanceID.argtypes = [ct.POINTER(ct.c_ubyte), ct.POINTER(ct.c_uint)]
    Mpsapi.MPSizectorS_GetPhyInstanceID.restype = ct.c_bool
    phyInstanceID = ct.pointer(ct.c_uint)
    Mpsapi.MPSizectorS_GetPhyInstanceID(sensor, phyInstanceID)
    return phyInstanceID[0]


# 20250811 添加设置工作模式
def SensorSetWorkingMode(sensor, workmode=MPSizectorS_WorkingModeType):
    Mpsapi.MPSizectorS_SetWorkingMode.argtypes = [ct.POINTER(ct.c_ubyte), MPSizectorS_WorkingModeType]
    Mpsapi.MPSizectorS_SetWorkingMode.restype = ct.c_bool
    return Mpsapi.MPSizectorS_SetWorkingMode(sensor, workmode)


# 软件触发
def SensorSoftTrigger(sensor):
    Mpsapi.MPSizectorS_FireSoftwareTrigger.argtypes = [ct.POINTER(ct.c_ubyte)]
    Mpsapi.MPSizectorS_FireSoftwareTrigger.restype = ct.c_bool
    global SensorIsBusy
    SensorIsBusy = True
    return Mpsapi.MPSizectorS_FireSoftwareTrigger(sensor)


# 获取高度伪彩色图缓存
def Uitls_GetColorDepthMap(mpdat=ct.POINTER(MPSizectorS_DataFrameUndefinedStruct), ColorMax=ct.c_float,
                           ColorMin=ct.c_float):
    Mpsapi.MPSizectorS_Utils_GetColorDepthBitmap.argtypes = [ct.POINTER(MPSizectorS_DataFrameUndefinedStruct),
                                                             ct.POINTER(ct.c_ubyte), ct.POINTER(ct.c_ubyte),
                                                             ct.POINTER(ct.c_ubyte), ct.c_float, ct.c_float]
    Mpsapi.MPSizectorS_Utils_GetColorDepthBitmap.restype = None
    rbuffer = ct.POINTER(ct.c_ubyte)
    gbuffer = ct.POINTER(ct.c_ubyte)
    bbuffer = ct.POINTER(ct.c_ubyte)
    Mpsapi.MPSizectorS_Utils_GetColorDepthBitmap(mpdat, rbuffer, gbuffer, bbuffer, ColorMax, ColorMin)
    return [rbuffer, gbuffer, bbuffer]


# 读取数据
def Uitls_LoadLoaclMpdata(fpath):
    MpsApiLoadData = Mpsapi.MPSizectorS_Utils_Load
    MpsApiLoadData.restype = ct.c_bool
    MpsApiLoadData.argtypes = [ct.POINTER(MPSizectorS_DataFrameUndefinedStruct), ct.c_char_p, ct.POINTER(ct.c_float),
                               ct.POINTER(ct.c_float)]
    data = ct.pointer(MPSizectorS_DataFrameUndefinedStruct())
    m = ct.c_float(10)
    n = ct.c_float(-10)
    res = MpsApiLoadData(data, ct.c_char_p(fpath), m, n)
    colorrange = MPSizectorS_ColorDepthRangeStruct()
    if res == True:
        print("Sucessfully Load Mpdat")
        colorrange.Max = m
        colorrange.Min = n
        return data, colorrange


# 保存数据
def Utils_SaveLocalMpdat(udmpdat, fpath, colormaxf, colorminf):
    # 打印结构体大小对比
    # print("Old DLL structure size:", ct.sizeof(MPSizectorS_DataFrameUndefinedStruct))
    MpsApiSaveUdMpdat = Mpsapi.MPSizectorS_Utils_Save
    MpsApiSaveUdMpdat.argtypes = [MPSizectorS_DataFrameUndefinedStruct, ct.c_char_p, ct.c_float, ct.c_float]
    MpsApiSaveUdMpdat.restype = ct.c_bool
    return MpsApiSaveUdMpdat(udmpdat, fpath, colormaxf, colorminf)


# 数据转换
def Uitls_ConvertTFloat3DDataFrame(mpdat):
    MpsApiConverTFloat3DDataFrame = Mpsapi.MPSizectorS_Utils_ConvertToFloat3DFrame
    MpsApiConverTFloat3DDataFrame.restype = MPSizectorS_DataFrameFloat3DStruct
    MpsApiConverTFloat3DDataFrame.argtypes = [MPSizectorS_DataFrameUndefinedStruct]
    return MpsApiConverTFloat3DDataFrame(mpdat)


def Uitls_ConvertTFix3DDataFrame(mpdat):
    MpsapiConverTFix3DDataFrame = Mpsapi.MPSizectorS_Utils_ConvertToFix3DFrame
    MpsapiConverTFix3DDataFrame.restype = MPSizectorS_DataFrameFix3DStruct
    MpsapiConverTFix3DDataFrame.argtypes = [MPSizectorS_DataFrameUndefinedStruct]
    return MpsapiConverTFix3DDataFrame(mpdat)

# 20260123 补充
def Utils_ConvertTFixZMapFrame(mpdat):
    MpsapiConverTFixZMapDataFrame = Mpsapi.MPSizectorS_Utils_ConvertToFixZMapFrame
    MpsapiConverTFixZMapDataFrame.restype = MPSizectorS_DataFrameFixZMapStruct
    MpsapiConverTFixZMapDataFrame.argtypes = [MPSizectorS_DataFrameUndefinedStruct]
    return MpsapiConverTFixZMapDataFrame(mpdat)

# 20260123 补充
def MPSizectorS_Utils_ConvertToFixZMapSimpleFrame(mpdat):
    MpsapiConverTFixZMapSimpleDataFrame = Mpsapi.MPSizectorS_Utils_ConvertToFixZMapSimpleFrame
    MpsapiConverTFixZMapSimpleDataFrame.restype = MPSizectorS_DataFrameFixZMapSimpleStruct
    MpsapiConverTFixZMapSimpleDataFrame.argtypes = [MPSizectorS_DataFrameUndefinedStruct]
    return MpsapiConverTFixZMapSimpleDataFrame(mpdat)

def Uitls_ConvertT2DDataFrame(mpdat):
    MpsapiConverT2DDataFrame = Mpsapi.MPSizectorS_Utils_ConvertTo2DFrame
    MpsapiConverT2DDataFrame.restype = MPSizectorS_DataFrame2DStruct
    MpsapiConverT2DDataFrame.argtypes = [MPSizectorS_DataFrameUndefinedStruct]
    return MpsapiConverT2DDataFrame(mpdat)


def Uitls_GetRoiMpdat(mpdat, x0, y0, w, h):
    if x0 < 0:
        x0 = 0
    if y0 < 0:
        y0 = 0
    roimpdat = MPSizectorS_DataFrameUndefinedStruct()
    Mpsapi.MPSizectorS_Utils_GetROIData.argtypes = [MPSizectorS_DataFrameUndefinedStruct,
                                                    ct.POINTER(MPSizectorS_DataFrameUndefinedStruct), ct.c_int,
                                                    ct.c_int, ct.c_int, ct.c_int]
    Mpsapi.MPSizectorS_Utils_GetROIData.restype = None
    Mpsapi.MPSizectorS_Utils_GetROIData(mpdat, ct.pointer(roimpdat), x0, y0, w, h)
    fov_W = roimpdat.FrameInfo.DeviceInfo.XMax / 1.5 * 2.0
    fov_H = roimpdat.FrameInfo.DeviceInfo.YMax / 1.5 * 2.0
    X_accuracy = fov_W / roimpdat.FrameInfo.DeviceInfo.SensorWidth
    Y_accuracy = fov_H / roimpdat.FrameInfo.DeviceInfo.SensorHeight
    fov_W_Roi = w * X_accuracy
    fov_H_Roi = h * Y_accuracy
    roimpdat.FrameInfo.DeviceInfo.XMax = fov_W_Roi / 2 * 1.5
    roimpdat.FrameInfo.DeviceInfo.YMax = fov_H_Roi / 2 * 1.5
    return roimpdat


# todo 20260227注释：这个函数应该是没有写完
def Uitls_GetColorRange(mpdat=MPSizectorS_DataFrameUndefinedStruct):
    colorrange = MPSizectorS_ColorDepthRangeStruct()
    if mpdat.FrameInfo.DataInfo.DataFormat == 0:
        Mpsapi.MPSizectorS_Utils_GetAutoColorDepthRange_Float3D.argtypes = [
            ct.POINTER(MPSizectorS_ColorDepthRangeStruct), MPSizectorS_HeadPackStructType,
            ct.POINTER(MPSizectorS_DataPointFloat3DStruct), ct.c_int, ct.c_float, ct.c_float]
        Mpsapi.MPSizectorS_Utils_GetAutoColorDepthRange_Float3D.restype = ct.c_bool
        Mpsapi.MPSizectorS_Utils_GetAutoColorDepthRange_Float3D(ct.pointer(colorrange), mpdat.FrameInfo,
                                                                Uitls_ConvertTFloat3DDataFrame(mpdat).Data, ct.c_int(3),
                                                                ct.c_float(0.002), ct.c_float(0.05))
    elif mpdat.FrameInfo.DataInfo.DataFormat == 1:
        Mpsapi.MPSizectorS_Utils_GetAutoColorDepthRange_Fix3D.argtypes = [ct.POINTER(MPSizectorS_ColorDepthRangeStruct),
                                                                          MPSizectorS_HeadPackStructType,
                                                                          ct.POINTER(MPSizectorS_DataPointFix3DStruct),
                                                                          ct.c_int, ct.c_float, ct.c_float]
        Mpsapi.MPSizectorS_Utils_GetAutoColorDepthRange_Fix3D.restype = ct.c_bool
        Mpsapi.MPSizectorS_Utils_GetAutoColorDepthRange_Fix3D(ct.pointer(colorrange), mpdat.FrameInfo,
                                                              Uitls_ConvertTFix3DDataFrame(mpdat).Data, ct.c_int(3),
                                                              ct.c_float(0.002), ct.c_float(0.05))
    return colorrange


def Uitls_GetDataPointInfo(mpdat, x, y):
    index = mpdat[0].FrameInfo.DataInfo.XPixResolution * y + x
    if mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FloatPointCloud.value:
        datainfo = bytes(mpdat[0].Data[index * 16:index * 16 + 16])
        datapoint = MPSizectorS_DataPointFloat3DStruct(datainfo[0], datainfo[1], 0, 0, unpack('f', datainfo[4:8])[0],
                                                       unpack('f', datainfo[8:12])[0], unpack('f', datainfo[12:16])[0])
        return datapoint
    elif mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixPointCloud.value:
        datainfo = bytes(mpdat[0].Data[index * 8:index * 8 + 8])
        datapoint = MPSizectorS_DataPointFix3DStruct(datainfo[0], datainfo[1], unpack('H', datainfo[2:4])[0],
                                                     unpack('H', datainfo[4:6])[0], unpack('H', datainfo[6:8])[0])
        return datapoint
    elif mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMap.value:
        datainfo = bytes(mpdat[0].Data[index * 4:index * 4 + 4])
        datapoint = MPSizectorS_DataPointFixZMapStruct(datainfo[0], datainfo[1], unpack('H', datainfo[2:4])[0])
        return datapoint
    elif mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMapSimple.value:
        datainfo = bytes(mpdat[0].Data[index * 2:index * 2 + 2])
        datapoint = (unpack('H', datainfo[0:2])[0])
        return datapoint
    elif mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_Image2D.value:
        datainfo = bytes(mpdat[0].Data[index])
        datapoint = (datainfo[0])
        return datapoint


def Uitls_GetDataPointStr(mpdat, x, y):
    index = mpdat[0].FrameInfo.DataInfo.XPixResolution * y + x
    if mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FloatPointCloud.value:
        datainfo = bytes(mpdat[0].Data[index * 16:index * 16 + 16])
        datapoint = ('Gray:' + str(datainfo[0]) + 'Mask:' + str(datainfo[1]) + 'X:' + str(
            round(unpack('f', datainfo[4:8])[0], 3)) + 'Y:' + str(
            round(unpack('f', datainfo[8:12])[0], 3)) + 'Z:' + str(round(unpack('f', datainfo[12:16])[0], 3)))
        return datapoint
    elif mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixPointCloud.value:
        datainfo = bytes(mpdat[0].Data[index * 8:index * 8 + 8])
        datapoint = ('Gray:' + str(datainfo[0]) + 'Mask:' + str(datainfo[1]) + 'X' + str(
            unpack('H', datainfo[2:4])[0]) + 'Y:' + str(unpack('H', datainfo[4:6])[0]) + 'Z:' + str(
            unpack('H', datainfo[6:8])[0]))
        return datapoint
    elif mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMap.value:
        datainfo = bytes(mpdat[0].Data[index * 4:index * 4 + 4])
        datapoint = (
                'Gray:' + str(datainfo[0]) + 'Mask:' + str(datainfo[1]) + 'Z:' + str(unpack('H', datainfo[2:4])[0]))
        return datapoint
    elif mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_FixZMapSimple.value:
        datainfo = bytes(mpdat[0].Data[index * 2:index * 2 + 2])
        datapoint = ('Z:' + str(unpack('H', datainfo[0:2])[0]))
        return datapoint
    elif mpdat[
        0].FrameInfo.DataInfo.DataFormat == MPSizectorS_DataFormatTypeEnum.MPSizectorS_DataFormatType_Image2D.value:
        datainfo = bytes(mpdat[0].Data[index])
        datapoint = ('Gray:' + str(datainfo[0]))
        return datapoint


def Uitls_PostProcessRangeCheck_Delete(pointsarray, xmax=float("inf"), xmin=float("-inf"), ymax=float("inf"),
                                       ymin=float("-inf"), zmax=float("inf"), zmin=float("-inf")):
    if zmin != float("-inf") and zmax != float("inf"):
        zmasks = np.where((pointsarray < zmin) | (pointsarray > zmax))
        new_pointsarray = np.delete(pointsarray, zmasks[0][(zmasks[1] == 2)], 0)
    if xmax != float("inf") and xmin != float("-inf"):
        xmasks = np.where((new_pointsarray < xmin) | (new_pointsarray > xmax))
        new_pointsarray = np.delete(new_pointsarray, xmasks[0][(xmasks[1] == 0)], 0)
    if ymax != float("inf") and ymin != float("-inf"):
        ymasks = np.where((new_pointsarray < ymin) | (new_pointsarray > ymax))
        new_pointsarray = np.delete(new_pointsarray, ymasks[0][(ymasks[1] == 1)], 0)
    return new_pointsarray


def Uitls_PostProcessRemoveBurrps(mpdat=MPSizectorS_DataFrameUndefinedStruct, paramWinSize=7, paramWinSize2=5,
                                  paramSlopeLevel=50, paramNeighborCloseLevel=50, paramNeighborNumLevel=50,
                                  paramEdgeSuppressLevel=50):
    Mpsapi.PostProcessRemoveBurrs.argtypes = [MPSizectorS_DataFrameUndefinedStruct, ct.c_uint, ct.c_uint, ct.c_uint,
                                              ct.c_uint, ct.c_uint, ct.c_uint]
    Mpsapi.PostProcessRemoveBurrs(mpdat, paramWinSize, paramWinSize2, paramSlopeLevel, paramNeighborCloseLevel,
                                  paramNeighborNumLevel, paramEdgeSuppressLevel)


def Uitls_GetColorDepthImage(mpdat: ct.POINTER(MPSizectorS_DataFrameUndefinedStruct), IsAutoColor=bool, colormax=10.0,
                             colormin=-10.0):
    w = mpdat[0].FrameInfo.DataInfo.XPixResolution
    h = mpdat[0].FrameInfo.DataInfo.YPixResolution
    numsize = w * h
    # 先创建类型，再实例化
    rb = (ct.c_byte * numsize)()            # ctypes 创建数组的语法             ctypes 版本创建的是 C语言兼容的内存缓冲区，可以直接传给 C 函数
    gb = (ct.c_byte * numsize)()
    bb = (ct.c_byte * numsize)()
    if IsAutoColor:
        colorrange = Uitls_GetColorRange(mpdat[0])          # 自动获取颜色范围，目前只有浮点和定点
        Mpsapi.MPSizectorS_Utils_GetColorDepthBitmap(mpdat, ct.cast(rb, ct.POINTER(ct.c_ubyte)),
                                                     ct.cast(gb, ct.POINTER(ct.c_ubyte)),
                                                     ct.cast(bb, ct.POINTER(ct.c_ubyte)), ct.c_float(colorrange.Max),
                                                     ct.c_float(colorrange.Min))
    else:
        Mpsapi.MPSizectorS_Utils_GetColorDepthBitmap(mpdat, ct.cast(rb, ct.POINTER(ct.c_ubyte)),
                                                     ct.cast(gb, ct.POINTER(ct.c_ubyte)),
                                                     ct.cast(bb, ct.POINTER(ct.c_ubyte)), ct.c_float(colormax),
                                                     ct.c_float(colormin))
    imgr = np.frombuffer(rb, dtype=np.uint8)            # 可以零拷贝转 NumPy
    imgg = np.frombuffer(gb, dtype=np.uint8)
    imgb = np.frombuffer(bb, dtype=np.uint8)
    imgr.resize(h, w)
    imgg.resize(h, w)
    imgb.resize(h, w)
    return cv.merge([imgb, imgg, imgr])         # 多个单通道图像合并成一个多通道图像 是 BGR顺序，因为OpenCV默认使用BGR而非RGB。


def Uitls_GetClibparam(sensor):
    np.set_printoptions(precision=None, suppress=True)
    params = SensorGetClibparam(sensor)
    CamreaScal = np.zeros((3, 1), dtype=np.float32)
    CamreaScal[0, 0] = params[3]
    CamreaScal[1, 0] = params[4]
    CamreaScal[2, 0] = 1
    CameraMat = np.zeros((3, 3), dtype=np.float32)
    CameraMat[0, 0] = 3691.52637  # params[0]
    CameraMat[1, 0] = 0
    CameraMat[2, 0] = 0
    CameraMat[0, 1] = 0
    CameraMat[1, 1] = params[0]
    CameraMat[2, 1] = 0
    CameraMat[0, 2] = params[1]
    CameraMat[1, 2] = params[2]
    CameraMat[2, 2] = 1
    CKappa = params[5]
    CameraExRtMat = np.zeros((4, 3))
    CameraExRtMat[0, 0] = params[6]
    CameraExRtMat[1, 0] = params[7]
    CameraExRtMat[2, 0] = params[8]
    CameraExRtMat[0, 1] = params[9]
    CameraExRtMat[1, 1] = params[10]
    CameraExRtMat[2, 1] = params[11]
    CameraExRtMat[0, 2] = params[12]
    CameraExRtMat[1, 2] = params[13]
    CameraExRtMat[2, 2] = params[14]
    CameraExRtMat[3, 0] = params[15]
    CameraExRtMat[3, 1] = params[16]
    CameraExRtMat[3, 2] = params[17]
    return [CameraMat, CamreaScal, CKappa, CameraExRtMat]


def Uitls_SetExtRTMat(sensor):
    clibparam = Uitls_GetClibparam(sensor)
    postprocesssetting = MPSizectorS_PostProcessSettingsStructType()
    Mpsapi.MPSizectorS_GetPostProcessSettings(sensor, ct.pointer(postprocesssetting))
    postprocesssetting.RTMatrix.R00 = clibparam[3][0, 0]
    postprocesssetting.RTMatrix.R01 = clibparam[3][1, 0]
    postprocesssetting.RTMatrix.R02 = clibparam[3][2, 0]
    postprocesssetting.RTMatrix.R10 = clibparam[3][0, 1]
    postprocesssetting.RTMatrix.R11 = clibparam[3][1, 1]
    postprocesssetting.RTMatrix.R12 = clibparam[3][2, 1]
    postprocesssetting.RTMatrix.R20 = clibparam[3][0, 2]
    postprocesssetting.RTMatrix.R21 = clibparam[3][1, 2]
    postprocesssetting.RTMatrix.R22 = clibparam[3][2, 2]
    postprocesssetting.RTMatrix.T0 = clibparam[3][3, 0]
    postprocesssetting.RTMatrix.T1 = clibparam[3][3, 1]
    postprocesssetting.RTMatrix.T2 = clibparam[3][3, 2]
    print(Mpsapi.MPSizectorS_SetPostProcessSettings(sensor, postprocesssetting))
    print(Mpsapi.MPSizectorS_SetUserRTMatrixEnableState(sensor, True))


def Utils_SetRTMat(sensor, rtmat):
    postprocesssetting = MPSizectorS_PostProcessSettingsStructType()
    Mpsapi.MPSizectorS_GetPostProcessSettings(sensor, ct.pointer(postprocesssetting))
    postprocesssetting.RTMatrix.R00 = rtmat[0][0]
    postprocesssetting.RTMatrix.R01 = rtmat[0][1]
    postprocesssetting.RTMatrix.R02 = rtmat[0][2]
    postprocesssetting.RTMatrix.R10 = rtmat[1][0]
    postprocesssetting.RTMatrix.R11 = rtmat[1][1]
    postprocesssetting.RTMatrix.R12 = rtmat[1][2]
    postprocesssetting.RTMatrix.R20 = rtmat[2][0]
    postprocesssetting.RTMatrix.R21 = rtmat[2][1]
    postprocesssetting.RTMatrix.R22 = rtmat[2][2]
    postprocesssetting.RTMatrix.T0 = rtmat[0][3]
    postprocesssetting.RTMatrix.T1 = rtmat[1][3]
    postprocesssetting.RTMatrix.T2 = rtmat[2][3]
    print(Mpsapi.MPSizectorS_SetPostProcessSettings(sensor, postprocesssetting))
    print(Mpsapi.MPSizectorS_SetUserRTMatrixEnableState(sensor, True))


def Uitls_Distorted(u, v, k):
    return 2 * u / (1 + math.sqrt(1 - 4 * k * (u * u + v * v)))


def Uitls_UnDistorted(u, v, k):
    return u / (1 + k * (u * u + v * v))


def Uitls_FromCcordToPcord(sensor, datapoint=MPSizectorS_DataPointFloat3DStruct):
    cameramats = Uitls_GetClibparam(sensor)
    u = (datapoint.X) / (datapoint.Z)
    v = (datapoint.Y) / (datapoint.Z)
    uv = np.asarray([u, v, 1])
    uv.resize(3, 1)
    u11 = (cameramats[0][0, 0] * u * cameramats[1][0, 0])
    v11 = (cameramats[0][1, 1] * v * cameramats[1][1, 0])
    u1 = Uitls_Distorted(u11, v11, cameramats[2])
    v1 = Uitls_Distorted(v11, u11, cameramats[2])
    x = u1 / cameramats[1][0, 0] + cameramats[0][0, 2]
    y = v1 / cameramats[1][1, 0] + cameramats[0][1, 2]
    return [x, y]


def Utils_DownSamplingData(mpdat: MPSizectorS_DataFrameUndefinedStruct, downtime: ct.c_int):
    Mpsapi.MPSizectorS_Utils_DownSamplingData.argtypes = [MPSizectorS_DataFrameUndefinedStruct,
                                                          ct.POINTER(MPSizectorS_DataFrameUndefinedStruct), ct.c_int]
    Mpsapi.MPSizectorS_Utils_DownSamplingData.restype = None
    downsamplingdata = MPSizectorS_DataFrameUndefinedStruct()
    Mpsapi.MPSizectorS_Utils_DownSamplingData(mpdat, downsamplingdata, downtime)
    return ct.pointer(downsamplingdata)


def Np_MatPoints_Create_MpFpc(mpdat: MPSizectorS_DataFrameFloat3DStruct):
    w = mpdat.FrameInfo.DataInfo.XPixResolution
    h = mpdat.FrameInfo.DataInfo.YPixResolution
    pointsnum = w * h
    dt = np.dtype({'names': ['G', 'M', 'R1', 'R2', 'X', 'Y', 'Z'], 'formats': ['B', 'B', 'B', 'B', 'f4', 'f4', 'f4'],
                   'offsets': [0, 1, 2, 3, 4, 8, 12], 'titles': ['Gv', 'Mv', 'Rv1', 'Rv2', 'Xv', 'Yv', 'Zv'],
                   'itemsize': 16})
    barray = bytearray(pointsnum * 16)
    ptr1 = (ct.c_ubyte * (pointsnum * 16)).from_buffer(barray)
    ct.memmove(ptr1, mpdat.Data, pointsnum * 16)
    matpoints = np.frombuffer(ptr1, dt, pointsnum)
    matpoints.resize(h, w)
    return np.lib.recfunctions.structured_to_unstructured(matpoints[['G', 'M', 'R1', 'R2', 'X', 'Y', 'Z']],
                                                          dtype=np.float32)


def Np_MatPoints_Create_MpFpcdataptr(w, h, data_ptr):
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


class Mpscameramanager():
    manager = None
    EmployerList = []
    EmployerNameList = []

    def __init__(self) -> None:
        self.manager = CreateSensor(0, 1)

    def Find_Employer(self):
        Mpscameramanager.EmployerNameList = []
        SensorUpdateDeviceList(self.manager)
        mpsdevicenum = SensorGetDeviceCount(self.manager)  # 获取找到的设备数量
        for i in range(mpsdevicenum):
            self.EmployerList.append(SensorGetDeviceInfo(self.manager, i))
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
        self.worker = CreateSensor(3, 1)
        self.info = workerinfo
        self.DataCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int, MPSizectorS_DataFrameUndefinedStruct)
        self.StateCallBack_Handle = ct.CFUNCTYPE(None, ct.c_int)
        self.SensorLogCallBack_Handle = ct.CFUNCTYPE(None, ct.c_char_p)
        self.MpdataCB1 = self.DataCallBack_Handle(dc)
        self.MpStateCB1 = self.StateCallBack_Handle(sc)
        self.MpLogCB1 = self.SensorLogCallBack_Handle(lc)
        SensorSetDataCallBack(self.worker, self.MpdataCB1)
        SensorSetStateCallBack(self.worker, self.MpStateCB1)
        SensorSetLogCallBack(self.worker, self.MpLogCB1)

    def Employed(self):
        SensorOpen(self.worker, self.info)

    def Fired(self):
        SensorClose(self.worker)

    def TakeImage(self):
        """采图,将相机状态置为未知
        """
        self.lastwork = None
        SensorSoftTrigger(self.worker)
        self.state = -1
        Mpscameramanager.KeepCheckingWork(self, 5, 2, 0.2)


class Mpscamera():
    def __init__(self) -> None:
        self.info = None
        self.basicsettings = None
        self.basicexpsettings = None
        self.expsettings = None
        self.reconstructsettings = None
        self.postprocesssetting = None

    def GetCameraInfoFromDevice(self, sensor_handle):
        currentdeviceinfo = SensorGetCurrentDeviceInfo(sensor_handle)
        currentbasicsettings = SensorGetBasicSettings(sensor_handle)
        currentexpbasicsettings = SensorGetExposureBasicSetting(sensor_handle)
        currentexpsettings = SensorGetExposureSetting(sensor_handle)
        currentreconsturctsettings = SensorGetReconstructionSettings(sensor_handle)
        currentpostprocesssettings = SensorGetPostProcessSettings(sensor_handle)
        self.info = {'name': str(currentdeviceinfo.DeviceName),
                     'snumber': str(currentdeviceinfo.DeviceNumber),
                     'activestate': str(currentdeviceinfo.IsActive),
                     'hwvision': str(currentdeviceinfo.HWVersion),
                     'fwvision': str(currentdeviceinfo.FWVersion),
                     'icsize': (str(currentdeviceinfo.SensorWidth) + '*' + str(currentdeviceinfo.SensorHeight)),
                     'interface': MPSizectorS_InterfaceTypeEnum(currentdeviceinfo.InterfaceType).name
                     }
        self.basicsettings = {'WorkingMode': MPSizectorS_WorkingModeTypeEnum(currentbasicsettings.WorkingMode).name,
                              'HoldState': str(currentbasicsettings.HoldState),
                              'BinningState': str(currentbasicsettings.BinningState),
                              'RoiX0Rodio': str(currentbasicsettings.RoiX0Rodio),
                              'RoiY0Rodio': str(currentbasicsettings.RoiY0Rodio),
                              'RoiWidhtRodio': str(currentbasicsettings.RoiWidhtRodio),
                              'RoiHeightRodio': str(currentbasicsettings.RoiHeightRodio),
                              'TriggerSource': MPSizectorS_TriggerSourceTypeEnum(
                                  currentbasicsettings.TriggerSource).name
                              }
        self.basicexpsettings = {
            'ExposureMode': MPSizectorS_ExposureModeTypeEnum(currentexpbasicsettings.ExposureMode).name,
            'ExposureNum': str(currentexpbasicsettings.ExposureNum),
            'AutoHDRPriority': str(currentexpbasicsettings.AutoHDRPriority),
            'AutoPHDRQuility': str(currentexpbasicsettings.AutoPHDRQuility)
        }
        self.expsettings = {'UserGain': str(currentexpsettings.UserGain),
                            'ExposureIntensity3D_1st': str(currentexpsettings.ExposureIntensity3D_1st),
                            'ExposureIntensity3D_2st': str(currentexpsettings.ExposureIntensity3D_2st),
                            'ExposureIntensity3D_3st': str(currentexpsettings.ExposureIntensity3D_3st),
                            'ExposureIntensity2D': str(currentexpsettings.ExposureIntensity2D),
                            'MultiHeadExpoVarMode': str(currentexpsettings.MultiHeadExpoVarMode),
                            'MultiHeadExpoVarRatio': str(currentexpsettings.MultiHeadExpoVarRatio)
                            }
        self.reconstructsettings = {
            'OverExposureFilterThreshold': str(currentreconsturctsettings.OverExposureFilterThreshold),
            'ValidPointThreshold0': str(currentreconsturctsettings.ValidPointThreshold0),
            'ValidPointThreshold1': str(currentreconsturctsettings.ValidPointThreshold1),
            'BurrFilterThreshold0': str(currentreconsturctsettings.BurrFilterThreshold0),
            'BurrFilterThreshold1': str(currentreconsturctsettings.BurrFilterThreshold1),
            'PreProcessLoopNum': str(currentreconsturctsettings.PreProcessLoopNum),
            'PreProcessThreshold': str(currentreconsturctsettings.PreProcessThreshold)
        }
        self.postprocesssetting = {
            'DataOutMode': MPSizectorS_DataFormatTypeEnum(currentpostprocesssettings.DataOutMode),
            'EnableREMatrix': str(currentpostprocesssettings.UserRTMatrixEnableState),
            'RtMatrix': mpsrtmat2string(currentpostprocesssettings.RTMatrix),
            'PointScaleSetting': mpspointscale2str(currentpostprocesssettings.PointScaleSetting),
            'RangeCheckEnableState': str(currentpostprocesssettings.RangeCheckEnableState),
            'RangeCheckSetting': mpsrange2str(currentpostprocesssettings.RangeCheckSetting)
        }

    def GetCameraInfoFromMpdat(self, mpdat_handle=ct.POINTER(MPSizectorS_DataFrameUndefinedStruct)):
        currentdeviceinfo = mpdat_handle[0].FrameInfo.DeviceInfo
        currentbasicsettings = mpdat_handle[0].FrameInfo.BasicSettting
        currentexpsettings = mpdat_handle[0].FrameInfo.ExposureSetting
        currentexpbasicsettings = currentexpsettings.ExposureBasicSetting
        currentreconsturctsettings = mpdat_handle[0].FrameInfo.ReconstructionSetting
        currentpostprocesssettings = mpdat_handle[0].FrameInfo.PostProcessSettings
        self.info = {'name': str(currentdeviceinfo.DeviceName),
                     'snumber': str(currentdeviceinfo.DeviceNumber),
                     'activestate': str(currentdeviceinfo.IsActive),
                     'hwvision': str(currentdeviceinfo.HWVersion),
                     'fwvision': str(currentdeviceinfo.FWVersion),
                     'icsize': (str(currentdeviceinfo.SensorWidth) + '*' + str(currentdeviceinfo.SensorHeight)),
                     'interface': MPSizectorS_InterfaceTypeEnum(currentdeviceinfo.InterfaceType).name
                     }
        self.basicsettings = {'WorkingMode': MPSizectorS_WorkingModeTypeEnum(currentbasicsettings.WorkingMode).name,
                              'HoldState': str(currentbasicsettings.HoldState),
                              'BinningState': str(currentbasicsettings.BinningState),
                              'RoiX0Rodio': str(currentbasicsettings.RoiX0Rodio),
                              'RoiY0Rodio': str(currentbasicsettings.RoiY0Rodio),
                              'RoiWidhtRodio': str(currentbasicsettings.RoiWidhtRodio),
                              'RoiHeightRodio': str(currentbasicsettings.RoiHeightRodio),
                              'TriggerSource': MPSizectorS_TriggerSourceTypeEnum(
                                  currentbasicsettings.TriggerSource).name
                              }
        self.basicexpsettings = {
            'ExposureMode': MPSizectorS_ExposureModeTypeEnum(currentexpbasicsettings.ExposureMode).name,
            'ExposureNum': str(currentexpbasicsettings.ExposureNum),
            'AutoHDRPriority': str(currentexpbasicsettings.AutoHDRPriority),
            'AutoPHDRQuility': str(currentexpbasicsettings.AutoPHDRQuility)
        }
        self.expsettings = {'UserGain': str(currentexpsettings.UserGain),
                            'ExposureIntensity3D_1st': str(currentexpsettings.ExposureIntensity3D_1st),
                            'ExposureIntensity3D_2st': str(currentexpsettings.ExposureIntensity3D_2st),
                            'ExposureIntensity3D_3st': str(currentexpsettings.ExposureIntensity3D_3st),
                            'ExposureIntensity2D': str(currentexpsettings.ExposureIntensity2D),
                            'MultiHeadExpoVarMode': str(currentexpsettings.MultiHeadExpoVarMode),
                            'MultiHeadExpoVarRatio': str(currentexpsettings.MultiHeadExpoVarRatio)
                            }
        self.reconstructsettings = {
            'OverExposureFilterThreshold': str(currentreconsturctsettings.OverExposureFilterThreshold),
            'ValidPointThreshold0': str(currentreconsturctsettings.ValidPointThreshold0),
            'ValidPointThreshold1': str(currentreconsturctsettings.ValidPointThreshold1),
            'BurrFilterThreshold0': str(currentreconsturctsettings.BurrFilterThreshold0),
            'BurrFilterThreshold1': str(currentreconsturctsettings.BurrFilterThreshold1),
            'PreProcessLoopNum': str(currentreconsturctsettings.PreProcessLoopNum),
            'PreProcessThreshold': str(currentreconsturctsettings.PreProcessThreshold)
        }
        self.postprocesssetting = {
            'DataOutMode': MPSizectorS_DataFormatTypeEnum(currentpostprocesssettings.DataOutMode),
            'EnableREMatrix': str(currentpostprocesssettings.UserRTMatrixEnableState),
            'RtMatrix': mpsrtmat2string(currentpostprocesssettings.RTMatrix),
            'PointScaleSetting': mpspointscale2str(currentpostprocesssettings.PointScaleSetting),
            'RangeCheckEnableState': str(currentpostprocesssettings.RangeCheckEnableState),
            'RangeCheckSetting': mpsrange2str(currentpostprocesssettings.RangeCheckSetting)
        }
