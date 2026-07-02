#ifndef __MPSIZECTORS_PROCESS_H__
#define __MPSIZECTORS_PROCESS_H__

#include "MPSizectorS_Types.h"

namespace mpapi
{
class  DLL_EXPORT MPSizectorS_Process
{
public:
	/// \~chinese
	/// <summary>
	/// 根据相机参数，将ZMap或ZMapSimple格式数据，转换为Float3D格式。
	/// </summary>
	/// <param name="SrcFrame">
	/// 原始Undefined格式数据，内容必须是ZMap、ZMapSimple格式。
	/// </param>
	/// <param name="DstFrame">
	/// 输出的Undefined格式数据，Float3D格式。
	/// </param>
	/// <returns>
	/// 转换操作是否成功
	/// </returns>
	/// \~english
	/// <summary>
	/// Convert data in ZMap or ZMapSimple format to Float3D format according to camera parameters.
	/// </summary>
	/// <param name="SrcFrame">
	/// Original data in Undefined format, the content must be in ZMap or ZMapSimple format.
	/// </param>
	/// <param name="DstFrame">
	/// The output data in Undefined format, in Float3D format.
	/// </param>
	/// <returns>
	/// Whether the conversion operation was successful。
	/// </returns>
	static bool ConvertZMapFrameToFloat3DFrame(MPSizectorS_DataFrameUndefinedStruct SrcFrame, MPSizectorS_DataFrameUndefinedStruct* DstFrame, MPSizectorS_CalibParamStructType CalibParam);

	/// \~chinese
	/// <summary>
	/// 将MPSizectorS_DataFrameFloat3DStruct数据转换为RangeImage图像数据。
	/// </summary>
	/// <param name="src_frame">
	/// 3D帧数据。
	/// </param>
	/// <param name="dst_image">
	/// RangeImage指针，需先初始化。
	/// </param>
	/// \~english
	/// <summary>
	/// Convert MPSizectorS_DataFrameFloat3DStruct data to RangeImage image data.
	/// </summary>
	/// <param name="src_frame">
	/// 3D Frame.
	/// </param>
	/// <param name="dst_image">
	/// RangeImage pointer, should already be initialized
	/// </param>
	static void ConvertToRangeImage_Float3D(MPSizectorS_DataFrameFloat3DStruct* Src_frame, MPSizectorS_RangeImageStructType* Dst_image);

	/// \~chinese
	/// <summary>
	/// 将MPSizectorS_DataFrameFix3DStruct数据转换为RangeImage图像数据。
	/// </summary>
	/// <param name="src_frame">
	/// 3D帧数据。
	/// </param>
	/// <param name="dst_image">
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
	static void ConvertToRangeImage_Fix3D(MPSizectorS_DataFrameFix3DStruct* Src_frame, MPSizectorS_RangeImageStructType* Dst_image);

	/// \~chinese
	/// <summary>
	/// 将MPSizectorS_DataFrameFloat3DStruct/MPSizectorS_DataFrameFix3DStruct数据转换为ZMapImage图像数据。
	/// </summary>
	/// <param name="src_frame">
	/// 3D帧数据。
	/// </param>
	/// <param name="dst_image">
	/// ZMapImage指针，需先初始化。ZMapImage如果有值需要先清空，ZMapImage使用完之后要进行释放
	/// </param>
	/// <param name="XPixelInterval/YPixelInterval/ZPixelInterval">
	/// X_PixelInterval/Y_PixelInterval/Z_PixelInterval为像素间隔(mm)
	/// </param>
	/// <param name="XMinOffset/YMinOffset/ZMinOffset">
	/// XMinOffset/YMinOffset/ZMinOffset图像数据点的下限范围，图像数据点的上限为上下限范围XMinOffset/YMinOffset/ZMinOffset * (-1)
	/// </param>
	/// \~english
	/// <summary>
	/// Convert MPSizectorS_DataFrameFloat3DStruct/MPSizectorS_DataFrameFix3DStruct data to ZMapImage image data.
	/// </summary>
	/// <param name="src_frame">
	/// 3D Frame.
	/// </param>
	/// <param name="dst_image">
	/// ZMapImage pointer, should already be initialized,If ZMapImage has a value, it needs to be cleared first. ZMapImage must be released after use.
	/// </param>
	/// <param name="X_PixelInterval/Y_PixelInterval/ZPixelInterval">
	/// X_PixelInterval/Y_PixelInterval/Z_PixelInterval is PixelInterval(mm)
	/// </param>
	/// <param name="XMinOffset/YMinOffset/ZMinOffset">
	/// XMinOffset/YMinOffset/ZMinOffset,The upper limit of the image data point is XMinOffset/YMinOffset/ZMinOffset * (-1)
	static void ConvertToZMap(MPSizectorS_DataFrameUndefinedStruct SrcFrame, MPSizectorS_DataFrameUndefinedStruct* DstDataFrame_ZMap,
		double XPixelIntervals = 0.01, double YPixelIntervals = 0.01,double ZPixelIntervals = 0.01, double XMinOffset = -16, double YMinOffset = -16, double ZMinOffset = -5);

	/// \~chinese
	/// <summary>
	/// 保存PLY点云数据到文件。
	/// </summary>
	/// <param name="DataFrame">
	/// 待保存的数据。
	/// </param>
	/// <param name="FileName">
	/// 目标文件名。
	/// </param>
	/// \~english
	/// <summary>
	/// Save PLY point cloud to file. 
	/// </summary>
	/// <param name="DataFrame">
	/// Data frame to be saved.
	/// </param>
	/// <param name="FileName">
	/// File name to save.
	/// </param>
	static bool SavePLY(MPSizectorS_DataFrameUndefinedStruct DataFrame, char* FileName);

	/// \~chinese
	/// <summary>
	/// 保存PCD点云数据到文件。
	/// </summary>
	/// <param name="DataFrame">
	/// 待保存的数据。
	/// </param>
	/// <param name="FileName">
	/// 目标文件名。
	/// </param>
	/// \~english
	/// <summary>
	/// Save PCD point cloud to file. 
	/// </summary>
	/// <param name="DataFrame">
	/// Data frame to be saved.
	/// </param>
	/// <param name="FileName">
	/// File name to save.
	/// </param>
	static bool SavePCD(MPSizectorS_DataFrameUndefinedStruct DataFrame, char* FileName);

	/// \~chinese
	/// <summary>
	/// 保存TIFF点云数据到文件。
	/// </summary>
	/// <param name="DataFrame">
	/// 待保存的数据。
	/// </param>
	/// </param>
	/// <param name="ConvertToRangeImage">
	/// 是否先转化为RangeImage格式。
	/// </param>
	/// <param name="FileName">
	/// 目标文件名。
	/// </param>
	/// \~english
	/// <summary>
	/// Save TIFF point cloud to file. 
	/// </summary>
	/// <param name="DataFrame">
	/// Data frame to be saved.
	/// </param>
	/// <param name="ConvertToRangeImage">
	/// whether convert to RangeImage format before save.
	/// </param>
	/// <param name="FileName">
	/// File name to save.
	/// </param>
	static bool SaveTIFF(MPSizectorS_DataFrameUndefinedStruct DataFrame, bool ConvertToRangeImage, char* FileName, bool EnableSaveFloatTypeData);

	/// \~chinese
	/// <summary>
	/// 根据相机温度对数据进行温漂补偿。
	/// </summary>
	/// <param name="DataFrame">
	/// 原始Undefined格式数据，在此数据上进行处理。
	/// </param>
	/// <param name="TemperatureDriftCompensation">
	/// 温漂补偿参数。
	/// </param>
	/// <returns>
	/// 转换操作是否成功
	/// </returns>
	/// \~english
	/// <summary>
	/// The data is compensated for temperature drift based on camera temperature..
	/// </summary>
	/// <param name="DataFrame">
	/// Original data in Undefined format, perform processing on this data.
	/// </param>
	/// <param name="TemperatureDriftCompensation">
	/// Temperature drift compensation parameters.
	/// </param>
	/// <returns>
	/// Whether the conversion operation was successful。
	/// </returns>
	static bool LinearTemperatureDriftCompensation(MPSizectorS_DataFrameUndefinedStruct DataFrame, MPSizectorS_LinearTemperatureDriftCompensationStructType TemperatureDriftCompensation);

	static void Compensation(MPSizectorS_DataFrameUndefinedStruct DataFrame, MPSizectorS_CompensationStructType CompensationParam);

	static void SoftwarePreProcess(MPSizectorS_DataFrameUndefinedStruct DataFrame, SoftwarePreprocessListRegisters SoftwarePreprocessList, SoftwarePreprocessPresetParamListStructType SoftwarePreprocessPresetParamList, bool HasCudaDevice = false);

	/// \~chinese
	/// <summary> 后处理：去除飞点。根据点与一定范围相邻点的相近数目来判断点是否应该去除。 </summary>
	/// <param name="dataFrame"> 三维帧 </param>
	/// <param name="paramWinSize"> 相邻点的范围 </param>
	/// <param name="paramWinSize2"> 在相邻点基础上找相关点的范围 </param>
	/// <param name="paramSlopeLevel"> 斜率参数，范围[0, 100]，值越大则将去除越多飞点 </param>
	/// <param name="paramNeighborCloseLevel"> 相邻点相近判断参数，范围[0, 100]，值越大则将去除越多飞点 </param>
	/// <param name="paramNeighborNumLevel"> 相近相邻点数目参数，范围[0, 100]，值越大则将去除越多飞点 </param>
	/// <param name="paramEdgeSuppressLevel"> 窄边抑制参数，范围[0, 100]，值越大则将去除越多飞点 </param>
	/// \~english
	/// <summary> Post process : remove burrs. </summary>
	/// <param name="dataFrame"> Data </param>
	/// <param name="paramWinSize"> Window size </param>
	/// <param name="paramWinSize2"> Window size </param>
	/// <param name="paramSlopeLevel"> Slope parameter, range [0, 100], the larger the value, the more burrs are removed </param>
	/// <param name="paramNeighborCloseLevel"> Close judge parameter, range [0, 100], the larger the value, the more burrs are removed </param>
	/// <param name="paramNeighborNumLevel"> Close number parameter, range [0, 100], the larger the value, the more burrs are removed </param>
	/// <param name="paramEdgeSuppressLevel"> Edge parameter, range [0, 100], the larger the value, the more burrs are removed </param>
	static void PostProcessRemoveBurrs(MPSizectorS_DataFrameUndefinedStruct DataFrame, unsigned int ParamWinSize = 5, unsigned int ParamWinSize2 = 2,
		unsigned int ParamSlopeLevel = 50, unsigned int ParamNeighborCloseLevel = 50, unsigned int ParamNeighborNumLevel = 50, unsigned int ParamEdgeSuppressLevel = 50);

	/// \~chinese
	/// <summary> 后处理：降噪。 </summary>
	/// <param name="dataFrame"> 三维帧 </param>
	/// <param name="paramWinSize"> 相邻点的范围 </param>
	/// <param name="paramNeighborCloseLevel"> 相邻点相近判断参数，范围[0, 100]，值越小则越多点参与降噪 </param>
	/// <param name="paramNeighborNumLevel"> 相近相邻点数目参数，范围[0, 100]，值越小则越多点参与降噪 </param>
	/// \~english
	/// <summary> Post process : filtrate. </summary>
	/// <param name="dataFrame"> Data </param>
	/// <param name="paramWinSize"> Window size </param>
	/// <param name="paramNeighborCloseLevel"> Close judge parameter, range [0, 100], the smaller the value, the more points are filtrated </param>
	/// <param name="paramNeighborNumLevel"> Close number parameter, range [0, 100], the smaller the value, the more points are filtrated </param>
	static void PostProcessFiltrate(MPSizectorS_DataFrameUndefinedStruct DataFrame, unsigned int ParamWinSize = 5, unsigned int ParamNeighborCloseLevel = 50,
		unsigned int ParamNeighborNumLevel = 50, bool FiltrateMendPointOnly = false);

	/// \~chinese
	/// <summary> 后处理：修补空点。根据无效点的相邻点信息估算其自身 </summary>
	/// <param name="dataFrame"> 三维帧 </param>
	/// <param name="paramWinSize"> 相邻点的范围 </param>
	/// <param name="method"> 方法，0：膨胀法，1：插值法 </param>
	/// <param name="paramWinSize2"> 膨胀法额外的相邻点的范围 </param>
	/// \~english
	/// <summary> Post process : mend empty point. </summary>
	/// <param name="dataFrame"> Data </param>
	/// <param name="paramWinSize"> Window size </param>
	/// <param name="method"> Method, 0 : dilate, 1 : interpolation </param>
	/// <param name="paramWinSize"> Extra window size for dilate method </param>
	static void PostProcessMend(MPSizectorS_DataFrameUndefinedStruct DataFrame, unsigned int ParamWinSize = 5, unsigned int Method = 1,
		unsigned int ParamWinSize2 = 3);

		
        /// \~chinese
        /// <summary> 后处理：范围检查。将超出所设置范围的点将视为无效点不做处理。 </summary>
        /// <param name="dataFrame"> 三维帧 </param>
        /// <param name="RecCenterX"> 胶囊环形中心X </param>
        /// <param name="RecCenterY"> 胶囊环形中心Y </param>
        /// <param name="InnerRecWidth"> 胶囊环形内矩形宽 </param>
        /// <param name="InnerRecHeight"> 胶囊环形外圆半径 </param>
        /// <param name="OuterRecWidth"> 胶囊环形内圆半径 </param>
        /// <param name="OuterRecHeight"> 胶囊环形外圆角度 </param>
        /// <param name="XMin"> 最小X </param>
        /// <param name="XMax"> 最大X </param>
        /// <param name="YMin"> 最小Y </param>
        /// <param name="YMax"> 最大Y </param>
        /// <param name="ZMin"> 最小Z </param>
        /// <param name="ZMax"> 最大Z </param>
        /// \~english
        /// <summary> Post process : Check Range. </summary>
        /// <param name="dataFrame"> Data </param>
        /// <param name="RecCenterX"> RingEndRect Center X </param>
        /// <param name="RecCenterY"> RingEndRect Center Y </param>
        /// <param name="InnerRecWidth"> RingEndRect Width </param>
        /// <param name="InnerRecHeight"> RingEndRect Outer </param>
        /// <param name="OuterRecWidth"> RingEndRect Inner </param>
        /// <param name="OuterRecHeight"> RingEndRect Angle </param>
        /// <param name="XMin"> XMin </param>
        /// <param name="XMax"> XMax </param>
        /// <param name="YMin"> YMin </param>
        /// <param name="YMax"> YMax </param>
        /// <param name="ZMin"> ZMin </param>
        /// <param name="ZMax"> ZMax </param>
    static void PostProcessRangeCheckRingEndRect(MPSizectorS_DataFrameUndefinedStruct DataFrame, float RingEndRectCenterX, float RingEndRectCenterY, float RingEndRectWidth, float RingEndRectOuterR, float RingEndRectInnerR, float RingEndRectAngle
            , float XMin, float XMax, float YMin, float YMax, float ZMin, float ZMax);
	/// \~chinese
	/// <summary> 后处理：范围检查。将超出所设置范围的点将视为无效点不做处理。 </summary>
	/// <param name="dataFrame"> 三维帧 </param>
	/// <param name="RecCenterX"> 矩形中心X </param>
	/// <param name="RecCenterY"> 矩形中心Y </param>
	/// <param name="InnerRecWidth"> 内矩形宽 </param>
	/// <param name="InnerRecHeight"> 内矩形高 </param>
	/// <param name="OuterRecWidth"> 外矩形宽 </param>
	/// <param name="OuterRecHeight"> 外矩形高 </param>
	/// <param name="RecAngle"> 矩形角度 </param>
	/// <param name="XMin"> 最小X </param>
	/// <param name="XMax"> 最大X </param>
	/// <param name="YMin"> 最小Y </param>
	/// <param name="YMax"> 最大Y </param>
	/// <param name="ZMin"> 最小Z </param>
	/// <param name="ZMax"> 最大Z </param>
	/// \~english
	/// <summary> Post process : Check Range. </summary>
	/// <param name="dataFrame"> Data </param>
	/// <param name="RecCenterX"> Rectangle Center X </param>
	/// <param name="RecCenterY"> Rectangle Center Y </param>
	/// <param name="InnerRecWidth"> Inner Rectangle Width </param>
	/// <param name="InnerRecHeight"> Inner Rectangle Height </param>
	/// <param name="OuterRecWidth"> Outer Rectangle Width </param>
	/// <param name="OuterRecHeight"> Outer Rectangle Height </param>
	/// <param name="XMin"> XMin </param>
	/// <param name="XMax"> XMax </param>
	/// <param name="YMin"> YMin </param>
	/// <param name="YMax"> YMax </param>
	/// <param name="ZMin"> ZMin </param>
	/// <param name="ZMax"> ZMax </param>
	static void PostProcessRangeCheckRect(MPSizectorS_DataFrameUndefinedStruct DataFrame, float RecCenterX, float RecCenterY, float InnerRecWidth, float InnerRecHeight,
		float OuterRecWidth, float OuterRecHeight,float XMin, float XMax, float YMin, float YMax, float ZMin, float ZMax);

	/// \~chinese
	/// <summary> 后处理：范围检查。将超出所设置范围的点将视为无效点不做处理。 </summary>
	/// <param name="dataFrame"> 三维帧 </param>
	/// <param name="CircleCenterX"> 圆心X </param>
	/// <param name="CircleCenterY"> 圆心Y </param>
	/// <param name="InnerCricleRadius"> 内圆半径 </param>
	/// <param name="OuterCircleRadius"> 外圆半径 </param>
	/// <param name="XMin"> 最小X </param>
	/// <param name="XMax"> 最大X </param>
	/// <param name="YMin"> 最小Y </param>
	/// <param name="YMax"> 最大Y </param>
	/// <param name="ZMin"> 最小Z </param>
	/// <param name="ZMax"> 最大Z </param>
	/// \~english
	/// <summary> Post process : Check Range. </summary>
	/// <param name="dataFrame"> Data </param>
	/// <param name="CircleCenterX"> Circle center X </param>
	/// <param name="CircleCenterY"> Circle center Y </param>
	/// <param name="InnerCricleRadius"> Inner circle radius </param>
	/// <param name="OuterCircleRadius"> Outer circle radius </param>
	/// <param name="XMin"> XMin </param>
	/// <param name="XMax"> XMax </param>
	/// <param name="YMin"> YMin </param>
	/// <param name="YMax"> YMax </param>
	/// <param name="ZMin"> ZMin </param>
	/// <param name="ZMax"> ZMax </param>
	static void PostProcessRangeCheckCircle(MPSizectorS_DataFrameUndefinedStruct DataFrame, float CircleCenterX, float CircleCenterY, float InnerCricleRadius,
		float OuterCircleRadius, float XMin, float XMax, float YMin, float YMax, float ZMin, float ZMax);

	/// \~chinese
	/// <summary> 后处理：通过参考平面范围检查。将超出所设置范围的点将视为无效点不做处理。 </summary>
	/// <param name="dataFrame"> 三维帧 </param>
	/// <param name="CircleCenterX"> 圆心X </param>
	/// <param name="CircleCenterY"> 圆心Y </param>
	/// <param name="InnerCricleRadius"> 内圆半径 </param>
	/// <param name="OuterCircleRadius"> 外圆半径 </param>
	/// <param name="planeNormalX"> 平面法相量X </param>
	/// <param name="planeNormalY"> 平面法相量Y </param>
	/// <param name="planeNormalZ"> 平面法相量Z </param>
	/// <param name="planeMeanX"> 平面中心点X </param>
	/// <param name="planeMeanY"> 平面中心点Y </param>
	/// <param name="planeMeanZ"> 平面中心点Z </param>
	/// <param name="distanceMin"> 距离下限 </param>
	/// <param name="distanceMax"> 距离上限 </param>
	/// \~english
	/// <summary> Post process : Check Range By Reference Plane. </summary>
	/// <param name="dataFrame"> Data </param>
	/// <param name="CircleCenterX"> Circle center X </param>
	/// <param name="CircleCenterY"> Circle center Y </param>
	/// <param name="InnerCricleRadius"> Inner circle radius </param>
	/// <param name="OuterCircleRadius"> Outer circle radius </param>
	/// <param name="planeNormalX"> Plane normal X </param>
	/// <param name="planeNormalY"> Plane normal Y </param>
	/// <param name="planeNormalZ"> Plane normal Z </param>
	/// <param name="planeMeanX"> Plane center X </param>
	/// <param name="planeMeanY"> Plane center Y </param>
	/// <param name="planeMeanZ"> Plane center Z </param>
	/// <param name="distanceMin"> distance Min </param>
	/// <param name="distanceMax"> distance Max </param>
	static void PostProcessCircleRangeCheck_ByReferencePlan(MPSizectorS_DataFrameUndefinedStruct DataFrame, float CircleCenterX, float CircleCenterY, float InnerCricleRadius,
		float OuterCircleRadius, float PlaneNormalX, float PlaneNormalY, float PlaneNormalZ, float PlaneMeanX, float PlaneMeanY, float PlaneMeanZ, float DistanceMin, float DistanceMax);

	/// \~chinese
    /// <summary> 后处理：通过参考平面进行矩形框范围检查。将超出所设置范围的点将视为无效点不做处理。 </summary>
    /// <param name="dataFrame"> 三维帧 </param>
    /// <param name="RecCenterX"> 胶囊环形中心X </param>
    /// <param name="RecCenterY"> 胶囊环形中心Y </param>
    /// <param name="InnerRecWidth"> 胶囊环形内矩形宽 </param>
    /// <param name="InnerRecHeight"> 胶囊环形外圆半径 </param>
    /// <param name="OuterRecWidth"> 胶囊环形内圆半径 </param>
    /// <param name="OuterRecHeight"> 胶囊环形外圆角度 </param>
    /// <param name="planeNormalX"> 平面法相量X </param>
    /// <param name="planeNormalY"> 平面法相量Y </param>
    /// <param name="planeNormalZ"> 平面法相量Z </param>
    /// <param name="planeMeanX"> 平面中心点X </param>
    /// <param name="planeMeanY"> 平面中心点Y </param>
    /// <param name="planeMeanZ"> 平面中心点Z </param>
    /// <param name="distanceMin"> 距离下限 </param>
    /// <param name="distanceMax"> 距离上限 </param>
    /// \~english
    /// <summary> Post process : Check Range By Reference Plane in Rectangle. </summary>
    /// <param name="dataFrame"> Data </param>
    /// <param name="RecCenterX"> RingEndRect Center X </param>
    /// <param name="RecCenterY"> RingEndRect Center Y </param>
    /// <param name="InnerRecWidth"> RingEndRect Width </param>
    /// <param name="InnerRecHeight"> RingEndRect Outer </param>
    /// <param name="OuterRecWidth"> RingEndRect Inner </param>
    /// <param name="OuterRecHeight"> RingEndRect Angle </param>
    /// <param name="planeNormalX"> Plane normal X </param>
    /// <param name="planeNormalY"> Plane normal Y </param>
    /// <param name="planeNormalZ"> Plane normal Z </param>
    /// <param name="planeMeanX"> Plane center X </param>
    /// <param name="planeMeanY"> Plane center Y </param>
    /// <param name="planeMeanZ"> Plane center Z </param>
    /// <param name="distanceMin"> distance Min </param>
    /// <param name="distanceMax"> distance Max </param>
    static  void PostProcessRingEndRectRangeCheck_ByReferencePlan(MPSizectorS_DataFrameUndefinedStruct DataFrame, float RingEndRectCenterX, float RingEndRectCenterY, float RingEndRectWidth, float RingEndRectOuterR, float RingEndRectInnerR, float RingEndRectAngle, float PlaneNormalX, float PlaneNormalY, float PlaneNormalZ, float PlaneMeanX, float PlaneMeanY, float PlaneMeanZ, float DistanceMin, float DistanceMax);

	/// \~chinese
	/// <summary> 后处理：通过参考平面进行矩形框范围检查。将超出所设置范围的点将视为无效点不做处理。 </summary>
	/// <param name="dataFrame"> 三维帧 </param>
	/// <param name="recCenterX">矩形中心点X</param>
	/// <param name="recCenterY">矩形中心点Y</param>
	/// <param name="innerRecWidth">矩形内宽</param>
	/// <param name="innerRecHeight">矩形内高</param>
	/// <param name="outerRecWidth">矩形外宽</param>
	/// <param name="outerRecHeight">矩形外高</param>
	/// <param name="OuterRecHeight"> 矩形角度 </param>
	/// <param name="planeNormalX"> 平面法相量X </param>
	/// <param name="planeNormalY"> 平面法相量Y </param>
	/// <param name="planeNormalZ"> 平面法相量Z </param>
	/// <param name="planeMeanX"> 平面中心点X </param>
	/// <param name="planeMeanY"> 平面中心点Y </param>
	/// <param name="planeMeanZ"> 平面中心点Z </param>
	/// <param name="distanceMin"> 距离下限 </param>
	/// <param name="distanceMax"> 距离上限 </param>
	/// \~english
	/// <summary> Post process : Check Range By Reference Plane in Rectangle. </summary>
	/// <param name="dataFrame"> Data </param>
	/// <param name="recCenterX">Rectangel center X</param>
	/// <param name="recCenterY">Rectangel center Y</param>
	/// <param name="innerRecWidth">Inner rectangle width</param>
	/// <param name="innerRecHeight">Inner rectangle height</param>
	/// <param name="outerRecWidth">Outer rectangle width</param>
	/// <param name="outerRecHeight">Outer rectangle height</param>
	/// <param name="planeNormalX"> Plane normal X </param>
	/// <param name="planeNormalY"> Plane normal Y </param>
	/// <param name="planeNormalZ"> Plane normal Z </param>
	/// <param name="planeMeanX"> Plane center X </param>
	/// <param name="planeMeanY"> Plane center Y </param>
	/// <param name="planeMeanZ"> Plane center Z </param>
	/// <param name="distanceMin"> distance Min </param>
	/// <param name="distanceMax"> distance Max </param>
	static void PostProcessRectangleRangeCheck_ByReferencePlan(MPSizectorS_DataFrameUndefinedStruct DataFrame, float RecCenterX, float RecCenterY, float InnerRecWidth, float InnerRecHeight, float OuterRecWidth, float OuterRecHeight, float PlaneNormalX, float PlaneNormalY, float PlaneNormalZ, float PlaneMeanX, float PlaneMeanY, float PlaneMeanZ, float DistanceMin, float DistanceMax);

	/// \~chinese
	/// <summary>对输入数据进行2X上采样。</summary>
	/// <param name="DataFrame"> 数据帧 </param>
	/// \~english
	/// <summary>The input data is sampled 2X up</summary>
	/// <param name="DataFrame"> Data </param>
	static MPSizectorS_DataFrameUndefinedStruct UpSamplingData2X(MPSizectorS_DataFrameUndefinedStruct DataFrame);

	/// \~chinese
	/// <summary>对输入数据进行下采样。</summary>
	/// <param name="DataFrame">数据帧</param>
	/// <param name="SamplingRate">采样率</param>
	/// <param name="mode">采样方法:0:跳过采样 1：平均值采样</param>
	/// \~english
	/// <summary>Input data is downsampled</summary>
	/// <param name="DataFrame">Data</param>
	/// <param name="SamplingRate">Sampling rate</param>
	/// <param name="mode">Sampling method:0:skip 1：binning</param>
	static MPSizectorS_DataFrameUndefinedStruct DownSamplingData(MPSizectorS_DataFrameUndefinedStruct DataFrame, int SamplingRate, int mode);
	
	/// \~chinese
	/// <summary>对输入数据进行拜尔解算到RGB。(需在调用前分配好内存,会直接对传入数据进行操作)</summary>
	/// <param name="DataFrame">数据帧</param>
	/// <param name="gainR">R通道增益</param>
	/// <param name="gainG">G通道增益</param>
	/// <param name="gainB">B通道增益</param>
	/// \~english
	/// <summary>Perform Bayer solution on the input data to RGB. </summary>
	/// <param name="DataFrame">Data Frame</param>
	/// <param name="gainR">R channel gain</param>
	/// <param name="gainG">G channel gain</param>
	/// <param name="gainB">B channel gain</param>
	static void ConvertBayerToRGBInternal(MPSizectorS_DataFrameUndefinedStruct* DataFrame, 
		MPSizectorS_BayerTransferType BayerTransferType = MPSizectorS_BayerTransferType::RGGB, 
		bool BtoCEnable = true, float GainR = 1.0f, float GainG = 1.0f, float GainB = 1.0f, 
		bool BtoGEnable = true, float GainR_forGray = 0.1f, float GainG_forGray = 0.1f, float GainB_forGray = 0.1f);

	/// \~chinese
	/// <summary>对输入数据中的Gray数据进行拜尔解算，并根据BToGEnable将灰度转换结果保存到原Gray内存，根据BToCEnable将原始bayer图像和解算RGB结果附加到外部曝光数据。</summary>
	/// <param name="DataFrame">数据帧</param>
	/// <param name="BayerTransferType">Bayer数据排布类型</param>
	/// <param name="BToCEnable">Bayer转RGB使能</param>
	/// <param name="GainR">R通道增益</param>
	/// <param name="GainG">G通道增益</param>
	/// <param name="GainB">B通道增益</param>
	/// <param name="BToGEnable">Bayer转Gray使能</param>
	/// <param name="GainR_forGray">R通道增益</param>
	/// <param name="GainG_forGray">G通道增益</param>
	/// <param name="GainB_forGray">B通道增益</param>
	/// \~english
	/// <summary>Perform Bayer solution on the input data to RGB. </summary>
	/// <param name="DataFrame">Data Frame</param>
	/// <param name="BayerTransferType">Bayer数据排布类型</param>
	/// <param name="BToCEnable">Bayer转RGB使能</param>
	/// <param name="GainR">R channel gain</param>
	/// <param name="GainG">G channel gain</param>
	/// <param name="GainB">B channel gain</param>
	static MPSizectorS_DataFrameUndefinedStruct ConvertBayerToRGB(MPSizectorS_DataFrameUndefinedStruct DataFrame, 
		MPSizectorS_BayerTransferType BayerTransferType = MPSizectorS_BayerTransferType::RGGB, 
		bool BToCEnable = true, float GainR = 1.0f, float GainG = 1.0f, float GainB = 1.0f, 
		bool BToGEnable = true, float GainR_forGray = 0.1f, float GainG_forGray = 0.1f, float GainB_forGray = 0.1f);

	/// \~chinese
	/// <summary>对输入数据进行拜尔解算到GRAY。</summary>
	/// <param name="DataFrame">数据帧</param>
	/// <param name="StartChannelIndex">开始图像通道索引</param>
	/// <param name="EndChannelIndex">终止图像通道索引</param>
	/// <param name="GainR">R通道增益</param>
	/// <param name="GainG">G通道增益</param>
	/// <param name="GainB">B通道增益</param>
	/// \~english
	/// <summary>Perform Bayer solution on the input data to GRAY. </summary>
	/// <param name="DataFrame">Data Frame</param>
	/// <param name="StartChannelIndex">Start channel index</param>
	/// <param name="EndChannelIndex">End channel index</param>
	/// <param name="GainR">R channel gain</param>
	/// <param name="GainG">G channel gain</param>
	/// <param name="GainB">B channel gain</param>
	static MPSizectorS_DataFrameUndefinedStruct ConvertFrame2DBayerToGray(MPSizectorS_DataFrameUndefinedStruct DataFrame, int StartChannelIndex, int EndChannelIndex, float GainR = 1.0f, float GainG = 1.0f, float GainB = 1.0f);

	/// \~chinese
	/// <summary> 获取指定ROI区域的数据。</summary>
	/// <param name="DataFrame3D">3D数据帧</param>
	/// <param name="DataFrame2D">2D数据帧</param>
	/// <param name="WIndex">数据帧中的W图像的索引</param>
	/// <param name="RGBIndex">数据帧中的RGB图像的索引</param>
	/// \~english
	/// <summary>Get ROI Data</summary>
	/// <param name="DataFrame3D">3D Data</param>
	/// <param name="DataFrame2D">2D Data</param>
	/// <param name="WIndex">Index of the W image in the data frame</param>
	/// <param name="RGBIndex">Index of the RGB image in the data frame</param>
	static MPSizectorS_DataFrameUndefinedStruct MergeWRGBData(MPSizectorS_DataFrameUndefinedStruct DataFrame3D, MPSizectorS_DataFrameUndefinedStruct DataFrame2D, int WIndex, int RGBIndex);

	/// \~chinese
	/// <summary> 获取指定ROI区域的数据。 </summary>
	/// <param name="dataFrame"> 数据帧 </param>
	/// <param name="StartX"> 起始X </param>
	/// <param name="StartY"> 起始Y </param>
	/// <param name="Width"> 宽度 </param>
	/// <param name="Height"> 高度 </param>
	/// \~english
	/// <summary> Get ROI Data </summary>
	/// <param name="dataFrame"> Data </param>
	/// <param name="StartX"> StartX </param>
	/// <param name="StartY"> StartY </param>
	/// <param name="Width"> Width </param>
	/// <param name="Height"> Height </param>
	static MPSizectorS_DataFrameUndefinedStruct GetROIData(MPSizectorS_DataFrameUndefinedStruct DataFrame, int StartX, int StartY, int Width, int Height);

	/// \~chinese
	/// <summary>
	/// 将数据去畸变。
	/// </summary>
    /// <param name="Frame">
    /// 图像数据。
    /// </param>
	/// <param name="CalibParam">
    /// 标定参数。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Undistort data.
	/// </summary>
    /// <param name="Frame">
    /// Image data.
    /// </param>
	/// <param name="CalibParam">
    /// Calib param.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	static bool Undistort(MPSizectorS_DataFrameUndefinedStruct Frame, MPSizectorS_CalibParamStructType CalibParam);

	/// \~chinese
	/// <summary>
	/// 极线校正
	/// </summary>
    /// <param name="Frame">
    /// 图像数据。
    /// </param>
	/// <param name="RotateMatrixParam">
    /// 旋转矩阵参数。3x3
    /// </param>
	/// <param name="NewCameraMatrixParam">
    /// 新相机内参。3x3
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Epipolar correction.
	/// </summary>
    /// <param name="Frame">
    /// Image data.
    /// </param>
	/// <param name="RotateMatrixParam">
    /// Rotation matrix parameters.3x3
    /// </param>
	/// <param name="NewCameraMatrixParam">
    /// New camera intrinsic parameters。3x3
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	static bool EpipolarRectification(MPSizectorS_DataFrameUndefinedStruct Frame, MPSizectorS_EpipolarRectificationParamStructType EpipolarRectificationParam);

	/// \~chinese
	/// <summary>
	/// 对图像进行直方图均衡化。
	/// </summary>
    /// <param name="Frame">
    /// 图像数据。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Undistort data.
	/// </summary>
    /// <param name="Frame">
    /// Image data.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	static bool EqualizeHist(MPSizectorS_DataFrameUndefinedStruct Frame);

	/// \~chinese
	/// <summary>
	/// 对图像中的中心光源进行均衡化。
	/// </summary>
    /// <param name="Frame">
    /// 图像数据。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Undistort data.
	/// </summary>
    /// <param name="Frame">
    /// Image data.
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	static bool EqualizeLight(MPSizectorS_DataFrameUndefinedStruct Frame);

	/// \~chinese
	/// <summary>
	/// 对多张不同曝光2D数据进行融合。
	/// </summary>
    /// <param name="FrameList">
    /// 图像数据列表(仅支持2D-单通道或3通道(RGB))。
    /// </param>
    /// <param name="HdrFrame">
    /// 输出的融合图像。(内存需调用FreeDataFrame释放)
    /// </param>
    /// <param name="contrastWeight">
    /// 对比度权重。
    /// </param>
    /// <param name="saturationWeight">
    /// 饱和度权重。
    /// </param>
    /// <param name="exposureWeight">
    /// 曝光权重。
    /// </param>
	/// <returns>
    /// 操作是否成功。成功为true, 失败为false。
    /// </returns>
	/// \~english
	/// <summary>
	/// Fusion of multiple 2D data with different exposures.
	/// </summary>
    /// <param name="FrameList">
    /// List of different exposure image data.(memory needs to be freed by calling FreeDataFrame)
    /// </param>
    /// <param name="HdrFrame">
    /// Output fused image.
    /// </param>
    /// <param name="contrastWeight">
    /// contrast weight。
    /// </param>
    /// <param name="saturationWeight">
    /// saturation weight。
    /// </param>
    /// <param name="exposureWeight">
    /// well-exposedness weight。
    /// </param>
	/// <returns>
    /// Success state of operation. Success is true, otherwise false.
    /// </returns>
	static bool MergeMertens(std::vector<MPSizectorS_DataFrameUndefinedStruct> FrameList, MPSizectorS_DataFrameUndefinedStruct* HdrFrame, float contrastWeight = 1, float saturationWeight = 1, float exposureWeight = 0);
};

}

#endif