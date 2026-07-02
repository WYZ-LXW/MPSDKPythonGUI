#ifndef __MPSIZECTORS_UTILS_H__
#define __MPSIZECTORS_UTILS_H__

#include "MPSizectorS_Types.h"

namespace mpapi
{

/// \~chinese
/// <summary>
/// Utils类, 包含数据转换、存储等辅助功能。
/// </summary>
/// \~english
/// <summary>
/// Utils class, including auxiliary functions like data conversion, data save load, etc.
/// </summary>
class DLL_EXPORT MPSizectorS_Utils
{
public:
	/// \~chinese
	/// <summary>
	/// 将回调函数提供的Undefined格式数据，转换为Float3D格式。
	/// </summary>
	/// <param name="Data">
	/// Undefined格式数据，内容必须是Float3D格式。
	/// </param>
	/// <returns>
	/// 转换得到的Float3D数据。
	/// </returns>
	/// \~english
	/// <summary>
	/// Convert Undefined data delievered by data callback to Float3D format. 
	/// </summary>
	/// <param name="Data">
	/// Data for Undefined format. The content must be of Float3D format.
	/// </param>
	/// <returns>
	/// Float3D result after conversion.
	/// </returns>
	static MPSizectorS_DataFrameFloat3DStruct ConvertToFloat3DFrame(MPSizectorS_DataFrameUndefinedStruct Data);

	/// \~chinese
	/// <summary>
	/// 将回调函数提供的Undefined格式数据，转换为Fix3D格式。
	/// </summary>
	/// <param name="Data">
	/// Undefined格式数据，内容必须是Fix3D格式。
	/// </param>
	/// <returns>
	/// 转换得到的Fix3D数据。
	/// </returns>
	/// \~english
	/// <summary>
	/// Convert Undefined data delievered by data callback to Fix3D format. 
	/// </summary>
	/// <param name="Data">
	/// Data for Undefined format. The content must be of Fix3D format.
	/// </param>
	/// <returns>
	/// Fix3D result after conversion.
	/// </returns>
	static MPSizectorS_DataFrameFix3DStruct ConvertToFix3DFrame(MPSizectorS_DataFrameUndefinedStruct Data);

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
	static MPSizectorS_DataFrameFixZMapStruct ConvertToFixZMapFrame(MPSizectorS_DataFrameUndefinedStruct Data);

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
	static MPSizectorS_DataFrameFixZMapSimpleStruct ConvertToFixZMapSimpleFrame(MPSizectorS_DataFrameUndefinedStruct Data);

	/// \~chinese
	/// <summary>
	/// 将回调函数提供的Undefined格式数据，转换为2D格式。
	/// </summary>
	/// <param name="Data">
	/// Undefined格式数据，内容必须是2D格式。
	/// </param>
	/// <returns>
	/// 转换得到的2D数据。
	/// </returns>
	/// \~english
	/// <summary>
	/// Convert Undefined data delievered by data callback to 2D format. 
	/// </summary>
	/// <param name="Data">
	/// Data for Undefined format. The content must be of 2D format.
	/// </param>
	/// <returns>
	/// 2D result after conversion.
	/// </returns>
	static MPSizectorS_DataFrame2DStruct ConvertTo2DFrame(MPSizectorS_DataFrameUndefinedStruct Data);

	/// \~chinese
	/// <summary>
	/// 保存Undefined格式数据到文件。
	/// </summary>
	/// <param name="DataFrame">
	/// 待保存的数据。
	/// </param>
	/// <param name="FileName">
	/// 目标文件名。
	/// </param>
	/// <param name="ColorDepthMin">
	/// 深度色谱范围最小值。
	/// </param>
	/// <param name="ColorDepthMax">
	/// 深度色谱范围最大值。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Save Undefined data to file. 
	/// </summary>
	/// <param name="DataFrame">
	/// Data frame to be saved.
	/// </param>
	/// <param name="FileName">
	/// File name to save.
	/// </param>
	/// <param name="ColorDepthMin">
	/// Min of color depth range.
	/// </param>
	/// <param name="ColorDepthMax">
	/// Max of color depth range.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	static bool Save(MPSizectorS_DataFrameUndefinedStruct DataFrame, char* FileName, float ColorDepthMin = 0, float ColorDepthMax = 0);

	/// \~chinese
	/// <summary>
	/// 从文件中读取Undefined格式数据。注意会为DataFrame.Data分配合适长度的内存，因此如果DataFrame本身指针有效，需要先释放。
	/// </summary>
	/// <param name="DataFrame">
	/// 通过参考返回，读取得到的数据。
	/// </param>
	/// <param name="FileName">
	/// 目标文件名。
	/// </param>
	/// <param name="ColorDepthMin">
	/// 深度色谱范围最小值。
	/// </param>
	/// <param name="ColorDepthMax">
	/// 深度色谱范围最大值。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Load Undefined data from file. Note that an appropriate amount of memory is allocated for datafame.Data, so if the DataFrame itself is valid, it needs to be freed first.
	/// </summary>
	/// <param name="DataFrame">
	/// Return by reference, data frame loaded.
	/// </param>
	/// <param name="FileName">
	/// File name to load.
	/// </param>
	/// <param name="ColorDepthMin">
	/// Min of color depth range.
	/// </param>
	/// <param name="ColorDepthMax">
	/// Max of color depth range.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	static bool Load(MPSizectorS_DataFrameUndefinedStruct* DataFrame, char* FileName, float* ColorDepthMin = NULL, float* ColorDepthMax = NULL);

	/// \~chinese
	/// <summary>
	/// 释放数据帧。
	/// </summary>
	/// <param name="DataFrame">
	/// 数据帧。
	/// </param>
	/// \~english
	/// <summary>
	/// Free data frame. 
	/// </summary>
	/// <param name="DataFrame">
	/// Data Frame.
	/// </param>
	static void FreeDataFrame(MPSizectorS_DataFrameUndefinedStruct& DataFrame);

	/// \~chinese
	/// <summary>
	/// 获取Float3D格式数据的自动色谱反范围。
	/// </summary>
	/// <param name="Result">
	/// 通过参考返回，计算得到的自动色谱范围结果。
	/// </param>
	/// <param name="FrameInfo">
	/// 数据帧信息。
	/// </param>
	/// <param name="Data">
	/// 3D数据。
	/// </param>
	/// <param name="Stride">
	/// 相邻采样点的像素跨距。
	/// </param>
	/// <param name="DropRatio">
	/// 统计时丢弃的最大和最小点的数量占所有点的比例。
	/// </param>
	/// <param name="ReservedRatio">
	/// 色谱边缘预留比例。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get the auto color depth range of Float3D. 
	/// </summary>
	/// <param name="Result">
	/// Return value by reference, auto color depth range result obtained after calculation.
	/// </param>
	/// <param name="FrameInfo">
	/// Data frame info.
	/// </param>
	/// <param name="Data">
	/// 3D point cloud data.
	/// </param>
	/// <param name="Stride">
	/// Adjacent sampling point pixel stride.
	/// </param>
	/// <param name="DropRatio">
	/// The ratio of dropped top and bottom data points when doing statistics.
	/// </param>
	/// <param name="ReservedRatio">
	/// The margin reserved at the boundary of color depth range.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	static bool GetAutoColorDepthRange_Float3D(MPSizectorS_ColorDepthRangeStruct* Result, MPSizectorS_HeadPackStructType FrameInfo, MPSizectorS_DataPointFloat3DStruct* Data, int Stride = 3, float DropRatio = 0.002f, float ReservedRatio = 0.05f);

	/// \~chinese
	/// <summary>
	/// 获取Fix3D格式数据的自动色谱反范围。
	/// </summary>
	/// <param name="Result">
	/// 通过参考返回，计算得到的自动色谱范围结果。
	/// </param>
	/// <param name="FrameInfo">
	/// 数据帧信息。
	/// </param>
	/// <param name="Data">
	/// 3D数据。
	/// </param>
	/// <param name="Stride">
	/// 相邻采样点的像素跨距。
	/// </param>
	/// <param name="DropRatio">
	/// 统计时丢弃的最大和最小点的数量占所有点的比例。
	/// </param>
	/// <param name="ReservedRatio">
	/// 色谱边缘预留比例。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get the auto color depth range of Fix3D. 
	/// </summary>
	/// <param name="Result">
	/// Return value by reference, auto color depth range result obtained after calculation.
	/// </param>
	/// <param name="FrameInfo">
	/// Data frame info.
	/// </param>
	/// <param name="Data">
	/// 3D point cloud data.
	/// </param>
	/// <param name="Stride">
	/// Adjacent sampling point pixel stride.
	/// </param>
	/// <param name="DropRatio">
	/// The ratio of dropped top and bottom data points when doing statistics.
	/// </param>
	/// <param name="ReservedRatio">
	/// The margin reserved at the boundary of color depth range.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	static bool GetAutoColorDepthRange_Fix3D(MPSizectorS_ColorDepthRangeStruct* Result, MPSizectorS_HeadPackStructType FrameInfo, MPSizectorS_DataPointFix3DStruct* Data, int Stride = 3, float DropRatio = 0.002f, float ReservedRatio = 0.05f);

	/// \~chinese
	/// <summary>
	/// 获取FixZMap格式数据的自动色谱反范围。
	/// </summary>
	/// <param name="Result">
	/// 通过参考返回，计算得到的自动色谱范围结果。
	/// </param>
	/// <param name="FrameInfo">
	/// 数据帧信息。
	/// </param>
	/// <param name="Data">
	/// 3D数据。
	/// </param>
	/// <param name="Stride">
	/// 相邻采样点的像素跨距。
	/// </param>
	/// <param name="DropRatio">
	/// 统计时丢弃的最大和最小点的数量占所有点的比例。
	/// </param>
	/// <param name="ReservedRatio">
	/// 色谱边缘预留比例。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get the auto color depth range of FixZMap. 
	/// </summary>
	/// <param name="Result">
	/// Return value by reference, auto color depth range result obtained after calculation.
	/// </param>
	/// <param name="FrameInfo">
	/// Data frame info.
	/// </param>
	/// <param name="Data">
	/// 3D point cloud data.
	/// </param>
	/// <param name="Stride">
	/// Adjacent sampling point pixel stride.
	/// </param>
	/// <param name="DropRatio">
	/// The ratio of dropped top and bottom data points when doing statistics.
	/// </param>
	/// <param name="ReservedRatio">
	/// The margin reserved at the boundary of color depth range.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	static bool GetAutoColorDepthRange_ZMap(MPSizectorS_ColorDepthRangeStruct* Result, MPSizectorS_HeadPackStructType FrameInfo, MPSizectorS_DataPointFixZMapStruct* Data, int Stride = 3, float DropRatio = 0.002f, float ReservedRatio = 0.05f);

	/// \~chinese
	/// <summary>
	/// 获取FixZMapSimple格式数据的自动色谱反范围。
	/// </summary>
	/// <param name="Result">
	/// 通过参考返回，计算得到的自动色谱范围结果。
	/// </param>
	/// <param name="FrameInfo">
	/// 数据帧信息。
	/// </param>
	/// <param name="Data">
	/// 3D数据。
	/// </param>
	/// <param name="Stride">
	/// 相邻采样点的像素跨距。
	/// </param>
	/// <param name="DropRatio">
	/// 统计时丢弃的最大和最小点的数量占所有点的比例。
	/// </param>
	/// <param name="ReservedRatio">
	/// 色谱边缘预留比例。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get the auto color depth range of FixZMapSimple. 
	/// </summary>
	/// <param name="Result">
	/// Return value by reference, auto color depth range result obtained after calculation.
	/// </param>
	/// <param name="FrameInfo">
	/// Data frame info.
	/// </param>
	/// <param name="Data">
	/// 3D point cloud data.
	/// </param>
	/// <param name="Stride">
	/// Adjacent sampling point pixel stride.
	/// </param>
	/// <param name="DropRatio">
	/// The ratio of dropped top and bottom data points when doing statistics.
	/// </param>
	/// <param name="ReservedRatio">
	/// The margin reserved at the boundary of color depth range.
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	static bool GetAutoColorDepthRange_ZMapSimple(MPSizectorS_ColorDepthRangeStruct* Result, MPSizectorS_HeadPackStructType FrameInfo, unsigned short* Z, int Stride = 3, float DropRatio = 0.002f, float ReservedRatio = 0.05f);

	/// \~chinese
	/// <summary>
	/// 将拍摄数据的灰度(Gray)信息转换成灰度Bitmap。
	/// </summary>
	/// <param name="src_frame">
	/// 帧数据。
	/// </param>
	/// <param name="BitmapBuffer">
	/// RangeImage指针，需先初始化。
	/// </param>
	/// \~english
	/// <summary>
	/// Convert MPSizectorS_DataFrameFix3DStruct data to RangeImage image data.
	/// </summary>
	/// <param name="src_frame">
	/// 3D Frame.
	/// </param>
	/// <param name="dst_image">
	/// RangeImage pointer, should already be initialized
	/// </param>
	static void GetGrayBitmap(MPSizectorS_DataFrameUndefinedStruct* Src_frame, unsigned char* BitmapBuffer);

	/// \~chinese
	/// <summary>
	/// 将3D拍摄数据按其坐标信息转换成彩色Bitmap。
	/// </summary>
	/// <param name="src_frame">
	/// 帧数据。
	/// </param>
	/// <param name="RedBuffer">
	/// Red缓存,缓存大小应等于3D帧数据尺寸。
	/// </param>
	/// <param name="GreenBuffer">
	/// Green缓存，缓存大小应等于3D帧数据尺寸。
	/// </param>
	/// <param name="BlueBuffer">
	/// Blue缓存，缓存大小应等于3D帧数据尺寸。
	/// </param>
	/// <param name="Max">
	/// \[输入\]:最大值。当坐标超过最大值，将显示过饱和颜色(TooHighColor)。
	/// </param>
	/// <param name="Min">
	/// \[输入\]:最小值。当坐标不足最小值，将显示欠饱和颜色(TooLowColor)。
	/// </param>
	/// \~english
	/// <summary>
	/// Convert MP3DFrameManaged to RGB bitmap according to its points' dimension value.
	/// </summary>
	/// <param name="src_frame">
	/// 3D Frame.
	/// </param>
	/// <param name="RedBuffer">
	/// Red buffer,
	/// </param>
	/// <param name="GreenBuffer">
	/// Green buffer,
	/// </param>
	/// <param name="BlueBuffer">
	/// Blue buffer,
	/// </param>
	/// <param name="Max">
	/// Max value of the source.
	/// </param>
	/// <param name="Min">
	/// Min value of the source.
	/// </param>
	static void GetColorDepthBitmap(MPSizectorS_DataFrameUndefinedStruct* DataFrame, unsigned char* RedBuffer, unsigned char* GreenBuffer, unsigned char* BlueBuffer, float Max, float Min);

	/// \~chinese
	/// <summary> 将相机硬件ROI0~255的数值转换为像素坐标的ROI。 </summary>
	/// <param name="devInfo"> 设备信息 </param>
	/// <param name="vSensorX0Ratio"> 硬件ROI的X起点，范围0~255的数值 </param>
	/// <param name="vSensorY0Ratio"> 硬件ROI的Y起点，范围0~255的数值 </param>
	/// <param name="vSensorWRatio"> 硬件ROI的宽度，范围0~255的数值 </param>
	/// <param name="vSensorHRatio"> 硬件ROI的高度，范围0~255的数值 </param>
	/// <param name="vSensorX0"> 像素ROI的X起点，单位像素 </param>
	/// <param name="vSensorY0"> 像素ROI的Y起点，单位像素 </param>
	/// <param name="vSensorXResol"> 像素ROI的宽度，单位像素 </param>
	/// <param name="vSensorYResol"> 像素ROI的高度，单位像素 </param>
	/// <param name="isBinningMode"> 是否为binning模式 </param>
	/// \~english
	/// <summary> Transform setting of number range from 0 to 255 to pixel ROI setting. </summary>
	/// <param name="devInfo"> Device info </param>
	/// <param name="vSensorX0Ratio"> ROI X start of number range from 0 to 255 </param>
	/// <param name="vSensorY0Ratio"> ROI Y start of number range from 0 to 255 </param>
	/// <param name="vSensorWRatio"> ROI width of number range from 0 to 255 </param>
	/// <param name="vSensorHRatio"> ROI height of number range from 0 to 255 </param>
	/// <param name="vSensorX0"> ROI X start of pixel </param>
	/// <param name="vSensorY0"> ROI Y start of pixel </param>
	/// <param name="vSensorXResol"> ROI width of pixel </param>
	/// <param name="vSensorYResol"> ROI height of pixel </param>
	/// <param name="isBinningMode"> If binning mode </param>
	static void TransformROISettingToROIPixel(MPSizectorS_DeviceInfoStructType DevInfo, unsigned char VSensorX0Ratio, unsigned char VSensorY0Ratio, unsigned char VSensorWRatio, unsigned char VSensorHRatio,
		unsigned int* OSensorX0, unsigned int* OSensorY0, unsigned int* OSensorXResol, unsigned int* OSensorYResol, bool IsBinningMode = false);

	/// \~chinese
	/// <summary> 将像素坐标的ROI设置转换为相机硬件ROI可接受的参数范围为0~255的数值。 </summary>
	/// <param name="devInfo"> 设备信息 </param>
	/// <param name="iXStartPixel"> 期望ROI的X起点，单位像素 </param>
	/// <param name="iYStartPixel"> 期望ROI的Y起点，单位像素 </param>
	/// <param name="iWidthPixel"> 期望ROI的宽度，单位像素 </param>
	/// <param name="iHeightPixel"> 期望ROI的高度，单位像素 </param>
	/// <param name="oROIX0Ratio"> 实际硬件ROI可接受的X起点，范围0~255的数值 </param>
	/// <param name="oROIY0Ratio"> 实际硬件ROI可接受的Y起点，范围0~255的数值 </param>
	/// <param name="oROIWidthRatio"> 实际硬件ROI可接受的宽度，范围0~255的数值 </param>
	/// <param name="oROIHeightRatio"> 实际硬件ROI可接受的高度，范围0~255的数值 </param>
	/// <param name="oXStartPixel"> 实际硬件ROI可接受的X起点，单位像素 </param>
	/// <param name="oYStartPixel"> 实际硬件ROI可接受的Y起点，单位像素 </param>
	/// <param name="oWidthPixel"> 实际硬件ROI可接受的宽度，单位像素 </param>
	/// <param name="oHeightPixel"> 实际硬件ROI可接受的高度，单位像素 </param>
	/// <param name="isBinningMode"> 是否为binning模式 </param>
	/// \~english
	/// <summary> Transform ROI setting of pixel to ROI setting of number range from 0 to 255 that are accepted by hardware. </summary>
	/// <param name="devInfo"> Device info </param>
	/// <param name="iXStartPixel"> Expected ROI X start of pixel </param>
	/// <param name="iYStartPixel"> Expected ROI Y start of pixel </param>
	/// <param name="iWidthPixel"> Expected ROI width of pixel </param>
	/// <param name="iHeightPixel"> Expected ROI height of pixel </param>
	/// <param name="oROIX0Ratio"> Accepted ROI X start of number range from 0 to 255 </param>
	/// <param name="oROIY0Ratio"> Accepted ROI Y start of number range from 0 to 255 </param>
	/// <param name="oROIWidthRatio"> Accepted ROI width of number range from 0 to 255 </param>
	/// <param name="oROIHeightRatio"> Accepted ROI height of number range from 0 to 255 </param>
	/// <param name="oXStartPixel"> Accepted ROI X start of pixel </param>
	/// <param name="oYStartPixel"> Accepted ROI Y start of pixel </param>
	/// <param name="oWidthPixel"> Accepted ROI width of pixel </param>
	/// <param name="oHeightPixel"> Accepted ROI height of pixel </param>
	/// <param name="isBinningMode"> If binning mode </param>
	static void TransformROIPixelToROISetting(MPSizectorS_DeviceInfoStructType devInfo, unsigned int iXStartPixel, unsigned int iYStartPixel, unsigned int iWidthPixel, unsigned int iHeightPixel,
		unsigned char* OROIX0Ratio, unsigned char* OROIY0Ratio, unsigned char* OROIWidthRatio, unsigned char* OROIHeightRatio,
		unsigned int* OXStartPixel, unsigned int* OYStartPixel, unsigned int* OWidthPixel, unsigned int* OHeightPixel, bool isBinningMode = false);

	/// \~chinese
	/// <summary>
	/// 获取3D数据的长度。
	/// </summary>
	/// <param name="DataInfo">
	/// 数据信息。
	/// </param>
	/// <returns>
	/// 3D数据的长度。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get 3D data length. 
	/// </summary>
	/// <param name="DataInfo">
	/// Data info.
	/// </param>
	/// <returns>
	/// 3D data length
	/// </returns>
	static unsigned int Get3DDataLen(MPSizectorS_HeadPackDataInfoStructType DataInfo);

	/// \~chinese
	/// <summary>
	/// 获取数据的长度。
	/// </summary>
	/// <param name="FrameInfo">
	/// 数据帧信息。
	/// </param>
	/// <returns>
	/// 数据的长度。
	/// </returns>
	/// \~english
	/// <summary>
	/// Get 3D data length. 
	/// </summary>
	/// <param name="FrameInfo">
	/// Frame info.
	/// </param>
	/// <returns>
	/// Data length
	/// </returns>
	static unsigned int GetDataLen(MPSizectorS_HeadPackStructType FrameInfo);

	/// \~chinese
	/// <summary>
	/// 读取实时后处理mppp文件的后处理设置。
	/// </summary>
	/// <param name="PostProcessParam">
	/// 读取结果的结构体数组的指针。
	/// </param>
	/// <param name="FileName">
	/// 文件名。
	/// </param>
	/// <param name="Cnt">
	/// 读取结果的条数。
	/// </param>
	/// <returns>
	/// 读取操作是否成功.
	/// </returns>
	/// \~english
	/// <summary>
	/// Get postprocess setting from mppp file. 
	/// </summary>
	/// <param name="PostProcessParam">
	/// A pointer to the structure array that reads the result.
	/// </param>
	/// <param name="FileName">
	/// File Name.
	/// </param>
	/// <param name="Cnt">
	/// The number of read result。
	/// </param>
	/// <returns>
	/// Load is or not success.
	/// </returns>
	static bool LoadPostProcessFile(MPSizectorS_SoftwarePostProcessStructType** PostProcessParam, char* FileName, int* Cnt);

	/// \~chinese
	/// <summary>
	/// 从图像数据计算矫正畸变参数。
	/// </summary>
	/// <param name="Data">
	/// 图像数据。
	/// </param>
	/// <param name="CorrectDistortionMatrix">
	/// 畸变矫正矩阵。
	/// </param>
	/// <param name="Interval">
	/// 像素间隔。
	/// </param>
	/// <returns>
	/// 操作是否成功。成功为true, 失败为false。
	/// </returns>
	/// \~english
	/// <summary>
	/// Calculate correct distortion param from data. 
	/// </summary>
	/// <param name="Data">
	/// Image Data.
	/// </param>
	/// <param name="CorrectDistortionMatrix">
	/// Correct distortion matrix.
	/// </param>
	/// <param name="Interval">
	/// Pixel interval。
	/// </param>
	/// <returns>
	/// Success state of operation. Success is true, otherwise false.
	/// </returns>
	static bool CalculateCorrectDistortionParamFromData(MPSizectorS_DataFrameUndefinedStruct Data, MPSizectorS_CorrectDistortionParamStructType* CorrectDistortionMatrix, int Interval = 16);

	/// <summary>
    /// data 与 compensationData 点对点相减， 用于校正data中的畸变，仅支持MPSizectorS_DataFrameUndefinedStruct。
    /// </summary>
    /// <param name="data">原数据 </param>
    /// <param name="compensationData">补偿数据 </param>
    /// <summary>
    /// Point-to-point subtraction of data and compensationData is used to correct distortion in data, only supports MPSizectorS_DataFrameUndefinedStruct.
    /// </summary>
    /// <param name="data">The data.</param>
    /// <param name="compensationData">The compensation data.</param>
	static void CompensateData(MPSizectorS_DataFrameUndefinedStruct data, MPSizectorS_DataFrameUndefinedStruct compensationData);
};

}

#endif