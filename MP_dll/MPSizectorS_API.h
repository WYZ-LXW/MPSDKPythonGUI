#ifndef __MPSIZECTORS_API_H__
#define __MPSIZECTORS_API_H__

#include <time.h>
#include "MPSizectorS_Types.h"
#include "MPSizectorS_Ext.h"
namespace mpapi
{
/////////////////////////////////////////////////////////////////////////
//// MPSizectorS API
/////////////////////////////////////////////////////////////////////////

/// \~chinese
/// <summary>
/// MPSizectorS接口类, 是用户进行3D相机所有控制的接口。
/// </summary>
/// \~english
/// <summary>
/// Interface class of MPSizectorS. It is used for all control functions of 3D camera.
/// </summary>
class DLL_EXPORT IMPSizectorS 
{
public: 
	/////////////////////////////////////////////////////////////////////
	//// Device Control Methods
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Device Control Methods
	#endif

	virtual ~IMPSizectorS(){}
	//// Connection Operations

	/// \~chinese
	/// <summary>
	/// 刷新设备列表。
	/// </summary>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Refresh the device list.
	/// </summary>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool UpdateDeviceList(void) = 0;

	/// \~chinese
	/// <summary>
	/// 获取设备计数。
	/// </summary>
	/// <returns>
	/// 设备计数。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get total device number in the device list.
	/// </summary>
	/// <returns>
	/// Total device number.
	/// </returns>
	virtual int GetDeviceCount(void) = 0;

	/// \~chinese
	/// <summary>
	/// 获取设备列表中指定Index的设备信息。
	/// </summary>
	/// <param name="Index">
	/// 指定的Index。
	/// </param>
	/// <returns>
	/// 设备信息。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get the device info of device with specified index in the device list.
	/// </summary>
	/// <param name="Index">
	/// Specified index.
	/// </param>
	/// <returns>
	/// Device info.
	/// </returns>
	virtual MPSizectorS_DeviceInfoStructType GetDeviceInfo(int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 获取当前设备的设备信息。
	/// </summary>
	/// <returns>
	/// 当前设备的设备信息。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get the device info of current device.
	/// </summary>
	/// <returns>
	/// Current device info.
	/// </returns>
	virtual MPSizectorS_DeviceInfoStructType GetCurrentDeviceInfo(void) = 0;

	/// \~chinese
	/// <summary>
	/// 打开指定设备。
	/// </summary>
	/// <param name="DeviceInfo">
	/// 指定设备的设备信息。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Open device.
	/// </summary>
	/// <param name="DeviceInfo">
	/// Device info of target device.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool Open(MPSizectorS_DeviceInfoStructType DeviceInfo) = 0;

	/// \~chinese
	/// <summary>
	/// 重新建立连接。当自动重连功能被禁用时，调用该函数以恢复断开的连接。
	/// </summary>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Reconnect the device. When auto-reconnect function is disabled, use this function to reconnect the device once the connection is lost.
	/// </summary>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool Reconnect(void) = 0;

	/// \~chinese
	/// <summary>
	/// 关闭当前连接。
	/// </summary>
	/// \~english
	/// <summary>
	/// Close current connection.
	/// </summary>
	virtual void Close(void) = 0;

	/// \~chinese
	/// <summary>
	/// 获取设备的当前状态。
	/// </summary>
	/// <returns>
	/// 设备的当前状态。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get current state of device.
	/// </summary>
	/// <returns>
	/// Device state.
	/// </returns>
	virtual MPSizectorS_DeviceStateType GetDeviceState(void) = 0;

	/// \~chinese
	/// <summary>
	/// 设置自动重连功能的使能状态。自动重连功能默认使能。
	/// </summary>
	/// <param name="AutoReconnect">
	/// 自动重连功能的使能状态。
	/// </param>
	/// \~english
	/// <summary>
	/// Set the enable state of auto-reconnect function. The auto-reconnect function is enabled in default.
	/// </summary>
	/// <param name="AutoReconnect">
	/// Enable state of auto-reconnect function.
	/// </param>
	virtual void SetAutoReconnect(bool AutoReconnect) = 0;

	/// \~chinese
	/// <summary>
	/// 获取自动重连功能的使能状态。自动重连功能默认使能。
	/// </summary>
	/// <param name="AutoReconnect">
	/// 自动重连功能的使能状态。
	/// </param>
	/// \~english
	/// <summary>
	/// Get the enable state of auto-reconnect function. The auto-reconnect function is enabled in default.
	/// </summary>
	/// <param name="AutoReconnect">
	/// Enable state of auto-reconnect function.
	/// </param>
	virtual void GetAutoReconnect(bool* AutoReconnect) = 0;

	/// \~chinese
	/// <summary>
	/// 发送软件触发。
	/// </summary>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Fire software trigger.
	/// </summary>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool FireSoftwareTrigger(void) = 0;

	/// \~chinese
	/// <summary>
	/// 同步拍摄数据帧。该函数在成功获取一帧完整的数据帧，或超时之后返回。
	/// </summary>
	/// <param name="SoftwareTrigger">
	/// 是否要发送软件触发。
	/// </param>
	/// <param name="DataFormat">
	/// 通过参考返回，拍摄得到的数据帧的格式。
	/// </param>
	/// <param name="Data">
	/// 通过参考返回，拍摄得到的数据帧。
	/// </param>
	/// <param name="TimeOutMS">
	/// 最长等待时间，以ms为单位。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Synchronized snap frame. Function returns after captured valid data frame, or time out.
	/// </summary>
	/// <param name="SoftwareTrigger">
	/// Whether to send a software trigger or not.
	/// </param>
	/// <param name="DataFormat">
	/// Return value by reference, Data format of captured frame.
	/// </param>
	/// <param name="Data">
	/// Return value by reference, Captured data frame.
	/// </param>
	/// <param name="TimeOutMS">
	/// Timeout delay in ms.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool Snap(bool SoftwareTrigger, MPSizectorS_DataFormatType* DataFormat, MPSizectorS_DataFrameUndefinedStruct* Data, unsigned int TimeOutMS) = 0;

	/// \~chinese
	/// <summary>
	/// 同步拍摄多个2D数据帧。该函数在成功获取多帧完整的2D数据帧，或超时之后返回。
	/// </summary>
	/// <param name="ExposureList">
	/// 拍摄数据的2D曝光值列表。
	/// </param>
	/// <param name="DataList">
	/// 拍摄得到的数据帧列表。
	/// </param>
	/// <param name="SingleFrameTimeOutMS">
	/// 拍摄单帧最长等待时间，以ms为单位。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Synchronously capture multiple 2D data frames. The function returns after successfully acquiring multiple complete 2D data frames or time out.
	/// </summary>
	/// <param name="ExposureList">
	/// List of 2D exposure values for captured data。
	/// </param>
	/// <param name="DataList">
	/// List of captured data frames。
	/// </param>
	/// <param name="SingleFrameTimeOutMS">
	/// Maximum single-frame wait time (ms).
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SnapMultiFrame2D(std::vector<float> ExposureList, std::vector<MPSizectorS_DataFrameUndefinedStruct>& DataList, unsigned int SingleFrameTimeOutMS) = 0;

	//// Capture Control

	#ifdef _WIN32
	#pragma endregion
	#endif

	/////////////////////////////////////////////////////////////////////
	//// Device Callback
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Device Callback
	#endif

	/// \~chinese
	/// <summary>
	/// 设置日志回调函数。
	/// </summary>
    /// <param name="CallBackFn">
    /// 日志回调函数的函数指针。
    /// </param>
	/// \~english
	/// <summary>
	/// Set log callback function.
	/// </summary>
    /// <param name="CallBackFn">
    /// Pointer to the log callback function.
    /// </param>
	virtual void SetLogCallBack(MPSizectorS_LogCallBackType CallBackFn) = 0; 

	/// \~chinese
	/// <summary>
	/// 设置日志回调函数。例如:Sensor->SetDataCallBack(&CustomSizectorSCamera::dataCallback, this);
	/// </summary>
    /// <param name="CallBackFn">
    /// 日志回调函数的函数指针。
    /// </param>
	/// <param name="Obj_Ptr">
    /// 日志回调函数的拥有对象的指针.
    /// </param>
	/// \~english
	/// <summary>
	/// Set log callback function. Ex. Sensor->SetDataCallBack(&CustomSizectorSCamera::dataCallback, this);
	/// </summary>
    /// <param name="CallBackFn">
    /// Pointer to the log callback function.
    /// </param>
	/// <param name="Obj_Ptr">
    /// Pointer to the object that is owner of callback function.
    /// </param>
	template <class T> void SetLogCallBack(void (T::*CallBackFn)(const char*), T* Obj_Ptr)
	{
		if (m_MPSizectorS_LogCallBackBase)
			delete m_MPSizectorS_LogCallBackBase;

		m_MPSizectorS_LogCallBackBase = new MPSizectorS_Ext::MPSizectorS_LogCallBackItem<T>(CallBackFn, Obj_Ptr);
		SetLogCallBack(m_MPSizectorS_LogCallBackBase);
	}

	/// \~chinese
	/// <summary>
	/// 清除日志回调函数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Clear log callback function.
	/// </summary>
	virtual void ResetLogCallBack() = 0;

	/// \~chinese
	/// <summary>
	/// 设置设备状态改变回调函数。
	/// </summary>
    /// <param name="CallBackFn">
    /// 设备状态改变回调函数的指针。
    /// </param>
	/// \~english
	/// <summary>
	/// Set device state change callback function.
	/// </summary>
    /// <param name="CallBackFn">
    /// Pointer to the device state change callback function.
    /// </param>
	virtual void SetDeviceStateChangeCallBack(MPSizectorS_DeviceStateChangeCallBackType CallBackFn) = 0;

	/// \~chinese
	/// <summary>
	/// 设置设备状态改变回调函数。例如:Sensor->SetDataCallBack(&CustomSizectorSCamera::dataCallback, this);
	/// </summary>
    /// <param name="CallBackFn">
    /// 设备状态改变回调函数的指针。
    /// </param>
	/// <param name="Obj_Ptr">
    /// 设备状态改变回调函数的拥有对象的指针.
    /// </param>
	/// \~english
	/// <summary>
	/// Set device state change callback function. Ex. Sensor->SetDataCallBack(&CustomSizectorSCamera::dataCallback, this);
	/// </summary>
    /// <param name="CallBackFn">
    /// Pointer to the device state change callback function.
    /// </param>
	/// <param name="Obj_Ptr">
    /// Pointer to the object that is owner of callback function.
    /// </param>
	template <class T> void SetDeviceStateChangeCallBack(void (T::*CallBackFn)(MPSizectorS_DeviceStateType), T* Obj_Ptr)
	{
		if (m_MPSizectorS_DeviceStateChangeCallBackBase)
			delete m_MPSizectorS_DeviceStateChangeCallBackBase;

		m_MPSizectorS_DeviceStateChangeCallBackBase = new MPSizectorS_Ext::MPSizectorS_DeviceStateChangeCallBackItem<T>(CallBackFn, Obj_Ptr);
		SetDeviceStateChangeCallBack(m_MPSizectorS_DeviceStateChangeCallBackBase);
	}

	/// \~chinese
	/// <summary>
	/// 清除状态改变回调函数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Clear device state change callback function.
	/// </summary>
	virtual void ResetDeviceStateChangeCallBack() = 0;

	/// \~chinese
	/// <summary>
	/// 设置数据回调函数。
	/// </summary>
    /// <param name="CallBackFn">
    /// 数据回调函数的指针。
    /// </param>
	/// \~english
	/// <summary>
	/// Set the data callback function.
	/// </summary>
    /// <param name="CallBackFn">
    /// Pointer to the data callback function.
    /// </param>
	virtual void SetDataCallBack(MPSizectorS_DataCallBackType CallBackFn) = 0;

	/// \~chinese
	/// <summary>
	/// 设置数据回调函数。例如:Sensor->SetDataCallBack(&CustomSizectorSCamera::dataCallback, this);
	/// </summary>
    /// <param name="CallBackFn">
    /// 数据回调函数的指针。
    /// </param>
	/// <param name="Obj_Ptr">
    /// 数据回调函数的拥有对象的指针.
    /// </param>
	/// \~english
	/// <summary>
	/// Set the data callback function. Ex. Sensor->SetDataCallBack(&CustomSizectorSCamera::dataCallback, this);
	/// </summary>
    /// <param name="CallBackFn">
    /// Pointer to the data callback function.
    /// </param>
	/// <param name="Obj_Ptr">
    /// Pointer to the object that is owner of callback function.
    /// </param>
	template <class T> void SetDataCallBack(void (T::*CallBackFn)(MPSizectorS_DataFormatType, MPSizectorS_DataFrameUndefinedStruct), T* Obj_Ptr)
	{
		if (m_MPSizectorS_DataCallBackBase)
			delete m_MPSizectorS_DataCallBackBase;

		m_MPSizectorS_DataCallBackBase = new MPSizectorS_Ext::MPSizectorS_DataCallBackItem<T>(CallBackFn, Obj_Ptr);
		SetDataCallBack(m_MPSizectorS_DataCallBackBase);
	}

	/// \~chinese
	/// <summary>
	/// 清除数据回调函数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Clear data callback function.
	/// </summary>
	virtual void ResetDataCallBack() = 0;

	/// \~chinese
	/// <summary>
	/// 设置head pack回调函数。
	/// </summary>
    /// <param name="CallBackFn">
    /// head pack回调函数的指针。
    /// </param>
	/// \~english
	/// <summary>
	/// Set the head pack callback function.
	/// </summary>
    /// <param name="CallBackFn">
    /// Pointer to the head pack callback function.
    /// </param>
	virtual void SetHeadPackCallBack(MPSizectorS_HeadPackCallBackType CallBackFn) = 0;

	/// \~chinese
	/// <summary>
	/// 设置head pack回调函数。例如:Sensor->SetDataCallBack(&CustomSizectorSCamera::dataCallback, this);
	/// </summary>
    /// <param name="CallBackFn">
    /// head pack回调函数的指针。
    /// </param>
	/// <param name="Obj_Ptr">
    /// head pack回调函数的拥有对象的指针.
    /// </param>
	/// \~english
	/// <summary>
	/// Set the head pack callback function. Ex. Sensor->SetDataCallBack(&CustomSizectorSCamera::dataCallback, this);
	/// </summary>
    /// <param name="CallBackFn">
    /// Pointer to the head pack callback function.
    /// </param>
	/// <param name="Obj_Ptr">
    /// Pointer to the object that is owner of callback function.
    /// </param>
	template <class T> void SetHeadPackCallBack(void (T::*CallBackFn)(MPSizectorS_HeadPackStructType), T* Obj_Ptr)
	{
		if (m_MPSizectorS_HeadPackCallBackBase)
			delete m_MPSizectorS_HeadPackCallBackBase;

		m_MPSizectorS_HeadPackCallBackBase = new MPSizectorS_Ext::MPSizectorS_HeadPackCallBackItem<T>(CallBackFn, Obj_Ptr);
		SetHeadPackCallBack(m_MPSizectorS_HeadPackCallBackBase);
	}

	/// \~chinese
	/// <summary>
	/// 清除head pack回调函数。
	/// </summary>
	/// \~english
	/// <summary>
	/// Clear head pack callback function.
	/// </summary>
	virtual void ResetHeadPackCallBack() = 0;

	/// \~chinese
	/// <summary>
	/// 释放创建的回调模板对象。
	/// </summary>
	/// \~english
	/// <summary>
	/// Releases the created callback template object
	/// </summary>
	void FreeCallbackObject() //虚析构函数在.NET调用时报异常
	{
		if (m_MPSizectorS_LogCallBackBase) 
		{
			ResetLogCallBack();
			delete m_MPSizectorS_LogCallBackBase;
		}
		if (m_MPSizectorS_DeviceStateChangeCallBackBase)
		{
			ResetDeviceStateChangeCallBack();
			delete m_MPSizectorS_DeviceStateChangeCallBackBase;
		}
		if (m_MPSizectorS_DataCallBackBase)
		{
			ResetDataCallBack();
			delete m_MPSizectorS_DataCallBackBase;
		}
		if (m_MPSizectorS_HeadPackCallBackBase)
		{
			ResetHeadPackCallBack();
			delete m_MPSizectorS_HeadPackCallBackBase;
		}
	}

	#ifdef _WIN32
	#pragma endregion
	#endif

	/////////////////////////////////////////////////////////////////////
	//// Normal Settings
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Normal Settings
	#endif

	//Basic Control

	/// \~chinese
	/// <summary>
	/// 获取工作模式。
	/// </summary>
    /// <param name="WorkingMode">
    /// 通过参考返回，工作模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get working mode.
	/// </summary>
    /// <param name="WorkingMode">
    /// Return value by reference, working mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetWorkingMode(MPSizectorS_WorkingModeType* WorkingMode) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定工作模式。
	/// </summary>
    /// <param name="WorkingMode">
    /// 工作模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set working mode.
	/// </summary>
    /// <param name="WorkingMode">
    /// Working mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetWorkingMode(MPSizectorS_WorkingModeType WorkingMode) = 0;

	/// \~chinese
	/// <summary>
	/// 获取暂停状态。
	/// </summary>
    /// <param name="HoldState">
    /// 通过参考返回，暂停状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get hold state.
	/// </summary>
    /// <param name="HoldState">
    /// Return value by reference, hold state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetHoldState(bool* HoldState) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定暂停状态。
	/// </summary>
    /// <param name="HoldState">
    /// 暂停状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set hold state.
	/// </summary>
    /// <param name="HoldState">
    /// Hold state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetHoldState(bool HoldState) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取像素合并使能状态。
	/// </summary>
    /// <param name="BinningState">
    /// 通过参考返回，像素合并使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get binning state.
	/// </summary>
    /// <param name="BinningState">
    /// Return value by reference, binning state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetBinningState(bool* BinningState) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定像素合并使能状态。
	/// </summary>
    /// <param name="BinningState">
    /// 像素合并使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set binning state.
	/// </summary>
    /// <param name="BinningState">
    /// binning state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetBinningState(bool BinningState) = 0;

	/// \~chinese
	/// <summary>
	/// 获取ROI X起始点在横向像素中的比值。
	/// </summary>
	/// <param name="ROIX0Ratio">
    /// ROI X起始点在横向像素中的比值，有效范围为[0, 255]，0为最小像素，255为最大像素。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
    /// Get the positon of ROI X start compare to horizontal pixeles.
	/// </summary>
	/// <param name="ROIX0Ratio">
    /// The positon of ROI X start compare to horizontal pixeles, valid value range is [0, 255], 0 is minimum pixel, 2555 is maximum pixel.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetROIX0Ratio(unsigned char* ROIX0Ratio) = 0;

	/// \~chinese
	/// <summary>
	/// 设置ROI X起始点在横向像素中的比值。
	/// </summary>
	/// <param name="ROIX0Ratio">
    /// ROI X起始点在横向像素中的比值，有效范围为[0, 255]，0为最小像素，255为最大像素。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
    /// Set the positon of ROI X start compare to horizontal pixeles.
	/// </summary>
	/// <param name="ROIX0Ratio">
    /// The positon of ROI X start compare to horizontal pixeles, valid value range is [0, 255], 0 is minimum pixel, 2555 is maximum pixel.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetROIX0Ratio(unsigned char ROIX0Ratio) = 0;

	/// \~chinese
	/// <summary>
	/// 获取ROI Y起始点在竖向像素中的比值。
	/// </summary>
	/// <param name="ROIY0Ratio">
    /// ROI Y起始点在竖向像素中的比值，有效范围为[0, 255]，0为最小像素，255为最大像素。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
    /// Get the positon of ROI Y start compare to vertical pixeles.
	/// </summary>
	/// <param name="ROIY0Ratio">
    /// The positon of ROI Y start compare to vertical pixeles, valid value range is [0, 255], 0 is minimum pixel, 2555 is maximum pixel.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetROIY0Ratio(unsigned char* ROIY0Ratio) = 0;

	/// \~chinese
	/// <summary>
	/// 设置ROI Y起始点在竖向像素中的比值。
	/// </summary>
	/// <param name="ROIY0Ratio">
    /// ROI Y起始点在竖向像素中的比值，有效范围为[0, 255]，0为最小像素，255为最大像素。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
    /// Set the positon of ROI Y start compare to vertical pixeles.
	/// </summary>
	/// <param name="ROIY0Ratio">
    /// The positon of ROI Y start compare to vertical pixeles, valid value range is [0, 255], 0 is minimum pixel, 2555 is maximum pixel.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetROIY0Ratio(unsigned char ROIY0Ratio) = 0;

	/// \~chinese
	/// <summary>
	/// 获取ROI宽度占横向像素中的比值。
	/// </summary>
	/// <param name="WidthRatio">
    /// ROI宽度占横向像素中的比值，有效范围为[0, 255]，0为最少像素，255为全部像素。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
    /// Get the width of ROI compare to horizontal pixeles.
	/// </summary>
	/// <param name="WidthRatio">
    /// The width of ROI compare to horizontal pixeles, valid value range is [0, 255], 0 is minimum pixeles, 2555 is all pixeles.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetROIWidthRatio(unsigned char* WidthRatio) = 0;

	/// \~chinese
	/// <summary>
	/// 设置ROI宽度占横向像素中的比值。
	/// </summary>
	/// <param name="WidthRatio">
    /// ROI宽度占横向像素中的比值，有效范围为[0, 255]，0为最少像素，255为全部像素。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
    /// Set the width of ROI compare to horizontal pixeles.
	/// </summary>
	/// <param name="WidthRatio">
    /// The width of ROI compare to horizontal pixeles, valid value range is [0, 255], 0 is minimum pixeles, 2555 is all pixeles.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetROIWidthRatio(unsigned char WidthRatio) = 0;

	/// \~chinese
	/// <summary>
	/// 获取ROI高度占竖向像素中的比值。
	/// </summary>
	/// <param name="HeightRatio">
    /// ROI高度占竖向像素中的比值，有效范围为[0, 255]，0为最少像素，255为全部像素。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
    /// Get the height of ROI compare to vertical pixeles.
	/// </summary>
	/// <param name="HeightRatio">
    /// The height of ROI compare to vertical pixeles, valid value range is [0, 255], 0 is minimum pixeles, 2555 is all pixeles.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetROIHeightRatio(unsigned char* HeightRatio) = 0;

	/// \~chinese
	/// <summary>
	/// 设置ROI高度占竖向像素中的比值。
	/// </summary>
	/// <param name="HeightRatio">
    /// ROI高度占竖向像素中的比值，有效范围为[0, 255]，0为最少像素，255为全部像素。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
    /// Set the height of ROI compare to vertical pixeles.
	/// </summary>
	/// <param name="HeightRatio">
    /// The height of ROI compare to vertical pixeles, valid value range is [0, 255], 0 is minimum pixeles, 2555 is all pixeles.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetROIHeightRatio(unsigned char HeightRatio) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取触发源。
	/// </summary>
    /// <param name="TriggerSource">
    /// 通过参考返回，触发源。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get trigger source.
	/// </summary>
    /// <param name="TriggerSource">
    /// Return value by reference, trigger source.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetTriggerSource(MPSizectorS_TriggerSourceType* TriggerSource) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定触发源。
	/// </summary>
    /// <param name="TriggerSource">
    /// 触发源。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set trigger source.
	/// </summary>
    /// <param name="TriggerSource">
    /// Trigger source.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetTriggerSource(MPSizectorS_TriggerSourceType TriggerSource) = 0;

	/// \~chinese
	/// <summary>
	/// 获取基础设置。
	/// </summary>
	/// <param name="BasicSettings">
	/// 通过参考返回，基础设置。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get basic setting.
	/// </summary>
	/// <param name="BasicSettings">
	/// Return value by reference, basic setting.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetBasicSettings(MPSizectorS_BasicSettingsStructType* BasicSettings) = 0;

	/// \~chinese
	/// <summary>
	/// 设定基础设置。
	/// </summary>
	/// <param name="BasicSettings">
	/// 基础设置。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set basic setting.
	/// </summary>
	/// <param name="BasicSettings">
	/// Basic setting.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetBasicSettings(MPSizectorS_BasicSettingsStructType BasicSettings) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光模式。
	/// </summary>
	/// <param name="ExposureMode">
	/// 曝光模式。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get exposure mode.
	/// </summary>
	/// <param name="ExposureMode">
	/// Exposure mode.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetExposureMode(MPSizectorS_ExposureModeType* ExposureMode) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光模式。
	/// </summary>
	/// <param name="ExposureMode">
	/// 曝光模式。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set exposure mode.
	/// </summary>
	/// <param name="ExposureMode">
	/// Exposure mode.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetExposureMode(MPSizectorS_ExposureModeType ExposureMode) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光次数。
	/// </summary>
	/// <param name="ExposureNumber">
	/// 曝光次数。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get exposure number.
	/// </summary>
	/// <param name="ExposureNumber">
	/// Exposure number.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetExposureNumber(unsigned char* ExposureNumber) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光次数,有效范围为[1, 3]。
	/// </summary>
	/// <param name="ExposureNumber">
	/// 曝光次数。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set exposure number, valid value range is [1, 3].
	/// </summary>
	/// <param name="ExposureNumber">
	/// Exposure number.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetExposureNumber(unsigned char ExposureNumber) = 0;

	/// \~chinese
	/// <summary>
	/// 获取自动HDR优先级。
	/// </summary>
	/// <param name="AutoHDRPriority">
	/// 自动HDR优先级。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get Auto HDR priority.
	/// </summary>
	/// <param name="AutoHDRPriority">
	/// Auto HDR priority.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetAutoHDRPriority(unsigned char* AutoHDRPriority) = 0;

	/// \~chinese
	/// <summary>
	/// 设置自动HDR优先级, 取值范围为[0, 7]。
	/// </summary>
	/// <param name="AutoHDRPriority">
	/// 自动HDR优先级。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set Auto HDR priority, valid value range is [0, 7].
	/// </summary>
	/// <param name="AutoHDRPriority">
	/// Auto HDR priority.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetAutoHDRPriority(unsigned char AutoHDRPriority) = 0;

	/// \~chinese
	/// <summary>
	/// 获取自动PHDR质量。
	/// </summary>
	/// <param name="AutoPHDRQuality">
	/// 自动PHDR质量。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get Auto PHDR quality.
	/// </summary>
	/// <param name="AutoPHDRQuality">
	/// Auto PHDR quality.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetAutoPHDRQuality(unsigned char* AutoPHDRQuality) = 0;

	/// \~chinese
	/// <summary>
	/// 设置自动PHDR质量, 取值范围为[0, 100]。
	/// </summary>
	/// <param name="AutoPHDRQuality">
	/// 自动PHDR质量。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set Auto PHDR quality, valid value range is [0, 100].
	/// </summary>
	/// <param name="AutoPHDRQuality">
	/// Auto PHDR quality.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetAutoPHDRQuality(unsigned char AutoPHDRQuality) = 0;

	//Exposure Settings
	
	/// \~chinese
	/// <summary>
	/// 获取基础曝光设置。
	/// </summary>
    /// <param name="ExposureBasicSetting">
    /// 通过参考返回，基础曝光设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure basic setting.
	/// </summary>
    /// <param name="ExposureBasicSetting">
    /// Return value by reference, exposure basic setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExposureBasicSetting(MPSizectorS_ExposureBasicSettingStructType* ExposureBasicSetting) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定基础曝光设置。
	/// </summary>
    /// <param name="ExposureBasicSetting">
    /// 基础曝光设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure basic setting.
	/// </summary>
    /// <param name="ExposureBasicSetting">
    /// Exposure basic setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExposureBasicSetting(MPSizectorS_ExposureBasicSettingStructType ExposureBasicSetting) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取用户增益。
	/// </summary>
    /// <param name="UserGain">
    /// 通过参考返回，用户增益。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get user gain.
	/// </summary>
    /// <param name="UserGain">
    /// Return value by reference, user gain.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetUserGain(unsigned char* UserGain) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定用户增益, 取值范围为[0, 5]。
	/// </summary>
    /// <param name="UserGain">
    /// 用户增益。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set user gain, valid value range is [0, 5].
	/// </summary>
    /// <param name="UserGain">
    /// User gain.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetUserGain(unsigned char UserGain) = 0;

	/// \~chinese
	/// <summary>
	/// 获取3D拍摄第1曝光强度。
	/// </summary>
    /// <param name="ExposureIntensity3D_1st">
    /// 通过参考返回，3D拍摄第1曝光强度。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get 1st exposure intensity for 3D.
	/// </summary>
    /// <param name="ExposureIntensity3D_1st">
    /// Return value by reference, 1st exposure intensity for 3D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExposureIntensity3D_1st(float* ExposureIntensity3D_1st) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定3D拍摄第1曝光强度, 取值范围为[0.1, 100]。
	/// </summary>
    /// <param name="ExposureIntensity3D_1st">
    /// 3D拍摄第1曝光强度。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set 1st exposure intensity for 3D, valid value range is [0.1, 100].
	/// </summary>
    /// <param name="ExposureIntensity3D_1st">
    /// 1st exposure intensity for 3D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExposureIntensity3D_1st(float ExposureIntensity3D_1st) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取3D拍摄第2曝光强度。
	/// </summary>
    /// <param name="ExposureIntensity3D_2nd">
    /// 通过参考返回，3D拍摄第2曝光强度。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get 2nd exposure intensity for 3D.
	/// </summary>
    /// <param name="ExposureIntensity3D_2nd">
    /// Return value by reference, 2nd exposure intensity for 3D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExposureIntensity3D_2nd(float* ExposureIntensity3D_2nd) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定3D拍摄第2曝光强度, 取值范围为[0.1, 100]。
	/// </summary>
    /// <param name="ExposureIntensity3D_2nd">
    /// 3D拍摄第2曝光强度。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set 2nd exposure intensity for 3D, valid value range is [0.1, 100].
	/// </summary>
    /// <param name="ExposureIntensity3D_2nd">
    /// 2nd exposure intensity for 3D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExposureIntensity3D_2nd(float ExposureIntensity3D_2nd) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取3D拍摄第3曝光强度。
	/// </summary>
    /// <param name="ExposureIntensity3D_3rd">
    /// 通过参考返回，3D拍摄第3曝光强度。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get 3rd exposure intensity for 3D.
	/// </summary>
    /// <param name="ExposureIntensity3D_3rd">
    /// Return value by reference, 3rd exposure intensity for 3D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExposureIntensity3D_3rd(float* ExposureIntensity3D_3rd) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定3D拍摄第3曝光强度, 取值范围为[0.1, 100]。
	/// </summary>
    /// <param name="ExposureIntensity3D_3rd">
    /// 3D拍摄第3曝光强度。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set 3rd exposure intensity for 3D, valid value range is [0.1, 100].
	/// </summary>
    /// <param name="ExposureIntensity3D_3rd">
    /// 3rd exposure intensity for 3D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExposureIntensity3D_3rd(float ExposureIntensity3D_3rd) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取2D拍摄曝光强度。
	/// </summary>
    /// <param name="ExposureIntensity2D">
    /// 通过参考返回，2D拍摄曝光强度。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure intensity for 2D.
	/// </summary>
    /// <param name="ExposureIntensity2D">
    /// Return value by reference, exposure intensity for 2D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExposureIntensity2D(float* ExposureIntensity2D) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定2D拍摄曝光强度, 取值范围为[0.1, 100]。
	/// </summary>
    /// <param name="ExposureIntensity2D">
    /// 2D拍摄曝光强度。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure intensity for 2D, valid value range is [0.1, 100].
	/// </summary>
    /// <param name="ExposureIntensity2D">
    /// Exposure intensity for 2D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExposureIntensity2D(float ExposureIntensity2D) = 0;	

	/// \~chinese
	/// <summary>
	/// 获取3D拍摄多头曝光差异模式。
	/// </summary>
    /// <param name="MultiHeadExpoVarMode">
    /// 通过参考返回，3D拍摄多头曝光差异模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get multi head exposure variance mode for 3D.
	/// </summary>
    /// <param name="MultiHeadExpoVarMode">
    /// Return value by reference, multi head exposure variance mode for 3D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMultiHeadExpoVarMode(unsigned char* MultiHeadExpoVarMode) = 0;

	/// \~chinese
	/// <summary>
	/// 设定3D拍摄多头曝光差异模式。
	/// </summary>
    /// <param name="MultiHeadExpoVarMode">
    /// 3D拍摄多头曝光差异模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set multi head exposure variance mode for 3D.
	/// </summary>
    /// <param name="MultiHeadExpoVarMode">
    /// Multi head exposure variance mode for 3D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetMultiHeadExpoVarMode(unsigned char MultiHeadExpoVarMode) = 0;

	/// \~chinese
	/// <summary>
	/// 获取3D拍摄多头曝光差异比例。
	/// </summary>
    /// <param name="MultiHeadExpoVarRatio">
    /// 通过参考返回，3D拍摄多头曝光差异比例。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get multi head exposure variance ratio for 3D.
	/// </summary>
    /// <param name="MultiHeadExpoVarRatio">
    /// Return value by reference, multi head exposure variance ratio for 3D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMultiHeadExpoVarRatio(unsigned char* MultiHeadExpoVarRatio) = 0;

	/// \~chinese
	/// <summary>
	/// 设定3D拍摄多头曝光差异比例。
	/// </summary>
    /// <param name="MultiHeadExpoVarRatio">
    /// 3D拍摄多头曝光差异比例。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set multi head exposure variance ratio for 3D.
	/// </summary>
    /// <param name="MultiHeadExpoVarRatio">
    /// multi head exposure variance ratio for 3D.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetMultiHeadExpoVarRatio(unsigned char MultiHeadExpoVarRatio) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光设置。
	/// </summary>
    /// <param name="ExposureSettings">
    /// 通过参考返回，曝光设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure setting.
	/// </summary>
    /// <param name="ExposureSettings">
    /// Return value by reference, exposure setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExposureSettings(MPSizectorS_ExposureSettingsStructType* ExposureSettings) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定曝光设置。
	/// </summary>
    /// <param name="ExposureSettings">
    /// 曝光设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure setting.
	/// </summary>
    /// <param name="ExposureSettings">
    /// Exposure setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExposureSettings(MPSizectorS_ExposureSettingsStructType ExposureSettings) = 0;

	//External Exposure Settings

	/// \~chinese
	/// <summary>
	/// 获取外部光源使能。
	/// </summary>
    /// <param name="ExternalExposureEnable">
    /// 通过参考返回，外部光源使能设置。Bit 0设置白光使能；Bit 1设置RGB使能；1为开启，0为关闭。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get enable of external light exposure.
	/// </summary>
    /// <param name="ExternalExposureEnable">
    /// Return value by reference, enable of external light exposure setting. Bit 0 for white enable; Bit 1 for RGB enable; 1 : on, 0 : off.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExternalExposureEnable(unsigned char* ExternalExposureEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 设定外部光源使能。
	/// </summary>
    /// <param name="ExternalExposureEnable">
    /// 外部光源使能设置。Bit 0设置白光使能；Bit 1设置RGB使能；1为开启，0为关闭。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set enable of external light exposure.
	/// </summary>
    /// <param name="ExternalExposureEnable">
    /// Enable of external light exposure setting. Bit 0 for white enable; Bit 1 for RGB enable; 1 : on, 0 : off.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExternalExposureEnable(unsigned char ExternalExposureEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取外部光源增益。
	/// </summary>
    /// <param name="ExternalExposureGain">
    /// 通过参考返回，外部光源增益设置。Bit 0 ~ Bit 3设置白光增益；Bit 4 ~ Bit 7设置红光增益；Bit 8 ~ Bit 11设置绿光增益；Bit 12 ~ Bit 15设置蓝光增益。有效范围[0, 4]。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get gain of external light exposure.
	/// </summary>
    /// <param name="ExternalExposureGain">
    /// Return value by reference, gain of external light exposure setting. Bit 0 ~ Bit 3 for white gain; Bit 4 ~ Bit 7 for red gain; Bit 8 ~ Bit 11 for green gain ;Bit 12 ~ Bit 15 for blue gain. Valid value range [0, 4].
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExternalExposureGain(unsigned short* ExternalExposureGain) = 0;

	/// \~chinese
	/// <summary>
	/// 设定外部光源增益。
	/// </summary>
    /// <param name="ExternalExposureGain">
    /// 外部光源增益设置。Bit 0 ~ Bit 3设置白光增益；Bit 4 ~ Bit 7设置红光增益；Bit 8 ~ Bit 11设置绿光增益；Bit 12 ~ Bit 15设置蓝光增益。有效范围[0, 4]。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set gain of external light exposure.
	/// </summary>
    /// <param name="ExternalExposureGain">
    /// Gain of external light exposure setting. Bit 0 ~ Bit 3 for white gain; Bit 4 ~ Bit 7 for red gain; Bit 8 ~ Bit 11 for green gain ;Bit 12 ~ Bit 15 for blue gain. Valid value range [0, 4].
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExternalExposureGain(unsigned short ExternalExposureGain) = 0;

	/// \~chinese
	/// <summary>
	/// 获取外部光源白光曝光时间。
	/// </summary>
    /// <param name="ExternalExposureTimeWhite_us">
    /// 通过参考返回，外部光源白光曝光时间，单位微秒。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure time of external white light.
	/// </summary>
    /// <param name="ExternalExposureTimeWhite_us">
    /// Return value by reference, exposure time of external white light, unit is us.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExternalExposureTimeWhite_us(unsigned short* ExternalExposureTimeWhite_us) = 0;

	/// \~chinese
	/// <summary>
	/// 设定外部光源白光曝光时间。
	/// </summary>
    /// <param name="ExternalExposureTimeWhite_us">
    /// 外部光源白光曝光时间，单位微秒。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure time of external white light.
	/// </summary>
    /// <param name="ExternalExposureTimeWhite_us">
    /// Exposure time of external white light, unit is us.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExternalExposureTimeWhite_us(unsigned short ExternalExposureTimeWhite_us) = 0;

	/// \~chinese
	/// <summary>
	/// 获取外部光源红光曝光时间。
	/// </summary>
    /// <param name="ExternalExposureTimeRed_us">
    /// 通过参考返回，外部光源红光曝光时间，单位微秒。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure time of external red light.
	/// </summary>
    /// <param name="ExternalExposureTimeRed_us">
    /// Return value by reference, exposure time of external red light, unit is us.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExternalExposureTimeRed_us(unsigned short* ExternalExposureTimeRed_us) = 0;

	/// \~chinese
	/// <summary>
	/// 设定外部光源红光曝光时间。
	/// </summary>
    /// <param name="ExternalExposureTimeRed_us">
    /// 外部光源红光曝光时间，单位微秒。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure time of external red light.
	/// </summary>
    /// <param name="ExternalExposureTimeRed_us">
    /// Exposure time of external red light, unit is us.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExternalExposureTimeRed_us(unsigned short ExternalExposureTimeRed_us) = 0;

	/// \~chinese
	/// <summary>
	/// 获取外部光源绿光曝光时间。
	/// </summary>
    /// <param name="ExternalExposureTimeGreen_us">
    /// 通过参考返回，外部光源绿光曝光时间，单位微秒。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure time of external green light.
	/// </summary>
    /// <param name="ExternalExposureTimeGreen_us">
    /// Return value by reference, exposure time of external green light, unit is us.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExternalExposureTimeGreen_us(unsigned short* ExternalExposureTimeGreen_us) = 0;

	/// \~chinese
	/// <summary>
	/// 设定外部光源绿光曝光时间。
	/// </summary>
    /// <param name="ExternalExposureTimeGreen_us">
    /// 外部光源绿光曝光时间，单位微秒。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure time of external green light.
	/// </summary>
    /// <param name="ExternalExposureTimeGreen_us">
    /// Exposure time of external green light, unit is us.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExternalExposureTimeGreen_us(unsigned short ExternalExposureTimeGreen_us) = 0;

	/// \~chinese
	/// <summary>
	/// 获取外部光源蓝光曝光时间。
	/// </summary>
    /// <param name="ExternalExposureTimeBlue_us">
    /// 通过参考返回，外部光源蓝光曝光时间，单位微秒。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure time of external blue light.
	/// </summary>
    /// <param name="ExternalExposureTimeBlue_us">
    /// Return value by reference, exposure time of external blue light, unit is us.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExternalExposureTimeBlue_us(unsigned short* ExternalExposureTimeBlue_us) = 0;

	/// \~chinese
	/// <summary>
	/// 设定外部光源蓝光曝光时间。
	/// </summary>
    /// <param name="ExternalExposureTimeBlue_us">
    /// 外部光源蓝光曝光时间，单位微秒。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure time of external blue light.
	/// </summary>
    /// <param name="ExternalExposureTimeBlue_us">
    /// Exposure time of external blue light, unit is us.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExternalExposureTimeBlue_us(unsigned short ExternalExposureTimeBlue_us) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取外部光源曝光设置。
	/// </summary>
    /// <param name="ExternalExposureTimeBlue_us">
    /// 通过参考返回，外部光源曝光设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure setting for external light.
	/// </summary>
    /// <param name="ExternalExposureTimeBlue_us">
    /// Return value by reference, exposure setting for external light.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExternalExposureSettings(MPSizectorS_ExternalExposureSettingsStructType* ExternalExposureSettings) = 0;

	/// \~chinese
	/// <summary>
	/// 设定外部光源曝光设置。
	/// </summary>
    /// <param name="ExternalExposureTimeBlue_us">
    /// 外部光源曝光设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure setting for external light.
	/// </summary>
    /// <param name="ExternalExposureTimeBlue_us">
    /// Exposure setting for external light.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExternalExposureSettings(MPSizectorS_ExternalExposureSettingsStructType ExternalExposureSettings) = 0;

	//Reconstruction Settings

	/// \~chinese
	/// <summary>
	/// 获取过曝剔除阈值(Custom模式)。
	/// </summary>
    /// <param name="OverExposureFilterThreshold">
    /// 通过参考返回，过曝剔除阈值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get over-exposure filter threshold(custom mode).
	/// </summary>
    /// <param name="OverExposureFilterThreshold">
    /// Return value by reference, over-exposure filter threshold.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetOverExposureFilterThreshold_Custom(unsigned char* OverExposureFilterThreshold) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取过曝剔除阈值。
	/// </summary>
    /// <param name="OverExposureFilterThreshold">
    /// 通过参考返回，过曝剔除阈值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get over-exposure filter threshold.
	/// </summary>
    /// <param name="OverExposureFilterThreshold">
    /// Return value by reference, over-exposure filter threshold.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetOverExposureFilterThreshold(unsigned char* OverExposureFilterThreshold) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定过曝剔除阈值, 取值范围为[0, 16]或254,其中254表示自动模式。
	/// </summary>
    /// <param name="OverExposureFilterThreshold">
    /// 过曝剔除阈值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set over-exposure filter threshold, valid value range is [0, 16] or 254.
	/// </summary>
    /// <param name="OverExposureFilterThreshold">
    /// Over-exposure filter threshold.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetOverExposureFilterThreshold(unsigned char OverExposureFilterThreshold) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取有效点阈值0。
	/// </summary>
    /// <param name="ValidPointThreshold0">
    /// 通过参考返回，有效点阈值0。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get valid point threshold 0.
	/// </summary>
    /// <param name="ValidPointThreshold0">
    /// Return value by reference, valid point threshold 0.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetValidPointThreshold0(unsigned char* ValidPointThreshold0) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定有效点阈值0, 取值范围为[0,100]。
	/// </summary>
    /// <param name="ValidPointThreshold0">
    /// 有效点阈值0。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set valid point threshold 0, valid value range is [0, 100].
	/// </summary>
    /// <param name="ValidPointThreshold0">
    /// Valid point threshold 0.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetValidPointThreshold0(unsigned char ValidPointThreshold0) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取有效点阈值1。
	/// </summary>
    /// <param name="ValidPointThreshold1">
    /// 通过参考返回，有效点阈值1。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get valid point threshold 1.
	/// </summary>
    /// <param name="ValidPointThreshold1">
    /// Return value by reference, valid point threshold 1.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetValidPointThreshold1(unsigned char* ValidPointThreshold1) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定有效点阈值1, 取值范围为[0,100]。
	/// </summary>
    /// <param name="ValidPointThreshold1">
    /// 有效点阈值1。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set valid point threshold 1, valid value range is [0, 100].
	/// </summary>
    /// <param name="ValidPointThreshold1">
    /// Valid point threshold 1.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetValidPointThreshold1(unsigned char ValidPointThreshold1) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取飞点剔除阈值0。
	/// </summary>
    /// <param name="BurrFilterThreshold0">
    /// 通过参考返回，飞点剔除阈值0。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get burr filter threshold 0.
	/// </summary>
    /// <param name="BurrFilterThreshold0">
    /// Return value by reference, burr filter threshold 0.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetBurrFilterThreshold0(unsigned char* BurrFilterThreshold0) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定飞点剔除阈值0, 取值范围为[0,100]。
	/// </summary>
    /// <param name="BurrFilterThreshold0">
    /// 飞点剔除阈值0。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set burr filter threshold 0, valid value range is [0, 100].
	/// </summary>
    /// <param name="BurrFilterThreshold0">
    /// Burr filter threshold 0.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetBurrFilterThreshold0(unsigned char BurrFilterThreshold0) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取飞点剔除阈值1。
	/// </summary>
    /// <param name="BurrFilterThreshold1">
    /// 通过参考返回，飞点剔除阈值1。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get burr filter threshold 1.
	/// </summary>
    /// <param name="BurrFilterThreshold1">
    /// Return value by reference, burr filter threshold 1.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetBurrFilterThreshold1(unsigned char* BurrFilterThreshold1) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定飞点剔除阈值1, 取值范围为[0,100]。
	/// </summary>
    /// <param name="BurrFilterThreshold1">
    /// 飞点剔除阈值1。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set burr filter threshold 1, valid value range is [0, 100].
	/// </summary>
    /// <param name="BurrFilterThreshold1">
    /// Burr filter threshold 1.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetBurrFilterThreshold1(unsigned char BurrFilterThreshold1) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取预处理迭代次数。
	/// </summary>
    /// <param name="PreProcessLoopNum">
    /// 通过参考返回，预处理迭代次数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get pre-process loop num.
	/// </summary>
    /// <param name="PreProcessLoopNum">
    /// Return value by reference, pre-process loop num.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetPreProcessLoopNum(unsigned char* PreProcessLoopNum) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定预处理迭代次数, 取值范围为[0,5]。
	/// </summary>
    /// <param name="PreProcessLoopNum">
    /// 预处理迭代次数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set pre-process loop num, valid value range is [0, 5].
	/// </summary>
    /// <param name="PreProcessLoopNum">
    /// Pre-process loop num.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetPreProcessLoopNum(unsigned char PreProcessLoopNum) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取预处理阈值。
	/// </summary>
    /// <param name="ProcessThreshold">
    /// 通过参考返回，预处理阈值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get pre-process threshold.
	/// </summary>
    /// <param name="ProcessThreshold">
    /// Return value by reference, pre-process threshold.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetPreProcessThreshold(unsigned char* ProcessThreshold) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定预处理阈值, 取值范围为[0,100]。
	/// </summary>
    /// <param name="ProcessThreshold">
    /// 预处理阈值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set pre-process threshold, valid value range is [0, 100].
	/// </summary>
    /// <param name="ProcessThreshold">
    /// Pre-process threshold.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetPreProcessThreshold(unsigned char ProcessThreshold) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取预处理预设模式。
	/// </summary>
    /// <param name="Mode">
    /// 预处理预设模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get pre-process preset mode.
	/// </summary>
    /// <param name="Mode">
    /// Pre-process preset mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetPreProcess_PresetMode(MPSizectorS_HardwarePreprocessModeType* Mode) = 0;

	/// \~chinese
	/// <summary>
	/// 设置预处理预设模式。
	/// </summary>
    /// <param name="Mode">
    /// 预处理预设模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set pre-process preset mode.
	/// </summary>
    /// <param name="Mode">
    /// Pre-process preset mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetPreProcess_PresetMode(MPSizectorS_HardwarePreprocessModeType Mode) = 0;

	/// \~chinese
	/// <summary>
	/// 获取飞点过滤预设模式。
	/// </summary>
    /// <param name="Mode">
    /// 飞点过滤预设模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get burr-filter preset mode.
	/// </summary>
    /// <param name="Mode">
    /// Burr-filter preset mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetBurrFilter_PresetMode(MPSizectorS_HardwarePreprocessModeType* Mode) = 0;

	/// \~chinese
	/// <summary>
	/// 设置飞点过滤预设模式。
	/// </summary>
    /// <param name="Mode">
    /// 飞点过滤预设模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set burr-filter preset mode.
	/// </summary>
    /// <param name="Mode">
    /// Burr-filter preset mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetBurrFilter_PresetMode(MPSizectorS_HardwarePreprocessModeType Mode) = 0;

	/// \~chinese
	/// <summary>
	/// 获取有效点阈值预设模式。
	/// </summary>
    /// <param name="Mode">
    /// 有效点阈值预设模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get valid-point-threshold preset mode.
	/// </summary>
    /// <param name="Mode">
    /// Valid-point-threshold preset mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetValidPointThreshold_PresetMode(MPSizectorS_HardwarePreprocessModeType* Mode) = 0;

	/// \~chinese
	/// <summary>
	/// 设置有效点阈值预设模式。
	/// </summary>
    /// <param name="Mode">
    /// 有效点阈值预设模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set valid-point-threshold preset mode.
	/// </summary>
    /// <param name="Mode">
    /// Valid-point-threshold preset mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetValidPointThreshold_PresetMode(MPSizectorS_HardwarePreprocessModeType Mode) = 0;

	/// \~chinese
	/// <summary>
	/// 获取重构设置。
	/// </summary>
    /// <param name="ReconstructionSettings">
    /// 通过参考返回，重构设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get reconstruction settings.
	/// </summary>
    /// <param name="ReconstructionSettings">
    /// Return value by reference, reconstruction settings.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetReconstructionSettings(MPSizectorS_ReconstructionSettingsStructType* ReconstructionSettings) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定重构设置。
	/// </summary>
    /// <param name="ReconstructionSettings">
    /// 重构设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set reconstruction settings.
	/// </summary>
    /// <param name="ReconstructionSettings">
    /// Reconstruction settings.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetReconstructionSettings(MPSizectorS_ReconstructionSettingsStructType ReconstructionSettings) = 0;

	//Multi Head Settings

	/// \~chinese
	/// <summary>
	/// 获取多头投影模式设置。
	/// </summary>
    /// <param name="ProjectionMode">
    /// 通过参考返回，多头投影模式设置。Bit 0设置投影0的使能；Bit 1设置投影1的使能；Bit 2设置投影2的使能；Bit 3设置投影3的使能；1为开启，0为关闭。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get multiple projection mode settings.
	/// </summary>
    /// <param name="ProjectionMode">
    /// Return value by reference, multiple projection mode settings. Bit 0 for projecting 0 enable;  Bit 1 for projecting 1 enable;  Bit 2 for projecting 2 enable;  Bit 3 for projecting 3 enable; 1 : on, 0 : off.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetProjectionMode(unsigned char* ProjectionMode) = 0;

	/// \~chinese
	/// <summary>
	/// 设定多头投影模式设置。
	/// </summary>
    /// <param name="ProjectionMode">
    /// 多头投影模式设置。Bit 0设置投影0的使能；Bit 1设置投影1的使能；Bit 2设置投影2的使能；Bit 3设置投影3的使能；1为开启，0为关闭。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set multiple projection mode settings.
	/// </summary>
    /// <param name="ProjectionMode">
    /// Multiple projection mode settings. Bit 0 for projecting 0 enable;  Bit 1 for projecting 1 enable;  Bit 2 for projecting 2 enable;  Bit 3 for projecting 3 enable; 1 : on, 0 : off.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetProjectionMode(unsigned char ProjectionMode) = 0;

	/// \~chinese
	/// <summary>
	/// 获取多头融合参数0设置。
	/// </summary>
    /// <param name="MergeParam0">
    /// 通过参考返回，多头融合参数0设置。更大的值将增大该因素的影响。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get multiple projection merge parameter 0 settings.
	/// </summary>
    /// <param name="MergeParam0">
    /// Return value by reference, multiple projection merge parameter 0 settings. Valid value is [0, 7]. Higher value results higher affect of this factor.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMergeParam0(unsigned char* MergeParam0) = 0;

	/// \~chinese
	/// <summary>
	/// 设定多头融合参数0设置。
	/// </summary>
    /// <param name="MergeParam0">
    /// 多头融合参数0设置。更大的值将增大该因素的影响。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set multiple projection merge parameter 0 settings.
	/// </summary>
    /// <param name="MergeParam0">
    /// Multiple projection merge parameter 0 settings. Valid value is [0, 7]. Higher value results higher affect of this factor.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetMergeParam0(unsigned char MergeParam0) = 0;

	/// \~chinese
	/// <summary>
	/// 获取多头融合参数1设置。
	/// </summary>
    /// <param name="MergeParam1">
    /// 通过参考返回，多头融合参数1设置。更大的值将增大该因素的影响。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get multiple projection merge parameter 1 settings.
	/// </summary>
    /// <param name="MergeParam1">
    /// Return value by reference, multiple projection merge parameter 1 settings. Valid value is [0, 7]. Higher value results higher affect of this factor.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMergeParam1(unsigned char* MergeParam1) = 0;

	/// \~chinese
	/// <summary>
	/// 设定多头融合参数1设置。
	/// </summary>
    /// <param name="MergeParam1">
    /// 多头融合参数1设置。更大的值将增大该因素的影响。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set multiple projection merge parameter 1 settings.
	/// </summary>
    /// <param name="MergeParam1">
    /// Multiple projection merge parameter 1 settings. Valid value is [0, 7]. Higher value results higher affect of this factor.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetMergeParam1(unsigned char MergeParam1) = 0;

	/// \~chinese
	/// <summary>
	/// 获取多头融合参数2设置。
	/// </summary>
    /// <param name="MergeParam2">
    /// 通过参考返回，多头融合参数2设置。更大的值将增大该因素的影响。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get multiple projection merge parameter 2 settings.
	/// </summary>
    /// <param name="MergeParam2">
    /// Return value by reference, multiple projection merge parameter 2 settings. Valid value is [0, 7]. Higher value results higher affect of this factor.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMergeParam2(unsigned char* MergeParam2) = 0;

	/// \~chinese
	/// <summary>
	/// 设定多头融合参数2设置。
	/// </summary>
    /// <param name="MergeParam2">
    /// 多头融合参数2设置。更大的值将增大该因素的影响。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set multiple projection merge parameter 2 settings.
	/// </summary>
    /// <param name="MergeParam2">
    /// Multiple projection merge parameter 2 settings. Valid value is [0, 7]. Higher value results higher affect of this factor.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetMergeParam2(unsigned char MergeParam2) = 0;

	/// \~chinese
	/// <summary>
	/// 获取多头融合参数3设置。
	/// </summary>
    /// <param name="MergeParam3">
    /// 通过参考返回，多头融合参数3设置。更大的值将增大该因素的影响。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get multiple projection merge parameter 3 settings.
	/// </summary>
    /// <param name="MergeParam3">
    /// Return value by reference, multiple projection merge parameter 3 settings. Valid value is [0, 7]. Higher value results higher affect of this factor.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMergeParam3(unsigned char* MergeParam3) = 0;

	/// \~chinese
	/// <summary>
	/// 设定多头融合参数3设置。
	/// </summary>
    /// <param name="MergeParam3">
    /// 多头融合参数3设置。更大的值将增大该因素的影响。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set multiple projection merge parameter 3 settings.
	/// </summary>
    /// <param name="MergeParam3">
    /// Multiple projection merge parameter 3 settings. Valid value is [0, 7]. Higher value results higher affect of this factor.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetMergeParam3(unsigned char MergeParam3) = 0;

	/// \~chinese
	/// <summary>
	/// 获取多头融合阈值设置。
	/// </summary>
    /// <param name="MergeThreshold">
    /// 通过参考返回，多头融合阈值设置。有效范围为[0, 7]。更大的值将减少参与融合的头的数量。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get multiple projection merge threshold settings.
	/// </summary>
    /// <param name="MergeThreshold">
    /// Return value by reference, multiple projection merge threshold settings. Valid value is [0, 7]. Higher value results less heads to participate in merge.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMergeThreshold(unsigned char* MergeThreshold) = 0;

	/// \~chinese
	/// <summary>
	/// 设定多头融合阈值设置。
	/// </summary>
    /// <param name="MergeThreshold">
    /// 多头融合阈值设置。有效范围为[0, 7]。更大的值将减少参与融合的头的数量。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set multiple projection merge threshold settings.
	/// </summary>
    /// <param name="MergeThreshold">
    /// Multiple projection merge threshold settings. Valid value is [0, 7]. Higher value results less heads to participate in merge.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetMergeThreshold(unsigned char MergeThreshold) = 0;

	/// \~chinese
	/// <summary>
	/// 获取多头融合数量设置。
	/// </summary>
    /// <param name="MergeNumber">
    /// 通过参考返回，多头融合数量设置。有效范围为[1, 4]。更大的值将增加参与融合的头的数量。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get multiple projection merge number settings.
	/// </summary>
    /// <param name="MergeNumber">
    /// Return value by reference, multiple projection merge number settings. Valid value is [1, 4]. Higher value results more heads to participate in merge.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMergeNumber(unsigned char* MergeNumber) = 0;

	/// \~chinese
	/// <summary>
	/// 设定多头融合数量设置。
	/// </summary>
    /// <param name="MergeNumber">
    /// 多头融合数量设置。有效范围为[1, 4]。更大的值将增加参与融合的头的数量。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set multiple projection merge number settings.
	/// </summary>
    /// <param name="MergeNumber">
    /// Multiple projection merge number settings. Valid value is [0, 7]. Higher value results more heads to participate in merge.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetMergeNumber(unsigned char MergeNumber) = 0;

	/// \~chinese
	/// <summary>
	/// 获取多头重构设置。
	/// </summary>
    /// <param name="MultiHeadSettings">
    /// 通过参考返回，多头重构设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get reconstruction setting for multiple projecting.
	/// </summary>
    /// <param name="MultiHeadSettings">
    /// Return value by reference, reconstruction setting for multiple projecting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMultiHeadSettings(MPSizectorS_MultiHeadSettingsStructType* MultiHeadSettings) = 0;

	/// \~chinese
	/// <summary>
	/// 设定多头重构设置。
	/// </summary>
    /// <param name="MultiHeadSettings">
    /// 多头重构设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set reconstruction setting for multiple projecting.
	/// </summary>
    /// <param name="MultiHeadSettings">
    /// Reconstruction setting for multiple projecting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetMultiHeadSettings(MPSizectorS_MultiHeadSettingsStructType MultiHeadSettings) = 0;

	//Post Process
	
	/// \~chinese
	/// <summary>
	/// 获取数据输出模式。
	/// </summary>
    /// <param name="DataOutMode">
    /// 通过参考返回，数据输出模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get data output mode.
	/// </summary>
    /// <param name="DataOutMode">
    /// Return value by reference, data output mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetDataOutMode(MPSizectorS_DataOutModeType* DataOutMode) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定数据输出模式。
	/// </summary>
    /// <param name="DataOutMode">
    /// 数据输出模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set data output mode.
	/// </summary>
    /// <param name="DataOutMode">
    /// Data output mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetDataOutMode(MPSizectorS_DataOutModeType DataOutMode) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取用户旋转平移矩阵使能状态。
	/// </summary>
    /// <param name="UserRTMatrixEnableState">
    /// 通过参考返回，用户旋转平移矩阵使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get user RT matrix enable state.
	/// </summary>
    /// <param name="UserRTMatrixEnableState">
    /// Return value by reference, user RT matrix enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetUserRTMatrixEnableState(bool* UserRTMatrixEnableState) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定用户旋转平移矩阵使能状态。
	/// </summary>
    /// <param name="UserRTMatrixEnableState">
    /// 用户旋转平移矩阵使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set user RT matrix enable state.
	/// </summary>
    /// <param name="UserRTMatrixEnableState">
    /// User RT matrix enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetUserRTMatrixEnableState(bool UserRTMatrixEnableState) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取用户旋转平移矩阵。
	/// </summary>
    /// <param name="UserRTMatrix">
    /// 通过参考返回，用户旋转平移矩阵。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get user RT matrix.
	/// </summary>
    /// <param name="UserRTMatrix">
    /// Return value by reference, user RT matrix.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetUserRTMatrix(MPSizectorS_RTMatrixStructType* UserRTMatrix) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定用户旋转平移矩阵。
	/// </summary>
    /// <param name="UserRTMatrix">
    /// 用户旋转平移矩阵。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set user RT matrix.
	/// </summary>
    /// <param name="UserRTMatrix">
    /// User RT matrix.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetUserRTMatrix(MPSizectorS_RTMatrixStructType UserRTMatrix) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取定点数映射设置。
	/// </summary>
    /// <param name="PointScaleSetting">
    /// 通过参考返回，定点数映射设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get point scale setting.
	/// </summary>
    /// <param name="PointScaleSetting">
    /// Return value by reference, point scale setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetPointScaleSetting(MPSizectorS_PointScaleSettingStructType* PointScaleSetting) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定定点数映射设置。
	/// </summary>
    /// <param name="PointScaleSetting">
    /// 定点数映射设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set point scale setting.
	/// </summary>
    /// <param name="PointScaleSetting">
    /// Point scale setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetPointScaleSetting(MPSizectorS_PointScaleSettingStructType PointScaleSetting) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取范围检查使能状态。
	/// </summary>
    /// <param name="RangeCheckEnableState">
    /// 通过参考返回，范围检查使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get range check enable state.
	/// </summary>
    /// <param name="RangeCheckEnableState">
    /// Return value by reference, range check enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetRangeCheckEnableState(bool* RangeCheckEnableState) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定范围检查使能状态。
	/// </summary>
    /// <param name="RangeCheckEnableState">
    /// 范围检查使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set range check enable state.
	/// </summary>
    /// <param name="RangeCheckEnableState">
    /// Range check enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetRangeCheckEnableState(bool RangeCheckEnableState) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取范围检查设置。
	/// </summary>
    /// <param name="RangeCheckSetting">
    /// 通过参考返回，范围检查设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get range check setting.
	/// </summary>
    /// <param name="RangeCheckSetting">
    /// Return value by reference, range check setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetRangeCheckSetting(MPSizectorS_RangeCheckSettingStructType* RangeCheckSetting) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定范围检查设置。
	/// </summary>
    /// <param name="RangeCheckSetting">
    /// 范围检查设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set range check setting.
	/// </summary>
    /// <param name="RangeCheckSetting">
    /// Range check setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetRangeCheckSetting(MPSizectorS_RangeCheckSettingStructType RangeCheckSetting) = 0;

	/// \~chinese
	/// <summary>
	/// 获取后处理设置。
	/// </summary>
    /// <param name="PostProcessSettings">
    /// 通过参考返回，后处理设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get post-process settings.
	/// </summary>
    /// <param name="PostProcessSettings">
    /// Return value by reference, post-process settings.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetPostProcessSettings(MPSizectorS_PostProcessSettingsStructType* PostProcessSettings) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定后处理设置。
	/// </summary>
    /// <param name="PostProcessSettings">
    /// 后处理设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set post-process settings.
	/// </summary>
    /// <param name="PostProcessSettings">
    /// Post-process settings.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetPostProcessSettings(MPSizectorS_PostProcessSettingsStructType PostProcessSettings) = 0;

	//IO Setting
	
	/// \~chinese
	/// <summary>
	/// 获取输出引脚寄存器值。
	/// </summary>
    /// <param name="EXTIOOutput">
    /// 通过参考返回，输出引脚寄存器值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get output pin register value.
	/// </summary>
    /// <param name="EXTIOOutput">
    /// Return value by reference, output pin register value.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetEXTIOOutput(unsigned char* EXTIOOutput) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定输出引脚寄存器值。
	/// </summary>
    /// <param name="EXTIOOutput">
    /// 输出引脚寄存器值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set output pin register value.
	/// </summary>
    /// <param name="EXTIOOutput">
    /// Output pin register value.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetEXTIOOutput(unsigned char EXTIOOutput) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取输出引脚0设置。
	/// </summary>
    /// <param name="EXTIOO0Setting">
    /// 通过参考返回，输出引脚0设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get output pin 0 setting.
	/// </summary>
    /// <param name="EXTIOO0Setting">
    /// Return value by reference, output pin 0 setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetEXTIO0Setting(MPSizectorS_OutputPinSettingStructType* EXTIOO0Setting) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定输出引脚0设置。
	/// </summary>
    /// <param name="EXTIOO0Setting">
    /// 输出引脚0设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set output pin 0 setting.
	/// </summary>
    /// <param name="EXTIOO0Setting">
    /// output pin 0 setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetEXTIO0Setting(MPSizectorS_OutputPinSettingStructType EXTIOO0Setting) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取输出引脚1设置。
	/// </summary>
    /// <param name="EXTIOO1Setting">
    /// 通过参考返回，输出引脚1设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get output pin 1 setting.
	/// </summary>
    /// <param name="EXTIOO1Setting">
    /// Return value by reference, output pin 1 setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetEXTIO1Setting(MPSizectorS_OutputPinSettingStructType* EXTIOO1Setting) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定输出引脚1设置。
	/// </summary>
    /// <param name="EXTIOO1Setting">
    /// 输出引脚1设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set output pin 1 setting.
	/// </summary>
    /// <param name="EXTIOO1Setting">
    /// Output pin 1 setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetEXTIO1Setting(MPSizectorS_OutputPinSettingStructType EXTIOO1Setting) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取硬件触发设置。
	/// </summary>
    /// <param name="HWTriggerSeting">
    /// 通过参考返回，硬件触发设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get hardware trigger setting.
	/// </summary>
    /// <param name="HWTriggerSeting">
    /// Return value by reference, hardware trigger setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetHWTriggerSetting(MPSizectorS_HWTriggerSettingStructType* HWTriggerSeting) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定硬件触发设置。
	/// </summary>
    /// <param name="HWTriggerSeting">
    /// 硬件触发设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set hardware trigger setting.
	/// </summary>
    /// <param name="HWTriggerSeting">
    /// Hardware trigger setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetHWTriggerSetting(MPSizectorS_HWTriggerSettingStructType HWTriggerSeting) = 0;

	/// \~chinese
	/// <summary>
	/// 获取输入引脚0设置。
	/// </summary>
    /// <param name="IOSettings">
    /// 通过参考返回，输入引脚0设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get input pin 0 setting.
	/// </summary>
    /// <param name="IOSettings">
    /// Return value by reference, input pin 0 setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetIOSettings(MPSizectorS_IOSettingsStructType* IOSettings) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定输入引脚0设置。
	/// </summary>
    /// <param name="IOSettings">
    /// 输入引脚0设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set input pin 0 setting.
	/// </summary>
    /// <param name="IOSettings">
    /// Input pin 0 setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetIOSettings(MPSizectorS_IOSettingsStructType IOSettings) = 0;
	
	//General Setting
	
	/// \~chinese
	/// <summary>
	/// 获取自动休眠使能状态。
	/// </summary>
    /// <param name="AutoSleepEnableState">
    /// 通过参考返回，自动休眠使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get auto-sleep enable state.
	/// </summary>
    /// <param name="AutoSleepEnableState">
    /// Return value by reference, auto-sleep enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetAutoSleepEnableState(bool* AutoSleepEnableState) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定自动休眠使能状态。
	/// </summary>
    /// <param name="AutoSleepEnableState">
    /// 自动休眠使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set auto-sleep enable state.
	/// </summary>
    /// <param name="AutoSleepEnableState">
    /// Auto-sleep enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetAutoSleepEnableState(bool AutoSleepEnableState) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取自动休眠延时。
	/// </summary>
    /// <param name="AutoSleepDelayMS">
    /// 通过参考返回，自动休眠延时。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get auto-sleep delay.
	/// </summary>
    /// <param name="AutoSleepDelayMS">
    /// Return value by reference, auto-sleep delay.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetAutoSleepDelayMS(unsigned short* AutoSleepDelayMS) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定自动休眠延时。
	/// </summary>
    /// <param name="AutoSleepDelayMS">
    /// 自动休眠延时。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set auto-sleep delay.
	/// </summary>
    /// <param name="AutoSleepDelayMS">
    /// Auto-sleep delay.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetAutoSleepDelayMS(unsigned short AutoSleepDelayMS) = 0;

	/// \~chinese
	/// <summary>
	/// 获取通用设置。
	/// </summary>
    /// <param name="GeneralSettings">
    /// 通过参考返回，通用设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get general setting.
	/// </summary>
    /// <param name="GeneralSettings">
    /// Return value by reference, general setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetGeneralSettings(MPSizectorS_GeneralSettingsStructType* GeneralSettings) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设定通用设置。
	/// </summary>
    /// <param name="GeneralSettings">
    /// 通用设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set general setting.
	/// </summary>
    /// <param name="GeneralSettings">
    /// General setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetGeneralSettings(MPSizectorS_GeneralSettingsStructType GeneralSettings) = 0;
	
	//All Settings

	/// \~chinese
	/// <summary>
	/// 获取所有设置。
	/// </summary>
	/// <param name="Settings">
	/// 通过参考返回，相机所有设置。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get all settings.
	/// </summary>
	/// <param name="Settings">
	/// Return value by reference, all settings.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetSettings(MPSizectorS_SettingsStructType* Settings) = 0;

	/// \~chinese
	/// <summary>
	/// 设定所有设置设置。
	/// </summary>
	/// <param name="Settings">
	/// 所有设置。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set all settings.
	/// </summary>
	/// <param name="Settings">
	/// All settings.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetSettings(MPSizectorS_SettingsStructType Settings) = 0;

	//Flash operations
	
	/// \~chinese
	/// <summary>
	/// 获取FlashROM中保存的设置。
	/// </summary>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get settings saved in FlashROM.
	/// </summary>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetDefaultSettings(MPSizectorS_SettingsStructType* Settings) = 0;

	/// \~chinese
	/// <summary>
	/// 将当前设置保存至FlashROM。将在设备上电时被调用。
	/// </summary>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Save current setting to FlashROM. It will be applied when device power up.
	/// </summary>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SaveSettingsAsDefault(void) = 0;

	/// \~chinese
	/// <summary>
	/// 调用FlashROM中保存的设置。
	/// </summary>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Apply the setting in FlashROM.
	/// </summary>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool LoadDefaultSettings(void) = 0;

	//GetCalibParam
	
	/// \~chinese
	/// <summary>
	/// 获取标定参数结构体
	/// </summary>
	/// <param name="CalibParam">
    /// 标定参数结构体。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get struct of the calibration param.
	/// </summary>
	/// <param name="CalibParam">
    /// Struct of the calibration
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetCalibParamStruct(MPSizectorS_CalibParamStructType* CalibParam) = 0;

	/// \~chinese
	/// <summary>
	/// 获取标定参数结构体(以相机中心为坐标系)
	/// </summary>
	/// <param name="CalibParam">
    /// 标定参数结构体。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get struct of the calibration param(use the center of the camera as the coordinate system).
	/// </summary>
	/// <param name="CalibParam">
    /// Struct of the calibration
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetCalibParamStruct_CameraAsOrigin(MPSizectorS_CalibParamStructType* CalibParam) = 0;

	//Data Tag
	
	/// \~chinese
	/// <summary>
	/// 获取数据标签。
	/// </summary>
    /// <param name="DataTag">
    /// 通过参考返回，数据标签。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get data tag.
	/// </summary>
    /// <param name="DataTag">
    /// Return value by reference, data tag.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetDataTag(unsigned short* DataTag) = 0; 
	
	/// \~chinese
	/// <summary>
	/// 设定数据标签。
	/// </summary>
    /// <param name="DataTag">
    /// 数据标签。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set data tag.
	/// </summary>
    /// <param name="DataTag">
    /// Data tag.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetDataTag(unsigned short DataTag) = 0;

	//States
	
	/// \~chinese
	/// <summary>
	/// 获取输入引脚寄存器值。
	/// </summary>
    /// <param name="EXTIOInput">
    /// 通过参考返回，输入引脚寄存器值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get input pin register value.
	/// </summary>
    /// <param name="EXTIOInput">
    /// Return value by reference, input pin register value.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetEXTIOInput(unsigned char* EXTIOInput) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取核心温度反馈信息。
	/// </summary>
    /// <param name="TempCore">
    /// 通过参考返回，核心温度反馈信息。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get core temperature feedback information.
	/// </summary>
    /// <param name="TempCore">
    /// Return value by reference, core temperature feedback information.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetTempCore(MPSizectorS_TemperatureFeedbackStructType* TempCore) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取温度传感器0反馈信息。
	/// </summary>
    /// <param name="Temp0">
    /// 通过参考返回，温度传感器0反馈信息。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get temperature sensor 0 feedback information.
	/// </summary>
    /// <param name="Temp0">
    /// Return value by reference, temperature sensor 0 feedback information.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetTemp0(MPSizectorS_TemperatureFeedbackStructType* Temp0) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取温度传感器1反馈信息。
	/// </summary>
    /// <param name="Temp1">
    /// 通过参考返回，温度传感器1反馈信息。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get temperature sensor 1 feedback information.
	/// </summary>
    /// <param name="Temp1">
    /// Return value by reference, temperature sensor 1 feedback information.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetTemp1(MPSizectorS_TemperatureFeedbackStructType* Temp1) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取温度传感器2反馈信息。
	/// </summary>
    /// <param name="Temp2">
    /// 通过参考返回，温度传感器2反馈信息。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get temperature sensor 2 feedback information.
	/// </summary>
    /// <param name="Temp2">
    /// Return value by reference, temperature sensor 2 feedback information.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetTemp2(MPSizectorS_TemperatureFeedbackStructType* Temp2) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取设备启动时间。
	/// </summary>
    /// <param name="StartUpTimeMS">
    /// 通过参考返回，设备启动时间。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get device start-up time.
	/// </summary>
    /// <param name="StartUpTimeMS">
    /// Return value by reference, device start-up time.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetStartUpTimeMS(unsigned int* StartUpTimeMS) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取设备连接时间。
	/// </summary>
    /// <param name="ConnectionTimeMS">
    /// 通过参考返回，设备连接时间。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get device connection time.
	/// </summary>
    /// <param name="ConnectionTimeMS">
    /// Return value by reference, device connection time.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetConnectionTimeMS(unsigned int* ConnectionTimeMS) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取拍摄计数。
	/// </summary>
    /// <param name="SnapCnt">
    /// 通过参考返回，拍摄计数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get snap count.
	/// </summary>
    /// <param name="SnapCnt">
    /// Return value by reference, snap count.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetSnapCnt(unsigned int* SnapCnt) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取传输重试总计数。
	/// </summary>
    /// <param name="TotalTransferRetryNum">
    /// 通过参考返回，传输重试总计数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get total transfer retry count.
	/// </summary>
    /// <param name="TotalTransferRetryNum">
    /// Return value by reference, total transfer retry count.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetTotalTransferRetryNum(unsigned short* TotalTransferRetryNum) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取当前帧的传输重试计数。
	/// </summary>
    /// <param name="CurrentTransferRetryNum">
    /// 通过参考返回，当前帧的传输重试计数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get current frame transfer retry count.
	/// </summary>
    /// <param name="CurrentTransferRetryNum">
    /// Return value by reference, current frame transfer retry count.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetCurrentTransferRetryNum(unsigned short* CurrentTransferRetryNum) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取拍摄重试总次数。
	/// </summary>
    /// <param name="TotalCaptureRetryNum">
    /// 通过参考返回，拍摄重试总次数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get total capture retry count.
	/// </summary>
    /// <param name="TotalCaptureRetryNum">
    /// Return value by reference, total capture retry count.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetTotalCaptureRetryNum(unsigned short* TotalCaptureRetryNum) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取当前TSN。
	/// </summary>
    /// <param name="CurrentTSN">
    /// 通过参考返回，当前TSN。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get current TSN.
	/// </summary>
    /// <param name="CurrentTSN">
    /// Return value by reference, current TSN.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetCurrentTSN(MPSizectorS_TSNStructType* CurrentTSN) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取最后一次软件触发TSN。
	/// </summary>
    /// <param name="SoftwareTSN">
    /// 通过参考返回，最后一次软件触发TSN。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get last software TSN.
	/// </summary>
    /// <param name="SoftwareTSN">
    /// Return value by reference, last software TSN.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetSoftwareTSN(MPSizectorS_TSNStructType* SoftwareTSN) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取最后一次自动触发TSN。
	/// </summary>
    /// <param name="AutoTSN">
    /// 通过参考返回，最后一次自动触发TSN。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get last auto TSN.
	/// </summary>
    /// <param name="AutoTSN">
    /// Return value by reference, last auto TSN.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetAutoTSN(MPSizectorS_TSNStructType* AutoTSN) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取最后一次硬件触发TSN。
	/// </summary>
    /// <param name="HardwareTSN">
    /// 通过参考返回，最后一次硬件触发TSN。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get last hardware TSN.
	/// </summary>
    /// <param name="HardwareTSN">
    /// Return value by reference, last hardware TSN.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetHardwareTSN(MPSizectorS_TSNStructType* HardwareTSN) = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取调试寄存器值。
	/// </summary>
    /// <param name="DebugRegisters">
    /// 通过参考返回，调试寄存器值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get debug registers.
	/// </summary>
    /// <param name="DebugRegisters">
    /// Return value by reference, debug registers.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetDebugRegisters(unsigned int* DebugRegisters) = 0;

	/// \~chinese
	/// <summary>
	/// 获取设备全部状态信息。
	/// </summary>
    /// <param name="States">
    /// 通过参考返回，设备全部状态信息。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get full device state information.
	/// </summary>
    /// <param name="States">
    /// Return value by reference, full device state information.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetStates(MPSizectorS_StatesStructType* States) = 0;

	/// \~chinese
	/// <summary>
	/// 获取硬件时间戳, 若固件不支持则返回时间为0。
	/// </summary>
    /// <param name="HardwareTimeStamps">
    /// 硬件时间戳。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get hardware time stamp, if the firmware does not support it then the return time is 0.
	/// </summary>
    /// <param name="HardwareTimeStamps">
    /// Hardware time stamp.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetHardwareTimeStamps(MPSizectorS_HardwareTimeStampsStructType* HardwareTimeStamps) = 0;

	/// \~chinese
	/// <summary>
	/// 获取多头配置。
	/// </summary>
    /// <param name="MultiHeadConfig">
    /// 多头配置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get multihead config.
	/// </summary>
    /// <param name="MultiHeadConfig">
    /// Multihead config.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMultiHeadConfig(unsigned int* MultiHeadConfig) = 0;

	#ifdef _WIN32
	#pragma endregion
	#endif

	/////////////////////////////////////////////////////////////////////
	//// Expert Settings
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Expert Settings
	#endif
	
	/// \~chinese
	/// <summary>
	/// 获取专业设置。
	/// </summary>
    /// <param name="ExpertSettings">
    /// 通过参考返回，专业设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get expert setting.
	/// </summary>
    /// <param name="ExpertSettings">
    /// Return value by reference, expert setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExpertSettings(MPSizectorS_ExpertSettingsStructType* ExpertSettings) = 0;

	/// \~chinese
	/// <summary>
	/// 设定专业设置。
	/// </summary>
    /// <param name="ExpertSettings">
    /// 通用设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set expert setting.
	/// </summary>
    /// <param name="ExpertSettings">
    /// Expert setting.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExpertSettings(MPSizectorS_ExpertSettingsStructType ExpertSettings) = 0;

	/// \~chinese
	/// <summary>
	/// 获取当前曝光兴趣区域数量。
	/// </summary>
    /// <param name="ExpROINum">
    /// 曝光兴趣区域数量。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure roi region num.
	/// </summary>
    /// <param name="ExpROINum">
    /// Exposure roi region num.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExpROINum(unsigned char* ExpROINum) = 0;

	/// \~chinese
	/// <summary>
	/// 设置当前曝光兴趣区域数量。
	/// </summary>
    /// <param name="ExpROINum">
    /// 曝光兴趣区域数量。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure roi region num.
	/// </summary>
    /// <param name="ExpROINum">
    /// Exposure roi region num.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExpROINum(unsigned char ExpROINum) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光区域中心X。
	/// </summary>
    /// <param name="ExpROIXCenter">
    /// 曝光区域中心X。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure roi center x.
	/// </summary>
    /// <param name="ExpROIXCenter">
    /// Exposure roi center x.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExpROIXCenter(unsigned short* ExpROIXCenter, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光区域中心X。
	/// </summary>
    /// <param name="ExpROIXCenter">
    /// 曝光区域中心X。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure roi center x.
	/// </summary>
    /// <param name="ExpROIXCenter">
    /// Exposure roi center x.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExpROIXCenter(unsigned short ExpROIXCenter, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光区域中心Y。
	/// </summary>
    /// <param name="ExpROIYCenter">
    /// 曝光区域中心Y。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure roi center y.
	/// </summary>
    /// <param name="ExpROIYCenter">
    /// Exposure roi center y.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExpROIYCenter(unsigned short* ExpROIYCenter, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光区域中心Y。
	/// </summary>
    /// <param name="ExpROIYCenter">
    /// 曝光区域中心Y。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure roi center y.
	/// </summary>
    /// <param name="ExpROIYCenter">
    /// Exposure roi center y.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExpROIYCenter(unsigned short ExpROIYCenter, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 获取当前曝光区域宽度。
	/// </summary>
    /// <param name="ExpROIWidth">
    /// 曝光区域宽度。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure roi width.
	/// </summary>
    /// <param name="ExpROIWidth">
    /// Exposure roi width.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExpROIWidth(unsigned short* ExpROIWidth, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 设置当前曝光区域宽度。
	/// </summary>
    /// <param name="ExpROIWidth">
    /// 曝光区域宽度。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure roi width.
	/// </summary>
    /// <param name="ExpROIWidth">
    /// Exposure roi width.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExpROIWidth(unsigned short ExpROIWidth, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 获取当前曝光区域高度。
	/// </summary>
    /// <param name="ExpROIHeight">
    /// 曝光区域高度。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure roi height.
	/// </summary>
    /// <param name="ExpROIHeight">
    /// Exposure roi height.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExpROIHeight(unsigned short* ExpROIHeight, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 设置当前曝光区域高度。
	/// </summary>
    /// <param name="ExpROIHeight">
    /// 曝光区域高度。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure roi height.
	/// </summary>
    /// <param name="ExpROIHeight">
    /// Exposure roi height.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExpROIHeight(unsigned short ExpROIHeight, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光兴趣区域的形状。
	/// </summary>
    /// <param name="ExpROIShape">
    /// 曝光兴趣区域形状。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure roi region shape.
	/// </summary>
    /// <param name="ExpROIShape">
    /// Exposure roi region shape.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExpROIShape(unsigned char* ExpROIShape, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光兴趣区域的形状。
	/// </summary>
    /// <param name="ExpROIShape">
    /// 曝光兴趣区域形状。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure roi region shape.
	/// </summary>
    /// <param name="ExpROIShape">
    /// Exposure roi region shape.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExpROIShape(unsigned char ExpROIShape, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光兴趣区域基准面使能。
	/// </summary>
    /// <param name="ExpROIBaseEnable">
    /// 曝光兴趣区域基准面使能。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure roi region base enable.
	/// </summary>
    /// <param name="ExpROIBaseEnable">
    /// Exposure roi region base enable.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExpROIBaseEnable(bool* ExpROIBaseEnable, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光兴趣区域基准面使能。
	/// </summary>
    /// <param name="ExpROIBaseEnable">
    /// 曝光兴趣区域基准面使能。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure roi region base enable.
	/// </summary>
    /// <param name="ExpROIBaseEnable">
    /// Exposure roi region base enable.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExpROIBaseEnable(bool ExpROIBaseEnable, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光兴趣区域极性。
	/// </summary>
    /// <param name="ExpROIPolarity">
    /// 曝光兴趣区域极性。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure roi region polarity.
	/// </summary>
    /// <param name="ExpROIPolarity">
    /// Exposure roi region polarity.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExpROIPolarity(unsigned char* ExpROIPolarity, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光兴趣区域极性。
	/// </summary>
    /// <param name="ExpROIPolarity">
    /// 曝光兴趣区域极性。
    /// </param>
	/// <param name="Index">
    /// 曝光区域序号。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure roi region polarity.
	/// </summary>
    /// <param name="ExpROIPolarity">
    /// Exposure roi region polarity.
    /// </param>
	/// <param name="Index">
    /// Exposure roi index.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExpROIPolarity(unsigned char ExpROIPolarity, int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光抑制1使能状态。
	/// </summary>
    /// <param name="SuppressExpo1Enable">
    /// 曝光抑制1使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set suppress exposure1 enable state.
	/// </summary>
    /// <param name="SuppressExpoParam1Enable">
    /// Suppress exposure1 enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetSuppressExpo1Enable(bool SuppressExpo1Enable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光抑制参数Narrow使能状态。
	/// </summary>
    /// <param name="SuppressExpoParam1Enable">
    /// 曝光抑制参数1使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get suppress exposure param narrow enable state.
	/// </summary>
    /// <param name="SuppressExpoParam1Enable">
    /// Suppress exposure param narrow enable.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetSuppressExpo1Enable(bool* SuppressExpo1Enable) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光抑制参数Filter使能状态。
	/// </summary>
    /// <param name="SuppressExpoParam2Enable">
    /// 曝光抑制参数2使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set suppress exposure param2 enable state.
	/// </summary>
    /// <param name="SuppressExpoParam2Enable">
    /// Suppress exposure param filter enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetSuppressExpo2Enable(bool SuppressExpo2Enable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光抑制参数Filter使能状态。
	/// </summary>
    /// <param name="SuppressExpoParam2Enable">
    /// 曝光抑制参数2使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get suppress exposure param2 enable state.
	/// </summary>
    /// <param name="SuppressExpoParam2Enable">
    /// Suppress exposure param filter enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetSuppressExpo2Enable(bool* SuppressExpo2Enable) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光抑制参数Filter使能状态。
	/// </summary>
    /// <param name="SuppressExpoParam3Enable">
    /// 曝光抑制参数3使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set suppress exposure param3 enable state.
	/// </summary>
    /// <param name="SuppressExpoParam3Enable">
    /// Suppress exposure param3 enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetSuppressExpo3Enable(bool SuppressExpo3Enable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光抑制参数Filter使能状态。
	/// </summary>
    /// <param name="SuppressExpoParam3Enable">
    /// 曝光抑制参数3使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get suppress exposure param3 enable state.
	/// </summary>
    /// <param name="SuppressExpoParam3Enable">S
    /// Suppress exposure param3 enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetSuppressExpo3Enable(bool* SuppressExpo3Enable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取X翻转使能状态。
	/// </summary>
    /// <param name="FlipXEnable">
    /// X翻转使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get flip x enable state.
	/// </summary>
    /// <param name="FlipXEnable">
    /// Flip x enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetFlipXEnable(bool* FlipXEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 设置X翻转使能状态。
	/// </summary>
    /// <param name="FlipXEnable">
    /// X翻转使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set flip x enable state.
	/// </summary>
    /// <param name="FlipXEnable">
    /// Flip x enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetFlipXEnable(bool FlipXEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取Y翻转使能状态。
	/// </summary>
    /// <param name="FlipYEnable">
    /// Y翻转使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get flip y enable state.
	/// </summary>
    /// <param name="FlipYEnable">
    /// Flip y enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetFlipYEnable(bool* FlipYEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 设置Y翻转使能状态。
	/// </summary>
    /// <param name="FlipYEnable">
    /// Y翻转使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set flip y enable state.
	/// </summary>
    /// <param name="FlipYEnable">
    /// Flip y enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetFlipYEnable(bool FlipYEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取反转下次像素合并使能状态。
	/// </summary>
    /// <param name="FlipNextBinningStateEnable">
    /// 通过参考返回，反转下次像素合并使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get flip next binning state enable.
	/// </summary>
    /// <param name="FlipNextBinningStateEnable">
    /// Return value by reference, flip next binning state enable.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetFlipNextBinningStateEnable(bool* FlipNextBinningStateEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 设置反转下次像素合并使能状态。
	/// </summary>
    /// <param name="BinningState">
    /// 反转下次像素合并使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set flip next binning state enable.
	/// </summary>
    /// <param name="BinningState">
    /// Flip next binning state enable.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetFlipNextBinningStateEnable(bool FlipNextBinningStateEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取消除灯光频闪模式。
	/// </summary>
    /// <param name="AntilampFlickerMode">
    /// 通过参考返回，消除灯光频闪模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get anti-lamp flicker mode.
	/// </summary>
    /// <param name="AntilampFlickerMode">
    /// Return value by reference, flip next binning state enable.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
    virtual bool GetAntilampFlickerMode(unsigned char* AntilampFlickerMode) = 0;

	/// \~chinese
	/// <summary>
	/// 设置消除灯光频闪模式。
	/// </summary>
    /// <param name="AntilampFlickerMode">
    /// 消除灯光频闪模式, 有效范围为[0, 2]。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set anti-lamp flicker mode, valid value range is [0, 2].
	/// </summary>
    /// <param name="AntilampFlickerMode">
    /// Anti-lamp flicker mode.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetAntilampFlickerMode(unsigned char AntilampFlickerMode) = 0;

	/// \~chinese
	/// <summary>
	/// 获取多头高度监控位置。
	/// </summary>
    /// <param name="position">
    /// 位置。
    /// </param>
	/// <param name="x">
    /// 位置的x值。
    /// </param>
	/// <param name="y">
    /// 位置的y值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get position of multihead monitor.
	/// </summary>
    /// <param name="position">
    /// Position。
    /// </param>
	/// <param name="x">
    /// x value of position.
    /// </param>
	/// <param name="y">
    /// y value of position.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetMonitorPosition(unsigned char position,unsigned short* X,  unsigned short* Y) = 0;

	/// \~chinese
	/// <summary>
	/// 设置多头高度监控位置。
	/// </summary>
    /// <param name="position">
    /// 位置。
    /// </param>
	/// <param name="x">
    /// 位置的x值。
    /// </param>
	/// <param name="y">
    /// 位置的y值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set position of multihead monitor.
	/// </summary>
    /// <param name="position">
    /// Position。
    /// </param>
	/// <param name="x">
    /// x value of position.
    /// </param>
	/// <param name="y">
    /// y value of position.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetMonitorPosition(unsigned char position,unsigned short X,  unsigned short Y) = 0;

	/// \~chinese
	/// <summary>
	/// 获取多头高度监控Z值。
	/// </summary>
    /// <param name="position">
    /// 位置。
    /// </param>
	/// <param name="head">
    /// 头的序号。
    /// </param>
	/// <param name="LastZ">
    /// Z值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get z value of multihead monitor.
	/// </summary>
    /// <param name="position">
    /// Position.
    /// </param>
	/// <param name="head">
    /// Index of head.
    /// </param>
	/// <param name="LastZ">
    /// Z value.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetLastZAt(unsigned char position,unsigned char Head, float* LastZ) = 0;

	/// \~chinese
	/// <summary>
	/// 获取自动HDR高级设置使能状态。
	/// </summary>
    /// <param name="AutoHDRAdvanceSettingsEnable">
    /// 自动HDR高级设置使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get auto hdr advance settings enable state.
	/// </summary>
    /// <param name="AutoHDRAdvanceSettingsEnable">
    /// Auto hdr advance settings enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetAutoHDRAdvanceSettingsEnable(bool* AutoHDRAdvanceSettingsEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 设置取自动HDR高级设置使能状态。
	/// </summary>
    /// <param name="AutoHDRAdvanceSettingsEnable">
    /// 自动HDR高级设置使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set auto hdr advance settings enable state.
	/// </summary>
    /// <param name="AutoHDRAdvanceSettingsEnable">
    /// Auto hdr advance settings enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetAutoHDRAdvanceSettingsEnable(bool AutoHDRAdvanceSettingsEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取差分预测图使能状态。
	/// </summary>
    /// <param name="DiffPrejudgePatternEnable">
    /// 差分预测图使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get diff prejudge pattern enable state.
	/// </summary>
    /// <param name="DiffPrejudgePatternEnable">
    /// Diff prejudge pattern enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetDiffPrejudgePatternEnable(bool* DiffPrejudgePatternEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 设置差分预测图使能状态。
	/// </summary>
    /// <param name="DiffPrejudgePatternEnable">
    /// 差分预测图使能状态。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set diff prejudge pattern enable state.
	/// </summary>
    /// <param name="DiffPrejudgePatternEnable">
    /// Diff prejudge pattern enable state.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetDiffPrejudgePatternEnable(bool DiffPrejudgePatternEnable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取预测图增益。
	/// </summary>
    /// <param name="PrejudgePatternGain">
    /// 预测图增益。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get prejudge pattern gain.
	/// </summary>
    /// <param name="PrejudgePatternGain">
    /// Prejudge pattern gain.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetPrejudgePatternGain(unsigned char* PrejudgePatternGain) = 0;

	/// \~chinese
	/// <summary>
	/// 设置预测图增益。
	/// </summary>
    /// <param name="PrejudgePatternGain">
    /// 预测图增益。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set prejudge pattern gain.
	/// </summary>
    /// <param name="PrejudgePatternGain">
    /// Prejudge pattern gain.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetPrejudgePatternGain(unsigned char PrejudgePatternGain) = 0;

	/// \~chinese
	/// <summary>
	/// 获取自动HDR高级设置。
	/// </summary>
    /// <param name="AutoHDRAdvanceSettings">
    /// 自动HDR高级设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get auto hdr advance settings.
	/// </summary>
    /// <param name="AutoHDRAdvanceSettings">
    /// Auto hdr advance settings.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetAutoHDRAdvanceSettings(MPSizectorS_AutoHDRAdvanceSettingsStructType* AutoHDRAdvanceSettings) = 0;

	/// \~chinese
	/// <summary>
	/// 设置自动HDR高级设置。
	/// </summary>
    /// <param name="AutoHDRAdvanceSettings">
    /// 自动HDR高级设置。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set auto hdr advance settings.
	/// </summary>
    /// <param name="AutoHDRAdvanceSettings">
    /// Auto hdr advance settings.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetAutoHDRAdvanceSettings(MPSizectorS_AutoHDRAdvanceSettingsStructType AutoHDRAdvanceSettings) = 0;

	/// \~chinese
	/// <summary>
	/// 获取曝光强度系数。
	/// </summary>
    /// <param name="expICoef">
    /// 强度系数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure intensity coef.
	/// </summary>
    /// <param name="expICoef">
    /// Exposure intensity coef.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetExpICoef(float* expICoef) = 0;

	/// \~chinese
	/// <summary>
	/// 设置曝光强度系数。
	/// </summary>
    /// <param name="expICoef">
    /// 强度系数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure intensity coef.
	/// </summary>
    /// <param name="expICoef">
    /// Exposure intensity coef.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetExpICoef(float expICoef) = 0;

	//Correction

	/// \~chinese
	/// <summary>
	/// 进行矫正畸变。
	/// </summary>
	/// <param name="ExpI">
    /// 曝光强度。
    /// </param>
	/// <param name="SnapWorkingMode">
    /// 工作模式。
    /// </param>
	/// <param name="EnableSaveToDevice">
    /// 是否写入设备。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Do correct distortion.
	/// </summary>
	/// <param name="ExpI">
    /// 曝光强度。
    /// </param>
	/// <param name="SnapWorkingMode">
    /// 工作模式。
    /// </param>
	/// <param name="EnableSaveToDevice">
    /// 是否写入设备。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns
	virtual bool CorrectDistortion(float ExpI, MPSizectorS_WorkingModeType SnapWorkingMode, bool EnableSaveToDevice) = 0;

	/// \~chinese
	/// <summary>
	/// 保存矫正畸变参数。
	/// </summary>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Save correction params.
	/// </summary>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SaveCorrectionParams(void) = 0;

	/// \~chinese
	/// <summary>
	/// 获取矫正畸变模式。
	/// </summary>
    /// <param name="Mode">
    /// 模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get correction mode.
	/// </summary>
    /// <param name="Mode">
    /// Mode。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetCorrectionMode(unsigned int* Mode) = 0;

	/// \~chinese
	/// <summary>
	/// 设置矫正畸变模式。
	/// </summary>
    /// <param name="Mode">
    /// 模式。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set correction mode.
	/// </summary>
    /// <param name="Mode">
    /// Mode。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetCorrectionMode(unsigned int Mode) = 0;

	/// \~chinese
	/// <summary>
	/// 获取矫正畸变参数。
	/// </summary>
    /// <param name="HeadIndex">
    /// 头的序号。
    /// </param>
	/// <param name="ParamIndex">
    /// 参数的序号。
    /// </param>
	/// <param name="Param">
    /// 参数值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get correction param.
	/// </summary>
    /// <param name="HeadIndex">
    /// Index of head。
    /// </param>
	/// <param name="ParamIndex">
    /// Param of head。
    /// </param>
	/// <param name="Param">
    /// Value of param。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetCorrectionParam(int HeadIndex, int ParamIndex, float* Param) = 0;

	/// \~chinese
	/// <summary>
	/// 设置矫正畸变参数。
	/// </summary>
    /// <param name="HeadIndex">
    /// 头的序号。
    /// </param>
	/// <param name="ParamIndex">
    /// 参数的序号。
    /// </param>
	/// <param name="Param">
    /// 参数值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set correction param.
	/// </summary>
    /// <param name="HeadIndex">
    /// Index of head。
    /// </param>
	/// <param name="ParamIndex">
    /// Param of head。
    /// </param>
	/// <param name="Param">
    /// Value of param。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetCorrectionParam(int HeadIndex, int ParamIndex, float Param) = 0;

	/// \~chinese
	/// <summary>
	/// 保存矫正畸变参数到文件。
	/// </summary>
    /// <param name="FileName">
    /// 文件名。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Save correction param to file.
	/// </summary>
    /// <param name="FileName">
    /// File name。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SaveCorrectionParamToXML(char* FileName) = 0;

	/// \~chinese
	/// <summary>
	/// 从文件加载矫正畸变参数。
	/// </summary>
    /// <param name="FileName">
    /// 文件名。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Load correction param from file.
	/// </summary>
    /// <param name="FileName">
    /// File name。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool LoadCorrectionParamFromXML(char* FileName) = 0;

	#ifdef _WIN32
	#pragma endregion
	#endif

	/////////////////////////////////////////////////////////////////////
	//// Expert Working Mode Settings
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Expert Working Mode Settings
	#endif

	/// \~chinese
	/// <summary>
	/// 设置专业工作模式的曝光基准时间。
	/// </summary>
    /// <param name="SensorExpBaseTime">
    /// 曝光基准时间。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set exposure base time of expert working mode.
	/// </summary>
    /// <param name="SensorExpBaseTime">
    /// Exposure base time.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetSensorExpBaseTime(unsigned int SensorExpBaseTime) = 0;

	/// \~chinese
	/// <summary>
	/// 获取专业工作模式的曝光基准时间。
	/// </summary>
    /// <param name="SensorExpBaseTime">
    /// 曝光基准时间。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get exposure base time of expert working mode.
	/// </summary>
    /// <param name="SensorExpBaseTime">
    /// Exposure base time.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetSensorExpBaseTime(unsigned int* SensorExpBaseTime) = 0;

	/// \~chinese
	/// <summary>
	/// 获取抗噪系数。
	/// </summary>
    /// <param name="AntiNoiseLevel">
    /// 抗噪系数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get anti noise level.
	/// </summary>
    /// <param name="AntiNoiseLevel">
    /// Anti noise level.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetAntiNoiseLevel(unsigned char* AntiNoiseLevel) = 0;

	/// \~chinese
	/// <summary>
	/// 设置抗噪系数。
	/// </summary>
    /// <param name="AntiNoiseLevel">
    /// 抗噪系数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set anti noise level.
	/// </summary>
    /// <param name="AntiNoiseLevel">
    /// Anti noise level.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetAntiNoiseLevel(unsigned char AntiNoiseLevel) = 0;

	/// \~chinese
	/// <summary>
	/// 设置专业工作模式的模型周期1。
	/// </summary>
    /// <param name="PatternPeriod1">
    /// 模型周期1。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set pattern period1 of expert working mode.
	/// </summary>
    /// <param name="PatternPeriod1">
    /// Pattern period1.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetPatternPeriod1(unsigned char PatternPeriod1) = 0;

	/// \~chinese
	/// <summary>
	/// 设置专业工作模式的模型周期2。
	/// </summary>
    /// <param name="PatternPeriod2">
    /// 模型周期1。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set pattern period2 of expert working mode.
	/// </summary>
    /// <param name="PatternPeriod2">
    /// Pattern period2.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetPatternPeriod2(unsigned char PatternPeriod2) = 0;

	/// \~chinese
	/// <summary>
	/// 获取专业工作模式的模型周期1。
	/// </summary>
    /// <param name="PatternPeriod1">
    /// 模型周期1。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get pattern period1 of expert working mode.
	/// </summary>
    /// <param name="PatternPeriod1">
    /// Pattern period1.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetPatternPeriod1(unsigned char* PatternPeriod1) = 0;

	/// \~chinese
	/// <summary>
	/// 获取专业工作模式的模型周期2。
	/// </summary>
    /// <param name="PatternPeriod2">
    /// 模型周期2。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get pattern period2 of expert working mode.
	/// </summary>
    /// <param name="PatternPeriod2">
    /// Pattern period2.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetPatternPeriod2(unsigned char* PatternPeriod2) = 0;
	
	/// \~chinese
	/// <summary>
	/// 设置超快模式和超动态模式的最小高度值
	/// </summary>
	/// <param name="ZMin">
    /// 最小高度值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// <param name="ZMin">
    /// Z min value。
    /// </param>
	/// Set Z min value of super fast 3d mode and super dynamic 3D mode.
	/// </summary>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetReconZMin(float ZMin) = 0;

	/// \~chinese
	/// <summary>
	/// 获取超快模式和超动态模式的最小高度值
	/// </summary>
	/// <param name="ZMin">
    /// 最小高度值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get Z Min value of super fast 3d mode and super dynamic 3D mode.
	/// </summary>
	/// <param name="ZMin">
    /// Z min value。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetReconZMin(float* ZMin) = 0;

	/// \~chinese
	/// <summary>
	/// 设置超快模式和超动态模式的最大高度值
	/// </summary>
	/// <param name="ZMax">
    /// 最大高度值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Set Z Max value of super fast 3d mode and super dynamic 3D mode.
	/// </summary>
	/// <param name="ZMax">
    /// Z max value。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool SetReconZMax(float ZMax) = 0;

	/// \~chinese
	/// <summary>
	/// 获取超快模式和超动态模式的最大高度值
	/// </summary>
	/// <param name="ZMax">
    /// 最大高度值。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Get Z Max value of super fast 3d mode and super dynamic 3D mode.
	/// </summary>
	/// <param name="ZMax">
    /// Z max value。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	virtual bool GetReconZMax(float* ZMax) = 0;

	#ifdef _WIN32
	#pragma endregion
	#endif

	/////////////////////////////////////////////////////////////////////
	//// Low Level Device Control Methods
	/////////////////////////////////////////////////////////////////////
	
	#ifdef _WIN32
	#pragma region Low Level Device Control Methods
	#endif

	/// \~chinese
	/// <summary>
	/// 强制PHY重连，制造商调试功能。
	/// </summary>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Force PHY to reconnect. Vender debug function.
	/// </summary>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool PhyReconnect(void) = 0;

	/// \~chinese
	/// <summary>
	/// 复位PHY，制造商调试功能。
	/// </summary>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Reset PHY. Vender debug function.
	/// </summary>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool PhyReset(void) = 0;

	/// \~chinese
	/// <summary>
	/// 强制PHY断开连接，制造商调试功能。
	/// </summary>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Force PHY to disconnect. Vender debug function.
	/// </summary>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool PhyDisconnect(void) = 0;

	/// \~chinese
	/// <summary>
	/// 硬复位核心，制造商调试功能。
	/// </summary>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Hard reset the core. Vender debug function.
	/// </summary>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool CoreHardReset(void) = 0;

	/// \~chinese
	/// <summary>
	/// 获取PHY固件版本，制造商调试功能。
	/// </summary>
	/// <param name="PhyFWVersion">
	/// 通过参考返回，PHY固件版本。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get the PHY firmware version. Vender debug function.
	/// </summary>
	/// <param name="PhyFWVersion">
	/// Return value by reference, PHY firmware version.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetPhyFWVersion(float *PhyFWVersion) = 0;

	/// \~chinese
	/// <summary>
	/// 获取PHY的实例ID，制造商调试功能。
	/// </summary>
	/// <param name="InstanceID">
	/// 通过参考返回，PHY实例ID。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get the PHY instance ID. Vender debug function.
	/// </summary>
	/// <param name="InstanceID">
	/// Return value by reference, PHY instance ID.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetPhyInstanceID(unsigned int* InstanceID) = 0;

	/// \~chinese
	/// <summary>
	/// 获取日志重要性等级。
	/// </summary>
	/// <param name="LogImportanceLevel">
	/// 日志重要性等级。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get log importance level.
	/// </summary>
	/// <param name="LogImportanceLevel">
	/// Log importance level.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetLogImportanceLevel(unsigned char* LogImportanceLevel) = 0;

	/// \~chinese
	/// <summary>
	/// 设置日志重要性等级。0:SystemLog,1:OperationLog(用户调用),2:DetailLog，大于当前设置的重要性等级的日志将不会被打印。
	/// </summary>
	/// <param name="LogImportanceLevel">
	/// 日志重要性等级。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set log importance level.
	/// </summary>
	/// <param name="LogImportanceLevel">
	/// Log importance level.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetLogImportanceLevel(unsigned char LogImportanceLevel) = 0;

	/// \~chinese
	/// <summary>
	/// 获取日志类型等级。
	/// </summary>
	/// <param name="LogTypeLevel">
	/// 日志类型等级。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get log type level.
	/// </summary>
	/// <param name="LogTypeLevel">
	/// Log type level.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetLogTypeLevel(unsigned char* LogTypeLevel) = 0;

	/// \~chinese
	/// <summary>
	/// 设置日志类型等级。0:InfoLog,1:NoticeLog,2:SuccessLog,3:FailureLog，小于当前设置的类型等级的日志将不会被打印
	/// </summary>
	/// <param name="LogTypeLevel">
	/// 日志类型等级。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set log type level.
	/// </summary>
	/// <param name="LogTypeLevel">
	/// Log type level.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetLogTypeLevel(unsigned char LogTypeLevel) = 0;

	#ifdef _WIN32
	#pragma endregion
	#endif

	/////////////////////////////////////////////////////////////////////
	//// Preprocess Methods
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Preprocess Methods
	#endif

	/// \~chinese
	/// <summary>
	/// 获取软件预处理个数。
	/// </summary>
	/// <param name="Count">
	/// 软件预处理个数。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get software preprocess count.
	/// </summary>
	/// <param name="Count">
	/// Software preprocess count.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetSoftwarePreprocessCount(unsigned int* Count) = 0;

	/// \~chinese
	/// <summary>
	/// 清空当前软件预处理。
	/// </summary>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Clear software preprocess list.
	/// </summary>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SoftwarePreprocessClear() = 0;
	
	/// \~chinese
	/// <summary>
	/// 获取软件预处理使能状态。
	/// </summary>
	/// <param name="Enable">
	/// 使能状态。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get software preprocess enable state.
	/// </summary>
	/// <param name="Enable">
	/// Enable state.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetSoftwarePreprocessEnable(bool* Enable) = 0;

	/// \~chinese
	/// <summary>
	/// 设置软件预处理使能状态。
	/// </summary>
	/// <param name="Enable">
	/// 使能状态。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set software preprocess enable state.
	/// </summary>
	/// <param name="Enable">
	/// Enable state.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetSoftwarePreprocessEnable(bool Enable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取软件预处理类型。
	/// </summary>
	/// <param name="Index">
	/// 软件预处理的序号。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get software preprocess type.
	/// </summary>
	/// <param name="Index">
	/// Software preprocess index.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual	MPSizectorS_SoftwarePreprocessType GetSoftwarePreprocessTypeAt(unsigned int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 获取软件预处理模式。
	/// </summary>
	/// <param name="Index">
	/// 软件预处理的序号。
	/// </param>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get software preprocess mode.
	/// </summary>
	/// <param name="Index">
	/// Software preprocess index.
	/// </param>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetSoftwarePreprocessModeAt(unsigned int Index, MPSizectorS_SoftwarePreprocessModeType* Mode) = 0;

	/// \~chinese
	/// <summary>
	/// 增加软件预处理修补。
	/// </summary>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="ParamWinSize">
	/// 窗口尺寸, 有效范围为[1, 50]。
	/// </param>
	/// <param name="ParamWinSize2">
	/// 次窗口尺寸, 有效范围为[1, 10]。
	/// </param>
	/// <param name="Method">
	/// 方法, 有效范围为[0, 1]。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Append software preprocess mend.
	/// </summary>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="ParamWinSize">
	/// Win Size, valid value range is [1, 50].
	/// </param>
	/// <param name="ParamWinSize2">
	/// Win Size2, valid value range is [1, 10].
	/// </param>
	/// <param name="Method">
	/// Method, valid value range is [0, 1].
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool AppendSoftwarePreprocess_Mend(MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamWinSize2 = 3, unsigned char Method = 1) = 0;

	/// \~chinese
	/// <summary>
	/// 获取软件预处理修补参数。
	/// </summary>
	/// <param name="Index">
	/// 软件预处理的序号。
	/// </param>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="ParamWinSize">
	/// 窗口尺寸。
	/// </param>
	/// <param name="ParamWinSize2">
	/// 次窗口尺寸。
	/// </param>
	/// <param name="Method">
	/// 方法。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get software preprocess params.
	/// </summary>
	/// <param name="Index">
	/// Software preprocess index.
	/// </param>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="ParamWinSize">
	/// Win size.
	/// </param>
	/// <param name="ParamWinSize2">
	/// Win size2.
	/// </param>
	/// <param name="Method">
	/// Method.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetSoftwarePreprocess_MendAt(unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char* ParamWinSize, unsigned char* ParamWinSize2, unsigned char* Method) = 0;

	/// \~chinese
	/// <summary>
	/// 设置软件预处理修补参数。
	/// </summary>
	/// <param name="Index">
	/// 软件预处理的序号。
	/// </param>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="ParamWinSize">
	/// 窗口尺寸, 有效范围为[1, 50]。
	/// </param>
	/// <param name="ParamWinSize2">
	/// 次窗口尺寸, 有效范围为[1, 10]。
	/// </param>
	/// <param name="Method">
	/// 方法, 有效范围为[0, 1]。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set software preprocess params.
	/// </summary>
	/// <param name="Index">
	/// Software preprocess index.
	/// </param>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="ParamWinSize">
	/// Win size, valid value range is [1, 50].
	/// </param>
	/// <param name="ParamWinSize2">
	/// Win size2, valid value range is [1, 10].
	/// </param>
	/// <param name="Method">
	/// Method, valid value range is [0, 1].
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetSoftwarePreprocess_MendAt(unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamWinSize2 = 3, unsigned char Method = 1) = 0;

	/// \~chinese
	/// <summary>
	/// 增加软件预处理去飞点。
	/// </summary>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="ParamWinSize">
	/// 窗口尺寸, 有效范围为[1, 31]。
	/// </param>
	/// <param name="ParamWinSize2">
	/// 次窗口尺寸, 有效范围为[1, 10]。
	/// </param>
	/// <param name="ParamSlopeLevel">
	/// 斜率, 有效范围为[0, 100]。
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// 临近阈值, 有效范围为[0, 100]。
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// 临近数量, 有效范围为[0, 100]。
	/// </param>
	/// <param name="ParamEdgeSuppressLevel">
	/// 抑制窄边, 有效范围为[0, 100]。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Append software preprocess remove burrs.
	/// </summary>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="ParamWinSize">
	/// Win size, valid value range is [1, 31].
	/// </param>
	/// <param name="ParamWinSize2">
	/// Win size2, valid value range is [1, 10].
	/// </param>
	/// <param name="ParamSlopeLevel">
	/// Slope level, valid value range is [0, 100].
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// Neighbor close level, valid value range is [0, 100].
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// Neighbor num level, valid value range is [0, 100]。
	/// </param>
	/// <param name="ParamEdgeSuppressLevel">
	/// Edge suppress level, valid value range is [0, 100]。
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool AppendSoftwarePreprocess_RemoveBurrs(MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamWinSize2 = 2,
		unsigned char ParamSlopeLevel = 50, unsigned char ParamNeighborCloseLevel = 50, unsigned char ParamNeighborNumLevel = 50, unsigned char ParamEdgeSuppressLevel = 50) = 0;

	/// \~chinese
	/// <summary>
	/// 获取软件预处理去飞点参数。
	/// </summary>
	/// <param name="Index">
	/// 软件预处理的序号。
	/// </param>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="ParamWinSize">
	/// 窗口尺寸。
	/// </param>
	/// <param name="ParamWinSize2">
	/// 次窗口尺寸。
	/// </param>
	/// <param name="ParamSlopeLevel">
	/// 斜率。
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// 临近阈值。
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// 临近数量。
	/// </param>
	/// <param name="ParamEdgeSuppressLevel">
	/// 抑制窄边。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get software preprocess remove burrs param.
	/// </summary>
	/// <param name="Index">
	/// Software preprocess index.
	/// </param>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="ParamWinSize">
	/// Win size.
	/// </param>
	/// <param name="ParamWinSize2">
	/// Win size2.
	/// </param>
	/// <param name="ParamSlopeLevel">
	/// Slope level.
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// Neighbor close level.
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// Neighbor num level。
	/// </param>
	/// <param name="ParamEdgeSuppressLevel">
	/// Edge suppress level。
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetSoftwarePreprocess_RemoveBurrsAt(unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char* ParamWinSize, unsigned char* ParamWinSize2,
		unsigned char* ParamSlopeLevel, unsigned char* ParamNeighborCloseLevel, unsigned char* ParamNeighborNumLevel, unsigned char* ParamEdgeSuppressLevel) = 0;

	/// \~chinese
	/// <summary>
	/// 设置软件预处理去飞点参数。
	/// </summary>
	/// <param name="Index">
	/// 软件预处理的序号。
	/// </param>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="ParamWinSize">
	/// 窗口尺寸, 有效范围为[1, 31]。
	/// </param>
	/// <param name="ParamWinSize2">
	/// 次窗口尺寸, 有效范围为[1, 10]。
	/// </param>
	/// <param name="ParamSlopeLevel">
	/// 斜率, 有效范围为[0, 100]。
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// 临近阈值, 有效范围为[0, 100]。
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// 临近数量, 有效范围为[0, 100]。
	/// </param>
	/// <param name="ParamEdgeSuppressLevel">
	/// 抑制窄边, 有效范围为[0, 100]。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set software preprocess remove burrs param.
	/// </summary>
	/// <param name="Index">
	/// Software preprocess index.
	/// </param>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="ParamWinSize">
	/// Win size, valid value range is [1, 31].
	/// </param>
	/// <param name="ParamWinSize2">
	/// Win size2, valid value range is [1, 10].
	/// </param>
	/// <param name="ParamSlopeLevel">
	/// Slope level, valid value range is [0, 100].
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// Neighbor close level, valid value range is [0, 100].
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// Neighbor num level, valid value range is [0, 100]。
	/// </param>
	/// <param name="ParamEdgeSuppressLevel">
	/// Edge suppress level, valid value range is [0, 100]。
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetSoftwarePreprocess_RemoveBurrsAt(unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamWinSize2 = 2,
		unsigned char ParamSlopeLevel = 50, unsigned char ParamNeighborCloseLevel = 50, unsigned char ParamNeighborNumLevel = 50, unsigned char ParamEdgeSuppressLevel = 50) = 0;

	/// \~chinese
	/// <summary>
	/// 增加软件预处理平滑。
	/// </summary>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="ParamWinSize">
	/// 窗口尺寸, 有效范围为[1, 31]。
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// 临近阈值, 有效范围为[0, 100]。
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// 临近数量, 有效范围为[0, 100]。
	/// </param>
	/// <param name="filtrateMendPointOnly">
	/// 只平滑修补点。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Append software preprocess filtrate.
	/// </summary>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="ParamWinSize">
	/// Win size, valid value range is [1, 31].
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// Neighbor close level, valid value range is [0, 100].
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// Neighbor num level, valid value range is [0, 100].
	/// </param>
	/// <param name="filtrateMendPointOnly">
	/// Only filtrate Mend Point.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool AppendSoftwarePreprocess_Filtrate(MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamNeighborCloseLevel = 50,
		unsigned char ParamNeighborNumLevel = 50, bool filtrateMendPointOnly = false) = 0;

	/// \~chinese
	/// <summary>
	/// 获取软件预处理平滑参数。
	/// </summary>
	/// <param name="Index">
	/// 软件预处理的序号。
	/// </param>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="ParamWinSize">
	/// 窗口尺寸。
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// 临近阈值。
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// 临近数量。
	/// </param>
	/// <param name="filtrateMendPointOnly">
	/// 只平滑修补点。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get software preprocess filtrate params.
	/// </summary>
	/// <param name="Index">
	/// Software preprocess index.
	/// </param>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="ParamWinSize">
	/// Win size.
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// Neighbor close level.
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// Neighbor num level.
	/// </param>
	/// <param name="filtrateMendPointOnly">
	/// Only filtrate Mend Point.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetSoftwarePreprocess_FiltrateAt(unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char* ParamWinSize, unsigned char* ParamNeighborCloseLevel,
		unsigned char* ParamNeighborNumLevel, bool* filtrateMendPointOnly) = 0;

	/// \~chinese
	/// <summary>
	/// 设置软件预处理平滑参数。
	/// </summary>
	/// <param name="Index">
	/// 软件预处理的序号。
	/// </param>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="ParamWinSize">
	/// 窗口尺寸, 有效范围为[1, 31]。
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// 临近阈值, 有效范围为[0, 100]。
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// 临近数量, 有效范围为[0, 100]。
	/// </param>
	/// <param name="filtrateMendPointOnly">
	/// 只平滑修补点。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set software preprocess filtrate params.
	/// </summary>
	/// <param name="Index">
	/// Software preprocess index.
	/// </param>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="ParamWinSize">
	/// Win size, valid value range is [1, 31].
	/// </param>
	/// <param name="ParamNeighborCloseLevel">
	/// Neighbor close level, valid value range is [0, 100].
	/// </param>
	/// <param name="ParamNeighborNumLevel">
	/// Neighbor num level, valid value range is [0, 100].
	/// </param>
	/// <param name="filtrateMendPointOnly">
	/// Only filtrate Mend Point.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetSoftwarePreprocess_FiltrateAt(unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char ParamWinSize, unsigned char ParamNeighborCloseLevel,
		unsigned char ParamNeighborNumLevel, bool filtrateMendPointOnly) = 0;

	/// \~chinese
	/// <summary>
	/// 增加软件预处理中值滤波。
	/// </summary>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="FilterWinSize">
	/// 滤波窗口尺寸, 有效范围为[1, 31]。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Append software preprocess median filter.
	/// </summary>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="FilterWinSize">
	/// Filter win size, valid value range is [1, 31].
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool AppendSoftwarePreprocess_MedianFilter(MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char FilterWinSize = 5) = 0;

	/// \~chinese
	/// <summary>
	/// 获取软件预处理中值滤波参数。
	/// </summary>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="FilterWinSize">
	/// 滤波窗口尺寸。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get software preprocess median filter params.
	/// </summary>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="FilterWinSize">
	/// Filter win size.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetSoftwarePreprocess_MedianFilterAt(unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char* FilterWinSize) = 0;

	/// \~chinese
	/// <summary>
	/// 设置软件预处理中值滤波参数。
	/// </summary>
	/// <param name="Mode">
	/// 软件预处理的模式。
	/// </param>
	/// <param name="FilterWinSize">
	/// 滤波窗口尺寸, 有效范围为[1, 31]。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set software preprocess median filter params.
	/// </summary>
	/// <param name="Mode">
	/// Software preprocess mode.
	/// </param>
	/// <param name="FilterWinSize">
	/// Filter win size, valid value range is [1, 31].
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetSoftwarePreprocess_MedianFilterAt(unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char FilterWinSize) = 0;

	/// \~chinese
	/// <summary>
	/// 删除指定序号软件预处理。
	/// </summary>
	/// <param name="Index">
	/// 软件预处理序号。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Delete software preprocess with index.
	/// </summary>
	/// <param name="Index">
	/// Software preprocess index.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SoftwarePreprocessDeleteAt(unsigned int Index) = 0;

	/// \~chinese
	/// <summary>
	/// 移动指定序号软件预处理。
	/// </summary>
	/// <param name="Index">
	/// 软件预处理序号。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Move software preprocess from a index to another index.
	/// </summary>
	/// <param name="Index">
	/// Software preprocess index.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SoftwarePreprocessMove(unsigned int FromIndex, unsigned int ToIndex) = 0;

	/// \~chinese
	/// <summary>
	/// 获取软件预处理列表(寄存器)。
	/// </summary>
	/// <param name="SoftPreprocessList">
	/// 软件预处理列表(寄存器)
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get software preprocess list(registers).
	/// </summary>
	/// <param name="Index">
	/// Software preprocess list(registers).
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetSoftwarePreprocessListRegisters(SoftwarePreprocessListRegisters* SoftPreprocessList) = 0;

	/// \~chinese
	/// <summary>
	/// 设置软件预处理列表(寄存器)。
	/// </summary>
	/// <param name="SoftPreprocessList">
	/// 软件预处理列表(寄存器)
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set software preprocess list(registers).
	/// </summary>
	/// <param name="Index">
	/// Software preprocess list(registers).
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetSoftwarePreprocessListRegisters(SoftwarePreprocessListRegisters* SoftPreprocessList) = 0;

	/// \~chinese
	/// <summary>
	/// 获取温漂补偿使能状态。
	/// </summary>
	/// <param name="Enable">
	/// 温漂补偿使能状态。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get temperature drift compensation enable state.
	/// </summary>
	/// <param name="Enable">
	/// Temperature drift compensation enable state.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetLinearTemperatureDriftCompensationEnable(bool* Enable) = 0;

	/// \~chinese
	/// <summary>
	/// 设置温漂补偿使能状态。
	/// </summary>
	/// <param name="Enable">
	/// 温漂补偿使能状态。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set temperature drift compensation enable state.
	/// </summary>
	/// <param name="Enable">
	/// Temperature drift compensation enable state.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetLinearTemperatureDriftCompensationEnable(bool Enable) = 0;

	/// \~chinese
	/// <summary>
	/// 获取温漂补偿参数K。
	/// </summary>
	/// <param name="K">
	/// 温漂补偿参数K。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get temperature drift compensation param k.
	/// </summary>
	/// <param name="K">
	/// Temperature drift compensation param k.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetLinearTemperatureDriftCompensationParamK(float* K) = 0;

	/// \~chinese
	/// <summary>
	/// 设置温漂补偿参数K。
	/// </summary>
	/// <param name="K">
	/// 温漂补偿参数K。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set temperature drift compensation param k.
	/// </summary>
	/// <param name="K">
	/// Temperature drift compensation param k.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool SetLinearTemperatureDriftCompensationParamK(float K) = 0;

	/// \~chinese
	/// <summary>
	/// 获取极线校正参数。
	/// </summary>
	/// <param name="EpipolarRectificationParam">
	/// 极线校正参数。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get epipolar rectification params.
	/// </summary>
	/// <param name="EpipolarRectificationParam">
	/// Epipolar rectification params.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual	bool GetEpipolarRectificationParam(MPSizectorS_EpipolarRectificationParamStructType* EpipolarRectificationParam) = 0;

	#ifdef _WIN32
	#pragma endregion
	#endif

	/////////////////////////////////////////////////////////////////////
	//// Assistant Methods
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Assistant Methods
	#endif

	/// \~chinese
	/// <summary>
	/// 将曝光强度转化为曝光时间。
	/// </summary>
	/// <param name="ExposureIntensity">
	/// 曝光强度。
	/// </param>
	/// <param name="WorkingMode">
	/// 工作模式。
	/// </param>
	/// <param name="ExposureTime">
	/// 曝光时间。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Transfer exposure intensity to exposure time.
	/// </summary>
	/// <param name="ExposureIntensity">
	/// Exposure intensity.
	/// </param>
	/// <param name="WorkingMode">
	/// Working mode.
	/// </param>
	/// <param name="ExposureTime">
	/// Exposure time.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool TransferExpoIntensityToExpoTime(float ExposureIntensity, MPSizectorS_WorkingModeType WorkingMode, float* ExposureTime) = 0;

	/// \~chinese
	/// <summary>
	/// 将曝光时间转化为曝光强度。
	/// </summary>
	/// <param name="ExposureTime">
	/// 曝光时间。
	/// </param>
	/// <param name="WorkingMode">
	/// 工作模式。
	/// </param>
	/// <param name="ExposureIntensity">
	/// 曝光强度。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Transfer exposure time to exposure intensity.
	/// </summary>
	/// <param name="ExposureTime">
	/// Exposure time.
	/// </param>
	/// <param name="WorkingMode">
	/// Working mode.
	/// </param>
	/// <param name="ExposureIntensity">
	/// Exposure intensity.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool TransferExpoTimeToExpoIntensity(float ExposureTime, MPSizectorS_WorkingModeType WorkingMode, float* ExposureIntensity) = 0;

	/// \~chinese
	/// <summary>
	/// 设置用户旋转平移矩阵。
	/// </summary>
	/// <param name="ThetaX">
	/// 旋转角度X（以角度为单位）。
	/// </param>
	/// <param name="ThetaY">
	/// 旋转角度Y（以角度为单位）。
	/// </param>
	/// <param name="ThetaZ">
	/// 旋转角度Z（以角度为单位）。
	/// </param>
	/// <param name="kX">
	/// X轴缩放因子。
	/// </param>
	/// <param name="kY">
	/// Y轴缩放因子。
	/// </param>
	/// <param name="kZ">
	/// Z轴缩放因子。
	/// </param>
	/// <param name="bX">
	/// X轴平移向量。
	/// </param>
	/// <param name="bY">
	/// Y轴平移向量。
	/// </param>
	/// <param name="bZ">
	/// Z轴平移向量。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true，失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Set user rotation and translation matrix.
	/// </summary>
	/// <param name="ThetaX">
	/// Rotation angle X (in degrees).
	/// </param>
	/// <param name="ThetaY">
	/// Rotation angle Y (in degrees).
	/// </param>
	/// <param name="ThetaZ">
	/// Rotation angle Z (in degrees).
	/// </param>
	/// <param name="kX">
	/// X-axis scaling factor.
	/// </param>
	/// <param name="kY">
	/// Y-axis scaling factor.
	/// </param>
	/// <param name="kZ">
	/// Z-axis scaling factor.
	/// </param>
	/// <param name="bX">
	/// X-axis translation vector.
	/// </param>
	/// <param name="bY">
	/// Y-axis translation vector.
	/// </param>
	/// <param name="bZ">
	/// Z-axis translation vector.
	/// </param>
	/// <returns>
	/// Success state of the operation. True for success, false for failure.
	/// </returns>
	virtual bool SetUserRTMatrixByRotateScaleTranslate(float ThetaX, float ThetaY, float ThetaZ, float kX, float kY, float kZ, float bX, float bY, float bZ) = 0;

	/// \~chinese
	/// <summary>
	/// 从用户旋转平移矩阵中获取旋转角度和缩放因子。
	/// </summary>
	/// <param name="ThetaX">
	/// 用于返回旋转角度X（以角度为单位）的指针。函数将在此处存储旋转角度X。
	/// </param>
	/// <param name="ThetaY">
	/// 用于返回旋转角度Y（以角度为单位）的指针。函数将在此处存储旋转角度Y。
	/// </param>
	/// <param name="ThetaZ">
	/// 用于返回旋转角度Z（以角度为单位）的指针。函数将在此处存储旋转角度Z。
	/// </param>
	/// <param name="kX">
	/// 用于返回X轴缩放因子的指针。函数将在此处存储X轴缩放因子。
	/// </param>
	/// <param name="kY">
	/// 用于返回Y轴缩放因子的指针。函数将在此处存储Y轴缩放因子。
	/// </param>
	/// <param name="kZ">
	/// 用于返回Z轴缩放因子的指针。函数将在此处存储Z轴缩放因子。
	/// </param>
	/// <param name="bX">
	/// 用于返回X轴平移向量的指针。函数将在此处存储X轴平移向量。
	/// </param>
	/// <param name="bY">
	/// 用于返回Y轴平移向量的指针。函数将在此处存储Y轴平移向量。
	/// </param>
	/// <param name="bZ">
	/// 用于返回Z轴平移向量的指针。函数将在此处存储Z轴平移向量。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true，失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get rotation angles and scaling factors from user rotation-translation matrix.
	/// </summary>
	/// <param name="ThetaX">
	/// Pointer to store the rotation angle X (in degrees). The function will store the rotation angle X here.
	/// </param>
	/// <param name="ThetaY">
	/// Pointer to store the rotation angle Y (in degrees). The function will store the rotation angle Y here.
	/// </param>
	/// <param name="ThetaZ">
	/// Pointer to store the rotation angle Z (in degrees). The function will store the rotation angle Z here.
	/// </param>
	/// <param name="kX">
	/// Pointer to store the scaling factor for the X-axis. The function will store the X-axis scaling factor here.
	/// </param>
	/// <param name="kY">
	/// Pointer to store the scaling factor for the Y-axis. The function will store the Y-axis scaling factor here.
	/// </param>
	/// <param name="kZ">
	/// Pointer to store the scaling factor for the Z-axis. The function will store the Z-axis scaling factor here.
	/// </param>
	/// <param name="bX">
	/// Pointer to store the translation vector for the X-axis. The function will store the X-axis translation vector here.
	/// </param>
	/// <param name="bY">
	/// Pointer to store the translation vector for the Y-axis. The function will store the Y-axis translation vector here.
	/// </param>
	/// <param name="bZ">
	/// Pointer to store the translation vector for the Z-axis. The function will store the Z-axis translation vector here.
	/// </param>
	/// <returns>
	/// Success state of the operation. True for success, false for failure.
	/// </returns>
	virtual bool GetRotateScaleTranslateFromUserRTMatrix(float* ThetaX, float* ThetaY, float* ThetaZ, float* kX, float* kY, float* kZ, float* bX, float* bY, float* bZ) = 0;

	/// \~chinese
	/// <summary>
	/// 从文件读取所有配置。
	/// </summary>
	/// <param name="FileName">
	/// 配置文件名。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Read all configuration from file.
	/// </summary>
	/// <param name="FileName">
	/// File Name。
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool ReadSettingsFromFile(char* FileName) = 0;

	/// \~chinese
	/// <summary>
	/// 写入所有配置到文件。
	/// </summary>
	/// <param name="FileName">
	/// 配置文件名。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Write all configuration to file.
	/// </summary>
	/// <param name="FileName">
	/// File Name。
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool WriteSettingsToFile(char* FileName) = 0;

	/// \~chinese
	/// <summary>
	/// 写入标定参数到文件。
	/// </summary>
	/// <param name="FileName">
	/// 配置文件名。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Write calib param to file.
	/// </summary>
	/// <param name="FileName">
	/// File Name。
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool WriteCalibParamToFile(char* FileName) = 0;

	/// \~chinese
	/// <summary>
	/// 保存相机内缓存的数据和日志以及当前sdk运行的pc信息到指定路径。
	/// </summary>
	/// <param name="TargetPath">
	/// 目标路径
	/// </param>
	/// <param name="Content">
	/// 保存数据的类型
	/// </param>
	/// <param name="OnlySaveLastData">
	/// 是否仅保存最后一次拍摄的数据缓存
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Save the data and logs cached in the camera and the PC information on which the SDK is currently running to the specified path.
	/// </summary>
	/// <param name="TargetPath">
	/// Target file path
	/// </param>
	/// <param name="Content">
	/// The type of data to be saved
	/// </param>
	/// <param name="OnlySaveLastData">
	/// Whether to only save the last captured data cache
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool Dump(char* TargetPath, MPSizectorS_DumpContentType Content = MPSizectorS_DumpContentType::MPSizectorS_DumpContentType_Normal, bool OnlySaveLastData = false) = 0;

	/// \~chinese
    /// <summary>
    /// 通过目标灰度值, 获取相应曝光强度。
    /// </summary>
    /// <param name="TargerGrayValue">
    /// 目标灰度值。
    /// </param>
    /// <param name="ExpI">
    /// 曝光强度。
    /// </param>
    /// <param name="GrayValueTH">
    /// 灰度阈值, 目标灰度上下浮动的范围。
    /// </param>
    /// <param name="GrayWinSize">
    /// 图像中心计算平均灰度的窗口大小。
    /// </param>
    /// <returns>
    /// 操作是否成功。
    /// </returns>
    /// \~english
    /// <summary>
    /// Get exposure intensity by target gray.
    /// </summary>
    /// <param name="TargerGrayValue">
    /// Target gray value.
    /// </param>
    /// <param name="ExpI">
    /// Exposure intensity.
    /// </param>
    /// <param name="GrayValueTH">
    /// Gray value threshold.
    /// </param>
    /// <param name="GrayWinSize">
    /// WinSize to calculate gray average.
    /// </param>
    /// <returns>
    /// If action done.
    /// </returns>
	virtual bool GetExpIByTargetGray(float* ExpI, unsigned char TargerGrayValue, unsigned char GrayValueTH = 10, int GrayWinSize = 100) = 0;

	/// \~chinese
	/// <summary>
	/// 获取当前标定参数的坐标系模式。
	/// </summary>
	/// <param name="CoordinateMode">
	/// 坐标系模式。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get calib param coordinate mode.
	/// </summary>
	/// <param name="CoordinateMode">
	/// Coordinate mode.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool GetCalibParamCoordinateMode(unsigned char* CoordinateMode) = 0;

	/// \~chinese
	/// <summary>
	/// 转换标定参数的坐标系,由数据坐标系转换为相机坐标系。
	/// </summary>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Transform calib param from data coordinate to camera coordinate.
	/// </summary>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool TransformCalibParamCoordinateFromDataToCamera() = 0;

	/// \~chinese
	/// <summary>
	/// 转换标定参数的坐标系,由相机坐标系转换为数据坐标系。
	/// </summary>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Transform calib param from camera coordinate to data coordinate.
	/// </summary>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	virtual bool TransformCalibParamCoordinateFromCameraToData() = 0;

	/// \~chinese
	/// <summary>
	/// 获取当前投影仪类型。
	/// </summary>
	/// <returns>
	/// 当前投影仪类型。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get current projector type.
	/// </summary>
	/// <returns>
	/// Current projector type.
	/// </returns>
	virtual unsigned char GetCurrentProjectorType() = 0;

	#ifdef _WIN32
	#pragma endregion
	#endif

protected:
	void Init()
	{
		m_MPSizectorS_LogCallBackBase = 0;
		m_MPSizectorS_DeviceStateChangeCallBackBase = 0;
		m_MPSizectorS_DataCallBackBase = 0;
		m_MPSizectorS_HeadPackCallBackBase = 0;
	}

	virtual void SetLogCallBack(MPSizectorS_Ext::MPSizectorS_LogCallBackBase* CallBackFn) = 0;
	virtual void SetDeviceStateChangeCallBack(MPSizectorS_Ext::MPSizectorS_DeviceStateChangeCallBackBase* CallBackFn) = 0;
	virtual void SetDataCallBack(MPSizectorS_Ext::MPSizectorS_DataCallBackBase* CallBackFn) = 0;
	virtual void SetHeadPackCallBack(MPSizectorS_Ext::MPSizectorS_HeadPackCallBackBase* CallBackFn) = 0;

private:
    MPSizectorS_Ext::MPSizectorS_LogCallBackBase* m_MPSizectorS_LogCallBackBase;
	MPSizectorS_Ext::MPSizectorS_DeviceStateChangeCallBackBase* m_MPSizectorS_DeviceStateChangeCallBackBase;
	MPSizectorS_Ext::MPSizectorS_DataCallBackBase* m_MPSizectorS_DataCallBackBase;
	MPSizectorS_Ext::MPSizectorS_HeadPackCallBackBase* m_MPSizectorS_HeadPackCallBackBase;
}; 

/// \~chinese
/// <summary>
/// MPSizectorS的工厂类, 用于产生实例。
/// </summary>
/// \~english
/// <summary>
/// Factory class of MPSizectorS, used to generate instance and destruct instance.
/// </summary>
class DLL_EXPORT MPSizectorS_Factory
{
public :
	/// \~chinese
	/// <summary>
	/// 获取一个新的MPSizectorS实例。
	/// </summary>
	/// \~english
	/// <summary>
	/// Get a new instance of MPSizectorS.
	/// </summary>
	static IMPSizectorS* GetInstance(MPSizectorS_LogMediaType LogMedia = MPSizectorS_LogMediaType_Off, int BufferRate = 1);

	/// \~chinese
	/// <summary>
	/// 析构一个MPSizectorS实例 
	/// </summary>
	/// \~english
	/// <summary>
	/// Destruct MPSizectorS instance.
	/// </summary>
	static void DestructInstance(IMPSizectorS* Instance)
	{
		//因为回调对象在动态库外创建，因此释放也要在动态库外，而不应该在_DestructInstance（会调用动态库）中释放。
		Instance->FreeCallbackObject();
		_DestructInstance(Instance);
	}

private:
	static void _DestructInstance(IMPSizectorS* Instance);
};

}

#endif
