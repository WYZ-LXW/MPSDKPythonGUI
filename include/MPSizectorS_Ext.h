#ifndef __MPSIZECTORS_EXT_H__
#define __MPSIZECTORS_EXT_H__

#include <fstream>
#include <string.h>
#include "MPSizectorS_Types.h"

namespace mpapi
{
/// \~chinese
/// <summary>
/// 额外的辅助类和辅助函数，通常不要直接使用该类。
/// </summary>
/// \~english
/// <summary>
/// Additional helper classes and helper functions, usually not used directly.
/// </summary>
class DLL_EXPORT MPSizectorS_Ext
{
public:

	/// \~chinese
	/// <summary>
	/// 自定义流对象，传入自定义的流Read实现，或传入std::ifstream。
	/// </summary>
	/// \~english
	/// <summary>
	/// A custom stream object, passed to a custom stream Read implementation, or std::ifstream.
	/// </summary>
	class DLL_EXPORT CustomStream
	{ 
	public:
		typedef void (*CustomStreamReadImpl)(char* Dest, unsigned int Cnt);

		CustomStream(CustomStreamReadImpl Impl, int Len);
		CustomStream(std::ifstream* StdIfstream);

		void Read(char* Dest, unsigned int Cnt);
		int Length();

	private:
		CustomStreamReadImpl m_CustomStreamReadImpl;
		int m_CustomStreamLength;
		std::ifstream* m_StdIfstream;
	};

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
	typedef void (*MPSizectorS_DeviceStateChangeCallBackType) (MPSizectorS_DeviceStateType DeviceState);

	class MPSizectorS_DeviceStateChangeCallBackBase
	{
	public:
		virtual void Call(MPSizectorS_DeviceStateType param) = 0;
		virtual ~MPSizectorS_DeviceStateChangeCallBackBase(){}
	};

	template <class T>
	class MPSizectorS_DeviceStateChangeCallBackItem : public MPSizectorS_DeviceStateChangeCallBackBase
	{
	private:
		void (T::*CallBackFn_Ptr)(MPSizectorS_DeviceStateType);
		T* Obj_Ptr;

	public:
		void Call(MPSizectorS_DeviceStateType param)
		{
			if (!Obj_Ptr)
				return;

			(Obj_Ptr->*CallBackFn_Ptr)(param);
		}

		MPSizectorS_DeviceStateChangeCallBackItem(void (T::*_CallBackFn_Ptr)(MPSizectorS_DeviceStateType), T* _Obj_Ptr):CallBackFn_Ptr(_CallBackFn_Ptr), Obj_Ptr(_Obj_Ptr) {}
	};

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
	typedef void (*MPSizectorS_LogCallBackType) (const char* Log);

	class MPSizectorS_LogCallBackBase
	{
	public:
		virtual void Call(const char* param) = 0;
		virtual ~MPSizectorS_LogCallBackBase(){}
	};

	template <class T>
	class MPSizectorS_LogCallBackItem : public MPSizectorS_LogCallBackBase
	{
	private:
		void (T::*CallBackFn_Ptr)(const char*);
		T* Obj_Ptr;

	public:
		void Call(const char* param)
		{
			if (!Obj_Ptr)
				return;

			(Obj_Ptr->*CallBackFn_Ptr)(param);
		}

		MPSizectorS_LogCallBackItem(void (T::*_CallBackFn_Ptr)(const char*), T* _Obj_Ptr):CallBackFn_Ptr(_CallBackFn_Ptr), Obj_Ptr(_Obj_Ptr) {}
	};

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
	typedef void (*MPSizectorS_DataCallBackType) (MPSizectorS_DataFormatType DataFormat, MPSizectorS_DataFrameUndefinedStruct DataFrame);

	class MPSizectorS_DataCallBackBase
	{
	public:
		virtual void Call(MPSizectorS_DataFormatType param1, MPSizectorS_DataFrameUndefinedStruct param2) = 0;
		virtual ~MPSizectorS_DataCallBackBase(){}
	};

	template <class T>
	class MPSizectorS_DataCallBackItem : public MPSizectorS_DataCallBackBase
	{
	private:
		void (T::*CallBackFn_Ptr)(MPSizectorS_DataFormatType, MPSizectorS_DataFrameUndefinedStruct);
		T* Obj_Ptr;

	public:
		void Call(MPSizectorS_DataFormatType param1, MPSizectorS_DataFrameUndefinedStruct param2)
		{
			if (!Obj_Ptr)
				return;

			(Obj_Ptr->*CallBackFn_Ptr)(param1, param2);
		}

		MPSizectorS_DataCallBackItem(void (T::*_CallBackFn_Ptr)(MPSizectorS_DataFormatType, MPSizectorS_DataFrameUndefinedStruct), T* _Obj_Ptr):CallBackFn_Ptr(_CallBackFn_Ptr), Obj_Ptr(_Obj_Ptr) {}
	};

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
	typedef void (*MPSizectorS_HeadPackCallBackType) (MPSizectorS_HeadPackStructType HeadPack);

	class MPSizectorS_HeadPackCallBackBase
	{
	public:
		virtual void Call(MPSizectorS_HeadPackStructType param) = 0;
		virtual ~MPSizectorS_HeadPackCallBackBase(){}
	};

	template <class T>
	class MPSizectorS_HeadPackCallBackItem : public MPSizectorS_HeadPackCallBackBase
	{
	private:
		void (T::*CallBackFn_Ptr)(MPSizectorS_HeadPackStructType);
		T* Obj_Ptr;

	public:
		void Call(MPSizectorS_HeadPackStructType param)
		{
			if (!Obj_Ptr)
				return;

			(Obj_Ptr->*CallBackFn_Ptr)(param);
		}

		MPSizectorS_HeadPackCallBackItem(void (T::*_CallBackFn_Ptr)(MPSizectorS_HeadPackStructType), T* _Obj_Ptr):CallBackFn_Ptr(_CallBackFn_Ptr), Obj_Ptr(_Obj_Ptr) {}
	};

	/// \~chinese
	/// <summary>
	/// 创建一个新的CustomStream实例。
	/// </summary>
	/// <param name="Impl">
	/// 自定义的流Read实现。
	/// </param>
	/// \~english
	/// <summary>
	/// Get a new instance of MPSizectorS.
	/// </summary>
	static CustomStream* CreateCustomStream(CustomStream::CustomStreamReadImpl Impl, int Len);

	/// \~chinese
	/// <summary>
	/// 析构一个CustomStream实例 
	/// </summary>
	/// \~english
	/// <summary>
	/// Destruct MPSizectorS instance.
	/// </summary>
	static void DestructCustomStream(CustomStream* Instance);

	static bool LoadFromCustomStream(MPSizectorS_DataFrameUndefinedStruct* DataFrame, MPSizectorS_Ext::CustomStream* Stream, int* LoadLength = NULL, float* ColorDepthMin = NULL, float* ColorDepthMax = NULL);
	
	/// \~chinese
	/// <summary>
	/// 从本地加载XML配置文件到SettingsStructType结构体
	/// </summary>
	/// <param name="Filepath">
	/// XML的路径
	/// </param>
	/// <param name="Setings">
	/// SettingsStructType结构体
	/// </param>
	/// \~english
	/// <summary>
	/// Load the XML configuration file locally into the SettingsStructType struct
	/// </summary>
	static bool LoadSettingFromXML(char* Filepath,MPSizectorS_SettingsStructType* Setings, char* errorMsg = nullptr, int errorMsgLength = 0);

	/// \~chinese
	/// <summary>
	/// 从SettingsStructType结构体中保存到本地路径
	/// </summary>
	/// <param name="Filepath">
	/// XML的路径
	/// </param>
	/// <param name="Setings">
	/// SettingsStructType结构体
	/// </param>
	/// \~english
	/// <summary>
	/// Save to the local path from the SettingsStructType struct
	/// </summary>
	static bool SaveSettingToXML(char* Filepath, MPSizectorS_SettingsStructType Setings);

	/// \~chinese
	/// <summary>
	/// 保存标定参数到本地文件
	/// </summary>
	/// <param name="Filepath">
	/// 文件路径
	/// </param>
	/// <param name="CalibParam">
	/// 标定参数结构体
	/// </param>
	/// <param name="DeviceInfo">
	/// 设备信息结构体
	/// </param>
	/// \~english
	/// <summary>
	/// Save to the local path from the SettingsStructType struct
	/// </summary>
	/// <param name="Filepath">
	/// File path
	/// </param>
	/// <param name="CalibParam">
	/// Calib param
	/// </param>
	/// <param name="DeviceInfo">
	/// Device info
	/// </param>
	static bool SaveCalibParamToXML(char* Filepath, MPSizectorS_CalibParamStructType CalibParam, MPSizectorS_DeviceInfoStructType DeviceInfo);

	/// \~chinese
	/// <summary>
	/// 从本地文件加载标定参数
	/// </summary>
	/// <param name="Filepath">
	/// 文件路径
	/// </param>
	/// <param name="CalibParam">
	/// 标定参数结构体
	/// </param>
	/// \~english
	/// <summary>
	/// Save to the local path from the SettingsStructType struct
	/// </summary>
	/// <param name="Filepath">
	/// File path
	/// </param>
	/// <param name="CalibParam">
	/// Calib param
	/// </param>
	static bool LoadCalibParamFromXML(char* Filepath, MPSizectorS_CalibParamStructType* CalibParam);

	/// \~chinese
	/// <summary>
	/// 将标定参数变换到以相机为坐标原点
	/// </summary>
	/// <param name="CalibParam">
	/// 标定参数结构体
	/// </param>
	/// <param name="ProjectorCount">
	/// 投影仪数量
	/// </param>
	/// \~english
	/// <summary>
	/// Transform the calibration parameters to the camera as the coordinate origin
	/// </summary>
	/// <param name="CalibParam">
	/// Calib param
	/// </param>
	/// <param name="ProjectorCount">
	/// Projector Count
	/// </param>
	static bool TransformCalibParam(MPSizectorS_CalibParamStructType* CalibParam, int ProjectorCount);
};

}

#endif
