#ifndef __MPSIZECTORS_TYPE_H__
#define __MPSIZECTORS_TYPE_H__

#include <functional>
#include <vector>
#include <cstring>

/////////////////////////////////////////////////////////////////////////
//// MPSizectorS API Types
/////////////////////////////////////////////////////////////////////////

/// \~chinese
/// <summary>
///制造商内部使用，DLL导出的标识。
/// </summary>
/// \~english
/// <summary>
///Vender internal use, the sign for DLL export.
/// </summary>
#ifndef _WIN32
#define DLL_EXPORT
#else
#define DLL_EXPORT __declspec(dllexport)
#endif

#ifdef QT_CORE_LIB //QT_VERSION_MAJOR >= 5
#ifndef MP_META
#include <QObject>
struct MP_META_DEMO {
    Q_GADGET
    Q_PROPERTY(int a MEMBER a)
public:
    int a;
};
#define MP_META Q_GADGET
#define MP_PROPERTY Q_PROPERTY
#define MP_ENUM_NS Q_ENUM_NS
#define MP_NAMESPACE Q_NAMESPACE
#endif
#else
// MP Meta Marco, used for platform compatility, never mind if not use Qt
#define MP_META
// MP Meta Property, used for platform compatility, never mind if not use Qt
#define MP_PROPERTY(...)
// MP Meta ENUM, used for platform compatility, never mind if not use Qt
#define MP_ENUM_NS(...)
// MP Meta ENUM, used for platform compatility, never mind if not use Qt
#define MP_NAMESPACE
#endif

/*************Consts***********/

namespace mpapi
{
MP_NAMESPACE
/// \~chinese
/// <summary>
/// MPDeviceInfo中DeviceName的缓冲区长度。
/// </summary>
/// \~english
/// <summary>
/// The DeviceName buffer size of MPDeviceInfo.
/// </summary>
#define MPSIZECTORS_PRODUCT_NAME_MAX_LEN 32

/// \~chinese
/// <summary>
/// MPDeviceInfo中DeviceSerialNumber的缓冲区长度。
/// </summary>
/// \~english
/// <summary>
/// The DeviceSerialNumber buffer size of MPDeviceInfo.
/// </summary>
#define MPSIZECTORS_PRODUCT_SERIAL_NUMBER_MAX_LEN 32

/// \~chinese
/// <summary>
/// API版本号。
/// </summary>
/// \~english
/// <summary>
/// API Version.
/// </summary>
#define MPSIZECTORS_API_VER 2.758f

/// \~chinese
/// <summary>
/// 设置文件版本号。
/// </summary>
/// \~english
/// <summary>
/// Setting File Version.
/// </summary>
#define MPSIZECTORS_SETTING_STRUCT_VER 1.0f

/// \~chinese
/// <summary>
/// 帧信息版本号。
/// </summary>
/// \~english
/// <summary>
/// Frame Info Version.
/// </summary>
#define MPSIZECTORS_HEADPACK_STRUCT_VER 2.5f

/// \~chinese
/// <summary>
/// 数据文件版本号。
/// </summary>
/// \~english
/// <summary>
/// Data File Version.
/// </summary>
#define MPSIZECTORS_MPDATA_FILE_VER 2.0f

/// \~chinese
/// <summary>
/// LOG文本的最大长度
/// </summary>
/// \~english
/// <summary>
/// Maximum length of the log string.
/// </summary>
#define MPSIZECTORS_MAX_LOG_STRING_LEN 256

/// \~chinese
/// <summary>
/// 缓存LOG文本的最大条数
/// </summary>
/// \~english
/// <summary>
/// Maximum length of the log string.
/// </summary>
#define MPSIZECTORS_MAX_LOG_CACHE_LEN 1000

/// \~chinese
/// <summary>
/// 缓存LOG文本内存的最大长度
/// </summary>
/// \~english
/// <summary>
/// Maximum length of the cache log buffer.
/// </summary>
#define MPSIZECTORS_MAX_LOG_CACHE_BUFFER_LEN 256000 //MPSIZECTORS_MAX_LOG_CACHE_LEN * 256

/// \~chinese
/// <summary>
/// DEBUG STATES长度
/// </summary>
/// \~english
/// <summary>
/// length of the debug states regs.
/// </summary>
#define MPSIZECTORS_DEBUG_STATES_SIZE 32

/// \~chinese
/// <summary>
/// 设备列表能接受的最大设备数量
/// </summary>
/// \~english
/// <summary>
/// Maximum number of devices that the device list can accept. 
/// </summary>
#define MPSIZECTORS_MAX_DEVICE_CNT 32

/*************Enumerations***********/

#ifdef _WIN32
#pragma region Enumerations
#endif

/// \~chinese
/// <summary>
/// 日志输出媒介枚举。作为设备类的构造函数参数
/// </summary>
/// \~english
/// <summary>
/// Enumeration of log output media. Used as parameter when constructing the device class.
/// </summary>
enum MPSizectorS_LogMediaType
{
	/// \~chinese
	/// <summary>
	/// 无日志输出
	/// </summary>
	/// \~english
	/// <summary>
	/// No log output.
	/// </summary>
	MPSizectorS_LogMediaType_Off = 0,

	/// \~chinese
	/// <summary>
	/// 当运行控制台程序时，将日志在控制台中打印输出。
	/// </summary>
	/// \~english
	/// <summary>
	/// Log output by print on console, Only used when running a console application.
	/// </summary>
	MPSizectorS_LogMediaType_Console = 1,

	/// \~chinese
	/// <summary>
	/// 将日志存储在可执行文件同目录下的日志文件中。
	/// </summary>
	/// \~english
	/// <summary>
	/// Log output to a log file under the exe path.
	/// </summary>
	MPSizectorS_LogMediaType_File = 2,

	/// \~chinese
	/// <summary>
	/// 将日志通过回调函数传递给客户处理。
	/// </summary>
	/// \~english
	/// <summary>
	/// Log output handled by user call back function.
	/// </summary>
	MPSizectorS_LogMediaType_CallBack = 3
};

/// \~chinese
/// <summary>
/// 设备状态枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of device states.
/// </summary>
enum MPSizectorS_DeviceStateType
{
	/// \~chinese
	/// <summary>
	/// 设备未连接。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device is disconnected.
	/// </summary>
	MPSizectorS_DeviceStateType_Disconnected = 0,

	/// \~chinese
	/// <summary>
	/// 设备正在初始化。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device is during the process of initialization.
	/// </summary>
	MPSizectorS_DeviceStateType_UnderInit = 1,

	/// \~chinese
	/// <summary>
	/// 设备处于待命状态，可进行一次新的拍摄。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device is stand by, ready to begin a new capture.
	/// </summary>
	MPSizectorS_DeviceStateType_StandBy = 2,

	/// \~chinese
	/// <summary>
	/// 设备正在曝光。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device is under the process of exposure.
	/// </summary>
	MPSizectorS_DeviceStateType_UnderExposure = 3,

	/// \~chinese
	/// <summary>
	/// 设备正在传输数据。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device is under the process of data transfer.
	/// </summary>
	MPSizectorS_DeviceStateType_UnderTransfer = 4,
};

/// \~chinese
/// <summary>
/// 多头配置枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of multiple head configuration.
/// </summary>
enum MPSizectorS_MultiHeadConfigType
{
	/// \~chinese
	/// <summary>
	/// 单头。
	/// </summary>
	/// \~english
	/// <summary>
	/// Single Head.
	/// </summary>
	MPSizectorS_HeadConfigType_SingleHead = 0,

	/// \~chinese
	/// <summary>
	/// 两头。
	/// </summary>
	/// \~english
	/// <summary>
	/// Two Head.
	/// </summary>
	MPSizectorS_HeadConfigType_TwoHead = 1,

	/// \~chinese
	/// <summary>
	/// 四头。
	/// </summary>
	/// \~english
	/// <summary>
	/// Four Head.
	/// </summary>
	MPSizectorS_HeadConfigType_FourHead = 2
};

/// \~chinese
/// <summary>
/// 设备连接接口类型枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of connection interface type.
/// </summary>
enum MPSizectorS_InterfaceType
{
	/// \~chinese
	/// <summary>
	/// 空类型，当未连接时或连接接口类型未确定时使用。
	/// </summary>
	/// \~english
	/// <summary>
	/// Null type, used when interface not connected or not decided.
	/// </summary>
	MPSizectorS_InterfaceType_NULL = 0,

	/// \~chinese
	/// <summary>
	/// 连接接口为USB2.0。
	/// </summary>
	/// \~english
	/// <summary>
	/// Interface type is USB2.0.
	/// </summary>
	MPSizectorS_InterfaceType_U2 = 1,

	/// \~chinese
	/// <summary>
	/// 连接接口为USB3.0。
	/// </summary>
	/// \~english
	/// <summary>
	/// Interface type is USB3.0.
	/// </summary>
	MPSizectorS_InterfaceType_U3 = 2
};

/// \~chinese
/// <summary>
/// 数据格式枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of data format.
/// </summary>
enum MPSizectorS_DataFormatType
{
	/// \~chinese
	/// <summary>
	/// 浮点数点云，每个点占用16字节。
	/// </summary>
	/// \~english
	/// <summary>
	/// Float point cloud, 16 bytes per point.
	/// </summary>
	MPSizectorS_DataFormatType_FloatPointCloud = 0,

	/// \~chinese
	/// <summary>
	/// 定点数点云，每个点占用8字节。
	/// </summary>
	/// \~english
	/// <summary>
	/// Fixed point cloud, 8 bytes per point.
	/// </summary>
	MPSizectorS_DataFormatType_FixPointCloud = 1,

	/// \~chinese
	/// <summary>
	/// 定点数深度图，每个点占用4字节。
	/// </summary>
	/// \~english
	/// <summary>
	/// Fixed point Z map image, 4 bytes per point.
	/// </summary>
	MPSizectorS_DataFormatType_FixZMap = 3,

	/// \~chinese
	/// <summary>
	/// 简化的定点数深度图，每个点占用2字节。
	/// </summary>
	/// \~english
	/// <summary>
	/// Simplified fixed point Z map image, 2 bytes per point.
	/// </summary>
	MPSizectorS_DataFormatType_FixZMapSimple = 5,

	/// \~chinese
	/// <summary>
	/// 2D图像，每个像素占用1字节。
	/// </summary>
	/// \~english
	/// <summary>
	/// Image 2D, 1 byte per pixel.
	/// </summary>
	MPSizectorS_DataFormatType_Image2D = 8
};
MP_ENUM_NS(MPSizectorS_DataFormatType)

/// \~chinese
/// <summary>
/// 触发信号来源枚举
/// </summary>
/// \~english
/// <summary>
/// Enumeration of Trigger Serial Number (TSN) source.
/// </summary>
enum MPSizectorS_TSNSourceType
{
	/// \~chinese
	/// <summary>
	/// 触发引号由软件触发产生。
	/// </summary>
	/// \~english
	/// <summary>
	/// Triggered by software trigger.
	/// </summary>
	MPSizectorS_TSNSourceType_SoftTrigger = 0,

	/// \~chinese
	/// <summary>
	/// 触发信号由自动触发产生（工作在连续拍摄模式下）。
	/// </summary>
	/// \~english
	/// <summary>
	/// Triggered by auto trigger(keep running mode).
	/// </summary>
	MPSizectorS_TSNSourceType_AutoTrigger = 1,

	/// \~chinese
	/// <summary>
	/// 触发信号由外部硬件引脚产生。
	/// </summary>
	/// \~english
	/// <summary>
	/// Triggered by external hardware pin signal.
	/// </summary>
	MPSizectorS_TSNSourceType_HardTrigger = 2
};
MP_ENUM_NS(MPSizectorS_TSNSourceType)

/// \~chinese
/// <summary>
/// 设备工作模式枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of device working mode.
/// </summary>
enum MPSizectorS_WorkingModeType
{
	/// \~chinese
	/// <summary>
	/// 快速3D模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// Fast 3D mode.
	/// </summary>
	MPSizectorS_WorkingModeType_3D_Fast = 0,

	/// \~chinese
	/// <summary>
	/// 标准3D模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// Standard 3D mode.
	/// </summary>
	MPSizectorS_WorkingModeType_3D_Standard = 1,

	/// \~chinese
	/// <summary>
	/// 精准3D模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// Precise 3D mode.
	/// </summary>
	MPSizectorS_WorkingModeType_3D_Precise = 2,

	/// \~chinese
	/// <summary>
	/// 超准3D模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// Super precise 3D mode.
	/// </summary>
	MPSizectorS_WorkingModeType_3D_SuperPrecise = 3,

	/// \~chinese
	/// <summary>
	/// 全白照明2D模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// 2D mode with full white illumination.
	/// </summary>
	MPSizectorS_WorkingModeType_2D_White = 4,

	/// \~chinese
	/// <summary>
	/// 无照明2D模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// 2D mode with no illumination.
	/// </summary>
	MPSizectorS_WorkingModeType_2D_Black = 5,

	/// \~chinese
	/// <summary>
	/// 带有网格图案投影的2D模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// 2D mode with grid pattern projection.
	/// </summary>
	MPSizectorS_WorkingModeType_2D_Grid = 6,

	/// \~chinese
	/// <summary>
	/// 曝光强度预测图。
	/// </summary>
	/// \~english
	/// <summary>
	/// 2D mode of exposure prediction.
	/// </summary>
	MPSizectorS_WorkingModeType_2D_ExposurePrediction = 7,

	/// \~chinese
	/// <summary>
	/// 3D超快模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// 3D mode of super fast.
	/// </summary>
	MPSizectorS_WorkingModeType_3D_SuperFast = 8,

	/// \~chinese
	/// <summary>
	/// 超动态。
	/// </summary>
	/// \~english
	/// <summary>
	/// Super dynamic 3D mode.
	/// </summary>
	MPSizectorS_WorkingModeType_3D_SuperDynamic = 10,
};
MP_ENUM_NS(MPSizectorS_WorkingModeType)

/// \~chinese
/// <summary>
/// 触发源枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of trigger source.
/// </summary>
enum MPSizectorS_TriggerSourceType
{
	/// \~chinese
	/// <summary>
	/// 仅接收软件触发。
	/// </summary>
	/// \~english
	/// <summary>
	/// Only triggered by software trigger.
	/// </summary>
	MPSizectorS_TriggerSourceType_SoftTriggerOnly = 0,

	/// \~chinese
	/// <summary>
	/// 连续拍摄，当一次拍摄完成后自动开始下一次拍摄。
	/// </summary>
	/// \~english
	/// <summary>
	/// Keep running, automatically start next snap when one capture is finished.
	/// </summary>
	MPSizectorS_TriggerSourceType_KeepRunning = 1,

	/// \~chinese
	/// <summary>
	/// 通过硬件引脚I0触发或软件触发。
	/// </summary>
	/// \~english
	/// <summary>
	/// Triggered by hardware pin I0 and software trigger.
	/// </summary>
	MPSizectorS_TriggerSourceType_HardTrigger_I0 = 2,

	/// \~chinese
	/// <summary>
	/// 通过硬件引脚I1触发或软件触发。
	/// </summary>
	/// \~english
	/// <summary>
	/// Triggered by hardware pin I1 and software trigger.
	/// </summary>
	MPSizectorS_TriggerSourceType_HardTrigger_I1 = 3
};
MP_ENUM_NS(MPSizectorS_TriggerSourceType)

/// \~chinese
/// <summary>
/// 曝光模式枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of exposure mode.
/// </summary>
enum MPSizectorS_ExposureModeType
{
	/// \~chinese
	/// <summary>
	/// 手动曝光模式。采用固定的曝光次数和曝光强度。在3D工作模式下，当曝光次数大于1，3D数据为HDR融合的结果。
	/// </summary>
	/// \~english
	/// <summary>
	/// Manual exposure mode. Using fixed exposure number and fixed exposure intensity values. For 3D working modes, when exposure number is set to be more than 1, 3D result is HDR result.
	/// </summary>
	MPSizectorS_ExposureModeType_Manual = 0,

	/// \~chinese
	/// <summary>
	/// 手动重复曝光模式。采用曝光强度1进行指定次数的重复拍摄。最终输出的3D数据为多次拍摄得到的多个3D数据的平均值。2D工作模式下不适用。
	/// </summary>
	/// \~english
	/// <summary>
	/// Manual repeat exposure mode. Using the 1st 3D exposure intensity value to repeat fixed number of exposures. The final 3D result is the averaged value of multiple exposures. Not valid for 2D working mode.
	/// </summary>
	MPSizectorS_ExposureModeType_ManualRepeat = 1,

	/// \~chinese
	/// <summary>
	/// 自动NHDR曝光模式。设备根据指定的曝光次数自动决定曝光强度。2D工作模式下不适用。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auto NHDR exposure mode. Exposure intensity values are decided by device automatically according to the configured exposure number. Not valid for 2D working mode.
	/// </summary>
	MPSizectorS_ExposureModeType_AutoNHDR = 2,

	/// \~chinese
	/// <summary>
	/// 自动PHDR曝光模式。设备根据指定的3D成像质量阈值
	/// </summary>
	/// \~english
	/// <summary>
	/// Auto PHDR exposure mode. Exposure number and exposure intensity values are decided by device automatically according to the configured 3D quality threshold. Not valid for 2D working mode.
	/// </summary>
	MPSizectorS_ExposureModeType_AutoPHDR = 3
};
MP_ENUM_NS(MPSizectorS_ExposureModeType)

/// \~chinese
/// <summary>
/// 3D数据输出模式枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of 3D data output mode.
/// </summary>
enum MPSizectorS_DataOutModeType
{
	/// \~chinese
	/// <summary>
	/// 浮点数点云3D数据模式。X,Y,Z分别通过32位浮点数表示。
	/// </summary>
	/// \~english
	/// <summary>
	/// Float point cloud 3D data mode. X, Y, Z is represented by a 32-bit float respectively.
	/// </summary>
	MPSizectorS_DataOutModeType_FloatPointCloud = 0,

	/// \~chinese
	/// <summary>
	/// 定点数点云3D数据模式。X,Y,Z分别通过16位定点数表示。
	/// </summary>
	/// \~english
	/// <summary>
	/// Fixed point cloud 3D data mode, X, Y, Z is represented by a 16-bit unsigned short respectively.
	/// </summary>
	MPSizectorS_DataOutModeType_FixPointCloud = 1,

	/// \~chinese
	/// <summary>
	/// 定点数深度图数据模式。没有X,Y的信息，Z通过16位定点数表示。
	/// </summary>
	/// \~english
	/// <summary>
	/// Fixed point Z map image data mode, No X and Y, Z is represented by a 16-bit unsigned short.
	/// </summary>
	MPSizectorS_DataOutModeType_FixZMap = 3,

	/// \~chinese
	/// <summary>
	/// 简化的定点数深度图数据模式。没有X,Y以及灰度和掩码的信息，Z通过16位定点数表示。
	/// </summary>
	/// \~english
	/// <summary>
	/// Simplified fixed point Z map image data mode, No X, Y, gray and mask information , Z is represented by a 16-bit unsigned short.
	/// </summary>
	MPSizectorS_DataOutModeType_FixZMapSimple = 5,
};
MP_ENUM_NS(MPSizectorS_DataOutModeType)

/// \~chinese
/// <summary>
/// 输出引脚模式枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of output pin mode.
/// </summary>
enum MPSizectorS_OutputPinModeType
{
	/// \~chinese
	/// <summary>
	/// 由用户控制。输出值由用户控制的寄存器决定。
	/// </summary>
	/// \~english
	/// <summary>
	/// Controlled by user. Output value is user-controlled register value.
	/// </summary>
	MPSizectorS_OutputPinModeType_UserControlled = 0,

	/// \~chinese
	/// <summary>
	/// 输出信号为初始化状态。对于正极性，1表示初始化完成。
	/// </summary>
	/// \~english
	/// <summary>
	/// The output signal indicates init state. For positive polarity, 1 indicates for init done.
	/// </summary>
	MPSizectorS_OutputPinModeType_InitDone = 1,

	/// \~chinese
	/// <summary>
	/// 输出信号为正在曝光状态。对于正极性，1表示正在曝光。
	/// </summary>
	/// \~english
	/// <summary>
	/// The output signal indicates exposure state. For positive polarity, 1 indicates for device during exposure
	/// </summary>
	MPSizectorS_OutputPinModeType_UnderExposure = 2,

	/// \~chinese
	/// <summary>
	/// 输出信号为忙状态。对于正极性，1表示设备正忙。与正在曝光不同，当设备正在传输数据时，忙状态也为1。
	/// </summary>
	/// \~english
	/// <summary>
	/// The output signal indicates busy state. For positive polarity, 1 indicates for busy. Different to the under exposure signal, busy signal is 1 also when device is during data transfer.
	/// </summary>
	MPSizectorS_OutputPinModeType_Busy = 3,

	/// \~chinese
	/// <summary>
	/// 输出触发外部光源的信号。取决于外部曝光的使能设置：如果使能了白光，将输出相应一个曝光触发信号；如果使能RGB，则输出相应连续3个曝光触发信号；如果同时使能白光和RGB，则输出相应连续4个曝光触发信号； 如果没有使能任何外部曝光，则无输出。
	/// </summary>
	/// \~english
	/// <summary>
	/// Output external trigger signals. Depends on settings of external exposure enable: if white is enabled, then output 1 trigger signal; if RGB is enabled, then output 3 trigger signals, if both white and RGB are enabled, then output 4 trigger signals; if none external exposure is enabled, then no output.
	/// </summary>
	MPSizectorS_OutputPinModeType_TriggerExternalExposure = 4
};
MP_ENUM_NS(MPSizectorS_OutputPinModeType)

/// \~chinese
/// <summary>
/// 温度反馈状态枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of temperature feed back states.
/// </summary>
enum MPSizectorS_TemperatureFeedBackStateType
{
	/// \~chinese
	/// <summary>
	/// 温度在范围内。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temperature is in range.
	/// </summary>
	MPSizectorS_TemperatureFeedBackStateType_InRange = 0,

	/// \~chinese
	/// <summary>
	/// 温度过高。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temperature is too high.
	/// </summary>
	MPSizectorS_TemperatureFeedBackStateType_TooHigh = 1,

	/// \~chinese
	/// <summary>
	/// 温度过低。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temperature is too low.
	/// </summary>
	MPSizectorS_TemperatureFeedBackStateType_TooLow = 2
};
MP_ENUM_NS(MPSizectorS_TemperatureFeedBackStateType)

/// \~chinese
/// <summary>
/// 曝光区域形状枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of exposure region shape.
/// </summary>
enum MPSizectorS_ExpROIShapeType
{
	Rect = 0,
	Circle = 1,
};

/// \~chinese
/// <summary>
/// 曝光区域极性枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of exposure region polarity.
/// </summary>
enum MPSizectorS_ExpROIPolarityType
{
	Negative = 0,
	Positive = 1,
};

/// \~chinese
/// <summary>
/// 抗频闪模式枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of anti lamp flicker mode.
/// </summary>
enum MPSizectorS_AntiLampFlickerModeType
{
	Off = 0,
	Hz50 = 1,
	Hz60 = 2,
};
MP_ENUM_NS(MPSizectorS_AntiLampFlickerModeType)

/// \~chinese
/// <summary>
/// 后处理类型枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of post process type.
/// </summary>
enum MPSizectorS_PostProcessType
{
	//范围检查
	MPSizectorS_PostProcessType_RangeCheck = 0,
	//去飞点
	MPSizectorS_PostProcessType_RemoveBurrs = 1,
	//修补
	MPSizectorS_PostProcessType_Mend = 2,
	//平滑
	MPSizectorS_PostProcessType_Filtrate = 3,
};

/// \~chinese
/// <summary>
/// 软件预处理类型枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of software preprocess type.
/// </summary>
enum MPSizectorS_SoftwarePreprocessType
{
    MPSizectorS_SoftwareProcessType_Invalid = 255,
	MPSizectorS_SoftwareProcessType_RangeCheck = 0,
    MPSizectorS_SoftwareProcessType_RemoveBurrs = 1,
    MPSizectorS_SoftwareProcessType_Mend = 2,
    MPSizectorS_SoftwareProcessType_Filtrate = 3,
	MPSizectorS_SoftwareProcessType_MedianFilter = 4,
};
MP_ENUM_NS(MPSizectorS_SoftwarePreprocessType)

/// \~chinese
/// <summary>
/// 软件预处理参数类型枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of software preprocess type.
/// </summary>
enum MPSizectorS_SoftwarePreprocessModeType
{
    MPSizectorS_SoftwarePreprocessModeType_Off = 0,
    MPSizectorS_SoftwarePreprocessModeType_Weak = 1,
    MPSizectorS_SoftwarePreprocessModeType_Normal = 2,
    MPSizectorS_SoftwarePreprocessModeType_Strong = 3,
    MPSizectorS_SoftwarePreprocessModeType_Custom = 4
};
MP_ENUM_NS(MPSizectorS_SoftwarePreprocessModeType)

/// \~chinese
/// <summary>
/// 硬件预处理参数类型枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of hardware preprocess type.
/// </summary>
enum MPSizectorS_HardwarePreprocessModeType
{
    MPSizectorS_HardwarePreprocessModeType_Weak = 0,
    MPSizectorS_HardwarePreprocessModeType_Normal = 1,
    MPSizectorS_HardwarePreprocessModeType_Strong = 2,
	MPSizectorS_HardwarePreprocessModeType_Custom = 3,
};
MP_ENUM_NS(MPSizectorS_HardwarePreprocessModeType)

/// \~chinese
/// <summary>
/// Dump存储内容类型枚举。
/// </summary>
/// \~english
/// <summary>
/// Enumeration of dump content type.
/// </summary>
enum MPSizectorS_DumpContentType
{
	MPSizectorS_DumpContentType_Basic = 0,
	MPSizectorS_DumpContentType_Normal = 1,
	MPSizectorS_DumpContentType_Expert = 2,
};
MP_ENUM_NS(MPSizectorS_DumpContentType)

/// \~chinese
/// <summary>
/// Bayer转换排序类型枚举。
/// </summary>
/// \~english
/// <summary>
/// Bayer transfer type.
/// </summary>
enum MPSizectorS_BayerTransferType
{
	RGGB = 0,
	GBRG = 1,
};
MP_ENUM_NS(MPSizectorS_BayerTransferType)

#ifdef _WIN32
#pragma endregion
#endif

/*************Structures***********/

#ifdef _WIN32
#pragma region Setting Inner Structures
#endif

////Device Info Structure

/// \~chinese
/// <summary>
/// 用于存储设备信息的结构体。
/// </summary>
/// \~english
/// <summary>
/// Device info structure.
/// </summary>
struct MPSizectorS_DeviceInfoStructType
{
	/// \~chinese
	/// <summary>
	///设备名称.
	/// </summary>
	/// \~english
	/// <summary>
	///Device name.
	/// </summary>
#ifdef _WIN32
    wchar_t DeviceName[MPSIZECTORS_PRODUCT_NAME_MAX_LEN];
#else
	char16_t DeviceName[MPSIZECTORS_PRODUCT_NAME_MAX_LEN];
#endif

	/// \~chinese
	/// <summary>
	///设备序列号。该序列号为设备的惟一序列号。
	/// </summary>
	/// \~english
	/// <summary>
	///Unique serial number for the device.
	/// </summary>
#ifdef _WIN32
    wchar_t DeviceSerialNumber[MPSIZECTORS_PRODUCT_SERIAL_NUMBER_MAX_LEN];
#else
    char16_t DeviceSerialNumber[MPSIZECTORS_PRODUCT_SERIAL_NUMBER_MAX_LEN];
#endif

	/// \~chinese
	/// <summary>
	///设备的激活状态 
	/// </summary>
	/// \~english
	/// <summary>
	///Activation state of device
	/// </summary>
	bool IsActivated;

	/// \~chinese
	/// <summary>
	///设备的固件版本号 
	/// </summary>
	/// \~english
	/// <summary>
	///Version of device firmware
	/// </summary>
	float HWVersion;

	/// \~chinese
	/// <summary>
	///设备的硬件版本号 
	/// </summary>
	/// \~english
	/// <summary>
	///Version of device hardware
	/// </summary>
	float FWVersion;

	/// \~chinese
	/// <summary>
	///设备所需要的最低SDK版本
	/// </summary>
	/// \~english
	/// <summary>
	///The minimum version required by device
	/// </summary>
	float MinimumSDKVersion;

	/// \~chinese
	/// <summary>
	///设备的X方向像素分辨率
	/// </summary>
	/// \~english
	/// <summary>
	///The pixel resolution of X direction
	/// </summary>
	unsigned int SensorWidth;

	/// \~chinese
	/// <summary>
	///设备的Y方向像素分辨率
	/// </summary>
	/// \~english
	/// <summary>
	///The pixel resolution of Y direction
	/// </summary>
	unsigned int SensorHeight;

	/// \~chinese
	/// <summary>
	///设备的像素分辨率
	/// </summary>
	/// \~english
	/// <summary>
	///The pixel resolution of device
	/// </summary>
	unsigned int SensorResolution;

	/// \~chinese
	/// <summary>
	///设备是否支持低分辨率模式
	/// </summary>
	/// \~english
	/// <summary>
	///Whether the device support low resolution mode.
	/// </summary>
	bool BinningPossibility;

	/// \~chinese
	/// <summary>
	///设备是否支持外部光源曝光的2D拍摄。
	/// </summary>
	/// \~english
	/// <summary>
	///Whether the device support capture 2D of external light exposure.
	/// </summary>
	bool ExternalExposurePossibility;

	/// \~chinese
	/// <summary>
	///设备的投影配置。
	/// </summary>
	/// \~english
	/// <summary>
	///Device configuration of projecting.
	/// </summary>
	MPSizectorS_MultiHeadConfigType MultiHeadConfig;

	/// \~chinese
	/// <summary>
	///设备的X方向像素分辨率(低分辨率模式)
	/// </summary>
	/// \~english
	/// <summary>
	///The pixel resolution of X direction (Low resolution mode)
	/// </summary>
	unsigned int SensorBinningWidth;

	/// \~chinese
	/// <summary>
	///设备的Y方向像素分辨率(低分辨率模式)
	/// </summary>
	/// \~english
	/// <summary>
	///The pixel resolution of Y direction(Low resolution mode)
	/// </summary>
	unsigned int SensorBinningHeight;

	/// \~chinese
	/// <summary>
	///设备的像素分辨率(低分辨率模式)
	/// </summary>
	/// \~english
	/// <summary>
	///The pixel resolution of device(Low resolution mode)
	/// </summary>
	unsigned int SensorBinningResolution;

	/// \~chinese
	/// <summary>
	///设备的X方向物理坐标最大值(mm)
	/// </summary>
	/// \~english
	/// <summary>
	///The maximum X coordinate value of device, in mm.
	/// </summary>
	float XMax;

	/// \~chinese
	/// <summary>
	///设备的Y方向物理坐标最大值(mm)
	/// </summary>
	/// \~english
	/// <summary>
	///The maximum Y coordinate value of device, in mm.
	/// </summary>
	float YMax;

	/// \~chinese
	/// <summary>
	///设备的Z方向物理坐标最大值(mm)
	/// </summary>
	/// \~english
	/// <summary>
	///The maximum Z coordinate value of device, in mm.
	/// </summary>
	float ZMax;

	/// \~chinese
	/// <summary>
	///设备连接接口。
	/// </summary>
	/// \~english
	/// <summary>
	///Device interface type.
	/// </summary>
	MPSizectorS_InterfaceType InterfaceType;

};

////Head Pack Data Info Structures

#ifdef _WIN32
#pragma region Head Pack Data Info Structures
#endif

/// \~chinese
/// <summary>
/// TSN信息结构体。标示了一个有效的触发信号的信号来源，及其序列号。
/// </summary>
/// \~english
/// <summary>
/// TSN structure. Indicates the ID of a valid trigger signal: source of trigger, SN of trigger.
/// </summary>
struct MPSizectorS_TSNStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_TSNSourceType Source MEMBER Source)
    MP_PROPERTY(unsigned int SN MEMBER SN)
public:
	/// \~chinese
	/// <summary>
	/// 触发信号来源。
	/// </summary>
	/// \~english
	/// <summary>
	/// Source of trigger.
	/// </summary>
	MPSizectorS_TSNSourceType Source;

	/// \~chinese
	/// <summary>
	/// 触发信号的序列号。
	/// </summary>
	/// \~english
	/// <summary>
	/// Serial number of trigger.
	/// </summary>
	unsigned int SN;
    bool operator!=(const MPSizectorS_TSNStructType& other) {
        return (Source != other.Source) || (SN != other.SN);
    }
};

/// \~chinese
/// <summary>
/// 数据信息结构体，在head pack中使用。
/// </summary>
/// \~english
/// <summary>
/// Data info structure, used in head pack.
/// </summary>
struct MPSizectorS_HeadPackDataInfoStructType
{

	/// \~chinese
	/// <summary>
	/// 数据格式。
	/// </summary>
	/// \~english
	/// <summary>
	/// Format of data.
	/// </summary>
	MPSizectorS_DataFormatType DataFormat;

	/// \~chinese
	/// <summary>
	/// 在此数据帧中包含的图像数量。对于3D数据帧，0表示仅包含1幅3D信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Data number included in this frame. For 3D frame, 0 means 1. 
	/// </summary>
	unsigned char DataNumber;

	/// \~chinese
	/// <summary>
	/// 数据标签。该变量由客户设置，用于在触发时标记不同的拍摄目的，并在回调中识别。
	/// </summary>
	/// \~english
	/// <summary>
	/// Data tag. This variable is set by user to mark frame captured for different purpose, and identify them at callback. 
	/// </summary>
	unsigned short DataTag;

	/// \~chinese
	/// <summary>
	/// X像素分辨率
	/// </summary>
	/// \~english
	/// <summary>
	/// X direction pixel resolution.
	/// </summary>
	unsigned short XPixResolution;

	/// \~chinese
	/// <summary>
	/// Y像素分辨率
	/// </summary>
	/// \~english
	/// <summary>
	/// Y direction pixel resolution.
	/// </summary>
	unsigned short YPixResolution;

	/// \~chinese
	/// <summary>
	/// 设备收到触发信号瞬间的时间戳，时间通过设备启动时间表示。
	/// </summary>
	/// \~english
	/// <summary>
	/// Time stemp at the moment trigger signal is recieved. Time counted in device start-up time.
	/// </summary>
	unsigned int DeviceTimeStamp;

	/// \~chinese
	/// <summary>
	/// PC收到完整的数据帧的时间戳。
	/// </summary>
	/// \~english
	/// <summary>
	/// The moment PC recieved the complete frame.
	/// </summary>
	time_t PCTimeStamp;

	/// \~chinese
	/// <summary>
	/// 当前数据的TSN。
	/// </summary>
	/// \~english
	/// <summary>
	/// TSN of current data.
	/// </summary>
	MPSizectorS_TSNStructType TSN;
};

#ifdef _WIN32
#pragma endregion
#endif

////Basic Settings Structures

/// \~chinese
/// <summary>
/// 基础设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of basic setting
/// </summary>
struct MPSizectorS_BasicSettingsStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_WorkingModeType WorkingMode MEMBER WorkingMode)
    MP_PROPERTY(bool HoldState MEMBER HoldState)
    MP_PROPERTY(bool BinningState MEMBER BinningState)
	MP_PROPERTY(unsigned char ROIX0Ratio MEMBER ROIX0Ratio)
    MP_PROPERTY(unsigned char ROIY0Ratio MEMBER ROIY0Ratio)
    MP_PROPERTY(unsigned char ROIWidthRatio MEMBER ROIWidthRatio)
    MP_PROPERTY(unsigned char ROIHeightRatio MEMBER ROIHeightRatio)
    MP_PROPERTY(MPSizectorS_TriggerSourceType TriggerSource MEMBER TriggerSource)
public:
	/// \~chinese
	/// <summary>
	/// 工作模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// Working mode.
	/// </summary>
	MPSizectorS_WorkingModeType WorkingMode;

	/// \~chinese
	/// <summary>
	/// 暂停状态。为true时，设备将忽略所有触发信号，不进入下一次拍摄。
	/// </summary>
	/// \~english
	/// <summary>
	/// Hold state. When hold state is true, device will not start a new capture (ignore all kinds of trigger).
	/// </summary>
	bool HoldState;

	/// \~chinese
	/// <summary>
	/// 像素合并状态。为true时，设备将工作在低分辨率模式（如果该设备具备此功能）。
	/// </summary>
	/// \~english
	/// <summary>
	/// Binning state. If binning state = 1, device will work under low resolution mode (if it is available).
	/// </summary>
	bool BinningState;

	/// \~chinese
	/// <summary>
	/// ROI X起始点。设置ROI X起始点在横向像素中的比值，取值范围为[0, 255]，0为最小像素，255为最大像素。
	/// </summary>
	/// \~english
	/// <summary>
	/// ROI X start point. Set the positon of ROI X start compare to horizontal pixeles, valid value range is [0, 255], 0 is minimum pixel, 2555 is maximum pixel.
	/// </summary>
	unsigned char ROIX0Ratio;

	/// \~chinese
	/// <summary>
	/// ROI Y起始点。设置ROI Y起始点在竖向像素中的比值，取值范围为[0, 255]，0为最小像素，255为最大像素。
	/// </summary>
	/// \~english
	/// <summary>
	/// ROI Y start point. Set the positon of ROI Y start compare to vertical pixeles, valid value range is [0, 255], 0 is minimum pixel, 2555 is maximum pixel.
	/// </summary>
	unsigned char ROIY0Ratio;

	/// \~chinese
	/// <summary>
	/// ROI宽度。设置ROI宽度占横向像素中的比值，取值范围为[0, 255]，0为最少像素，255为全部像素。
	/// </summary>
	/// \~english
	/// <summary>
	/// ROI width. Set the width of ROI compare to horizontal pixeles, valid value range is [0, 255], 0 is minimum pixeles, 2555 is all pixeles.
	/// </summary>
	unsigned char ROIWidthRatio;

	/// \~chinese
	/// <summary>
	/// ROI高度。设置ROI高度占竖向像素中的比值，取值范围为[0, 255]，0为最少像素，255为全部像素。
	/// </summary>
	/// \~english
	/// <summary>
	/// ROI width. Set the height of ROI compare to vertical pixeles, valid value range is [0, 255], 0 is minimum pixeles, 2555 is all pixeles.
	/// </summary>
	unsigned char ROIHeightRatio;

	/// \~chinese
	/// <summary>
	/// 触发源。
	/// </summary>
	/// \~english
	/// <summary>
	/// Trigger source.
	/// </summary>
	MPSizectorS_TriggerSourceType TriggerSource;
    bool operator!=(const MPSizectorS_BasicSettingsStructType& other) {
        return true;
    }
};

////Basic Exposure Settings Structures

#ifdef _WIN32
#pragma region Exposure Settings Structures
#endif

/// \~chinese
/// <summary>
/// 基础曝光设置。
/// </summary>
/// \~english
/// <summary>
/// Structure of exposure basic setting.
/// </summary>
struct MPSizectorS_ExposureBasicSettingStructType
{
	MP_META
	MP_PROPERTY(MPSizectorS_ExposureModeType ExposureMode MEMBER ExposureMode)
	MP_PROPERTY(unsigned char ExposureNumber MEMBER ExposureNumber)
    MP_PROPERTY(unsigned char AutoHDRPriority MEMBER AutoHDRPriority)
    MP_PROPERTY(unsigned char AutoPHDRQuality MEMBER AutoPHDRQuality)
public:
	/// \~chinese
	/// <summary>
	/// 曝光模式，可在手动/自动HDR， 以及重复曝光模式之中切换。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure mode, select between Manual/Auto HDR and repeat.
	/// </summary>
	MPSizectorS_ExposureModeType ExposureMode;

	/// \~chinese
	/// <summary>
	/// 曝光次数，有效值为1，2，3。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure number. Valid value is 1, 2, 3.
	/// </summary>
	unsigned char ExposureNumber;

	/// \~chinese
	/// <summary>
	/// 自动HDR优先级，有效范围为[0, 7]。0表示以完整性为最高优先级，7表示以重复精度为最高优先级。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auto HDR priority. Valid value range is [0, 7]. 0 for highest priority for completeness, 7 for highest priority for repeatability.
	/// </summary>
	unsigned char AutoHDRPriority;

	/// \~chinese
	/// <summary>
	/// 自动PHDR质量，有效范围为[0, 100]。0表示最低的质量要求，100表示最高的质量要求。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auto PHDR quality. Valid value range is [0, 100]. 0 for lowest quality threshold, 100 for highest quality threshold.
	/// </summary>
	unsigned char AutoPHDRQuality;
    bool operator!=(const MPSizectorS_ExposureBasicSettingStructType& other) {
        return (ExposureMode != other.ExposureMode) ||
                (ExposureNumber != other.ExposureNumber) ||
                (AutoHDRPriority != other.AutoHDRPriority) ||
                (AutoPHDRQuality != other.AutoPHDRQuality);
    }
};

/// \~chinese
/// <summary>
/// 曝光设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of exposure setting.
/// </summary>
struct MPSizectorS_ExposureSettingsStructType
{
	MP_META
	MP_PROPERTY(MPSizectorS_ExposureBasicSettingStructType ExposureBasicSetting MEMBER ExposureBasicSetting)
	MP_PROPERTY(unsigned char UserGain MEMBER UserGain)
public:
	/// \~chinese
	/// <summary>
	/// 基础曝光设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Basic exposure setting.
	/// </summary>
	MPSizectorS_ExposureBasicSettingStructType ExposureBasicSetting;

	/// \~chinese
	/// <summary>
	/// 用户增益（仅对3D有效）。有效范围为[0, 3]。更高的用户增益将缩短曝光时间，但降低重复精度。
	/// </summary>
	/// \~english
	/// <summary>
	/// User gain (only for 3D mode). Valid value range is [0, 3]. Higher gain value will result shorter exposure time, but worse repeatability.
	/// </summary>
	unsigned char UserGain;

	/// \~chinese
	/// <summary>
	/// 3D工作模式的第1曝光强度，有效范围为[0.1, 100]。
	/// </summary>
	/// \~english
	/// <summary>
	/// 1st exposure intensity for 3D mode. Valid value range is [0.1, 100].
	/// </summary>
	float ExposureIntensity3D_1st;

	/// \~chinese
	/// <summary>
	/// 3D工作模式的第2曝光强度，有效范围为[0.1, 100]。
	/// </summary>
	/// \~english
	/// <summary>
	/// 2nd exposure intensity for 3D mode. Valid value range is [0.1, 100].
	/// </summary>
	float ExposureIntensity3D_2nd;

	/// \~chinese
	/// <summary>
	/// 3D工作模式的第3曝光强度，有效范围为[0.1, 100]。
	/// </summary>
	/// \~english
	/// <summary>
	/// 3rd exposure intensity for 3D mode. Valid value range is [0.1, 100].
	/// </summary>
	float ExposureIntensity3D_3rd;

	/// \~chinese
	/// <summary>
	/// 2D工作模式及3D模式下灰度图像的曝光强度，有效范围为[0.1, 100]。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure intensity for 2D mode (except exposure prediction) and 3D mode gray image.
	/// </summary>
	float ExposureIntensity2D;

	/// \~chinese
	/// <summary>
	/// 3D工作模式的四头曝光模式，有效范围为[0, 15]。
	/// </summary>
	/// \~english
	/// <summary>
	/// Multi head exposure variance mode for 3D mode. Valid value range is [0, 15].
	/// </summary>
	unsigned char MultiHeadExpoVarMode;

	/// \~chinese
	/// <summary>
	/// 3D工作模式的四头曝光差异，有效范围为[0, 15]。
	/// </summary>
	/// \~english
	/// <summary>
	/// Multi head exposure variance ratio 3D mode. Valid value range is [0, 15].
	/// </summary>
	unsigned char MultiHeadExpoVarRatio;
    bool operator!=(const MPSizectorS_ExposureSettingsStructType& other) {
        return true;
    }
};

#ifdef _WIN32
#pragma endregion
#endif

////External Exposure Settings Structures

/// \~chinese
/// <summary>
/// 外部光源的曝光设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of exposure setting for external light.
/// </summary>
struct MPSizectorS_ExternalExposureSettingsStructType
{
	/// \~chinese
	/// <summary>
	/// 外部光源使能。Bit 0设置白光使能；Bit 1设置RGB使能；1为开启，0为关闭。
	/// </summary>
	/// \~english
	/// <summary>
	/// Enable of external light exposure. Bit 0 for white enable; Bit 1 for RGB enable; 1 : on, 0 : off.
	/// </summary>
	unsigned char ExternalExposureEnable;

	/// \~chinese
	/// <summary>
	/// 外部光源增益。Bit 0 ~ Bit 3设置白光增益；Bit 4 ~ Bit 7设置红光增益；Bit 8 ~ Bit 11设置绿光增益；Bit 12 ~ Bit 15设置蓝光增益。有效范围[0, 4]。
	/// </summary>
	/// \~english
	/// <summary>
	/// Gain of external light exposure. Bit 0 ~ Bit 3 for white gain; Bit 4 ~ Bit 7 for red gain; Bit 8 ~ Bit 11 for green gain ;Bit 12 ~ Bit 15 for blue gain. Valid value range [0, 4].
	/// </summary>
	unsigned short ExternalExposureGain;

	/// \~chinese
	/// <summary>
	/// 外部光源白光曝光时间，单位微秒。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure time of external white light, unit is us.
	/// </summary>
	unsigned short ExternalExposureTimeWhite_us;

	/// \~chinese
	/// <summary>
	/// 外部光源红光曝光时间，单位微秒。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure time of external red light, unit is us.
	/// </summary>
	unsigned short ExternalExposureTimeRed_us;

	/// \~chinese
	/// <summary>
	/// 外部光源绿光曝光时间，单位微秒。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure time of external green light, unit is us.
	/// </summary>
	unsigned short ExternalExposureTimeGreen_us;

	/// \~chinese
	/// <summary>
	/// 外部光源蓝光曝光时间，单位微秒。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure time of external blue light, unit is us.
	/// </summary>
	unsigned short ExternalExposureTimeBlue_us;
};

////AutoHDR Result Structures

/// \~chinese
/// <summary>
/// 自动HDR的计算结果反馈结构体。该结构体的信息由设备产生，并通过head pack发回至用户端。
/// </summary>
/// \~english
/// <summary>
/// Structure of Auto HDR calculation result. This structure is generated by device and sent to user through head pack.
/// </summary>
struct MPSizectorS_AutoHDRResultStructType
{

	/// \~chinese
	/// <summary>
	/// 自动HDR结果是否被运用到当前拍摄。
	/// </summary>
	/// \~english
	/// <summary>
	/// Is the Auto HDR result applied fo capture or not.
	/// </summary>
	bool IsUsingAutoHDRResult;

	/// \~chinese
	/// <summary>
	/// 曝光次数。提示了下列第1，2，3曝光强度的有效状态。当处于自动PHDR模式时，该值也是由设备自主产生。
	/// </summary>
	/// \~english
	/// <summary>
	/// Number of exposures. Indicating the valid state of following 1st, 2nd, 3rd exposure intensity. It is calculated result under Auto PHDR mode。
	/// </summary>
	unsigned char ExposureNum;

	/// \~chinese
	/// <summary>
	/// 自动HDR得到的第1曝光强度，有效范围为[0, 100]。
	/// </summary>
	/// \~english
	/// <summary>
	/// 1st exposure intensity calculated by Auto HDR. Valid value is [0, 100].
	/// </summary>
	float AutoHDR_ExposureIntensity3D_1st;

	/// \~chinese
	/// <summary>
	/// 自动HDR得到的第2曝光强度，有效范围为[0, 100]。
	/// </summary>
	/// \~english
	/// <summary>
	/// 2nd exposure intensity calculated by Auto HDR. Valid value is [0, 100].
	/// </summary>
	float AutoHDR_ExposureIntensity3D_2nd;

	/// \~chinese
	/// <summary>
	/// 自动HDR得到的第3曝光强度，有效范围为[0, 100]。
	/// </summary>
	/// \~english
	/// <summary>
	/// 3rd exposure intensity calculated by Auto HDR. Valid value is [0, 100].
	/// </summary>
	float AutoHDR_ExposureIntensity3D_3rd;

	/// \~chinese
	/// <summary>
	/// 自动HDR得到的曝光设置的预估得分。有效范围为[0, 100]。
	/// </summary>
	/// \~english
	/// <summary>
	/// Estimated score of the exposure configuration given by Auto HDR. Valid value is [0, 100].
	/// </summary>
	unsigned char Score;
};

////Reconstruction Settings Structures

/// \~chinese
/// <summary>
/// 重构设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of reconstruction setting.
/// </summary>
struct MPSizectorS_ReconstructionSettingsStructType
{

	/// \~chinese
	/// <summary>
	/// 过曝滤除阈值，有效范围为[0, 16]和254。\n
	/// 值为0时，允许任何程度的过曝，不剔除任何过曝点。\n
	/// 值为16时，不允许任何成都的过曝，剔除所有过曝点。\n
	/// 值为254时，设备根据不同的3D工作模式，自动设置过曝滤除阈值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Over exposure filter threshold. Valid value is [0, 16] and 254. \n
	/// Value 0 results all over-exposured pixels are still reconstructed. \n
	/// Value 16 results all over-exposured pixels are marked as invalid point.\n
	/// Value 254 results a auto-decided threshold for different 3D working modes.
	/// </summary>
	unsigned char OverExposureFilterThreshold;

	/// \~chinese
	/// <summary>
	/// 有效点阈值0。有效范围为[0, 100]。0为最宽松，100为最严格。
	/// </summary>
	/// \~english
	/// <summary>
	/// Valid point threshold 0. Valid value is [0, 100]. 0 for most loosest, 100 for tightest.
	/// </summary>
	unsigned char ValidPointThreshold0;

	/// \~chinese
	/// <summary>
	/// 有效点阈值1。有效范围为[0, 100]。0为最宽松，100为最严格。
	/// </summary>
	/// \~english
	/// <summary>
	/// Valid point threshold 1. Valid value is [0, 100]. 0 for most loosest, 100 for tightest.
	/// </summary>
	unsigned char ValidPointThreshold1;

	/// \~chinese
	/// <summary>
	/// 飞点剔除阈值0。有效范围为[0, 100]。0为最宽松，100为最严格。
	/// </summary>
	/// \~english
	/// <summary>
	/// Burr filter threshold 0. Valid value is [0, 100]. 0 for most loosest, 100 for tightest.
	/// </summary>
	unsigned char BurrFilterThreshold0;

	/// \~chinese
	/// <summary>
	/// 飞点剔除阈值1。有效范围为[0, 100]。0为最宽松，100为最严格。
	/// </summary>
	/// \~english
	/// <summary>
	/// Burr filter threshold 1. Valid value is [0, 100]. 0 for most loosest, 100 for tightest.
	/// </summary>
	unsigned char BurrFilterThreshold1;

	/// \~chinese
	/// <summary>
	/// 预处理迭代次数。有效范围为[0, 5]。设置为0时，预处理功能关闭。更高的迭代次数将带来更平滑的表面，但损失更多图像细节。
	/// </summary>
	/// \~english
	/// <summary>
	/// Pre-process loop number. Valid value is [0, 5]. 0 for pre-process function disabled. Higher loop number will result a smoother surface, but loosing more details.
	/// </summary>
	unsigned char PreProcessLoopNum;

	/// \~chinese
	/// <summary>
	/// 预处理阈值。有效范围为[0, 100]。更大的值将更大程度地减少预处理对台阶边缘的变形。
	/// </summary>
	/// \~english
	/// <summary>
	/// Pre-process threshod. Valid value is [0, 100]. Higher value results less deformation at the edge.
	/// </summary>
	unsigned char PreProcessThreshold;
};

////MultiHead Settings Structures

/// \~chinese
/// <summary>
/// 多头重构设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of reconstruction setting for multiple projecting.
/// </summary>
struct MPSizectorS_MultiHeadSettingsStructType
{
	/// \~chinese
	/// <summary>
	/// 投影模式。Bit 0设置投影0的使能；Bit 1设置投影1的使能；Bit 2设置投影2的使能；Bit 3设置投影3的使能；1为开启，0为关闭。
	/// </summary>
	/// \~english
	/// <summary>
	/// Projection mode. Bit 0 for projecting 0 enable;  Bit 1 for projecting 1 enable;  Bit 2 for projecting 2 enable;  Bit 3 for projecting 3 enable; 1 : on, 0 : off.
	/// </summary>
	unsigned char ProjectionMode;

	/// \~chinese
	/// <summary>
	/// 融合参数0。有效范围为[0, 7]。更大的值将增大该因素的影响。
	/// </summary>
	/// \~english
	/// <summary>
	/// Merge parameter 0. Valid value is [0, 7]. Higher value results higher affect of this factor.
	/// </summary>
	unsigned char MergeParam0;

	/// \~chinese
	/// <summary>
	/// 融合参数1。有效范围为[0, 7]。更大的值将增大该因素的影响。
	/// </summary>
	/// \~english
	/// <summary>
	/// Merge parameter 1. Valid value is [0, 7]. Higher value results higher affect of this factor.
	/// </summary>
	unsigned char MergeParam1;

	/// \~chinese
	/// <summary>
	/// 融合参数2。有效范围为[0, 4]。更大的值将增大该因素的影响。
	/// </summary>
	/// \~english
	/// <summary>
	/// Merge parameter 2. Valid value is [0, 4]. Higher value results higher affect of this factor.
	/// </summary>
	unsigned char MergeParam2;

	/// \~chinese
	/// <summary>
	/// 融合阈值。有效范围为[0, 7]。更大的值将减少参与融合的头的数量。
	/// </summary>
	/// \~english
	/// <summary>
	/// Merge threshold. Valid value is [0, 7]. Higher value results less heads to participate in merge.
	/// </summary>
	unsigned char MergeThreshold;
};

////PostProcess Settings Structures

#ifdef _WIN32
#pragma region PostProcess Settings Structures
#endif

/// \~chinese
/// <summary>
/// 旋转平移矩阵结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of RT matrix.
/// </summary>
struct MPSizectorS_RTMatrixStructType
{
    MP_META
    MP_PROPERTY(float R00 MEMBER R00)
    MP_PROPERTY(float R01 MEMBER R01)
    MP_PROPERTY(float R02 MEMBER R02)
    MP_PROPERTY(float R10 MEMBER R10)
    MP_PROPERTY(float R11 MEMBER R11)
    MP_PROPERTY(float R12 MEMBER R12)
    MP_PROPERTY(float R20 MEMBER R20)
    MP_PROPERTY(float R21 MEMBER R21)
    MP_PROPERTY(float R22 MEMBER R22)
    MP_PROPERTY(float T0 MEMBER T0)
    MP_PROPERTY(float T1 MEMBER T1)
    MP_PROPERTY(float T2 MEMBER T2)
public:
	/// \~chinese
	/// <summary>
	/// 旋转矩阵00。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rotation 00.
	/// </summary>
	float R00;

	/// \~chinese
	/// <summary>
	/// 旋转矩阵01。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rotation 01.
	/// </summary>
	float R01;

	/// \~chinese
	/// <summary>
	/// 旋转矩阵02。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rotation 02.
	/// </summary>
	float R02;

	/// \~chinese
	/// <summary>
	/// 旋转矩阵10。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rotation 10.
	/// </summary>
	float R10;

	/// \~chinese
	/// <summary>
	/// 旋转矩阵11。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rotation 11.
	/// </summary>
	float R11;

	/// \~chinese
	/// <summary>
	/// 旋转矩阵12。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rotation 12.
	/// </summary>
	float R12;

	/// \~chinese
	/// <summary>
	/// 旋转矩阵20。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rotation 20.
	/// </summary>
	float R20;

	/// \~chinese
	/// <summary>
	/// 旋转矩阵21。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rotation 21.
	/// </summary>
	float R21;

	/// \~chinese
	/// <summary>
	/// 旋转矩阵22。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rotation 22.
	/// </summary>
	float R22;

	/// \~chinese
	/// <summary>
	/// 平移矩阵0。
	/// </summary>
	/// \~english
	/// <summary>
	/// Transfer 0.
	/// </summary>
	float T0;

	/// \~chinese
	/// <summary>
	/// 平移矩阵1。
	/// </summary>
	/// \~english
	/// <summary>
	/// Transfer 1.
	/// </summary>
	float T1;

	/// \~chinese
	/// <summary>
	/// 平移矩阵2。
	/// </summary>
	/// \~english
	/// <summary>
	/// Transfer 2.
	/// </summary>
	float T2;
    bool operator!=(const MPSizectorS_RTMatrixStructType& other) {
        return (R00 != other.R00) || (R01 != other.R01) || (R02 != other.R02) ||
                (R10 != other.R10) || (R11 != other.R11) || (R12 != other.R12) ||
                (R20 != other.R20) || (R21 != other.R21) || (R22 != other.R22) ||
                (T0 != other.T0) || (T1 != other.T1) || (T2 != other.T2);
    }
};

struct MPSizectorS_CorrectDistortionParamStructType
{
public:
	double p0;

	double p1;

	double p2;

	double p3;

	double p4;

	double p5;

	double p6;

	double p7;

	double p8;

	double p9;
};

/// \~chinese
/// <summary>
/// 定点数映射设置结构体。用于在浮点数和定点数点云之间转换。\n
/// 例：浮点数和定点数格式的X值关系如下：XFloat = XIncrement * XFixedPoint + X0Pos
/// </summary>
/// \~english
/// <summary>
/// Structure of point scale setting. Used to convert between float point cloud and fixed point cloud format.\n
/// e.g., relationship between float and fixed point X value: XFloat = XIncrement * XFixedPoint + X0Pos
/// </summary>
struct MPSizectorS_PointScaleSettingStructType
{
    MP_META
    MP_PROPERTY(float X0Pos MEMBER X0Pos)
    MP_PROPERTY(float XIncrement MEMBER XIncrement)
    MP_PROPERTY(float Y0Pos MEMBER Y0Pos)
    MP_PROPERTY(float YIncrement MEMBER YIncrement)
    MP_PROPERTY(float Z0Pos MEMBER Z0Pos)
    MP_PROPERTY(float ZIncrement MEMBER ZIncrement)
public:
	/// \~chinese
	/// <summary>
	/// 当定点数数据为0时，所表示的X轴坐标值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Coordinate value for X fixed point data = 0.
	/// </summary>
	float X0Pos;

	/// \~chinese
	/// <summary>
	/// 当定点数数据增加1时，所表示的X轴坐标值的增量。
	/// </summary>
	/// \~english
	/// <summary>
	/// Value increment for X. 
	/// </summary>
	float XIncrement;

	/// \~chinese
	/// <summary>
	/// 保留。
	/// </summary>
	/// \~english
	/// <summary>
	/// Reserved.
	/// </summary>
	float XReserved;

	/// \~chinese
	/// <summary>
	/// 当定点数数据为0时，所表示的Y轴坐标值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Coordinate value for Y fixed point data = 0.
	/// </summary>
	float Y0Pos;

	/// \~chinese
	/// <summary>
	/// 当定点数数据增加1时，所表示的Y轴坐标值的增量。
	/// </summary>
	/// \~english
	/// <summary>
	/// Value increment for Y. 
	/// </summary>
	float YIncrement;

	/// \~chinese
	/// <summary>
	/// 保留。
	/// </summary>
	/// \~english
	/// <summary>
	/// Reserved.
	/// </summary>
	float YReserved;

	/// \~chinese
	/// <summary>
	/// 当定点数数据为0时，所表示的Z轴坐标值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Coordinate value for Z fixed point data = 0.
	/// </summary>
	float Z0Pos;

	/// \~chinese
	/// <summary>
	/// 当定点数数据增加1时，所表示的Z轴坐标值的增量。
	/// </summary>
	/// \~english
	/// <summary>
	/// Value increment for Z. 
	/// </summary>
	float ZIncrement;
    bool operator!=(const MPSizectorS_PointScaleSettingStructType& other) {
        return (X0Pos != other.X0Pos) || (XIncrement != other.XIncrement) || (XReserved != other.XReserved) ||
                (Y0Pos != other.Y0Pos) || (YIncrement != other.YIncrement) || (YReserved != other.YReserved) ||
                (Z0Pos != other.Z0Pos) || (ZIncrement != other.ZIncrement);
    }
};

/// \~chinese
/// <summary>
/// 由用户指定的范围检查设置结构体。包含了X, Y, Z轴的有效范围信息。
/// </summary>
/// \~english
/// <summary>
/// Structure of user defined range check setting. Contains the valid range value of X, Y, Z.
/// </summary>
struct MPSizectorS_RangeCheckSettingStructType
{
    MP_META
    MP_PROPERTY(float UXmax MEMBER UXmax)
    MP_PROPERTY(float UXmin MEMBER UXmin)
    MP_PROPERTY(float UYmax MEMBER UYmax)
    MP_PROPERTY(float UYmin MEMBER UYmin)
    MP_PROPERTY(float UZmax MEMBER UZmax)
    MP_PROPERTY(float UZmin MEMBER UZmin)
public:
	/// \~chinese
	/// <summary>
	/// X轴最大值。
	/// </summary>
	/// \~english
	/// <summary>
	/// X max value.
	/// </summary>
	float UXmax;

	/// \~chinese
	/// <summary>
	/// X轴最小值。
	/// </summary>
	/// \~english
	/// <summary>
	/// X min value.
	/// </summary>
	float UXmin;

	/// \~chinese
	/// <summary>
	/// Y轴最大值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Y max value.
	/// </summary>
	float UYmax;

	/// \~chinese
	/// <summary>
	/// Y轴最小值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Y min value.
	/// </summary>
	float UYmin;

	/// \~chinese
	/// <summary>
	/// Z轴最大值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Z max value.
	/// </summary>
	float UZmax;

	/// \~chinese
	/// <summary>
	/// Z轴最小值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Z min value.
	/// </summary>
	float UZmin;
    bool operator!=(const MPSizectorS_RangeCheckSettingStructType& other) {
        return (UXmax != other.UXmax) || (UXmin != other.UXmin) ||
                (UYmax != other.UYmax) || (UYmin != other.UYmin) ||
                (UZmax != other.UZmax) || (UZmin != other.UZmin) ;
    }
};

/// \~chinese
/// <summary>
/// 后处理设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of post-process setting.
/// </summary>
struct MPSizectorS_PostProcessSettingsStructType
{

	/// \~chinese
	/// <summary>
	/// 3D数据输出模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// 3D data output mode.
	/// </summary>
	MPSizectorS_DataOutModeType DataOutMode;

	/// \~chinese
	/// <summary>
	/// 用户旋转平移矩阵的使能状态。
	/// </summary>
	/// \~english
	/// <summary>
	/// Enable state of user RT matrix.
	/// </summary>
	bool UserRTMatrixEnableState;

	/// \~chinese
	/// <summary>
	/// 用户旋转平移矩阵。
	/// </summary>
	/// \~english
	/// <summary>
	/// User RT matrix.
	/// </summary>
	MPSizectorS_RTMatrixStructType UserRTMatrix;

	/// \~chinese
	/// <summary>
	/// 定点数映射设置。用于在浮点数和定点数3D格式之间转换。
	/// </summary>
	/// \~english
	/// <summary>
	/// Point scale setting, applied when generating fixed point cloud.
	/// </summary>
	MPSizectorS_PointScaleSettingStructType PointScaleSetting;

	/// \~chinese
	/// <summary>
	/// 范围检查功能的使能状态。
	/// </summary>
	/// \~english
	/// <summary>
	/// Enable state of range check function.
	/// </summary>
	bool RangeCheckEnableState;

	/// \~chinese
	/// <summary>
	/// 范围检查功能的设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Range check setting.
	/// </summary>
	MPSizectorS_RangeCheckSettingStructType RangeCheckSetting;
};

#ifdef _WIN32
#pragma endregion
#endif

////IO Settings Structures

#ifdef _WIN32
#pragma region IO Settings Structures
#endif

/// \~chinese
/// <summary>
/// 输出引脚设置结构体（单个PIN脚的设置）。
/// </summary>
/// \~english
/// <summary>
/// Structure of output pin setting (for one pin).
/// </summary>
struct MPSizectorS_OutputPinSettingStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_OutputPinModeType PinMode MEMBER PinMode)
    MP_PROPERTY(bool IsReversedForSpecialFunction MEMBER IsReversedForSpecialFunction)
public:
	/// \~chinese
	/// <summary>
	/// 输出引脚模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// Output pin mode.
	/// </summary>
	MPSizectorS_OutputPinModeType PinMode;

	/// \~chinese
	/// <summary>
	/// 特殊功能输出信号的极性是否反转。
	/// </summary>
	/// \~english
	/// <summary>
	/// Polarity of special function output signal. true to reverse the polarity.
	/// </summary>
	bool IsReversedForSpecialFunction;
    bool operator!=(const MPSizectorS_OutputPinSettingStructType& other) {
        return (PinMode != other.PinMode) ||
                (IsReversedForSpecialFunction != other.IsReversedForSpecialFunction);
    }
};

/// \~chinese
/// <summary>
/// 硬件触发设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of hardware trigger setting.
/// </summary>
struct MPSizectorS_HWTriggerSettingStructType
{

	/// \~chinese
	/// <summary>
	/// 硬件触发的信号极性是否反转。值为true时上升沿触发，值为false时下降沿触发。
	/// </summary>
	/// \~english
	/// <summary>
	/// Polarity of HW trigger. false for triggered as rising edge. true for trigger as dropping edge.
	/// </summary>
	bool IsReversed;

	/// \~chinese
	/// <summary>
	/// 硬件触发的延迟时间，以100us为单位。
	/// </summary>
	/// \~english
	/// <summary>
	/// Delay for trigger in unit of 100us.
	/// </summary>
	unsigned short DelayIn100us;
};

/// \~chinese
/// <summary>
/// IO设置结构个体
/// </summary>
/// \~english
/// <summary>
/// Structure of IO settings.
/// </summary>
struct MPSizectorS_IOSettingsStructType
{

	/// \~chinese
	/// <summary>
	/// 硬件输出引脚的寄存器值。每个Bit表示一个Pin
	/// </summary>
	/// \~english
	/// <summary>
	/// Value register of output pin. Bitwise represented.
	/// </summary>
	unsigned char EXTIOOutput;

	/// \~chinese
	/// <summary>
	/// 输出引脚0的设置
	/// </summary>
	/// \~english
	/// <summary>
	/// Output pin setting for pin 0.
	/// </summary>
	MPSizectorS_OutputPinSettingStructType EXTIOO0Setting;

	/// \~chinese
	/// <summary>
	/// 输出引脚1的设置
	/// </summary>
	/// \~english
	/// <summary>
	/// Output pin setting for pin 1.
	/// </summary>
	MPSizectorS_OutputPinSettingStructType EXTIOO1Setting;

	/// \~chinese
	/// <summary>
	/// 硬件触发设置
	/// </summary>
	/// \~english
	/// <summary>
	/// Hardware trigger setting.
	/// </summary>
	MPSizectorS_HWTriggerSettingStructType HWTriggerSeting;
};

#ifdef _WIN32
#pragma endregion
#endif

////General Settings Structures

/// \~chinese
/// <summary>
/// 通用设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of general setting.
/// </summary>
struct MPSizectorS_GeneralSettingsStructType
{

	/// \~chinese
	/// <summary>
	/// 自动休眠功能的使能状态。值为true时，设备会在闲置指定时间后自动进入休眠状态，并且在触发信号到来时自动苏醒。
	/// </summary>
	/// \~english
	/// <summary>
	/// Enable state of auto-sleep function. When true, the device will enter sleep mode after a certain idle time, and automatically wake-up when a trigger signal is comming.
	/// </summary>
	bool AutoSleepEnableState;

	/// \~chinese
	/// <summary>
	/// 进入休眠状态的延时，单位为ms。
	/// </summary>
	/// \~english
	/// <summary>
	/// Time period threshold for entering sleep mode, in ms.
	/// </summary>
	unsigned short AutoSleepDelayMS;
};

////Debug Info Structures

#ifdef _WIN32
#pragma region Debug Info Structures
#endif

/// \~chinese
/// <summary>
/// 温度反馈信息结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of temperature feed back information.
/// </summary>
struct MPSizectorS_TemperatureFeedbackStructType
{
    MP_META
    MP_PROPERTY(bool SensorValid MEMBER SensorValid)
    MP_PROPERTY(signed char TempValueC MEMBER TempValueC)
    MP_PROPERTY(MPSizectorS_TemperatureFeedBackStateType State MEMBER State)
public:
	/// \~chinese
	/// <summary>
	/// 温度传感器的有效状态。值为true时传感器有效，值为false时传感器无效。
	/// </summary>
	/// \~english
	/// <summary>
	/// State of the sensor. If the sensor does not exist or can not access, value is false.
	/// </summary>
	bool SensorValid;

	/// \~chinese
	/// <summary>
	/// 温度读数，以摄氏度为单位。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temperature reading in Celsius.
	/// </summary>
	signed char TempValueC;

	/// \~chinese
	/// <summary>
	/// 温度状态判断。指示该传感器的读数是否在范围之内。
	/// </summary>
	/// \~english
	/// <summary>
	/// State judgement. Indicates the temperature is in range or not.
	/// </summary>
	MPSizectorS_TemperatureFeedBackStateType State;
    bool operator!=(const MPSizectorS_TemperatureFeedbackStructType& other) {
        return (SensorValid != other.SensorValid) || (TempValueC != other.TempValueC) ||
                (State != other.State);
    }
};

/// \~chinese
/// <summary>
/// 调试信息结构体，由设备产生并通过head pack发送至PC。该结构体是StatesStructType的简略版本。
/// </summary>
/// \~english
/// <summary>
/// Debug info structure generated by device and sent to PC through head pack. This is a compact version of StatesStructType.
/// </summary>
struct MPSizectorS_HeadDebugInfoStructType
{
	/// \~chinese
	/// <summary>
	/// 设备连接时间，单位为ms。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device connected time in ms.
	/// </summary>
	unsigned int ConnectionTimeMS;

	/// \~chinese
	/// <summary>
	/// 设备拍摄计数，包括2D拍摄与3D拍摄。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device snap counter (include 2D and 3D).
	/// </summary>
	unsigned int SnapCnt;

	/// \~chinese
	/// <summary>
	/// 传输重试总次数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Total transfer retry counter.
	/// </summary>
	unsigned short TotalTransferRetryNum;

	/// \~chinese
	/// <summary>
	/// 当前帧的传输重试次数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Current frame transfer retry counter.
	/// </summary>
	unsigned short CurrentTransferRetryNum;

	/// \~chinese
	/// <summary>
	/// 拍摄重试总计数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Total capture retry number.
	/// </summary>
	unsigned short TotalCaptureRetryNum;

	/// \~chinese
	/// <summary>
	/// 核心温度传感器的反馈信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Core temperature sensor feedback structure.
	/// </summary>
	MPSizectorS_TemperatureFeedbackStructType TempCore;

	/// \~chinese
	/// <summary>
	/// 温度传感器0的反馈信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temprature sensor 0 feedback structure.
	/// </summary>
	MPSizectorS_TemperatureFeedbackStructType Temp0;

	/// \~chinese
	/// <summary>
	/// 温度传感器1的反馈信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temprature sensor 1 feedback structure.
	/// </summary>
	MPSizectorS_TemperatureFeedbackStructType Temp1;

	/// \~chinese
	/// <summary>
	/// 温度传感器2的反馈信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temprature sensor 2 feedback structure.
	/// </summary>
	MPSizectorS_TemperatureFeedbackStructType Temp2;

	/// \~chinese
	/// <summary>
	/// 设备初始化状态寄存器。\n
	/// byte 0: 0x00 表示正在初始化， 0x01 表示初始化完成且未进入睡眠模式。 0x02 表示正在睡眠模式。\n
	/// 其他字节为生产商预留的调试信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Init state register.\n
	/// byte 0: 0x00 for under init. 0x01 for init done and not in sleep mode. 0x02 for in sleep mode.\n
	/// other bytes: reserved for vender diagostics purpose.
	/// </summary>
	unsigned int InitStates;

	/// \~chinese
	/// <summary>
	/// 硬件输入引脚状态。由于head pack被频繁且规律地发送回PC，用户可以通过读取head pack中的该变量来刷新输入引脚状态，而不是直接读取寄存器。
	/// </summary>
	/// \~english
	/// <summary>
	/// Hardware input pin state. As the head pack is sent from device to PC regularly, user can refresh the hardware input pin value by reading it from head pack instead of reading register.
	/// </summary>
	unsigned char EXTIOInput;

	/// \~chinese
	/// <summary>
	/// 当前设备的设置是否有效，0时无效，其他时有效。设置无效时无法触发拍摄。
	/// </summary>
	/// \~english
	/// <summary>
	/// Validation indication for current device settings. 0 : invalid, others : valid. When setting is invalid, capture can't be triggered.
	/// </summary>
	bool SettingValidation;
};

#ifdef _WIN32
#pragma endregion
#endif

////Expert Settings Structures

#ifdef _WIN32
#pragma region Expert Settings Structures
#endif

/// \~chinese
/// <summary>
/// 曝光区域的结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of exposure roi region.
/// </summary>
struct MPSizectorS_ExpROIStructType
{
	/// \~chinese
	/// <summary>
	/// 曝光区域的起点X。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure ROI StartX.
	/// </summary>
	unsigned short ExpROIXCenter;
	/// \~chinese
	/// <summary>
	/// 曝光区域的起点Y。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure ROI StartY.
	/// </summary>
	unsigned short ExpROIYCenter;
	/// \~chinese
	/// <summary>
	/// 曝光区域的宽度。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure ROI Width.
	/// </summary>
	unsigned short ExpROIWidth;
	/// \~chinese
	/// <summary>
	/// 曝光区域的高度。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure ROI Height.
	/// </summary>
	unsigned short ExpROIHeight;
	/// \~chinese
	/// <summary>
	/// 曝光区域的形状。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure ROI Shape.
	/// </summary>
	MPSizectorS_ExpROIShapeType ShapeType;
	/// \~chinese
	/// <summary>
	/// 曝光区域的是否为基准区域。
	/// </summary>
	/// \~english
	/// <summary>
	/// Whether the exposure ROI is the base region
	/// </summary>
	bool IsBase;
	/// \~chinese
	/// <summary>
	/// 曝光区域的极性。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposire ROI polarity
	/// </summary>
	MPSizectorS_ExpROIPolarityType Polarity;
};

/// \~chinese
/// <summary>
/// 抗过曝使能的结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of suppress exposure enable.
/// </summary>
struct MPSizectorS_SuppressExpoEnableStructType
{
	/// \~chinese
	/// <summary>
	/// 曝光抑制参数1。
	/// </summary>
	/// \~english
	/// <summary>
	/// Suppress Exposure Param1
	/// </summary>
	bool SuppressExpo1Enable;

	/// \~chinese
	/// <summary>
	/// 曝光抑制参数2。
	/// </summary>
	/// \~english
	/// <summary>
	/// Suppress Exposure Param2
	/// </summary>
	bool SuppressExpo2Enable;

	/// \~chinese
	/// <summary>
	/// 曝光抑制参数3。
	/// </summary>
	/// \~english
	/// <summary>
	/// Suppress Exposure Param2
	/// </summary>
	bool SuppressExpo3Enable;
};

/// \~chinese
/// <summary>
/// 翻转使能的结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of flip enable.
/// </summary>
struct MPSizectorS_FlipEnableStructType
{
	/// \~chinese
	/// <summary>
	/// 开启X翻转。
	/// </summary>
	/// \~english
	/// <summary>
	/// Enable Flip X
	/// </summary>
	bool FlipXEnable;

	/// \~chinese
	/// <summary>
	/// 开启Y翻转。
	/// </summary>
	/// \~english
	/// <summary>
	/// Enable Flip Y
	/// </summary>
	bool FlipYEnable;
};

/// \~chinese
/// <summary>
/// 多头高度监控位置的结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of multi head monitor position.
/// </summary>
struct MPSizectorS_MonitorPositionStructType
{
	/// \~chinese
	/// <summary>
	/// 监视位置X。
	/// </summary>
	/// \~english
	/// <summary>
	/// Monitor Position X.
	/// </summary>
	unsigned short MonitorPositionX;
	/// \~chinese
	/// <summary>
	/// 监视位置Y。
	/// </summary>
	/// \~english
	/// <summary>
	/// Monitor Position Y.
	/// </summary>
	unsigned short MonitorPositionY;
};

/// \~chinese
/// <summary>
/// 多头监控Z值的结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of multi head monitor z value.
/// </summary>
struct MPSizectorS_MonitorZStructType
{
	/// \~chinese
	/// <summary>
	/// 监视高度0。
	/// </summary>
	/// \~english
	/// <summary>
	/// Monitor Z0.
	/// </summary>
	float Z0;

	/// \~chinese
	/// <summary>
	/// 监视高度1。
	/// </summary>
	/// \~english
	/// <summary>
	/// Monitor Z1.
	/// </summary>
	float Z1;

	/// \~chinese
	/// <summary>
	/// 监视高度2。
	/// </summary>
	/// \~english
	/// <summary>
	/// Monitor Z2.
	/// </summary>
	float Z2;

	/// \~chinese
	/// <summary>
	/// 监视高度3。
	/// </summary>
	/// \~english
	/// <summary>
	/// Monitor Z3.
	/// </summary>
	float Z3;
};

/// \~chinese
/// <summary>
/// 专业设置的结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of expert settings.
/// </summary>
struct MPSizectorS_ExpertSettingsStructType
{
	/// \~chinese
	/// <summary>
	/// 曝光区域数量。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure ROI Num.
	/// </summary>
	unsigned char ExpROINum;

	/// \~chinese
	/// <summary>
	/// 曝光区域。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure ROI Regions.
	/// </summary>
	MPSizectorS_ExpROIStructType ExpROI[4];

	/// \~chinese
	/// <summary>
	/// 保留。
	/// </summary>
	/// \~english
	/// <summary>
	/// Reserved.
	/// </summary>
	unsigned char Reserved;

	/// \~chinese
	/// <summary>
	/// 曝光抑制参数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Suppress Exposure Params.
	/// </summary>
	MPSizectorS_SuppressExpoEnableStructType SuppressExpoEnable;

	/// \~chinese
	/// <summary>
	/// 翻转参数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Flip Params.
	/// </summary>
	MPSizectorS_FlipEnableStructType FlipEnableStructType;

	/// \~chinese
	/// <summary>
	/// 抗频闪模式。
	/// </summary>
	/// \~english
	/// <summary>
	/// Anti-Lamp Flicker Mode.
	/// </summary>
	MPSizectorS_AntiLampFlickerModeType AntiLampFlickerMode;

	/// \~chinese
	/// <summary>
	/// 监视位置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Monitor Positions.
	/// </summary>
	MPSizectorS_MonitorPositionStructType MonitorPosition[4];

	/// \~chinese
	/// <summary>
	/// 监视高度。
	/// </summary>
	/// \~english
	/// <summary>
	/// Monitor Z.
	/// </summary>
	MPSizectorS_MonitorZStructType MonitorZArr[4];
};

/// \~chinese
/// <summary>
/// 自动HDR高级设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of auto hdr advance settings.
/// </summary>
struct MPSizectorS_AutoHDRAdvanceSettingsStructType
{
	/// \~chinese
	/// <summary>
	/// 是否启用自动HDR高级设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auto hdr advance settings enable.
	/// </summary>
	bool AutoHDRAdvanceSettingsEnable;

	/// \~chinese
	/// <summary>
	/// 是否启用差分预测图。
	/// </summary>
	/// \~english
	/// <summary>
	/// Diff prejudge pattern enable.
	/// </summary>
	bool DiffPrejudgePatternEnable;

	/// \~chinese
	/// <summary>
	/// 预测图增益。
	/// </summary>
	/// \~english
	/// <summary>
	/// Prejudge pattern gain.
	/// </summary>
	unsigned char PrejudgePatternGain;
};

/// \~chinese
/// <summary>
/// 曝光系数设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Exposure intensity coef settings.
/// </summary>
struct MPSizectorS_ExpICoefSettingsStructType
{
	/// \~chinese
	/// <summary>
	/// 曝光系数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure intensity coef.
	/// </summary>
	float ExpICoef;

	/// \~chinese
	/// <summary>
	/// 最大曝光系数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Max exposure intensity coef.
	/// </summary>
	float ExpICoefMax;
};

/// \~chinese
/// <summary>
/// 标定参数结构体,将工作坐标转换到相机和投影坐标系,坐标系的单位是毫米。
/// </summary>
/// \~english
/// <summary>
/// Structure of calib param, convert working coordinates to camera and projection coordinate systems(coordinate system is in millimeters).
/// </summary>
struct MPSizectorS_CalibParamStructType
{
    MP_META
    MP_PROPERTY(unsigned int CalibDate MEMBER CalibDate)
    MP_PROPERTY(float CF1 MEMBER CF1)
    MP_PROPERTY(float CF2 MEMBER CF2)
    MP_PROPERTY(float CC1 MEMBER CC1)
    MP_PROPERTY(float CC2 MEMBER CC2)
    MP_PROPERTY(float CSx MEMBER CSx)
    MP_PROPERTY(float CSy MEMBER CSy)
    MP_PROPERTY(float CKappa MEMBER CKappa)
    MP_PROPERTY(float CR00 MEMBER CR00)
    MP_PROPERTY(float CR01 MEMBER CR01)
    MP_PROPERTY(float CR02 MEMBER CR02)
    MP_PROPERTY(float CR10 MEMBER CR10)
    MP_PROPERTY(float CR11 MEMBER CR11)
    MP_PROPERTY(float CR12 MEMBER CR12)
    MP_PROPERTY(float CR20 MEMBER CR20)
    MP_PROPERTY(float CR21 MEMBER CR21)
    MP_PROPERTY(float CR22 MEMBER CR22)
    MP_PROPERTY(float CT0 MEMBER CT0)
    MP_PROPERTY(float CT1 MEMBER CT1)
    MP_PROPERTY(float CT2 MEMBER CT2)
    MP_PROPERTY(std::vector<float> PF1 READ PF1Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PF2 READ PF2Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PC1 READ PC1Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PC2 READ PC2Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PSx READ PSxVector CONSTANT)
    MP_PROPERTY(std::vector<float> PSy READ PSyVector CONSTANT)
    MP_PROPERTY(std::vector<float> PKappa READ PKappaVector CONSTANT)
    MP_PROPERTY(std::vector<float> PR00 READ PR00Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PR01 READ PR01Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PR02 READ PR02Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PR10 READ PR10Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PR11 READ PR11Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PR12 READ PR12Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PR20 READ PR20Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PR21 READ PR21Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PR22 READ PR22Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PT0 READ PT0Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PT1 READ PT1Vector CONSTANT)
    MP_PROPERTY(std::vector<float> PT2 READ PT2Vector CONSTANT)
public:
	/// \~chinese
    /// <summary>
    /// 标定日期。
    /// </summary>
    /// \~english
    /// <summary>
    /// Calibration date
    /// </summary>
	unsigned int CalibDate;

	/// \~chinese
    /// <summary>
    /// 相机侧焦距除以Sx,单位毫米。
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera principal distance.
    /// </summary>
	float CF1;

	/// \~chinese
    /// <summary>
    /// 相机侧焦距除以Sy,单位毫米。
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera principal distance.
    /// </summary>
	float CF2;

	/// \~chinese
    /// <summary>
    /// 相机侧图像中主点的X坐标。
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera column coordinate of the principal point in the image.
    /// </summary>
	float CC1;

	/// \~chinese
    /// <summary>
    /// 相机侧图像中主点的Y坐标。
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera row coordinate of the principal point in the image.
    /// </summary>
	float CC2;

	/// \~chinese
    /// <summary>
    /// 相机侧传感器上两个相邻单元之间的水平距离。
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera horizontal distance between two neighboring cells on the sensor.
    /// </summary>
	float CSx;

	/// \~chinese
    /// <summary>
    /// 相机侧传感器上两个相邻单元之间的垂直距离。
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera vertical distance between two neighboring cells on the sensor.
    /// </summary>
	float CSy;

	/// \~chinese
    /// <summary>
    /// 相机侧畸变系数，用于模拟径向镜头的畸变。
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera distortion coefficient to model the radial lens distortions.
    /// </summary>
	float CKappa;

	/// \~chinese
    /// <summary>
    /// 相机侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera rotation matrix param.
    /// </summary>
	float CR00;

	/// \~chinese
    /// <summary>
    /// 相机侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera rotation matrix param.
    /// </summary>
	float CR01;

	/// \~chinese
    /// <summary>
    /// 相机侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera rotation matrix param.
    /// </summary>
	float CR02;

	/// \~chinese
    /// <summary>
    /// 相机侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera rotation matrix param.
    /// </summary>
	float CR10;

	/// \~chinese
    /// <summary>
    /// 相机侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera rotation matrix param.
    /// </summary>
	float CR11;

	/// \~chinese
    /// <summary>
    /// 相机侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera rotation matrix param.
    /// </summary>
	float CR12;

	/// \~chinese
    /// <summary>
    /// 相机侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera rotation matrix param.
    /// </summary>
	float CR20;

	/// \~chinese
    /// <summary>
    /// 相机侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera rotation matrix param.
    /// </summary>
	float CR21;

	/// \~chinese
    /// <summary>
    /// 相机侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera rotation matrix param.
    /// </summary>
	float CR22;

	/// \~chinese
    /// <summary>
    /// 相机侧X方向偏移量
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera x-direction offset vector.
    /// </summary>
	float CT0;

	/// \~chinese
    /// <summary>
    /// 相机侧Y方向偏移量
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera y-direction offset vector
    /// </summary>
	float CT1;

	/// \~chinese
    /// <summary>
    /// 相机侧Z方向偏移量
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera z-direction offset vector
    /// </summary>
	float CT2;

	/// \~chinese
    /// <summary>
    /// 投影侧焦距除以Sx,单位毫米。
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera principal distance.
    /// </summary>
	float PF1[4];

	/// \~chinese
    /// <summary>
    /// 投影侧焦距除以Sy,单位毫米。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection principal distance.
    /// </summary>
	float PF2[4];

	/// \~chinese
    /// <summary>
    /// 投影侧图像中主点的X坐标。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection column coordinate of the principal point in the image.
    /// </summary>
	float PC1[4];

	/// \~chinese
    /// <summary>
    /// 投影侧图像中主点的Y坐标。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection row coordinate of the principal point in the image.
    /// </summary>
	float PC2[4];

	/// \~chinese
    /// <summary>
    /// 投影侧传感器上两个相邻单元之间的水平距离。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection horizontal distance between two neighboring cells on the sensor.
    /// </summary>
	float PSx[4];

	/// \~chinese
    /// <summary>
    /// 投影侧传感器上两个相邻单元之间的垂直距离。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection vertical distance between two neighboring cells on the sensor.
    /// </summary>
	float PSy[4];

	/// \~chinese
    /// <summary>
    /// 投影侧畸变系数，用于模拟径向镜头的畸变。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection distortion coefficient to model the radial lens distortions.
    /// </summary>
	float PKappa[4];

	/// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
	float PR00[4];

	/// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
	float PR01[4];

	/// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
	float PR02[4];

	/// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
	float PR10[4];

	/// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
	float PR11[4];

	/// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
	float PR12[4];

	/// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
	float PR20[4];

	/// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
	float PR21[4];

	/// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
	float PR22[4];

	/// \~chinese
    /// <summary>
    /// 投影侧X方向偏移量
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection x-direction offset vector.
    /// </summary>
	float PT0[4];

	/// \~chinese
    /// <summary>
    /// 投影侧Y方向偏移量
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection y-direction offset vector
    /// </summary>
	float PT1[4];

	/// \~chinese
    /// <summary>
    /// 投影侧Z方向偏移量
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection z-direction offset vector
    /// </summary>
	float PT2[4];

    std::vector<float> PF1Vector() {
        return std::vector<float>(PF1, PF1 + 4);
    }
    std::vector<float> PF2Vector() {
        return std::vector<float>(PF2, PF2 + 4);
    }
    std::vector<float> PC1Vector() {
        return std::vector<float>(PC1, PC1 + 4);
    }
    std::vector<float> PC2Vector() {
        return std::vector<float>(PC2, PC2 + 4);
    }
    std::vector<float> PSxVector() {
        return std::vector<float>(PSx, PSx + 4);
    }
    std::vector<float> PSyVector() {
        return std::vector<float>(PSy, PSy + 4);
    }
    std::vector<float> PKappaVector() {
        return std::vector<float>(PKappa, PKappa + 4);
    }
    std::vector<float> PR00Vector() {
        return std::vector<float>(PR00, PR00 + 4);
    }
    std::vector<float> PR01Vector() {
        return std::vector<float>(PR01, PR01 + 4);
    }
    std::vector<float> PR02Vector() {
        return std::vector<float>(PR02, PR02 + 4);
    }
    std::vector<float> PR10Vector() {
        return std::vector<float>(PR10, PR10 + 4);
    }
    std::vector<float> PR11Vector() {
        return std::vector<float>(PR11, PR11 + 4);
    }
    std::vector<float> PR12Vector() {
        return std::vector<float>(PR12, PR12 + 4);
    }
    std::vector<float> PR20Vector() {
        return std::vector<float>(PR20, PR20 + 4);
    }
    std::vector<float> PR21Vector() {
        return std::vector<float>(PR21, PR21 + 4);
    }
    std::vector<float> PR22Vector() {
        return std::vector<float>(PR22, PR22 + 4);
    }
    std::vector<float> PT0Vector() {
        return std::vector<float>(PT0, PT0 + 4);
    }
    std::vector<float> PT1Vector() {
        return std::vector<float>(PT1, PT1 + 4);
    }
    std::vector<float> PT2Vector() {
        return std::vector<float>(PT2, PT2 + 4);
    }
    bool operator!=(const MPSizectorS_CalibParamStructType& other) {
        return (CalibDate != other.CalibDate || CF1 != other.CF1 || CF2 != other.CF2 ||
            CC1 != other.CC1 || CC2 != other.CC2 || CSx != other.CSx ||
            CSy != other.CSy || CKappa != other.CKappa ||
            CR00 != other.CR00 || CR01 != other.CR01 || CR02 != other.CR02 ||
            CR10 != other.CR10 || CR11 != other.CR11 || CR12 != other.CR12 ||
            CR20 != other.CR20 || CR21 != other.CR21 || CR22 != other.CR22 ||
            CT0 != other.CT0 || CT1 != other.CT1 || CT2 != other.CT2 ||
            memcmp(PF1,other.PF1,sizeof(PF1)) != 0 ||
            memcmp(PF2,other.PF2,sizeof(PF2)) != 0 ||
            memcmp(PC1,other.PC1,sizeof(PC1)) != 0 ||
            memcmp(PC2,other.PC2,sizeof(PC2)) != 0 ||
            memcmp(PSx,other.PSx,sizeof(PSx)) != 0 ||
            memcmp(PSy,other.PSy,sizeof(PSy)) != 0 ||
            memcmp(PKappa,other.PKappa,sizeof(PKappa)) != 0 ||
            memcmp(PR00,other.PR00,sizeof(PR00)) != 0 ||
            memcmp(PR01,other.PR01,sizeof(PR01)) != 0 ||
            memcmp(PR02,other.PR02,sizeof(PR02)) != 0 ||
            memcmp(PR10,other.PR10,sizeof(PR10)) != 0 ||
            memcmp(PR11,other.PR11,sizeof(PR11)) != 0 ||
            memcmp(PR12,other.PR12,sizeof(PR12)) != 0 ||
            memcmp(PR20,other.PR20,sizeof(PR20)) != 0 ||
            memcmp(PR21,other.PR21,sizeof(PR21)) != 0 ||
            memcmp(PR22,other.PR22,sizeof(PR22)) != 0 ||
            memcmp(PT0,other.PT0,sizeof(PT0)) != 0 ||
            memcmp(PT1,other.PT1,sizeof(PT1)) != 0 ||
            memcmp(PT2,other.PT2,sizeof(PT2)) != 0 );
    }
};

/// \~chinese
/// <summary>
/// 软件预处理预设参数列表结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of software preprocess preset param list.
/// </summary>
struct SoftwarePreprocessPresetParamListStructType
{
	struct PreprocessPresetRemoveBurrsStructType
	{
		unsigned char ParamWinSize;

		unsigned char ParamWinSize2;

		unsigned char ParamSlopeLevel;

		unsigned char ParamNeighborCloseLevel;

		unsigned char ParamNeighborNumLevel;

		unsigned char ParamEdgeSuppressLevel;

		unsigned char Reserved[2];
	};

	struct PreprocessPresetMendStructType
	{
		unsigned char ParamWinSize;
		unsigned char ParamWinSize2;
		unsigned char Method;
		unsigned char Reserved;
	};

	struct PreprocessPresetFiltrateStructType
	{
		unsigned char ParamWinSize;
		unsigned char ParamNeighborCloseLevel;
		unsigned char ParamNeighborNumLevel;
		bool filtrateMendPointOnly;
	};

	struct PreprocessPresetMedianFilterStructType
	{
		unsigned char FilterWinSize;
		unsigned char Reserved[3];
	};

	struct PreprocessPresetStructType
	{
		PreprocessPresetRemoveBurrsStructType RemoveBurrsPreset;
		PreprocessPresetMendStructType MendPreset;
		PreprocessPresetFiltrateStructType FiltratePreset;
		PreprocessPresetMedianFilterStructType MedianFilterPreset;
	};

	unsigned short Version[4];

	float MinZ;

	float MaxZ;

	float ZPrecision;

	PreprocessPresetStructType PresetParam[3];
};

struct HardwarePreprocessPresetParamListStructType
{
	struct PrProcess_PresetStructType
	{
		unsigned char PreProcessLoopNum;
		unsigned char PreProcessThreshold;
	};

	struct BurrFilter_PresetStructType
	{
		unsigned char BurrFilterThreshold0;
		unsigned char BurrFilterThreshold1;
	};

	struct ValidPointThreshold_PresetStructType
	{
		unsigned char ValidPointThreshold0;
		unsigned char ValidPointThreshold1;
	};

	struct HardwarePreprocessPresetParamStructType
	{
		PrProcess_PresetStructType PreProcess_PresetParam;
		BurrFilter_PresetStructType BurrFilter_PresetParam;
		ValidPointThreshold_PresetStructType ValidPointThreshold_PresetParam;
	};

	HardwarePreprocessPresetParamStructType HardwarePreprocessParams[3];
};

/// \~chinese
/// <summary>
/// 软件预处理列表结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of software preprocess list.
/// </summary>
struct DLL_EXPORT SoftwarePreprocessListRegisters
{
	unsigned char Number;

	bool Enable;

	unsigned char Reserved[2];

	struct PreprocessStructType
	{
		unsigned char Size;

		unsigned char Address;
			
		unsigned char VersionAndMode;

		unsigned char Type;
	};

	PreprocessStructType Preprocess[15];

	unsigned int Parameters[32];

	bool appendSoftwarePreprocessToSettingStruct_RemoveBurrs(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamWinSize2 = 2,
    unsigned char ParamSlopeLevel = 50, unsigned char ParamNeighborCloseLevel = 50, unsigned char ParamNeighborNumLevel = 50, unsigned char ParamEdgeSuppressLevel = 50);

    bool appendSoftwarePreprocessToSettingStruct_Mend(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamWinSize2 = 3, unsigned char Method = 1);

    bool appendSoftwarePreprocessToSettingStruct_Filtrate(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize, unsigned char ParamNeighborCloseLevel,
        unsigned char ParamNeighborNumLevel, bool filtrateMendPointOnly);

    bool appendSoftwarePreprocessToSettingStruct_MedianFilter(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char FilterWinSize);

    bool getSoftwarePreprocessFromSettingStruct_RemoveBurrsAt(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char* ParamWinSize, unsigned char* ParamWinSize2,
        unsigned char* ParamSlopeLevel, unsigned char* ParamNeighborCloseLevel, unsigned char* ParamNeighborNumLevel, unsigned char* ParamEdgeSuppressLevel);

    bool getSoftwarePreprocessFromSettingStruct_MendAt(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char* ParamWinSize, unsigned char* ParamWinSize2, unsigned char* Method);
    bool getSoftwarePreprocessFromSettingStruct_FiltrateAt(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char* ParamWinSize, unsigned char* ParamNeighborCloseLevel,
        unsigned char* ParamNeighborNumLevel, bool* filtrateMendPointOnly);

    bool getSoftwarePreprocessFromSettingStruct_MedianFilterAt(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char* FilterWinSize);

	bool SetSoftwarePreprocessToSettingStruct_RemoveBurrsAt(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize, unsigned char ParamWinSize2,
		unsigned char ParamSlopeLevel, unsigned char ParamNeighborCloseLevel, unsigned char ParamNeighborNumLevel, unsigned char ParamEdgeSuppressLevel);

	bool SetSoftwarePreprocessToSettingStruct_MendAt(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize, unsigned char ParamWinSize2, unsigned char Method);

	bool SetSoftwarePreprocessToSettingStruct_FiltrateAt(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char ParamWinSize, unsigned char ParamNeighborCloseLevel,
		unsigned char ParamNeighborNumLevel, bool filtrateMendPointOnly);

	bool SetSoftwarePreprocessToSettingStruct_MedianFilterAt(SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char FilterWinSize);

    bool getNewSoftwarePreprocessAddressFromSettingStruct(unsigned int* PreprocessAddress, unsigned int* ParametersAddresss);

    bool softwarePreprocessSettingStructDeleteAt(unsigned int Index);

    MPSizectorS_SoftwarePreprocessType getSoftwarePreprocessTypeFromSettingStructAt(unsigned int Index);

    bool getSoftwarePreprocessModeFromSettingStructAt(unsigned int Index, MPSizectorS_SoftwarePreprocessModeType* Mode);

    int getSoftwarePreprocessModeIndexFromSettingStruct(MPSizectorS_SoftwarePreprocessModeType Mode);

    bool softwarePreprocessSettingStructMove(unsigned int FromIndex, unsigned int ToIndex);
};

/// \~chinese
/// <summary>
/// 硬件预处理模式列表结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of hardware preprocess mode list.
/// </summary>
struct HardwarePreprocessModeListStructType
{
	MPSizectorS_HardwarePreprocessModeType PreProcess_PresetMode;
	MPSizectorS_HardwarePreprocessModeType BurrFilter_PresetMode;
	MPSizectorS_HardwarePreprocessModeType ValidPointThreshold_PresetMode;
};

/// \~chinese
/// <summary>
/// 线性温漂补偿参数结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of linear temperature drift compensation.
/// </summary>
struct MPSizectorS_LinearTemperatureDriftCompensationStructType 
{
	bool Enable;
	float K;
};

/// \~chinese
/// <summary>
/// 补偿结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of compensation.
/// </summary>
struct MPSizectorS_CompensationStructType 
{
	MPSizectorS_LinearTemperatureDriftCompensationStructType LinearTemperatureDriftCompensationParam;
};

/// \~chinese
/// <summary>
/// 极线校正参数结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of epipolar rectification.
/// </summary>
struct MPSizectorS_EpipolarRectificationParamStructType
{
	unsigned char Enable;
    unsigned char Valid;
	unsigned char Reserved1;
	unsigned char Reserved2;
	//校正相机需要做的旋转变换
	float CR00;
	float CR01; 
	float CR02; 
	float CR10; 
	float CR11; 
	float CR12; 
	float CR20; 
	float CR21; 
	float CR22; 
	//新相机xy方向焦距(像素单位)，相机图像主点xy坐标
	float CF1; 
	float CF2; 
	float CC1;
	float CC2;
};

/// \~chinese
/// <summary>
/// 亮度统一参数结构体。
/// </summary>
/// \~english
/// <summary>
/// Bright unify params struct type.
/// </summary>
struct MPSizectorS_BrightUnifyParamStructType
{
	unsigned char BrightUnifyEnable;

	float BrightUnifyParam[36];
};

/// \~chinese
/// <summary>
/// 部分工厂设置结构体。
/// </summary>
/// \~english
/// <summary>
/// Partial factory settings struct type.
/// </summary>
struct MPSizectorS_PartialFactorySettingsStructType
{
	unsigned int MultiHeadConfig;
	float ExpICoef;
	float ExpICoefMax;
	float LED0Coef;
    float LED1Coef;
    float LED2Coef;
    float LED3Coef;
	unsigned int LEDCoefEN;
    float PreJudgeExpI_0;
    float PreJudgeExpI_1;
    float PreJudgeExpI_2;
	unsigned char PreJudge_AmpTH;
	unsigned char PreJudge_AmpRatioTH;
    float PreJudge_IdealGray;
    unsigned char PreJudge_RSideWidth_Standard;
    unsigned char PreJudge_RSideWidth_Precise;
    unsigned char PreJudge_RSideWidth_SuperPrecise;
    unsigned char PreJudge_LSideWidth_Standard;
    unsigned char PreJudge_LSideWidth_Precise;
    unsigned char PreJudge_LSideWidth_SuperPrecise;
	//是否启用RGB转W
	unsigned char BtoG_Enable;
	float BtoG_Recon_Weight_R;
    float BtoG_Recon_Weight_G;
    float BtoG_Recon_Weight_B;

    //是否启用W转RGB
    unsigned char BtoC_Enable;
	float BtoC_2D_Weight_R;
    float BtoC_2D_Weight_G;
    float BtoC_2D_Weight_B;

	unsigned char SensorType;
	unsigned char ProjectorType;
    unsigned char LEDPWM;

	unsigned char Reserve[96];
};

#ifdef _WIN32
#pragma endregion
#endif

#ifdef _WIN32
#pragma endregion
#endif

////Settings Structure Type

/// \~chinese
/// <summary>
/// 所有设置的结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of all the settings.
/// </summary>
struct MPSizectorS_SettingsStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_BasicSettingsStructType BasicSettings MEMBER BasicSettings)
    MP_PROPERTY(MPSizectorS_ExposureSettingsStructType ExposureSettings MEMBER ExposureSettings)
public:
	/// \~chinese
	/// <summary>
	/// 基础设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Basic settings.
	/// </summary>
	MPSizectorS_BasicSettingsStructType BasicSettings;

	/// \~chinese
	/// <summary>
	/// 曝光设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure settings.
	/// </summary>
	MPSizectorS_ExposureSettingsStructType ExposureSettings;

	/// \~chinese
	/// <summary>
	/// 外部光源的曝光设置。
	/// </summary>
	/// \~english
	/// <summary>
	///Exposure settings for external light.
	/// </summary>
	MPSizectorS_ExternalExposureSettingsStructType ExternalExposureSettings;

	/// \~chinese
	/// <summary>
	/// 重构设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Reconstruction settings.
	/// </summary>
	MPSizectorS_ReconstructionSettingsStructType ReconstructionSettings;

	/// \~chinese
	/// <summary>
	/// 多头重构设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Reconstruction settings for multiple projecting.
	/// </summary>
	MPSizectorS_MultiHeadSettingsStructType MultiHeadSettings;

	/// \~chinese
	/// <summary>
	/// 后处理设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Post-process settings.
	/// </summary>
	MPSizectorS_PostProcessSettingsStructType PostProcessSettings;

	/// \~chinese
	/// <summary>
	/// IO设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// IO settings.
	/// </summary>
	MPSizectorS_IOSettingsStructType IOSettings;

	/// \~chinese
	/// <summary>
	/// 通用设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// General settings.
	/// </summary>
	MPSizectorS_GeneralSettingsStructType GeneralSettings;

	/// \~chinese
	/// <summary>
	/// 畸变矫正使能状态。
	/// </summary>
	/// \~english
	/// <summary>
	/// Correct distortion enable state.
	/// </summary>
    bool CorrectDistortionEnable;

	/// \~chinese
	/// <summary>
	/// 专业设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Expert settings.
	/// </summary>
	MPSizectorS_ExpertSettingsStructType ExpertSettings;

	/// \~chinese
	/// <summary>
	/// 自动HDR高级设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auto hdr advance settings.
	/// </summary>
	MPSizectorS_AutoHDRAdvanceSettingsStructType AutoHDRAdvanceSettings;
	
	/// \~chinese
	/// <summary>
	/// 软件预处理列表。
	/// </summary>
	/// \~english
	/// <summary>
	/// Software preprocess list.
	/// </summary>
	SoftwarePreprocessListRegisters SoftwarePreprocessList;

	/// \~chinese
	/// <summary>
	/// 硬件预处理模式列表。
	/// </summary>
	/// \~english
	/// <summary>
	/// Hardware preprocess mode list.
	/// </summary>
	HardwarePreprocessModeListStructType  HardwarePreprocessModeList;

	/// \~chinese
	/// <summary>
	/// 软件预处理预设参数列表。
	/// </summary>
	/// \~english
	/// <summary>
	/// Software preprocess preset param list.
	/// </summary>
	SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList;

	/// \~chinese
	/// <summary>
	/// 补偿参数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Compensation params.
	/// </summary>
	MPSizectorS_CompensationStructType CompensationParams;

	/// \~chinese
    /// <summary>
    /// SDK版本。
    /// </summary>
    /// \~english
    /// <summary>
    /// SDK version.
    /// </summary>
	float SDKVersion;

	/// \~chinese
    /// <summary>
    /// 设置文件版本。
    /// </summary>
    /// \~english
    /// <summary>
    /// Setting file version.
    /// </summary>
	float SettingVersion;
};

////HeadPack Structure Type

/// \~chinese
/// <summary>
/// head pack结构体。它被频繁且规律地发送回PC，并且被包含在每一个数据帧之中。
/// </summary>
/// \~english
/// <summary>
/// Structure of head pack. It is regularly sent from device to PC, and also included in every data frame.
/// </summary>
struct MPSizectorS_HeadPackStructType
{
	/// \~chinese
	/// <summary>
	/// 设备信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device Info
	/// </summary>
	MPSizectorS_DeviceInfoStructType DeviceInfo;

	/// \~chinese
	/// <summary>
	/// 数据信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Data Info
	/// </summary>
	MPSizectorS_HeadPackDataInfoStructType DataInfo;

	/// \~chinese
	/// <summary>
	/// 基础设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Basic Settings
	/// </summary>
	MPSizectorS_BasicSettingsStructType BasicSettings;

	/// \~chinese
	/// <summary>
	/// 曝光设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure Settings
	/// </summary>
	MPSizectorS_ExposureSettingsStructType ExposureSettings;

	/// \~chinese
	/// <summary>
	/// 外部光源的曝光设置。
	/// </summary>
	/// \~english
	/// <summary>
	///Exposure settings for external light.
	/// </summary>
	MPSizectorS_ExternalExposureSettingsStructType ExternalExposureSettings;

	/// \~chinese
	/// <summary>
	/// 自动HDR结果。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auto HDR Result
	/// </summary>
	MPSizectorS_AutoHDRResultStructType AutoHDRResult;

	/// \~chinese
	/// <summary>
	/// 重构设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Recon Settings
	/// </summary>
	MPSizectorS_ReconstructionSettingsStructType ReconstructionSettings;

	/// \~chinese
	/// <summary>
	/// 多头重构设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Reconstruction settings for multiple projecting.
	/// </summary>
	MPSizectorS_MultiHeadSettingsStructType MultiHeadSettings;

	/// \~chinese
	/// <summary>
	/// 后处理设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Post Process Settings
	/// </summary>
	MPSizectorS_PostProcessSettingsStructType PostProcessSettings;

	/// \~chinese
	/// <summary>
	/// 通用设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// General Settings
	/// </summary>
	MPSizectorS_GeneralSettingsStructType GeneralSetting;

	/// \~chinese
	/// <summary>
	/// 调试信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Debug Info
	/// </summary>
	MPSizectorS_HeadDebugInfoStructType DebugInfo;

	/// \~chinese
	/// <summary>
	/// 专业设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Expert Settings
	/// </summary>
	MPSizectorS_ExpertSettingsStructType ExpertSettings;

	/// \~chinese
	/// <summary>
	/// IO设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// IO settings.
	/// </summary>
	MPSizectorS_IOSettingsStructType IOSettings;

	/// \~chinese
	/// <summary>
	/// 自动HDR高级设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auto hdr advance settings.
	/// </summary>
	MPSizectorS_AutoHDRAdvanceSettingsStructType AutoHDRAdvanceSettings;

	/// \~chinese
	/// <summary>
	/// 曝光系数设置结构体。
	/// </summary>
	/// \~english
	/// <summary>
	/// Exposure intensity coef settings.
	/// </summary>
	MPSizectorS_ExpICoefSettingsStructType ExpICoefSettings;

	/// \~chinese
	/// <summary>
	/// 畸变矫正使能状态。
	/// </summary>
	/// \~english
	/// <summary>
	/// Correct distortion enable state.
	/// </summary>
    bool CorrectDistortionEnable;

	// \~chinese
    /// <summary>
    /// 用户投影仪功率使能状态。
    /// </summary>
    /// \~english
    /// <summary>
    /// Correct distortion enable state.
    /// </summary>
	bool LEDPWM_User_En;

	/// \~chinese
    /// <summary>
    /// 用户投影仪功率。
    /// </summary>
    /// \~english
    /// <summary>
    /// LEDPWM of user.
    /// </summary>
	unsigned char LEDPWM_User;

	/// \~chinese
    /// <summary>
    /// 标定参数坐标系模式。
    /// </summary>
    /// \~english
    /// <summary>
    /// Calib param coordinate mode.
    /// </summary>
	unsigned char CalibParamCoordinateMode;

	unsigned char Reserved1[56];

	/// \~chinese
	/// <summary>
	/// 帧信息版本。
	/// </summary>
	/// \~english
	/// <summary>
	/// HeadPack struct version.
	/// </summary>
	float SettingsVersion;

	/// \~chinese
	/// <summary>
	/// 标定参数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Calib param.
	/// </summary>
	MPSizectorS_CalibParamStructType CalibParam;

	/// \~chinese
	/// <summary>
	/// 软件预处理列表。
	/// </summary>
	/// \~english
	/// <summary>
	/// Software preprocess list.
	/// </summary>
	SoftwarePreprocessListRegisters SoftwarePreprocessList;

	/// \~chinese
	/// <summary>
	/// 硬件预处理模式列表。
	/// </summary>
	/// \~english
	/// <summary>
	/// Hardware preprocess mode list.
	/// </summary>
	HardwarePreprocessModeListStructType  HardwarePreprocessModeList;

	/// \~chinese
	/// <summary>
	/// 软件预处理预设参数列表。
	/// </summary>
	/// \~english
	/// <summary>
	/// Software preprocess preset param list.
	/// </summary>
	SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList;

	/// \~chinese
	/// <summary>
	/// 补偿参数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temperature compensation params.
	/// </summary>
	MPSizectorS_CompensationStructType CompensationParams;

	/// \~chinese
    /// <summary>
    /// 极线校正参数结构体。
    /// </summary>
    /// \~english
    /// <summary>
    /// Structure of epipolar rectification.
    /// </summary>
	MPSizectorS_EpipolarRectificationParamStructType EpipolarRectificationParam;

	/// \~chinese
    /// <summary>
    /// 亮度统一参数。
    /// </summary>
    /// \~english
    /// <summary>
    /// Bright unify params.
    /// </summary>
	MPSizectorS_BrightUnifyParamStructType BrightUnifyParams;
				
	unsigned char Reserved2[204];

	/// \~chinese
	/// <summary>
	/// head pack结构体长度有效性。
	/// </summary>
	/// \~english
	/// <summary>
	/// Validity of the length of the head pack structure.
	/// </summary>
	unsigned int FrameInfoLengthValid;

	/// \~chinese
	/// <summary>
	/// head pack结构体长度。
	/// </summary>
	/// \~english
	/// <summary>
	/// Length of the head pack structure.
	/// </summary>
	unsigned int FrameInfoLength;

	/// \~chinese
	/// <summary>
	/// 部分工厂设置。
	/// </summary>
	/// \~english
	/// <summary>
	/// Partial factory settings.
	/// </summary>
	MPSizectorS_PartialFactorySettingsStructType PartialFactorySettings;
};

////States Structure Type

/// \~chinese
/// <summary>
/// 所有设备状态信息的结构体
/// </summary>
/// \~english
/// <summary>
/// Structure of full device state information.
/// </summary>
struct MPSizectorS_StatesStructType
{

	/// \~chinese
	/// <summary>
	/// 输入引脚寄存器值，每一个bit表示一个引脚。
	/// </summary>
	/// \~english
	/// <summary>
	/// Input pin register value. Bitwise represented.
	/// </summary>
	unsigned char EXTIOInput;

	/// \~chinese
	/// <summary>
	/// 核心温度传感器的反馈信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Core temperature sensor feedback.
	/// </summary>
	MPSizectorS_TemperatureFeedbackStructType TempCore;

	/// \~chinese
	/// <summary>
	/// 温度传感器0的反馈信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temprature sensor 0 feedback.
	/// </summary>
	MPSizectorS_TemperatureFeedbackStructType Temp0;

	/// \~chinese
	/// <summary>
	/// 温度传感器1的反馈信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temprature sensor 1 feedback.
	/// </summary>
	MPSizectorS_TemperatureFeedbackStructType Temp1;

	/// \~chinese
	/// <summary>
	/// 温度传感器2的反馈信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Temprature sensor 2 feedback.
	/// </summary>
	MPSizectorS_TemperatureFeedbackStructType Temp2;

	/// \~chinese
	/// <summary>
	/// 设备启动时间，单位为ms。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device start-up time in ms.
	/// </summary>
	unsigned int StartUpTimeMS;

	/// \~chinese
	/// <summary>
	/// 设备连接时间，单位为ms。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device connected time in ms.
	/// </summary>
	unsigned int ConnectionTimeMS;

	/// \~chinese
	/// <summary>
	/// 设备拍摄计数，包括2D拍摄与3D拍摄。
	/// </summary>
	/// \~english
	/// <summary>
	/// Device snap counter (include 2D and 3D).
	/// </summary>
	unsigned int SnapCnt;

	/// \~chinese
	/// <summary>
	/// 传输重试总计数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Total transfer retry counter.
	/// </summary>
	unsigned short TotalTransferRetryNum;

	/// \~chinese
	/// <summary>
	/// 当前帧的传输重试计数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Current frame transfer retry counter.
	/// </summary>
	unsigned short CurrentTransferRetryNum;

	/// \~chinese
	/// <summary>
	/// 拍摄重试总计数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Total capture retry number.
	/// </summary>
	unsigned short TotalCaptureRetryNum;

	/// \~chinese
	/// <summary>
	/// 当前正在执行拍摄或传输的TSN。若处于空闲状态，则是最后一次拍摄的TSN。
	/// </summary>
	/// \~english
	/// <summary>
	/// Current executing frame TSN. Under idle state, it is last frame TSN.
	/// </summary>
	MPSizectorS_TSNStructType CurrentTSN;

	/// \~chinese
	/// <summary>
	/// 最后一次由软件触发的TSN。
	/// </summary>
	/// \~english
	/// <summary>
	/// Latest TSN triggered by software trigger.
	/// </summary>
	MPSizectorS_TSNStructType SoftwareTSN;

	/// \~chinese
	/// <summary>
	/// 最后一次连续拍摄时自动触发的TSN。
	/// </summary>
	/// \~english
	/// <summary>
	/// Latest TSN triggered by keep running trigger.
	/// </summary>
	MPSizectorS_TSNStructType AutoTSN;

	/// \~chinese
	/// <summary>
	/// 最后一次硬件触发的TSN。
	/// </summary>
	/// \~english
	/// <summary>
	/// Lastest TSN triggered by hardware trigger.
	/// </summary>
	MPSizectorS_TSNStructType HardwareTSN;

	/// \~chinese
	/// <summary>
	/// 制造商调试用途的寄存器。
	/// </summary>
	/// \~english
	/// <summary>
	/// Vender debug purpose registers.
	/// </summary>
	unsigned int DebugRegisters[MPSIZECTORS_DEBUG_STATES_SIZE];
};

////Data Structures

#ifdef _WIN32
#pragma region Data Structures
#endif

/// \~chinese
/// <summary>
/// 浮点数格式3D数据点结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of 3D data point in float format.
/// </summary>
struct MPSizectorS_DataPointFloat3DStruct
{
	/// \~chinese
	/// <summary>
	/// 像素灰度值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Gray scale value of the point.
	/// </summary>
	unsigned char Gray;

	/// \~chinese
	/// <summary>
	/// 像素掩码值。\n
	/// 注意！相比于Sizector-H/HD, Mask的定义已经发生改变，继续使用 Mask == 0 来判断是否是有效点将导致错误！\n
	/// bit 0 至 bit 2: 有效状态掩码. 0x00为有效点。 0x01为过曝点。0x02为重构失败。0x03为超出用户设定范围（像素点被范围检查功能剔除）。0x04 为数据溢出 (转换至定点数的过程中，定点数的值超出 0~65535 的范围)。\n
	/// bit 3 至 bit 4: HDR掩码, 有效点最终采用的数据的曝光次数。例如，当HDR融合采用了3次曝光，最终采用了第二次曝光的结果作为该像素点的结果，则为2。\n
	/// bit 5 至 bit 7: HDR掩码, 各次曝光的有效状态。
	/// 当采用多个投影时, bit 3 至 bit 7的含义改变: bit 3 保留位, bit 4 至 bit 7分别表示投影0 至 投影3是否参与到该点的三维重构。
	/// </summary>
	/// \~english
	/// <summary>
	/// Mask value of the point. \n\n
	/// Notice! The definition of mask has been changed compared to Sizector-H/HD! Using Mask == 0 to judge valid point will cause error! \n\n
	/// bit 0 to bit 2: valid mask. 0x00 for valid point, 0x01 for over-exposure. 0x02 for reconstruction failed. 0x03 for out of user range(points that filtered by range check function). 0x04 for data overflow (caused by converting to fixed-point data, and value is out of 0~65535).\n\n
	/// bit 3 to bit 4: HDR mask, exposure index of valid point. For example, when 3 exposures are taken for HDR fusion, and finally the value of exposure 2 is taken as the result, the exposure index of valid point is 2.\n\n
	/// bit 5 to bit 7: HDR mask, valid state of each exposure. 
	/// When multiple projecting is used, bit 3 to bit 7 have different meaning: bit 3 is reserved, bit 4 to bit 7 separately indicate whether projecting 0 to projecting 3 is used in construnct this point.
	/// </summary>
	unsigned char Mask;

	/// \~chinese
	/// <summary>
	/// X 坐标，单位mm。
	/// </summary>
	/// \~english
	/// <summary>
	/// X coordinate in mm.
	/// </summary>
	float X;

	/// \~chinese
	/// <summary>
	/// Y 坐标，单位mm。
	/// </summary>
	/// \~english
	/// <summary>
	/// Y coordinate in mm. 
	/// </summary>
	float Y;

	/// \~chinese
	/// <summary>
	/// Z 坐标，单位mm。
	/// </summary>
	/// \~english
	/// <summary>
	///	Z coordinate in mm. 
	/// </summary>
	float Z;
};

/// \~chinese
/// <summary>
/// 浮点数格式的3D数据帧结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of 3D data frame in float point format
/// </summary>
struct MPSizectorS_DataFrameFloat3DStruct
{

	/// \~chinese
	/// <summary>
	/// 数据帧信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Frame information.
	/// </summary>
	MPSizectorS_HeadPackStructType FrameInfo;

	/// \~chinese
	/// <summary>
	/// 浮点数格式的点云数据。
	/// </summary>
	/// \~english
	/// <summary>
	/// Point cloud data in float point format.
	/// </summary>
	MPSizectorS_DataPointFloat3DStruct* Data;

	/// \~chinese
	/// <summary>
	/// 外部白光曝光时拍摄的2D辅助图像。如果没有启用外部白光曝光，则为null。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auxiliary 2D image captured when external white light turned on. If not enable external white exposure, then it is null.
	/// </summary>
	unsigned char* AuxiliaryWhite;

	/// \~chinese
	/// <summary>
	/// 外部RGB曝光时拍摄的3张2D辅助图像。如果没有启用外部RGB曝光，则为null。
	/// </summary>
	/// \~english
	/// <summary>
	/// Three auxiliary 2D images captured when external RGB light turned on. If not enable external RGB exposure, then it is null.
	/// </summary>
	unsigned char* AuxiliaryRGB;
};

/// \~chinese
/// <summary>
/// 定点数格式3D数据点结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of 3D data point in fixed point format. The data scale information is saved in the FrameInfo of data frame.
/// </summary>
struct MPSizectorS_DataPointFix3DStruct
{
	/// \~chinese
	/// <summary>
	/// 像素灰度值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Gray scale value of the point.
	/// </summary>
	unsigned char Gray;

	/// \~chinese
	/// <summary>
	/// 像素掩码值。\n
	/// 注意！相比于Sizector-H/HD, Mask的定义已经发生改变，继续使用 Mask == 0 来判断是否是有效点将导致错误！\n
	/// bit 0 至 bit 2: 有效状态掩码. 0x00为有效点。 0x01为过曝点。0x02为重构失败。0x03为超出用户设定范围（像素点被范围检查功能剔除）。0x04 为数据溢出 (转换至定点数的过程中，定点数的值超出 0~65535 的范围)。\n
	/// bit 3 至 bit 4: HDR掩码, 有效点最终采用的数据的曝光次数。例如，当HDR融合采用了3次曝光，最终采用了第二次曝光的结果作为该像素点的结果，则为2。\n
	/// bit 5 至 bit 7: HDR掩码, 各次曝光的有效状态。
	/// 当采用多个投影时, bit 3 至 bit 7的含义改变: bit 3 保留位, bit 4 至 bit 7分别表示投影0 至 投影3是否参与到该点的三维重构。
	/// </summary>
	/// \~english
	/// <summary>
	/// Mask value of the point. \n\n
	/// Notice! The definition of mask has been changed compared to Sizector-H/HD! Using Mask == 0 to judge valid point will cause error! \n\n
	/// bit 0 to bit 2: valid mask. 0x00 for valid point, 0x01 for over-exposure. 0x02 for reconstruction failed. 0x03 for out of user range(points that filtered by range check function). 0x04 for data overflow (caused by converting to fixed-point data, and value is out of 0~65535).\n\n
	/// bit 3 to bit 4: HDR mask, exposure index of valid point. For example, when 3 exposures are taken for HDR fusion, and finally the value of exposure 2 is taken as the result, the exposure index of valid point is 2.\n\n
	/// bit 5 to bit 7: HDR mask, valid state of each exposure. 
	/// When multiple projecting is used, bit 3 to bit 7 have different meaning: bit 3 is reserved, bit 4 to bit 7 separately indicate whether projecting 0 to projecting 3 is used in construnct this point.
	/// </summary>
	unsigned char Mask;

	/// \~chinese
	/// <summary>
	/// 转换后的X值。 
	/// </summary>
	/// \~english
	/// <summary>
	/// Rescaled X value.
	/// </summary>
	unsigned short X;

	/// \~chinese
	/// <summary>
	/// 转换后的Y值。 
	/// </summary>
	/// \~english
	/// <summary>
	/// Rescaled Y value.
	/// </summary>
	unsigned short Y;

	/// \~chinese
	/// <summary>
	/// 转换后的Z值。 
	/// </summary>
	/// \~english
	/// <summary>
	/// Rescaled Z value.
	/// </summary>
	unsigned short Z;
};

/// \~chinese
/// <summary>
/// 定点数格式的3D数据帧结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of 3D data frame in fixed point format. 
/// </summary>
struct MPSizectorS_DataFrameFix3DStruct
{

	/// \~chinese
	/// <summary>
	/// 数据帧信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Frame information.
	/// </summary>
	MPSizectorS_HeadPackStructType FrameInfo;

	/// \~chinese
	/// <summary>
	/// 定点数格式的点云数据。
	/// </summary>
	/// \~english
	/// <summary>
	/// Point cloud data in fixed point format.
	/// </summary>
	MPSizectorS_DataPointFix3DStruct* Data;

	/// \~chinese
	/// <summary>
	/// 外部白光曝光时拍摄的2D辅助图像。如果没有启用外部白光曝光，则为null。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auxiliary 2D image captured when external white light turned on. If not enable external white exposure, then it is null.
	/// </summary>
	unsigned char* AuxiliaryWhite;

	/// \~chinese
	/// <summary>
	/// 外部RGB曝光时拍摄的3张2D辅助图像。如果没有启用外部RGB曝光，则为null。
	/// </summary>
	/// \~english
	/// <summary>
	/// Three auxiliary 2D images captured when external RGB light turned on. If not enable external RGB exposure, then it is null.
	/// </summary>
	unsigned char* AuxiliaryRGB;
};

/// \~chinese
/// <summary>
/// 定点数深度图格式3D数据点结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of 3D data point in fixed point z map format. The data scale information is saved in the FrameInfo of data frame.
/// </summary>
struct MPSizectorS_DataPointFixZMapStruct
{
	/// \~chinese
	/// <summary>
	/// 像素灰度值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Gray scale value of the point.
	/// </summary>
	unsigned char Gray;

	/// \~chinese
	/// <summary>
	/// 像素掩码值。\n
	/// 注意！相比于Sizector-H/HD, Mask的定义已经发生改变，继续使用 Mask == 0 来判断是否是有效点将导致错误！\n
	/// bit 0 至 bit 2: 有效状态掩码. 0x00为有效点。 0x01为过曝点。0x02为重构失败。0x03为超出用户设定范围（像素点被范围检查功能剔除）。0x04 为数据溢出 (转换至定点数的过程中，定点数的值超出 0~65535 的范围)。\n
	/// bit 3 至 bit 4: HDR掩码, 有效点最终采用的数据的曝光次数。例如，当HDR融合采用了3次曝光，最终采用了第二次曝光的结果作为该像素点的结果，则为2。\n
	/// bit 5 至 bit 7: HDR掩码, 各次曝光的有效状态。
	/// 当采用多个投影时, bit 3 至 bit 7的含义改变: bit 3 保留位, bit 4 至 bit 7分别表示投影0 至 投影3是否参与到该点的三维重构。
	/// </summary>
	/// \~english
	/// <summary>
	/// Mask value of the point. \n\n
	/// Notice! The definition of mask has been changed compared to Sizector-H/HD! Using Mask == 0 to judge valid point will cause error! \n\n
	/// bit 0 to bit 2: valid mask. 0x00 for valid point, 0x01 for over-exposure. 0x02 for reconstruction failed. 0x03 for out of user range(points that filtered by range check function). 0x04 for data overflow (caused by converting to fixed-point data, and value is out of 0~65535).\n\n
	/// bit 3 to bit 4: HDR mask, exposure index of valid point. For example, when 3 exposures are taken for HDR fusion, and finally the value of exposure 2 is taken as the result, the exposure index of valid point is 2.\n\n
	/// bit 5 to bit 7: HDR mask, valid state of each exposure. 
	/// When multiple projecting is used, bit 3 to bit 7 have different meaning: bit 3 is reserved, bit 4 to bit 7 separately indicate whether projecting 0 to projecting 3 is used in construnct this point.
	/// </summary>
	unsigned char Mask;

	/// \~chinese
	/// <summary>
	/// 转换后的Z值。 
	/// </summary>
	/// \~english
	/// <summary>
	/// Rescaled Z value.
	/// </summary>
	unsigned short Z;
};

/// \~chinese
/// <summary>
/// 定点数深度图的3D数据帧结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of 3D data frame in fixed point z map format. 
/// </summary>
struct MPSizectorS_DataFrameFixZMapStruct
{
	/// \~chinese
	/// <summary>
	/// 数据帧信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Frame information.
	/// </summary>
	MPSizectorS_HeadPackStructType FrameInfo;

	/// \~chinese
	/// <summary>
	/// 定点数深度图格式3D数据点数据。
	/// </summary>
	/// \~english
	/// <summary>
	/// Z map data in fixed point format.
	/// </summary>
	MPSizectorS_DataPointFixZMapStruct* Data;

	/// \~chinese
	/// <summary>
	/// 外部白光曝光时拍摄的2D辅助图像。如果没有启用外部白光曝光，则为null。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auxiliary 2D image captured when external white light turned on. If not enable external white exposure, then it is null.
	/// </summary>
	unsigned char* AuxiliaryWhite;

	/// \~chinese
	/// <summary>
	/// 外部RGB曝光时拍摄的3张2D辅助图像。如果没有启用外部RGB曝光，则为null。
	/// </summary>
	/// \~english
	/// <summary>
	/// Three auxiliary 2D images captured when external RGB light turned on. If not enable external RGB exposure, then it is null.
	/// </summary>
	unsigned char* AuxiliaryRGB;
};

/// \~chinese
/// <summary>
/// 简化的定点数深度图的3D数据帧结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of 3D data frame in simplified fixed point z map format. 
/// </summary>
struct MPSizectorS_DataFrameFixZMapSimpleStruct
{
	/// \~chinese
	/// <summary>
	/// 数据帧信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Frame information.
	/// </summary>
	MPSizectorS_HeadPackStructType FrameInfo;

	/// \~chinese
	/// <summary>
	/// 转换后的Z值。0和65535代表无效点数据。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rescaled Z value.0 and 65535 mean invalid data.
	/// </summary>
	unsigned short* Z;

	/// \~chinese
	/// <summary>
	/// 外部白光曝光时拍摄的2D辅助图像。如果没有启用外部白光曝光，则为null。
	/// </summary>
	/// \~english
	/// <summary>
	/// Auxiliary 2D image captured when external white light turned on. If not enable external white exposure, then it is null.
	/// </summary>
	unsigned char* AuxiliaryWhite;

	/// \~chinese
	/// <summary>
	/// 外部RGB曝光时拍摄的3张2D辅助图像。如果没有启用外部RGB曝光，则为null。
	/// </summary>
	/// \~english
	/// <summary>
	/// Three auxiliary 2D images captured when external RGB light turned on. If not enable external RGB exposure, then it is null.
	/// </summary>
	unsigned char* AuxiliaryRGB;
};

/// \~chinese
/// <summary>
/// 2D数据帧结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of 2D data frame.
/// </summary>
struct MPSizectorS_DataFrame2DStruct
{

	/// \~chinese
	/// <summary>
	/// 数据帧信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Frame information.
	/// </summary>
	MPSizectorS_HeadPackStructType FrameInfo;

	/// \~chinese
	/// <summary>
	/// 灰度数据。
	/// </summary>
	/// \~english
	/// <summary>
	/// Gray scale data.
	/// </summary>
	unsigned char* Data;
};

/// \~chinese
/// <summary>
/// 未定义格式数据帧结构体。该类型为数据回调提供的唯一数据类型，它是一种中间数据格式，用于避免采用多个回调函数传递不同格式的数据。
/// </summary>
/// \~english
/// <summary>
/// Structure of undefined format data. This is the only data type delievered from callback. It is an intermediate data format to avoid using different callback functions to deliever different format of data.
/// </summary>
struct MPSizectorS_DataFrameUndefinedStruct
{

	/// \~chinese
	/// <summary>
	/// 数据帧信息。
	/// </summary>
	/// \~english
	/// <summary>
	/// Frame information.
	/// </summary>
	MPSizectorS_HeadPackStructType FrameInfo;

	/// \~chinese
	/// <summary>
	/// 数据。
	/// </summary>
	/// \~english
	/// <summary>
	/// Data.
	/// </summary>
	unsigned char* Data;

	MPSizectorS_DataFrameUndefinedStruct()
	{
		Data = NULL;
	}
};

#ifdef _WIN32
#pragma endregion
#endif

#ifdef _WIN32
#pragma region Others Structure
#endif

////Others Structure

/// \~chinese
/// <summary>
/// 硬件时间戳的结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of hardware timestamp.
/// </summary>
struct MPSizectorS_HardwareTimeStampsStructType
{
	unsigned int TriggerTimeMs;
	unsigned int ExpStartTimeMs;
	unsigned int ExpEndTimeMs;
	unsigned int TransEndTimeMs;
};

/// \~chinese
/// <summary>
/// 深度色谱范围设置。
/// </summary>
/// \~english
/// <summary>
/// Structure of color depth range setting.
/// </summary>
struct MPSizectorS_ColorDepthRangeStruct
{

	/// \~chinese
	/// <summary>
	/// 深度色谱下限。
	/// </summary>
	/// \~english
	/// <summary>
	/// Rang lower bound.
	/// </summary>
	float Min;

	/// \~chinese
	/// <summary>
	/// 深度色谱上限。
	/// </summary>
	/// \~english
	/// <summary>
	/// Range upper bound.
	/// </summary>
	float Max;
};

/// \~chinese
/// <summary>
/// 软件后处理结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of software post process.
/// </summary>
struct MPSizectorS_SoftwarePostProcessStructType
{
	MPSizectorS_PostProcessType Type;
	float param[50];
};

/// \~chinese
/// <summary>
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
/// </summary>
struct MPSizectorS_RangeImageStructType
{
	/// \~chinese
	/// <summary>
	/// 高度数据数组指针(mm)。
	/// </summary>
	/// \~english
	/// <summary>
	/// Height data array, in mm.
	/// </summary>
	float* ZRawData;
	/// \~chinese
	/// <summary>
	/// 以unsigned short表示的高度数据数组指针(mm)。
	/// </summary>
	/// \~english
	/// <summary>
	/// Height data array stored as unsigned short type, in mm.
	/// </summary>
	unsigned short* RangeData;
	/// \~chinese
	/// <summary>
	/// 像素灰度值数值指针。
	/// </summary>
	/// \~english
	/// <summary>
	/// Gray scale value array.
	/// </summary>
	unsigned char* Textures;
	/// \~chinese
	/// <summary>
	/// 掩码数据指针，指示对应高度数据是否为有效值。
	/// </summary>
	/// \~english
	/// <summary>
	/// Pointer to the mask data, indicate whether the height data is valid.
	/// </summary>
	bool* Mask;
	/// \~chinese
	/// <summary>
	/// 图像的X方向像素长度。
	/// </summary>
	/// \~english
	/// <summary>
	/// The pixel resolution of X direction.
	/// </summary>
	unsigned int Width;
	/// \~chinese
	/// <summary>
	/// 图像的Y方向像素长度。
	/// </summary>
	/// \~english
	/// <summary>
	/// The pixel resolution of Y direction.
	/// </summary>
	unsigned int Height;
	/// \~chinese
	/// <summary>
	/// 图像的X方向偏移(mm)。
	/// </summary>
	/// \~english
	/// <summary>
	/// The offset of X direction, in mm.
	/// </summary>
	float XOffset;
	/// \~chinese
	/// <summary>
	/// 图像的Y方向偏移(mm)。
	/// </summary>
	/// \~english
	/// <summary>
	/// The offset of Y direction, in mm.
	/// </summary>
	float YOffset;
	/// \~chinese
	/// <summary>
	/// 图像的Z方向偏移(mm)。
	/// </summary>
	/// \~english
	/// <summary>
	/// The offset of Z direction, in mm.
	/// </summary>
	float ZOffset;
	/// \~chinese
	/// <summary>
	/// 图像的X和Y方向像素间隔(mm)。
	/// </summary>
	/// \~english
	/// <summary>
	/// The pixel interval of X and Y direction, in mm.
	/// </summary>
	float PixelInterval;
	/// \~chinese
	/// <summary>
	/// 图像的Z方向像素间隔(mm)。
	/// </summary>
	/// \~english
	/// <summary>
	/// The pixel interval of Z direction, in mm.
	/// </summary>
	float ZInterval;

	MPSizectorS_RangeImageStructType()
	{
		ZRawData = NULL;
		RangeData = NULL;
		Textures = NULL;
		Mask = NULL;
	}
};

#ifdef _WIN32
#pragma endregion
#endif

////Callback Types

/// \~chinese
/// <summary>
/// 设备状态改变回调函数类型。
/// </summary>
/// <param name="DeviceState">
/// 设备当前状态。
/// </param>
/// \~english
/// <summary>
/// Callback type of device state change callback.
/// </summary>
/// <param name="DeviceState">
/// Current state of device.
/// </param>
typedef void(*MPSizectorS_DeviceStateChangeCallBackType) (MPSizectorS_DeviceStateType DeviceState);

/// \~chinese
/// 日志回调函数类型<summary>
/// 日志回调函数类型。
/// </summary>
/// <param name="Log">
/// 日志信息。
/// </param>
/// \~english
/// 日志回调函数类型<summary>
/// Callback type of log callback.
/// </summary>
/// <param name="Log">
/// Log information.
/// </param>
typedef void(*MPSizectorS_LogCallBackType) (const char* Log);

/// \~chinese
/// <summary>
/// 数据回调函数类型。
/// </summary>
/// <param name="DataFormat">
/// 传回的数据格式。
/// </param>
/// <param name="DataFrame">
/// 传回的数据帧。
/// </param>
/// \~english
/// <summary>
/// Callback type of data callback.
/// </summary>
/// <param name="DataFormat">
/// Format of DataFrame
/// </param>
/// <param name="DataFrame">
/// Delievered data frame.
/// </param>
typedef void(*MPSizectorS_DataCallBackType) (MPSizectorS_DataFormatType DataFormat, MPSizectorS_DataFrameUndefinedStruct DataFrame);

/// \~chinese
/// <summary>
/// head pack回调函数类型
/// </summary>
/// <param name="HeadPack">
/// 传回的head pack信息
/// </param>
/// \~english
/// <summary>
/// Callback type of head pack callback.
/// </summary>
/// <param name="HeadPack">
/// Delievered head pack.
/// </param>
typedef void(*MPSizectorS_HeadPackCallBackType) (MPSizectorS_HeadPackStructType HeadPack);

}

#endif
