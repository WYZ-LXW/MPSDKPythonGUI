#ifndef __MPSIZECTORS_C_API_H__
#define __MPSIZECTORS_C_API_H__

#include "MPSizectorS_Ext.h"
#include "MPSizectorS_API.h"

namespace mpapi
{
/// \~chinese
/// <summary>
/// C语言风格函数，参考MPSizectorS_Ext和MPSizectorS_API中对应函数的说明。
/// </summary>
/// \~english
/// <summary>
/// C-style function. See the illustration of corresponding member of MPSizectorS_Ext and MPSizectorS_API.
/// </summary>
extern "C"
{
	/// \~chinese
	/// <summary>
	/// 获取API版本号。
	/// </summary>
	/// \~english
	/// <summary>
	/// Get API Version. 
	/// </summary>
	DLL_EXPORT float GetAPIVersion();

#ifdef _WIN32
#pragma region MPSizectorS C API
#endif

	/////////////////////////////////////////////////////////////////////
	//// Device Create and Delete
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Device Create and Delete
	#endif

	//Device Create and Delete
	/// \~chinese
	/// <summary>
	/// C语言风格函数，获取一个新的MPSizectorS实例。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. Get a new instance of MPSizectorS. \n
	/// </summary>
	DLL_EXPORT IMPSizectorS* MPSizectorS_Create(MPSizectorS_LogMediaType LogMedia, int BufferRate);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，删除一个MPSizectorS实例。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. Delete a MPSizectorS instance. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Delete(IMPSizectorS* PIMPSizectorS);

	#ifdef _WIN32
	#pragma endregion
	#endif

	/////////////////////////////////////////////////////////////////////
	//// Device Control Methods
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Device Control Methods
	#endif

	// Connection Operations

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_UpdateDeviceList(IMPSizectorS* PIMPSizectorS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT int MPSizectorS_GetDeviceCount(IMPSizectorS* PIMPSizectorS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_GetDeviceInfo(IMPSizectorS* PIMPSizectorS, MPSizectorS_DeviceInfoStructType* pDeviceInfo, int Index);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_GetCurrentDeviceInfo(IMPSizectorS* PIMPSizectorS, MPSizectorS_DeviceInfoStructType* pDeviceInfo); 

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Open(IMPSizectorS* PIMPSizectorS, MPSizectorS_DeviceInfoStructType DeviceInfo); 

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Reconnect(IMPSizectorS* PIMPSizectorS); 

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Close(IMPSizectorS* PIMPSizectorS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT MPSizectorS_DeviceStateType MPSizectorS_GetDeviceState(IMPSizectorS* PIMPSizectorS); 

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_SetAutoReconnect(IMPSizectorS* PIMPSizectorS, bool AutoReconnect);

	//Capture Control

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_FireSoftwareTrigger(IMPSizectorS* PIMPSizectorS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Snap(IMPSizectorS* PIMPSizectorS, bool SoftwareTrigger, MPSizectorS_DataFormatType* DataFormat, MPSizectorS_DataFrameUndefinedStruct* Data, unsigned int TimeOutMS);
	
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SnapMultiFrame2D(IMPSizectorS* PIMPSizectorS, std::vector<float> ExposureList, std::vector<MPSizectorS_DataFrameUndefinedStruct>& DataList, unsigned int SingleFrameTimeOutMS);

	#ifdef _WIN32
	#pragma endregion
	#endif

	/////////////////////////////////////////////////////////////////////
	//// Device Callback
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Device Callback
	#endif

	//Call Back Setting

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_SetLogCallBack(IMPSizectorS* PIMPSizectorS, MPSizectorS_LogCallBackType CallBackFn); 

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_SetDeviceStateChangeCallBack(IMPSizectorS* PIMPSizectorS, MPSizectorS_DeviceStateChangeCallBackType CallBackFn);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_SetDataCallBack(IMPSizectorS* PIMPSizectorS, MPSizectorS_DataCallBackType CallBackFn);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_SetHeadPackCallBack(IMPSizectorS* PIMPSizectorS, MPSizectorS_HeadPackCallBackType CallBackFn);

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
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetWorkingMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_WorkingModeType* WorkingMode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetWorkingMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_WorkingModeType WorkingMode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetHoldState(IMPSizectorS* PIMPSizectorS, bool* HoldState);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetHoldState(IMPSizectorS* PIMPSizectorS, bool HoldState);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetBinningState(IMPSizectorS* PIMPSizectorS, bool* BinningState);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetBinningState(IMPSizectorS* PIMPSizectorS, bool BinningState);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetROIX0Ratio(IMPSizectorS* PIMPSizectorS, unsigned char* ROIX0Ratio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetROIX0Ratio(IMPSizectorS* PIMPSizectorS, unsigned char ROIX0Ratio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetROIY0Ratio(IMPSizectorS* PIMPSizectorS, unsigned char* ROIY0Ratio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetROIY0Ratio(IMPSizectorS* PIMPSizectorS, unsigned char ROIY0Ratio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetROIWidthRatio(IMPSizectorS* PIMPSizectorS, unsigned char* ROIWidthRatio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetROIWidthRatio(IMPSizectorS* PIMPSizectorS, unsigned char ROIWidthRatio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetROIHeightRatio(IMPSizectorS* PIMPSizectorS, unsigned char* ROIHeightRatio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetROIHeightRatio(IMPSizectorS* PIMPSizectorS, unsigned char ROIHeightRatio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetTriggerSource(IMPSizectorS* PIMPSizectorS, MPSizectorS_TriggerSourceType* TriggerSource);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetTriggerSource(IMPSizectorS* PIMPSizectorS, MPSizectorS_TriggerSourceType TriggerSource);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetBasicSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_BasicSettingsStructType* BasicSettings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetBasicSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_BasicSettingsStructType BasicSettings);

	//Exposure Settings

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExposureMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_ExposureModeType* ExposureMode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExposureMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_ExposureModeType ExposureMode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExposureNumber(IMPSizectorS* PIMPSizectorS, unsigned char* ExposureNumber);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExposureNumber(IMPSizectorS* PIMPSizectorS, unsigned char ExposureNumber);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetAutoHDRPriority(IMPSizectorS* PIMPSizectorS, unsigned char* AutoHDRPriority);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetAutoHDRPriority(IMPSizectorS* PIMPSizectorS, unsigned char AutoHDRPriority);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetAutoPHDRQuality(IMPSizectorS* PIMPSizectorS, unsigned char* AutoPHDRQuality);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetAutoPHDRQuality(IMPSizectorS* PIMPSizectorS, unsigned char AutoPHDRQuality);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExposureBasicSetting(IMPSizectorS* PIMPSizectorS, MPSizectorS_ExposureBasicSettingStructType* ExposureBasicSetting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExposureBasicSetting(IMPSizectorS* PIMPSizectorS, MPSizectorS_ExposureBasicSettingStructType ExposureBasicSetting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetUserGain(IMPSizectorS* PIMPSizectorS, unsigned char* UserGain);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetUserGain(IMPSizectorS* PIMPSizectorS, unsigned char UserGain);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExposureIntensity3D_1st(IMPSizectorS* PIMPSizectorS, float* ExposureIntensity3D_1st);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExposureIntensity3D_1st(IMPSizectorS* PIMPSizectorS, float ExposureIntensity3D_1st);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExposureIntensity3D_2nd(IMPSizectorS* PIMPSizectorS, float* ExposureIntensity3D_2nd);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExposureIntensity3D_2nd(IMPSizectorS* PIMPSizectorS, float ExposureIntensity3D_2nd);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExposureIntensity3D_3rd(IMPSizectorS* PIMPSizectorS, float* ExposureIntensity3D_3rd);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。\n
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n\n
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExposureIntensity3D_3rd(IMPSizectorS* PIMPSizectorS, float ExposureIntensity3D_3rd);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExposureIntensity2D(IMPSizectorS* PIMPSizectorS, float* ExposureIntensity2D);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExposureIntensity2D(IMPSizectorS* PIMPSizectorS, float ExposureIntensity2D);	

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMultiHeadExpoVarMode(IMPSizectorS* PIMPSizectorS, unsigned char* MultiHeadExpoVarMode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetMultiHeadExpoVarMode(IMPSizectorS* PIMPSizectorS, unsigned char MultiHeadExpoVarMode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMultiHeadExpoVarRatio(IMPSizectorS* PIMPSizectorS, unsigned char* MultiHeadExpoVarRatio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetMultiHeadExpoVarRatio(IMPSizectorS* PIMPSizectorS, unsigned char MultiHeadExpoVarRatio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExposureSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_ExposureSettingsStructType* ExposureSettings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExposureSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_ExposureSettingsStructType ExposureSettings);

	//External Exposure Settings

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExternalExposureEnable(IMPSizectorS* PIMPSizectorS, unsigned char* ExternalExposureEnable);	

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExternalExposureEnable(IMPSizectorS* PIMPSizectorS, unsigned char ExternalExposureEnable);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExternalExposureGain(IMPSizectorS* PIMPSizectorS, unsigned short* ExternalExposureGain);	

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExternalExposureGain(IMPSizectorS* PIMPSizectorS, unsigned short ExternalExposureGain);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExternalExposureTimeWhite_us(IMPSizectorS* PIMPSizectorS, unsigned short* ExternalExposureTimeWhite_us);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExternalExposureTimeWhite_us(IMPSizectorS* PIMPSizectorS, unsigned short ExternalExposureTimeWhite_us);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExternalExposureTimeRed_us(IMPSizectorS* PIMPSizectorS, unsigned short* ExternalExposureTimeRed_us);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExternalExposureTimeRed_us(IMPSizectorS* PIMPSizectorS, unsigned short ExternalExposureTimeRed_us);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExternalExposureTimeGreen_us(IMPSizectorS* PIMPSizectorS, unsigned short* ExternalExposureTimeGreen_us);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExternalExposureTimeGreen_us(IMPSizectorS* PIMPSizectorS, unsigned short ExternalExposureTimeGreen_us);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExternalExposureTimeBlue_us(IMPSizectorS* PIMPSizectorS, unsigned short* ExternalExposureTimeBlue_us);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExternalExposureTimeBlue_us(IMPSizectorS* PIMPSizectorS, unsigned short ExternalExposureTimeBlue_us);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExternalExposureSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_ExternalExposureSettingsStructType* ExternalExposureSettings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExternalExposureSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_ExternalExposureSettingsStructType ExternalExposureSettings);

	//Reconstruction Settings

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetOverExposureFilterThreshold_Custom(IMPSizectorS* PIMPSizectorS, unsigned char* OverExposureFilterThreshold);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetOverExposureFilterThreshold(IMPSizectorS* PIMPSizectorS, unsigned char* OverExposureFilterThreshold);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetOverExposureFilterThreshold(IMPSizectorS* PIMPSizectorS, unsigned char OverExposureFilterThreshold);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetValidPointThreshold0(IMPSizectorS* PIMPSizectorS, unsigned char* ValidPointThreshold0);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetValidPointThreshold0(IMPSizectorS* PIMPSizectorS, unsigned char ValidPointThreshold0);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetValidPointThreshold1(IMPSizectorS* PIMPSizectorS, unsigned char* ValidPointThreshold1);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetValidPointThreshold1(IMPSizectorS* PIMPSizectorS, unsigned char ValidPointThreshold1);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetBurrFilterThreshold0(IMPSizectorS* PIMPSizectorS, unsigned char* BurrFilterThreshold0);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetBurrFilterThreshold0(IMPSizectorS* PIMPSizectorS, unsigned char BurrFilterThreshold0);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetBurrFilterThreshold1(IMPSizectorS* PIMPSizectorS, unsigned char* BurrFilterThreshold1);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetBurrFilterThreshold1(IMPSizectorS* PIMPSizectorS, unsigned char BurrFilterThreshold1);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetPreProcessLoopNum(IMPSizectorS* PIMPSizectorS, unsigned char* PreProcessLoopNum);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetPreProcessLoopNum(IMPSizectorS* PIMPSizectorS, unsigned char PreProcessLoopNum);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetPreProcessThreshold(IMPSizectorS* PIMPSizectorS, unsigned char* ProcessThreshold);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetPreProcessThreshold(IMPSizectorS* PIMPSizectorS, unsigned char ProcessThreshold);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetPreProcess_PresetMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_HardwarePreprocessModeType* Mode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetPreProcess_PresetMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_HardwarePreprocessModeType Mode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetBurrFilter_PresetMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_HardwarePreprocessModeType* Mode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetBurrFilter_PresetMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_HardwarePreprocessModeType Mode);
	
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetValidPointThreshold_PresetMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_HardwarePreprocessModeType* Mode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetValidPointThreshold_PresetMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_HardwarePreprocessModeType Mode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetReconstructionSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_ReconstructionSettingsStructType* ReconstructionSettings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetReconstructionSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_ReconstructionSettingsStructType ReconstructionSettings);

	//Multi Head Settings

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetProjectionMode(IMPSizectorS* PIMPSizectorS, unsigned char* ProjectionMode);	

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetProjectionMode(IMPSizectorS* PIMPSizectorS, unsigned char ProjectionMode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMergeParam0(IMPSizectorS* PIMPSizectorS, unsigned char* MergeParam0);	

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetMergeParam0(IMPSizectorS* PIMPSizectorS, unsigned char MergeParam0);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMergeParam1(IMPSizectorS* PIMPSizectorS, unsigned char* MergeParam1);	

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetMergeParam1(IMPSizectorS* PIMPSizectorS, unsigned char MergeParam1);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMergeParam2(IMPSizectorS* PIMPSizectorS, unsigned char* MergeParam2);	

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetMergeParam2(IMPSizectorS* PIMPSizectorS, unsigned char MergeParam2);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMergeParam3(IMPSizectorS* PIMPSizectorS, unsigned char* MergeParam3);	

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetMergeParam3(IMPSizectorS* PIMPSizectorS, unsigned char MergeParam3);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMergeThreshold(IMPSizectorS* PIMPSizectorS, unsigned char* MergeThreshold);	

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetMergeThreshold(IMPSizectorS* PIMPSizectorS, unsigned char MergeThreshold);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMergeNumber(IMPSizectorS* PIMPSizectorS, unsigned char* MergeNumber);	

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetMergeNumber(IMPSizectorS* PIMPSizectorS, unsigned char MergeNumber);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMultiHeadSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_MultiHeadSettingsStructType* MultiHeadSettings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetMultiHeadSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_MultiHeadSettingsStructType MultiHeadSettings);

	//Post Process

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetDataOutMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_DataOutModeType* DataOutMode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetDataOutMode(IMPSizectorS* PIMPSizectorS, MPSizectorS_DataOutModeType DataOutMode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetUserRTMatrixEnableState(IMPSizectorS* PIMPSizectorS, bool* UserRTMatrixEnableState);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetUserRTMatrixEnableState(IMPSizectorS* PIMPSizectorS, bool UserRTMatrixEnableState);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetUserRTMatrix(IMPSizectorS* PIMPSizectorS, MPSizectorS_RTMatrixStructType* UserRTMatrix);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetUserRTMatrix(IMPSizectorS* PIMPSizectorS, MPSizectorS_RTMatrixStructType UserRTMatrix);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetPointScaleSetting(IMPSizectorS* PIMPSizectorS, MPSizectorS_PointScaleSettingStructType* PointScaleSetting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetPointScaleSetting(IMPSizectorS* PIMPSizectorS, MPSizectorS_PointScaleSettingStructType PointScaleSetting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetRangeCheckEnableState(IMPSizectorS* PIMPSizectorS, bool* RangeCheckEnableState);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetRangeCheckEnableState(IMPSizectorS* PIMPSizectorS, bool RangeCheckEnableState);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetRangeCheckSetting(IMPSizectorS* PIMPSizectorS, MPSizectorS_RangeCheckSettingStructType* RangeCheckSetting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetRangeCheckSetting(IMPSizectorS* PIMPSizectorS, MPSizectorS_RangeCheckSettingStructType RangeCheckSetting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetPostProcessSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_PostProcessSettingsStructType* PostProcessSettings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetPostProcessSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_PostProcessSettingsStructType PostProcessSettings);

	//IO Setting

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetEXTIOOutput(IMPSizectorS* PIMPSizectorS, unsigned char* EXTIOOutput);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetEXTIOOutput(IMPSizectorS* PIMPSizectorS, unsigned char EXTIOOutput);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetEXTIO0Setting(IMPSizectorS* PIMPSizectorS, MPSizectorS_OutputPinSettingStructType* EXTIOO0Setting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetEXTIO0Setting(IMPSizectorS* PIMPSizectorS, MPSizectorS_OutputPinSettingStructType EXTIOO0Setting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetEXTIO1Setting(IMPSizectorS* PIMPSizectorS, MPSizectorS_OutputPinSettingStructType* EXTIOO1Setting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetEXTIO1Setting(IMPSizectorS* PIMPSizectorS, MPSizectorS_OutputPinSettingStructType EXTIOO1Setting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetHWTriggerSetting(IMPSizectorS* PIMPSizectorS, MPSizectorS_HWTriggerSettingStructType* HWTriggerSeting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetHWTriggerSetting(IMPSizectorS* PIMPSizectorS, MPSizectorS_HWTriggerSettingStructType HWTriggerSeting);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetIOSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_IOSettingsStructType* IOSettings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetIOSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_IOSettingsStructType IOSettings);

	//General Setting

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetAutoSleepEnableState(IMPSizectorS* PIMPSizectorS, bool* AutoSleepEnableState);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetAutoSleepEnableState(IMPSizectorS* PIMPSizectorS, bool AutoSleepEnableState);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetAutoSleepDelayMS(IMPSizectorS* PIMPSizectorS, unsigned short* AutoSleepDelayMS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetAutoSleepDelayMS(IMPSizectorS* PIMPSizectorS, unsigned short AutoSleepDelayMS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetGeneralSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_GeneralSettingsStructType* GeneralSettings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetGeneralSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_GeneralSettingsStructType GeneralSettings);

	//All Settings

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_SettingsStructType* Settings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_SettingsStructType Settings);

	//Flash operations

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetDefaultSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_SettingsStructType* Settings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SaveSettingsAsDefault(IMPSizectorS* PIMPSizectorS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_LoadDefaultSettings(IMPSizectorS* PIMPSizectorS);

	//GetCalibParam

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetCalibParamStruct(IMPSizectorS* PIMPSizectorS, MPSizectorS_CalibParamStructType* CalibParam);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetCalibParamStruct_CameraAsOrigin(IMPSizectorS* PIMPSizectorS, MPSizectorS_CalibParamStructType* CalibParam);

	//Data Tag
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetDataTag(IMPSizectorS* PIMPSizectorS, unsigned short* DataTag);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetDataTag(IMPSizectorS* PIMPSizectorS, unsigned short DataTag);

	//States

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetEXTIOInput(IMPSizectorS* PIMPSizectorS, unsigned char* EXTIOInput);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetTempCore(IMPSizectorS* PIMPSizectorS, MPSizectorS_TemperatureFeedbackStructType* TempCore);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetTemp0(IMPSizectorS* PIMPSizectorS, MPSizectorS_TemperatureFeedbackStructType* Temp0);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetTemp1(IMPSizectorS* PIMPSizectorS, MPSizectorS_TemperatureFeedbackStructType* Temp1);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetTemp2(IMPSizectorS* PIMPSizectorS, MPSizectorS_TemperatureFeedbackStructType* Temp2);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetStartUpTimeMS(IMPSizectorS* PIMPSizectorS, unsigned int* StartUpTimeMS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetConnectionTimeMS(IMPSizectorS* PIMPSizectorS, unsigned int* ConnectionTimeMS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSnapCnt(IMPSizectorS* PIMPSizectorS, unsigned int* SnapCnt);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetTotalTransferRetryNum(IMPSizectorS* PIMPSizectorS, unsigned short* TotalTransferRetryNum);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetCurrentTransferRetryNum(IMPSizectorS* PIMPSizectorS, unsigned short* CurrentTransferRetryNum);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetTotalCaptureRetryNum(IMPSizectorS* PIMPSizectorS, unsigned short* TotalCaptureRetryNum);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetCurrentTSN(IMPSizectorS* PIMPSizectorS, MPSizectorS_TSNStructType* CurrentTSN);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSoftwareTSN(IMPSizectorS* PIMPSizectorS, MPSizectorS_TSNStructType* SoftwareTSN);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetAutoTSN(IMPSizectorS* PIMPSizectorS, MPSizectorS_TSNStructType* AutoTSN);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetHardwareTSN(IMPSizectorS* PIMPSizectorS, MPSizectorS_TSNStructType* HardwareTSN);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetDebugRegisters(IMPSizectorS* PIMPSizectorS, unsigned int* DebugRegisters);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetStates(IMPSizectorS* PIMPSizectorS, MPSizectorS_StatesStructType* States);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetHardwareTimeStamps(IMPSizectorS* PIMPSizectorS, MPSizectorS_HardwareTimeStampsStructType* HardwareTimeStamps);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMultiHeadConfig(IMPSizectorS* PIMPSizectorS, unsigned int* MultiHeadConfig);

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
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpertSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_ExpertSettingsStructType* ExpertSettings);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExpertSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_ExpertSettingsStructType ExpertSettings);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpROINum(IMPSizectorS* PIMPSizectorS, unsigned char* ExpROINum);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExpROINum(IMPSizectorS* PIMPSizectorS, unsigned char ExpROINum);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpROIXCenter(IMPSizectorS* PIMPSizectorS, unsigned short* ExpROIRatio, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExpROIXCenter(IMPSizectorS* PIMPSizectorS, unsigned short ExpROIRatio, int Index);
	/// \~chinese
/// <summary>
/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
/// </summary>
/// \~english
/// <summary>
/// C-style function. See the illustration of corresponding member of IMPSizector. \n
/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpROIYCenter(IMPSizectorS* PIMPSizectorS, unsigned short* ExpROIRatio, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExpROIYCenter(IMPSizectorS* PIMPSizectorS, unsigned short ExpROIRatio, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpROIWidth(IMPSizectorS* PIMPSizectorS, unsigned short* ExpROIRatio, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExpROIWidth(IMPSizectorS* PIMPSizectorS, unsigned short ExpROIRatio, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpROIHeight(IMPSizectorS* PIMPSizectorS, unsigned short* ExpROIRatio, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExpROIHeight(IMPSizectorS* PIMPSizectorS, unsigned short ExpROIRatio, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpROIShape(IMPSizectorS* PIMPSizectorS, unsigned char* ExpROIMode, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExpROIShape(IMPSizectorS* PIMPSizectorS, unsigned char ExpROIShape, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpROIBaseEnable(IMPSizectorS* PIMPSizectorS, bool* ExpROIBaseEnable, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExpROIBaseEnable(IMPSizectorS* PIMPSizectorS, bool ExpROIBaseEnable, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpROIPolarity(IMPSizectorS* PIMPSizectorS, unsigned char* ExpROIProperty, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExpROIPolarity(IMPSizectorS* PIMPSizectorS, unsigned char ExpROIProperty, int Index);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSuppressExpo1Enable(IMPSizectorS* PIMPSizectorS, bool* SuppressExpo1Enable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSuppressExpo1Enable(IMPSizectorS* PIMPSizectorS, bool SuppressExpo1Enable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSuppressExpo2Enable(IMPSizectorS* PIMPSizectorS, bool* SuppressExpo2Enable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSuppressExpo2Enable(IMPSizectorS* PIMPSizectorS, bool SuppressExpo2Enable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSuppressExpo3Enable(IMPSizectorS* PIMPSizectorS, bool* SuppressExpo3Enable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSuppressExpo3Enable(IMPSizectorS* PIMPSizectorS, bool SuppressExpo3Enable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetFlipXEnable(IMPSizectorS* PIMPSizectorS, bool* FlipXEnable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetFlipXEnable(IMPSizectorS* PIMPSizectorS, bool FlipXEnable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetFlipYEnable(IMPSizectorS* PIMPSizectorS, bool* FlipYEnable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetFlipYEnable(IMPSizectorS* PIMPSizectorS, bool FlipYEnable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetFlipNextBinningStateEnable(IMPSizectorS* PIMPSizectorS, bool* FlipNextBinningStateEnable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetFlipNextBinningStateEnable(IMPSizectorS* PIMPSizectorS, bool FlipNextBinningStateEnable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetAntilampFlickerMode(IMPSizectorS* PIMPSizectorS, unsigned char* AntilampFlickerMode);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetAntilampFlickerMode(IMPSizectorS* PIMPSizectorS, unsigned char AntilampFlickerMode);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetMonitorPosition(IMPSizectorS* PIMPSizectorS, unsigned char Position,unsigned short* X,  unsigned short* Y);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetMonitorPosition(IMPSizectorS* PIMPSizectorS, unsigned char Position, unsigned short X,  unsigned short Y);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetLastZAt(IMPSizectorS* PIMPSizectorS, unsigned char Positon, unsigned char Head ,float* LastZAt);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetAutoHDRAdvanceSettingsEnable(IMPSizectorS* PIMPSizectorS, bool* AutoHDRAdvanceSettingsEnable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetAutoHDRAdvanceSettingsEnable(IMPSizectorS* PIMPSizectorS, bool AutoHDRAdvanceSettingsEnable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetDiffPrejudgePatternEnable(IMPSizectorS* PIMPSizectorS, bool* DiffPrejudgePatternEnable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetDiffPrejudgePatternEnable(IMPSizectorS* PIMPSizectorS, bool DiffPrejudgePatternEnable);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetPrejudgePatternGain(IMPSizectorS* PIMPSizectorS, unsigned char* PrejudgePatternGain);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetPrejudgePatternGain(IMPSizectorS* PIMPSizectorS, unsigned char PrejudgePatternGain);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetAutoHDRAdvanceSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_AutoHDRAdvanceSettingsStructType* AutoHDRAdvanceSettings);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetAutoHDRAdvanceSettings(IMPSizectorS* PIMPSizectorS, MPSizectorS_AutoHDRAdvanceSettingsStructType AutoHDRAdvanceSettings);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpICoef(IMPSizectorS* PIMPSizectorS, float* ExpICoef);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetExpICoef(IMPSizectorS* PIMPSizectorS, float ExpICoef);

	//Corrections

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_CorrectDistortion(IMPSizectorS* PIMPSizectorS, float ExpI, MPSizectorS_WorkingModeType SnapWorkingMode = MPSizectorS_WorkingModeType_3D_SuperPrecise, bool EnableSaveToDevice = true);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SaveCorrectionParams(IMPSizectorS* PIMPSizectorS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetCorrectionMode(IMPSizectorS* PIMPSizectorS, unsigned int* Mode);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetCorrectionMode(IMPSizectorS* PIMPSizectorS, unsigned int Mode);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetCorrectionParam(IMPSizectorS* PIMPSizectorS, int HeadIndex, int ParamIndex, float* Param);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetCorrectionParam(IMPSizectorS* PIMPSizectorS, int HeadIndex, int ParamIndex, float Param);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SaveCorrectionParamToXML(IMPSizectorS* PIMPSizectorS, char* FileName);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_LoadCorrectionParamFromXML(IMPSizectorS* PIMPSizectorS, char* FileName);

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
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSensorExpBaseTime(IMPSizectorS* PIMPSizectorS, unsigned int* SensorExpBaseTime);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSensorExpBaseTime(IMPSizectorS* PIMPSizectorS, unsigned int SensorExpBaseTime);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetAntiNoiseLevel(IMPSizectorS* PIMPSizectorS, unsigned char* AntiNoiseLevel);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetAntiNoiseLevel(IMPSizectorS* PIMPSizectorS, unsigned char AntiNoiseLevel);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetPatternPeriod1(IMPSizectorS* PIMPSizectorS, unsigned char* PatternPeriod1);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetPatternPeriod1(IMPSizectorS* PIMPSizectorS, unsigned char PatternPeriod1);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetPatternPeriod2(IMPSizectorS* PIMPSizectorS, unsigned char PatternPeriod2);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetPatternPeriod2(IMPSizectorS* PIMPSizectorS, unsigned char* PatternPeriod2);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetReconZMin(IMPSizectorS* PIMPSizectorS, float ZMin);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetReconZMin(IMPSizectorS* PIMPSizectorS, float* ZMin);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetReconZMax(IMPSizectorS* PIMPSizectorS, float ZMax);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetReconZMax(IMPSizectorS* PIMPSizectorS, float* ZMax);

	#ifdef _WIN32
	#pragma endregion
	#endif

	/////////////////////////////////////////////////////////////////////
	//// Low Level Device Control Methods
	/////////////////////////////////////////////////////////////////////

	#ifdef _WIN32
	#pragma region Low Level Device Control Methods
	#endif

	//Low Level Control Commands

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_PhyReconnect(IMPSizectorS* PIMPSizectorS);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_PhyReset(IMPSizectorS* PIMPSizectorS);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_PhyDisconnect(IMPSizectorS* PIMPSizectorS);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_CoreHardReset(IMPSizectorS* PIMPSizectorS);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT  bool MPSizectorS_GetPhyFWVersion(IMPSizectorS* PIMPSizectorS, float *PhyFWVersion);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT  bool MPSizectorS_GetPhyInstanceID(IMPSizectorS* PIMPSizectorS, unsigned int* InstanceID);

	//Log Level Control

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetLogImportanceLevel(IMPSizectorS* pIMPSizectorS, unsigned char* LogImportanceLevel);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetLogImportanceLevel(IMPSizectorS* pIMPSizectorS, unsigned char LogImportanceLevel);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetLogTypeLevel(IMPSizectorS* pIMPSizectorS, unsigned char* LogTypeLevel);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetLogTypeLevel(IMPSizectorS* pIMPSizectorS, unsigned char LogTypeLevel);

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
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSoftwarePreprocessCount(IMPSizectorS* PIMPSizectorS, unsigned int* Count);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SoftwarePreprocessClear(IMPSizectorS* PIMPSizectorS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSoftwarePreprocessEnable(IMPSizectorS* PIMPSizectorS, bool* Enable);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSoftwarePreprocessEnable(IMPSizectorS* PIMPSizectorS, bool Enable);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT MPSizectorS_SoftwarePreprocessType GetSoftwarePreprocessTypeAt(IMPSizectorS* PIMPSizectorS, unsigned int Index);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSoftwarePreprocessModeAt(IMPSizectorS* PIMPSizectorS, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType* Mode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_AppendSoftwarePreprocess_Mend(IMPSizectorS* PIMPSizectorS, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamWinSize2 = 3, unsigned char Method = 1);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSoftwarePreprocess_MendAt(IMPSizectorS* PIMPSizectorS, unsigned int index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char* ParamWinSize, unsigned char* ParamWinSize2, unsigned char* Method);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSoftwarePreprocess_MendAt(IMPSizectorS* PIMPSizectorS, unsigned int index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamWinSize2 = 3, unsigned char Method = 1);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_AppendSoftwarePreprocess_RemoveBurrs(IMPSizectorS* PIMPSizectorS, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamWinSize2 = 2,
		unsigned char ParamSlopeLevel = 50, unsigned char ParamNeighborCloseLevel = 50, unsigned char ParamNeighborNumLevel = 50, unsigned char ParamEdgeSuppressLevel = 50);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSoftwarePreprocess_RemoveBurrsAt(IMPSizectorS* PIMPSizectorS, unsigned int index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char* ParamWinSize, unsigned char* ParamWinSize2,
		unsigned char* ParamSlopeLevel, unsigned char* ParamNeighborCloseLevel, unsigned char* ParamNeighborNumLevel, unsigned char* ParamEdgeSuppressLevel);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSoftwarePreprocess_RemoveBurrsAt(IMPSizectorS* PIMPSizectorS, unsigned int index, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamWinSize2 = 2,
		unsigned char ParamSlopeLevel = 50, unsigned char ParamNeighborCloseLevel = 50, unsigned char ParamNeighborNumLevel = 50, unsigned char ParamEdgeSuppressLevel = 50);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_AppendSoftwarePreprocess_Filtrate(IMPSizectorS* PIMPSizectorS, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char ParamWinSize = 5, unsigned char ParamNeighborCloseLevel = 50,
		unsigned char ParamNeighborNumLevel = 50, bool filtrateMendPointOnly = false);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSoftwarePreprocess_FiltrateAt(IMPSizectorS* PIMPSizectorS, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char* ParamWinSize, unsigned char* ParamNeighborCloseLevel,
		unsigned char* ParamNeighborNumLevel, bool* filtrateMendPointOnly);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSoftwarePreprocess_FiltrateAt(IMPSizectorS* PIMPSizectorS, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char ParamWinSize = 5, unsigned char ParamNeighborCloseLevel = 50,
		unsigned char ParamNeighborNumLevel = 50, bool filtrateMendPointOnly = false);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_AppendSoftwarePreprocess_MedianFilter(IMPSizectorS* PIMPSizectorS, MPSizectorS_SoftwarePreprocessModeType Mode, unsigned char FilterWinSize = 5);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSoftwarePreprocess_MedianFilterAt(IMPSizectorS* PIMPSizectorS, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char* FilterWinSize);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSoftwarePreprocess_MedianFilterAt(IMPSizectorS* PIMPSizectorS, unsigned int Index, MPSizectorS_SoftwarePreprocessModeType Mode,unsigned char FilterWinSize);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SoftwarePreprocessDeleteAt(IMPSizectorS* PIMPSizectorS, unsigned int Index);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SoftwarePreprocessMove(IMPSizectorS* PIMPSizectorS, unsigned int FromIndex, unsigned int ToIndex);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetSoftwarePreprocessListRegisters(IMPSizectorS* PIMPSizectorS, SoftwarePreprocessListRegisters* SoftPreprocessList);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetSoftwarePreprocessListRegisters(IMPSizectorS* PIMPSizectorS, SoftwarePreprocessListRegisters* SoftPreprocessList);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetLinearTemperatureDriftCompensationEnable(IMPSizectorS* PIMPSizectorS, bool* Enable);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetLinearTemperatureDriftCompensationEnable(IMPSizectorS* PIMPSizectorS, bool Enable);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetLinearTemperatureDriftCompensationParamK(IMPSizectorS* PIMPSizectorS, float* K);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_SetLinearTemperatureDriftCompensationParamK(IMPSizectorS* PIMPSizectorS, float K);

	#ifdef _WIN32
	#pragma endregion
	#endif

	// Assistant Methods

	#ifdef _WIN32
	#pragma region Assistant Methods
	#endif

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_TransferExpoIntensityToExpoTime(IMPSizectorS* PIMPSizectorS, float ExposureIntensity, MPSizectorS_WorkingModeType WorkingMode, float* ExposureTime);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_TransferExpoTimeToExpoIntensity(IMPSizectorS* PIMPSizectorS, float ExposureTime, MPSizectorS_WorkingModeType WorkingMode, float* ExposureIntensity);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Dump(IMPSizectorS* PIMPSizectorS, char* TargetPath, MPSizectorS_DumpContentType Content = MPSizectorS_DumpContentType::MPSizectorS_DumpContentType_Normal, bool OnlySaveLastData = false);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetExpIByTargetGray(IMPSizectorS* PIMPSizectorS, float* ExpI, unsigned char TargerGrayValue, unsigned char GrayValueTH = 10, int GrayWinSize = 100);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_GetCalibParamCoordinateMode(IMPSizectorS* PIMPSizectorS, unsigned char* CoordinateMode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_TransformCalibParamCoordinateFromDataToCamera(IMPSizectorS* PIMPSizectorS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_TransformCalibParamCoordinateFromCameraToData(IMPSizectorS* PIMPSizectorS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT unsigned char MPSizectorS_GetCurrentProjectorType(IMPSizectorS* PIMPSizectorS);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_ReadSettingsFromFile(IMPSizectorS* PIMPSizectorS, char* TargetPath);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_WriteSettingsToFile(IMPSizectorS* PIMPSizectorS, char* TargetPath);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考IMPSizectorS类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_WriteCalibParamToFile(IMPSizectorS* PIMPSizectorS, char* FileName);

	#ifdef _WIN32
	#pragma endregion
	#endif

#ifdef _WIN32
#pragma endregion
#endif

#ifdef _WIN32
#pragma region MPSizectorS_Utils C API
#endif

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT MPSizectorS_DataFrameFloat3DStruct MPSizectorS_Utils_ConvertToFloat3DFrame(MPSizectorS_DataFrameUndefinedStruct Data); 

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT MPSizectorS_DataFrameFix3DStruct MPSizectorS_Utils_ConvertToFix3DFrame(MPSizectorS_DataFrameUndefinedStruct Data);

	/// \~chinese
	/// <summary>
	/// 将回调函数提供的Undefined格式数据，转换为FixZMap格式。
	/// </summary>
	/// <param name="Data">
	/// Undefined格式数据，内容必须是FixZMap格式。
	/// </param>
	/// <returns>
	/// 转换得到的FixZMap数据。
	/// </returns>
	/// \~english
	/// <summary>
	/// Convert Undefined data delievered by data callback to FixZMap format. 
	/// </summary>
	/// <param name="Data">
	/// Data for Undefined format. The content must be of FixZMap format.
	/// </param>
	/// <returns>
	/// FixZMap result after conversion.
	/// </returns>
	DLL_EXPORT MPSizectorS_DataFrameFixZMapStruct MPSizectorS_Utils_ConvertToFixZMapFrame(MPSizectorS_DataFrameUndefinedStruct Data);

	/// \~chinese
	/// <summary>
	/// 将回调函数提供的Undefined格式数据，转换为FixZMapSimple格式。
	/// </summary>
	/// <param name="Data">
	/// Undefined格式数据，内容必须是FixZMapSimple格式。
	/// </param>
	/// <returns>
	/// 转换得到的FixZMapSimple数据。
	/// </returns>
	/// \~english
	/// <summary>
	/// Convert Undefined data delievered by data callback to FixZMapSimple format. 
	/// </summary>
	/// <param name="Data">
	/// Data for Undefined format. The content must be of FixZMapSimple format.
	/// </param>
	/// <returns>
	/// FixZMapSimple result after conversion.
	/// </returns>
	DLL_EXPORT MPSizectorS_DataFrameFixZMapSimpleStruct MPSizectorS_Utils_ConvertToFixZMapSimpleFrame(MPSizectorS_DataFrameUndefinedStruct Data);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT MPSizectorS_DataFrame2DStruct MPSizectorS_Utils_ConvertTo2DFrame(MPSizectorS_DataFrameUndefinedStruct Data);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Utils_Save(MPSizectorS_DataFrameUndefinedStruct DataFrame, char* FileName, float ColorDepthMin = 0, float ColorDepthMax = 0);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Utils_Load(MPSizectorS_DataFrameUndefinedStruct* DataFrame, char* FileName, float* ColorDepthMin = NULL, float* ColorDepthMax = NULL);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Utils_FreeDataFrame(MPSizectorS_DataFrameUndefinedStruct dataFrame);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Utils_GetAutoColorDepthRange_Float3D(MPSizectorS_ColorDepthRangeStruct* Result, MPSizectorS_HeadPackStructType FrameInfo, MPSizectorS_DataPointFloat3DStruct* Data, int Stride, float DropRatio, float ReservedRatio);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Utils_GetAutoColorDepthRange_Fix3D(MPSizectorS_ColorDepthRangeStruct* Result, MPSizectorS_HeadPackStructType FrameInfo, MPSizectorS_DataPointFix3DStruct* Data, int Stride = 3, float DropRatio = 0.002f, float ReservedRatio = 0.05f);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Utils_GetAutoColorDepthRange_ZMap(MPSizectorS_ColorDepthRangeStruct* Result, MPSizectorS_HeadPackStructType FrameInfo, MPSizectorS_DataPointFixZMapStruct* Data, int Stride = 3, float DropRatio = 0.002f, float ReservedRatio = 0.05f);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Utils_GetAutoColorDepthRange_ZMapSimple(MPSizectorS_ColorDepthRangeStruct* Result, MPSizectorS_HeadPackStructType FrameInfo, unsigned short* Z, int Stride = 3, float DropRatio = 0.002f, float ReservedRatio = 0.05f);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Utils_GetGrayBitmap(MPSizectorS_DataFrameUndefinedStruct* Src_frame, unsigned char* BitmapBuffer);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Utils_GetColorDepthBitmap(MPSizectorS_DataFrameUndefinedStruct* DataFrame, unsigned char* RedBuffer, unsigned char* GreenBuffer, unsigned char* BlueBuffer, float Max, float Min);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Utils_TransformROISettingToROIPixel(MPSizectorS_DeviceInfoStructType DevInfo, unsigned char VSensorX0Ratio, unsigned char VSensorY0Ratio, unsigned char VSensorWRatio, unsigned char VSensorHRatio,
		unsigned int* OSensorX0, unsigned int* OSensorY0, unsigned int* OSensorXResol, unsigned int* OSensorYResol, bool IsBinningMode = false);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Utils_TransformROIPixelToROISetting(MPSizectorS_DeviceInfoStructType DevInfo, unsigned int IXStartPixel, unsigned int IYStartPixel, unsigned int IWidthPixel, unsigned int IHeightPixel,
		unsigned char* OROIX0Ratio, unsigned char* OROIY0Ratio, unsigned char* OROIWidthRatio, unsigned char* OROIHeightRatio,
		unsigned int* OXStartPixel, unsigned int* OYStartPixel, unsigned int* OWidthPixel, unsigned int* OHeightPixel, bool IsBinningMode = false);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT unsigned int MPSizectorS_Utils_Get3DDataLen(MPSizectorS_HeadPackDataInfoStructType DataInfo);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT unsigned int MPSizectorS_Utils_GetDataLen(MPSizectorS_HeadPackStructType DataInfo);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Utils_LoadPostProcessFile(MPSizectorS_SoftwarePostProcessStructType** PostProcessParam, char* FileName, int* Cnt);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Utils_CalculateCorrectDistortionParamFromData(MPSizectorS_DataFrameUndefinedStruct Data, MPSizectorS_CorrectDistortionParamStructType* CorrectDistortionMatrix, int Interval = 16);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Utils类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Utils_CompensateData(MPSizectorS_DataFrameUndefinedStruct data, MPSizectorS_DataFrameUndefinedStruct compensationData);

#ifdef _WIN32
#pragma endregion
#endif

#ifdef _WIN32
#pragma region MPSizectorS_Process C API
#endif

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Process_ConvertZMapFrameToFloat3DFrame(MPSizectorS_DataFrameUndefinedStruct SrcFrame, MPSizectorS_DataFrameUndefinedStruct* DstFrame, MPSizectorS_CalibParamStructType CalibParam);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_ConvertToRangeImage_Float3D(MPSizectorS_DataFrameFloat3DStruct* src_frame, MPSizectorS_RangeImageStructType* dst_image);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_ConvertToRangeImage_Fix3D(MPSizectorS_DataFrameFix3DStruct* src_frame, MPSizectorS_RangeImageStructType* dst_image);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Process_SavePLY(MPSizectorS_DataFrameUndefinedStruct DataFrame, char * FileName);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Process_SavePCD(MPSizectorS_DataFrameUndefinedStruct DataFrame, char * FileName);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Process_SaveTIFF(MPSizectorS_DataFrameUndefinedStruct DataFrame, bool convertToRangeImage, char * FileName, bool EnableSaveFloatTypeData = false);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_SoftwarePreProcess(MPSizectorS_DataFrameUndefinedStruct DataFrame, SoftwarePreprocessListRegisters SoftwarePreprocessList, SoftwarePreprocessPresetParamListStructType  SoftwarePreprocessPresetParamList, bool HasCudaDevice = false);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_PostProcessRemoveBurrs(MPSizectorS_DataFrameUndefinedStruct dataFrame, unsigned int paramWinSize, unsigned int paramWinSize2, unsigned int paramSlopeLevel, unsigned int paramNeighborCloseLevel, unsigned int paramNeighborNumLevel, unsigned int paramEdgeSuppressLevel);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_PostProcessFiltrate(MPSizectorS_DataFrameUndefinedStruct dataFrame, unsigned int paramWinSize, unsigned int paramNeighborCloseLevel, unsigned int paramNeighborNumLevel, bool filtrateMendPointOnly);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_PostProcessMend(MPSizectorS_DataFrameUndefinedStruct dataFrame, unsigned int paramWinSize, unsigned int method, unsigned int paramWinSize2);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_PostProcessRangeCheckRect(MPSizectorS_DataFrameUndefinedStruct dataFrame, float RecCenterX, float RecCenterY, float InnerRecWidth, float InnerRecHeight, float OuterRecWidth, float OuterRecHeight, float XMin, float XMax, float YMin, float YMax, float ZMin, float ZMax);
		/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_PostProcessRangeCheckRingEndRect(MPSizectorS_DataFrameUndefinedStruct DataFrame, float RingEndRectCenterX, float RingEndRectCenterY, float RingEndRectWidth, float RingEndRectOuterR, float RingEndRectInnerR, float RingEndRectAngle,float XMin, float XMax, float YMin, float YMax, float ZMin, float ZMax);	
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_PostProcessRangeCheckCircle(MPSizectorS_DataFrameUndefinedStruct dataFrame, float CircleCenterX, float CircleCenterY, float InnerCircleRadius, float OuterCircleRadius, float XMin, float XMax, float YMin, float YMax, float ZMin, float ZMax);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_PostProcessCircleRangeCheck_ByReferencePlan(MPSizectorS_DataFrameUndefinedStruct dataFrame, float circleCenterX, float circleCenterY, float innerCricleRadius, float outerCircleRadius, float planeNormalX, float planeNormalY, float planeNormalZ, float planeMeanX, float planeMeanY, float planeMeanZ, float distanceMin, float distanceMax);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_PostProcessRectangleRangeCheck_ByReferencePlan(MPSizectorS_DataFrameUndefinedStruct dataFrame, float recCenterX, float recCenterY, float innerRecWidth, float innerRecHeight, float outerRecWidth, float outerRecHeight, float planeNormalX, float planeNormalY, float planeNormalZ, float planeMeanX, float planeMeanY, float planeMeanZ, float distanceMin, float distanceMax);
		/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_PostProcessRingEndRectRangeCheck_ByReferencePlan(MPSizectorS_DataFrameUndefinedStruct DataFrame, float RingEndRectCenterX, float RingEndRectCenterY, float RingEndRectWidth, float RingEndRectOuterR, float RingEndRectInnerR, float RingEndRectAngle,float PlaneNormalX, float PlaneNormalY, float PlaneNormalZ, float PlaneMeanX, float PlaneMeanY, float PlaneMeanZ, float DistanceMin, float DistanceMax);
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_UpSamplingData2X(MPSizectorS_DataFrameUndefinedStruct dataFrame, MPSizectorS_DataFrameUndefinedStruct* out_frame);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_DownSamplingData(MPSizectorS_DataFrameUndefinedStruct dataFrame, MPSizectorS_DataFrameUndefinedStruct* out_frame, int samplingRate, int mode);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_ConvertBayerToRGB(MPSizectorS_DataFrameUndefinedStruct SrcFrame, MPSizectorS_DataFrameUndefinedStruct* OutFrame, MPSizectorS_BayerTransferType BayerTransferType, bool BToCEnable, float GainR, float GainG, float GainB, bool BToGEnable, float GainR_Recon, float GainG_Recon, float GainB_Recon);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_ConvertFrame2DBayerToGray(MPSizectorS_DataFrameUndefinedStruct SrcFrame, MPSizectorS_DataFrameUndefinedStruct* OutFrame, int StartChannelIndex, int EndChannelIndex, float GainR, float GainG, float GainB);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_MergeWRGBData(MPSizectorS_DataFrameUndefinedStruct dataFrame3D, MPSizectorS_DataFrameUndefinedStruct dataFrame2D, int WIndex, int RGBIndex, MPSizectorS_DataFrameUndefinedStruct* out_frame);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Process_GetROIData(MPSizectorS_DataFrameUndefinedStruct dataFrame, MPSizectorS_DataFrameUndefinedStruct* out_frame, int StartX, int StartY, int Width, int Height);
	
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Process_Undistort(MPSizectorS_DataFrameUndefinedStruct Frame, MPSizectorS_CalibParamStructType CalibParam);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Process_Undistort(MPSizectorS_DataFrameUndefinedStruct Frame, MPSizectorS_CalibParamStructType CalibParam);
	
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Process_EpipolarRectification(MPSizectorS_DataFrameUndefinedStruct Frame, MPSizectorS_EpipolarRectificationParamStructType EpipolarRectificationParam);
	
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Process_EqualizeHist(MPSizectorS_DataFrameUndefinedStruct Frame);
	
	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Process_EqualizeLight(MPSizectorS_DataFrameUndefinedStruct Frame);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Process类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Process_MergeMertens(std::vector<MPSizectorS_DataFrameUndefinedStruct> FrameList, MPSizectorS_DataFrameUndefinedStruct* HdrFrame, float contrastWeight = 1, float saturationWeight = 1, float exposureWeight = 0);

#ifdef _WIN32
#pragma endregion
#endif

#ifdef _WIN32
#pragma region MPSizectorS_Ext C API
#endif

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Ext类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT MPSizectorS_Ext::CustomStream*  MPSizectorS_Ext_CreateCustomStream(MPSizectorS_Ext::CustomStream::CustomStreamReadImpl Impl, int Len);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Ext类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT void MPSizectorS_Ext_DestructCustomStream(MPSizectorS_Ext::CustomStream* Instance);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Ext类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Ext_LoadFromCustomStream(MPSizectorS_DataFrameUndefinedStruct* DataFrame, MPSizectorS_Ext::CustomStream* Stream,
		int* LoadLength = NULL, float* ColorDepthMin = NULL, float* ColorDepthMax = NULL);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Ext类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Ext_LoadSettingFromXML(char* Filepath, MPSizectorS_SettingsStructType* Setings);

	/// \~chinese
	/// <summary>
	/// C语言风格函数，参考MPSizectorS_Ext类中对应函数的说明。
	/// </summary>
	/// \~english
	/// <summary>
	/// C-style function. See the illustration of corresponding member of IMPSizector. \n
	/// </summary>
	DLL_EXPORT bool MPSizectorS_Ext_SaveSettingToXML(char* Filepath, MPSizectorS_SettingsStructType Setings);

#ifdef _WIN32
#pragma endregion
#endif

}

}

#endif

