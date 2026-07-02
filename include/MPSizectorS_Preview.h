#ifndef __MPSIZECTORS_PREVIEW_H__
#define __MPSIZECTORS_PREVIEW_H__

#include "MPSizectorS_Types.h"
#include "MPSizectorS_Utils.h"

//Q_DECLARE_METATYPE(char)
//Q_DECLARE_OPAQUE_POINTER(char)
//Q_DECLARE_OPAQUE_POINTER(char*)

#ifdef USE_QT
#include <QVariant>
// this is to solve compile error
struct MP_META_DEMO2 {
    Q_GADGET
    Q_PROPERTY(int a MEMBER a)
public:
    int a;
};
#endif

namespace mpapi {
namespace preview {
MP_NAMESPACE
enum MPSizectorS_DataFormatType_Preview
{
    FloatPointCloud = 0,

    FixPointCloud = 1,

    FixZMap = 3,

    FixZMapSimple = 5,

    Image2D = 8
};
MP_ENUM_NS(MPSizectorS_DataFormatType_Preview)

enum MPSizectorS_TSNSourceType_Preview
{
    SoftTrigger = 0,

    AutoTrigger = 1,

    HardTrigger = 2
};
MP_ENUM_NS(MPSizectorS_TSNSourceType_Preview)

struct MPSizectorS_TSNStructType_Preview
{
    MP_META
    MP_PROPERTY(MPSizectorS_TSNSourceType_Preview Source MEMBER Source)
    MP_PROPERTY(unsigned int SN MEMBER SN)

public:
    MPSizectorS_TSNSourceType_Preview Source;
    unsigned int SN;

    bool operator!=(const MPSizectorS_TSNStructType_Preview& other) {
        return (Source != other.Source) ||
               (SN != other.SN);
    }
};

struct MPSizectorS_DataInfoStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_DataFormatType_Preview DataFormat MEMBER DataFormat)
    MP_PROPERTY(unsigned char DataNumber MEMBER DataNumber)
    MP_PROPERTY(unsigned short DataTag MEMBER DataTag)
    MP_PROPERTY(unsigned short XPixStart MEMBER XPixStart)
    MP_PROPERTY(unsigned short YPixStart MEMBER YPixStart)
    MP_PROPERTY(unsigned short XPixResolution MEMBER XPixResolution)
    MP_PROPERTY(unsigned short YPixResolution MEMBER YPixResolution)
    MP_PROPERTY(time_t PCTimeStamp MEMBER PCTimeStamp)
    MP_PROPERTY(MPSizectorS_TSNStructType_Preview TSN MEMBER TSN)
public:
    MPSizectorS_DataFormatType_Preview DataFormat;
    unsigned char DataNumber;
    unsigned short DataTag;
    unsigned short XPixStart;
    unsigned short YPixStart;
    unsigned short XPixResolution;
    unsigned short YPixResolution;
    time_t PCTimeStamp;
    MPSizectorS_TSNStructType_Preview TSN;
    bool operator!=(const MPSizectorS_DataInfoStructType& other) {
        return (DataFormat != other.DataFormat) ||
                (DataNumber != other.DataNumber) ||
                (DataTag != other.DataTag) ||
                (XPixStart != other.XPixStart) ||
                (YPixStart != other.YPixStart) ||
                (XPixResolution != other.XPixResolution) ||
                (YPixResolution != other.YPixResolution) ||
                (PCTimeStamp != other.PCTimeStamp) ||
                (TSN != other.TSN);
    }
};

//DeviceSettings-releated
struct MPSizectorS_ExposureSettingsStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_ExposureModeType ExposureMode MEMBER ExposureMode)
    MP_PROPERTY(unsigned char ExposureNumber MEMBER ExposureNumber)
    MP_PROPERTY(unsigned char AutoHDRPriority MEMBER AutoHDRPriority)
    MP_PROPERTY(unsigned char AutoPHDRQuality MEMBER AutoPHDRQuality)
    MP_PROPERTY(float ManualExposureIntensity3D_1st MEMBER ManualExposureIntensity3D_1st)
    MP_PROPERTY(float ManualExposureIntensity3D_2nd MEMBER ManualExposureIntensity3D_2nd)
    MP_PROPERTY(float ManualExposureIntensity3D_3rd MEMBER ManualExposureIntensity3D_3rd)
    MP_PROPERTY(float ExposureIntensity2D MEMBER ExposureIntensity2D)
    public:
        MPSizectorS_ExposureModeType ExposureMode;
    unsigned char ExposureNumber;
    unsigned char AutoHDRPriority;
    unsigned char AutoPHDRQuality;
    float ManualExposureIntensity3D_1st;
    float ManualExposureIntensity3D_2nd;
    float ManualExposureIntensity3D_3rd;
    float ExposureIntensity2D;

    bool operator!=(const MPSizectorS_ExposureSettingsStructType& other) {
        return (ExposureMode != other.ExposureMode) ||
                (ExposureNumber != other.ExposureNumber) ||
                (AutoHDRPriority != other.AutoHDRPriority) ||
                (AutoPHDRQuality != other.AutoPHDRQuality) ||
                (ManualExposureIntensity3D_1st!=other.ManualExposureIntensity3D_1st)||
                (ManualExposureIntensity3D_2nd!=other.ManualExposureIntensity3D_2nd)||
                (ManualExposureIntensity3D_3rd!=other.ManualExposureIntensity3D_3rd)||
                (ExposureIntensity2D!=other.ExposureIntensity2D);
    }
};

struct MPSizectorS_SensorSettingsStructType
{
    MP_META
    MP_PROPERTY(bool BinningState MEMBER BinningState)
    MP_PROPERTY(unsigned char UserGain MEMBER UserGain)
    MP_PROPERTY(MPSizectorS_DataOutModeType DataOutMode MEMBER DataOutMode)
    MP_PROPERTY(MPSizectorS_AntiLampFlickerModeType AntiLampFlickerMode MEMBER AntiLampFlickerMode)
    MP_PROPERTY(bool AutoSleepEnableState MEMBER AutoSleepEnableState)
    MP_PROPERTY(unsigned short AutoSleepDelayMS MEMBER AutoSleepDelayMS)
    MP_PROPERTY(unsigned char ROIX0Ratio MEMBER ROIX0Ratio)
    MP_PROPERTY(unsigned char ROIY0Ratio MEMBER ROIY0Ratio)
    MP_PROPERTY(unsigned char ROIWidthRatio MEMBER ROIWidthRatio)
    MP_PROPERTY(unsigned char ROIHeightRatio MEMBER ROIHeightRatio)
    public:
        bool BinningState;
    unsigned char UserGain;
    MPSizectorS_DataOutModeType DataOutMode;
    MPSizectorS_AntiLampFlickerModeType AntiLampFlickerMode;
    bool AutoSleepEnableState;
    unsigned short AutoSleepDelayMS;
    unsigned char ROIX0Ratio;
    unsigned char ROIY0Ratio;
    unsigned char ROIWidthRatio;
    unsigned char ROIHeightRatio;

    bool operator!=(const MPSizectorS_SensorSettingsStructType& other) {
        return (BinningState != other.BinningState) ||
                (UserGain != other.UserGain) ||
                (DataOutMode != other.DataOutMode) ||
                (AntiLampFlickerMode != other.AntiLampFlickerMode) ||
                (AutoSleepEnableState != other.AutoSleepEnableState) ||
                (AutoSleepDelayMS != other.AutoSleepDelayMS) ||
                (ROIX0Ratio != other.ROIX0Ratio) ||
                (ROIY0Ratio != other.ROIY0Ratio) ||
                (ROIWidthRatio != other.ROIWidthRatio) ||
                (ROIHeightRatio != other.ROIHeightRatio);
    }
};

//struct MPSizectorS_HardwarePreprocessSettingsStructType
//{
//    MP_META
//    MP_PROPERTY(unsigned char OverExposureFilterThreshold MEMBER OverExposureFilterThreshold)
//    MP_PROPERTY(MPSizectorS_HardwarePreprocessModeType ValidPointThresholdMode MEMBER ValidPointThresholdMode)
//    MP_PROPERTY(unsigned char CustomValidPointThreshold0 MEMBER CustomValidPointThreshold0)
//    MP_PROPERTY(unsigned char CustomValidPointThreshold1 MEMBER CustomValidPointThreshold1)
//    MP_PROPERTY(MPSizectorS_HardwarePreprocessModeType BurrFilterThresholdMode MEMBER BurrFilterThresholdMode)
//    MP_PROPERTY(unsigned char CustomBurrFilterThreshold0 MEMBER CustomBurrFilterThreshold0)
//    MP_PROPERTY(unsigned char CustomBurrFilterThreshold1 MEMBER CustomBurrFilterThreshold1)
//    MP_PROPERTY(MPSizectorS_HardwarePreprocessModeType PreProcessModeMode MEMBER PreProcessModeMode)
//    MP_PROPERTY(unsigned char CustomPreProcessLoopNum MEMBER CustomPreProcessLoopNum)
//    MP_PROPERTY(unsigned char CustomPreProcessThreshold MEMBER CustomPreProcessThreshold)
//    MP_PROPERTY(bool UserRTMatrixEnableState MEMBER UserRTMatrixEnableState)
//    MP_PROPERTY(MPSizectorS_RTMatrixStructType UserRTMatrix MEMBER UserRTMatrix)
//    MP_PROPERTY(bool RangeCheckEnableState MEMBER RangeCheckEnableState)
//    MP_PROPERTY(MPSizectorS_RangeCheckSettingStructType RangeCheckSetting MEMBER RangeCheckSetting)
//public:
//    unsigned char OverExposureFilterThreshold;
//    MPSizectorS_HardwarePreprocessModeType ValidPointThresholdMode;
//    unsigned char CustomValidPointThreshold0;
//    unsigned char CustomValidPointThreshold1;
//    MPSizectorS_HardwarePreprocessModeType BurrFilterThresholdMode;
//    unsigned char CustomBurrFilterThreshold0;
//    unsigned char CustomBurrFilterThreshold1;
//    MPSizectorS_HardwarePreprocessModeType PreProcessModeMode;
//    unsigned char CustomPreProcessLoopNum;
//    unsigned char CustomPreProcessThreshold;
//    bool UserRTMatrixEnableState;
//    MPSizectorS_RTMatrixStructType UserRTMatrix;
//    bool RangeCheckEnableState;
//    MPSizectorS_RangeCheckSettingStructType RangeCheckSetting;
//    bool operator!=(const MPSizectorS_HardwarePreprocessSettingsStructType& other) {
//        return (OverExposureFilterThreshold != other.OverExposureFilterThreshold) ||
//                (ValidPointThresholdMode != other.ValidPointThresholdMode) ||
//                (CustomValidPointThreshold0 != other.CustomValidPointThreshold0) ||
//                (CustomValidPointThreshold1 != other.CustomValidPointThreshold1) ||
//                (BurrFilterThresholdMode != other.BurrFilterThresholdMode) ||
//                (CustomBurrFilterThreshold0 != other.CustomBurrFilterThreshold0) ||
//                (CustomBurrFilterThreshold1 != other.CustomBurrFilterThreshold1) ||
//                (PreProcessModeMode != other.PreProcessModeMode) ||
//                (CustomPreProcessLoopNum != other.CustomPreProcessLoopNum) ||
//                (CustomPreProcessThreshold != other.CustomPreProcessThreshold) ||
//                (UserRTMatrixEnableState != other.UserRTMatrixEnableState) ||
//                (UserRTMatrix != other.UserRTMatrix) ||
//                (RangeCheckEnableState != other.RangeCheckEnableState) ||
//                (RangeCheckSetting != other.RangeCheckSetting);
//    }
//};

struct MPSizectorS_IOSettingsStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_TriggerSourceType TriggerSource MEMBER TriggerSource)
    MP_PROPERTY(MPSizectorS_OutputPinSettingStructType OutputPin0Setting MEMBER OutputPin0Setting)
    MP_PROPERTY(MPSizectorS_OutputPinSettingStructType OutputPin1Setting MEMBER OutputPin1Setting)
    public:
        MPSizectorS_TriggerSourceType TriggerSource;
    MPSizectorS_OutputPinSettingStructType OutputPin0Setting;
    MPSizectorS_OutputPinSettingStructType OutputPin1Setting;
    bool operator!=(const MPSizectorS_IOSettingsStructType& other) {
        return (TriggerSource != other.TriggerSource) ||
                (OutputPin0Setting != other.OutputPin0Setting) ||
                (OutputPin1Setting != other.OutputPin1Setting);
    }
};

struct MPSizectorS_SoftwarePreprocessItemStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_SoftwarePreprocessType Type MEMBER Type)
    MP_PROPERTY(MPSizectorS_SoftwarePreprocessModeType ModeType MEMBER ModeType)
    MP_PROPERTY(std::vector<char> Parameters READ ParametersVector CONSTANT)
    MP_PROPERTY(unsigned char Version MEMBER Version)
public:
    MPSizectorS_SoftwarePreprocessType Type;
    MPSizectorS_SoftwarePreprocessModeType ModeType;
    char Parameters[64];
    unsigned char Version;

    std::vector<char> ParametersVector() {
        return std::vector<char>(Parameters, Parameters + 64);
    }
    bool operator!=(const MPSizectorS_SoftwarePreprocessItemStructType& other) {
        return (Type != other.Type) ||
                (ModeType != other.ModeType) ||
                (memcmp(Parameters,other.Parameters,sizeof(Parameters)) != 0) ||
                (Version != other.Version);
    }
};

struct MPSizectorS_SoftwarePreprocessSettingsStructType
{
    MP_META
    MP_PROPERTY(unsigned int Number MEMBER Number)
    MP_PROPERTY(bool Enable MEMBER Enable)
    MP_PROPERTY(std::vector<MPSizectorS_SoftwarePreprocessItemStructType> ItemVector READ ItemVector CONSTANT)
public:
    unsigned int Number;
    bool Enable;
    MPSizectorS_SoftwarePreprocessItemStructType Item[15];

    std::vector<MPSizectorS_SoftwarePreprocessItemStructType> ItemVector() {
        return std::vector<MPSizectorS_SoftwarePreprocessItemStructType>(Item, (Number >=0 && Number < 16) ? Item + Number : Item + 15);
    }
    bool operator!=(const MPSizectorS_SoftwarePreprocessSettingsStructType& other) {
        if (Number != other.Number || Enable != other.Enable)
            return false;
        for (int i = 0; i < Number; i++) {
            if (Item[i] != other.Item[i])
                return false;
        }
        return true;
    }
};

enum MPSizectorS_WorkingModeType_Preview
{
    Fast_3D = 0,

    Standard_3D = 1,

    Precise_3D = 2,

    SuperPrecise_3D = 3,

    White_2D = 4,

    Black_2D = 5,

    Grid_2D = 6,

    ExposurePrediction_2D = 7,

    SuperFast_2D = 8,

    SuperDynamic_2D = 10,
};
MP_ENUM_NS(MPSizectorS_WorkingModeType_Preview)

struct MPSizectorS_BasicSettingsStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_WorkingModeType_Preview WorkingMode MEMBER WorkingMode)
public:
    MPSizectorS_WorkingModeType_Preview WorkingMode;

    bool operator!=(const MPSizectorS_BasicSettingsStructType& other) {
        return (WorkingMode != other.WorkingMode);
    }
};

enum MPSizectorS_ExposureModeType_Preview
{
    Manual = 0,

    ManualRepeat = 1,

    AutoNHDR = 2,

    AutoPHDR = 3
};
MP_ENUM_NS(MPSizectorS_ExposureModeType_Preview)

struct MPSizectorS_CaptureSettingsStructType
{
    MP_META
    MP_PROPERTY(bool BinningMode MEMBER BinningMode)
    MP_PROPERTY(float Intensity2D MEMBER Intensity2D)
    MP_PROPERTY(MPSizectorS_ExposureModeType_Preview Mode MEMBER Mode)
    MP_PROPERTY(unsigned char AutoHDRPriority MEMBER AutoHDRPriority)
    MP_PROPERTY(unsigned char AutoPHDRQuality MEMBER AutoPHDRQuality)
    MP_PROPERTY(unsigned char ExposureMultiplier MEMBER ExposureMultiplier)
    MP_PROPERTY(float Intensity3D_1st MEMBER Intensity3D_1st)
    MP_PROPERTY(float Intensity3D_2nd MEMBER Intensity3D_2nd)
    MP_PROPERTY(float Intensity3D_3rd MEMBER Intensity3D_3rd)
    MP_PROPERTY(unsigned char Gain MEMBER Gain)
    MP_PROPERTY(MPSizectorS_AntiLampFlickerModeType AntiLampFlickerMode MEMBER AntiLampFlickerMode)

public:
    bool BinningMode;
    float Intensity2D;
    MPSizectorS_ExposureModeType_Preview Mode;
    unsigned char AutoHDRPriority;
    unsigned char AutoPHDRQuality;
    unsigned char ExposureMultiplier;
    float Intensity3D_1st;
    float Intensity3D_2nd;
    float Intensity3D_3rd;
    unsigned char Gain;
    MPSizectorS_AntiLampFlickerModeType AntiLampFlickerMode;

    bool operator!=(const MPSizectorS_CaptureSettingsStructType& other) {
        return (BinningMode != other.BinningMode) ||
               (Intensity2D != other.Intensity2D) ||
               (Mode != other.Mode) ||
               (AutoHDRPriority != other.AutoHDRPriority) ||
               (AutoPHDRQuality != other.AutoPHDRQuality) ||
               (ExposureMultiplier != other.ExposureMultiplier) ||
               (Intensity3D_1st != other.Intensity3D_1st) ||
               (Intensity3D_2nd != other.Intensity3D_2nd) ||
                (Intensity3D_3rd != other.Intensity3D_3rd) ||
                (Gain != other.Gain) ||
                (AntiLampFlickerMode != other.AntiLampFlickerMode);
    }
};

enum MPSizectorS_HardwarePreprocessModeType_Preview
{
    Weak = 0,
    Normal = 1,
    Strong = 2,
    Custom = 3,
};
MP_ENUM_NS(MPSizectorS_HardwarePreprocessModeType_Preview)

enum MPSizectorS_OverExposureFilterMode_Preview
{
    OverExposureFilterMode_Auto = 0,
    OverExposureFilterMode_Custom = 1
};
MP_ENUM_NS(MPSizectorS_OverExposureFilterMode_Preview)

struct MPSizectorS_3DReconstructionSettingsStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_OverExposureFilterMode_Preview OverExposureFilter MEMBER OverExposureFilter)
    MP_PROPERTY(unsigned char Threshold MEMBER Threshold)
    MP_PROPERTY(MPSizectorS_HardwarePreprocessModeType_Preview ValidPointJudge MEMBER ValidPointJudge)
    MP_PROPERTY(unsigned char BrightnessThreshold MEMBER BrightnessThreshold)
    MP_PROPERTY(unsigned char ContrastThreshold MEMBER ContrastThreshold)
    MP_PROPERTY(MPSizectorS_HardwarePreprocessModeType_Preview BurrFilter MEMBER BurrFilter)
    MP_PROPERTY(unsigned char LightSuppression MEMBER LightSuppression)
    MP_PROPERTY(unsigned char ReflexSuppression MEMBER ReflexSuppression)

public:
    MPSizectorS_OverExposureFilterMode_Preview OverExposureFilter;
    unsigned char Threshold;
    MPSizectorS_HardwarePreprocessModeType_Preview ValidPointJudge;
    unsigned char BrightnessThreshold;
    unsigned char ContrastThreshold;
    MPSizectorS_HardwarePreprocessModeType_Preview BurrFilter;
    unsigned char LightSuppression;
    unsigned char ReflexSuppression;

    bool operator!=(const MPSizectorS_3DReconstructionSettingsStructType& other) {
        return (OverExposureFilter != other.OverExposureFilter) ||
               (Threshold != other.Threshold) ||
               (ValidPointJudge != other.ValidPointJudge) ||
               (BrightnessThreshold != other.BrightnessThreshold) ||
               (ContrastThreshold != other.ContrastThreshold) ||
               (ContrastThreshold != other.ContrastThreshold) ||
               (BurrFilter != other.BurrFilter) ||
               (LightSuppression != other.LightSuppression) ||
               (ReflexSuppression != other.ReflexSuppression);
    }
};

struct MPSizectorS_HardwarePreprocessRangeCheckSettingsStructType
{
    MP_META
    MP_PROPERTY(bool RangeCheckEnableState MEMBER RangeCheckEnableState)
    MP_PROPERTY(MPSizectorS_RangeCheckSettingStructType RangeCheckSetting MEMBER RangeCheckSetting)

public:
    bool RangeCheckEnableState;
    MPSizectorS_RangeCheckSettingStructType RangeCheckSetting;

    bool operator!=(const MPSizectorS_HardwarePreprocessRangeCheckSettingsStructType& other) {
        return (RangeCheckEnableState != other.RangeCheckEnableState) ||
               (RangeCheckSetting != other.RangeCheckSetting);
    }
};

enum MPSizectorS_TemperatureFeedBackStateType_Preview
{
    InRange = 0,

    TooHigh = 1,

    TooLow = 2
};
MP_ENUM_NS(MPSizectorS_TemperatureFeedBackStateType_Preview)

struct MPSizectorS_HardwarePreprocessSettingsStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_HardwarePreprocessModeType_Preview MeanFilter MEMBER MeanFilter)
    MP_PROPERTY(unsigned char LoopNum MEMBER LoopNum)
    MP_PROPERTY(unsigned char Threshold MEMBER Threshold)
    MP_PROPERTY(MPSizectorS_HardwarePreprocessRangeCheckSettingsStructType RangeCheck MEMBER RangeCheck)

public:
    MPSizectorS_HardwarePreprocessModeType_Preview MeanFilter;
    unsigned char LoopNum;
    unsigned char Threshold;
    MPSizectorS_HardwarePreprocessRangeCheckSettingsStructType RangeCheck;

    bool operator!=(const MPSizectorS_HardwarePreprocessSettingsStructType& other) {
        return (MeanFilter != other.MeanFilter) ||
               (LoopNum != other.LoopNum) ||
               (Threshold != other.Threshold) ||
               (RangeCheck != other.RangeCheck);
    }
};

struct MPSizectorS_LinearTemperatureDriftCompensationStructType_Preview
{
    MP_META
    MP_PROPERTY(bool Enable MEMBER Enable)
    MP_PROPERTY(float K MEMBER K)


public:
    bool Enable;
    float K;

    bool operator!=(const MPSizectorS_LinearTemperatureDriftCompensationStructType_Preview& other) {
        return (Enable != other.Enable) ||
               (K != other.K);
    }
};

struct MPSizectorS_CompensationStructType_Preview
{
    MP_META
    MP_PROPERTY(MPSizectorS_LinearTemperatureDriftCompensationStructType_Preview TemperatureCompensationParams MEMBER TemperatureCompensationParams)

public:
    MPSizectorS_LinearTemperatureDriftCompensationStructType_Preview TemperatureCompensationParams;

    bool operator!=(const MPSizectorS_CompensationStructType_Preview& other) {
        return TemperatureCompensationParams != other.TemperatureCompensationParams;
    }
};

struct MPSizectorS_DeviceSettingsStructType
{
    MP_META
//    MP_PROPERTY(MPSizectorS_WorkingModeType WorkingMode MEMBER WorkingMode)
//    MP_PROPERTY(MPSizectorS_ExposureSettingsStructType ExposureSettings MEMBER ExposureSettings)
//    MP_PROPERTY(MPSizectorS_SensorSettingsStructType SensorSettings MEMBER SensorSettings)
//    MP_PROPERTY(MPSizectorS_HardwarePreprocessSettingsStructType HardwarePreprocessSettings MEMBER HardwarePreprocessSettings)
//    MP_PROPERTY(MPSizectorS_IOSettingsStructType IOSettings MEMBER IOSettings)
//    MP_PROPERTY(MPSizectorS_SoftwarePreprocessSettingsStructType SoftwarePreprocessSettings MEMBER SoftwarePreprocessSettings)
    MP_PROPERTY(MPSizectorS_BasicSettingsStructType Basic MEMBER Basic)
    MP_PROPERTY(MPSizectorS_CaptureSettingsStructType Capture MEMBER Capture)
    MP_PROPERTY(MPSizectorS_3DReconstructionSettingsStructType Reconstruction3D MEMBER Reconstruction3D)
    MP_PROPERTY(MPSizectorS_HardwarePreprocessSettingsStructType HardwarePreprocess MEMBER HardwarePreprocess)
    MP_PROPERTY(MPSizectorS_CompensationStructType_Preview CompensationParams MEMBER CompensationParams)
    MP_PROPERTY(MPSizectorS_SoftwarePreprocessSettingsStructType SoftwarePreprocessSettings MEMBER SoftwarePreprocessSettings)
public:
//    MPSizectorS_WorkingModeType WorkingMode;
//    MPSizectorS_ExposureSettingsStructType ExposureSettings;
//    MPSizectorS_SensorSettingsStructType SensorSettings;
//    MPSizectorS_HardwarePreprocessSettingsStructType HardwarePreprocessSettings;
//    MPSizectorS_IOSettingsStructType IOSettings;
//    MPSizectorS_SoftwarePreprocessSettingsStructType SoftwarePreprocessSettings;
    MPSizectorS_BasicSettingsStructType Basic;
    MPSizectorS_CaptureSettingsStructType Capture;
    MPSizectorS_3DReconstructionSettingsStructType Reconstruction3D;
    MPSizectorS_HardwarePreprocessSettingsStructType HardwarePreprocess;
    MPSizectorS_SoftwarePreprocessSettingsStructType SoftwarePreprocessSettings;
    MPSizectorS_CompensationStructType_Preview CompensationParams;

//    bool operator!=(const MPSizectorS_DeviceSettingsStructType& other) {
//        return (Basic != other.Basic) ||
//                (Capture != other.Capture) ||
//                (SensorSettings != other.SensorSettings) ||
//                (HardwarePreprocessSettings != other.HardwarePreprocessSettings) ||
//                (IOSettings != other.IOSettings) ||
//                (SoftwarePreprocessSettings != other.SoftwarePreprocessSettings);

    bool operator!=(const MPSizectorS_DeviceSettingsStructType& other) {
        return (Basic != other.Basic) ||
               (Capture != other.Capture) ||
               (Reconstruction3D != other.Reconstruction3D) ||
               (HardwarePreprocess != other.HardwarePreprocess) ||
               (SoftwarePreprocessSettings != other.SoftwarePreprocessSettings) ||
               (CompensationParams != other.CompensationParams);
    }
};

struct MPSizectorS_DynamicParameterStructType
{
    MP_META
    MP_PROPERTY(unsigned char HDRExposureNum MEMBER HDRExposureNum)
    MP_PROPERTY(float AutoHDR_ExposureIntensity3D_1st MEMBER AutoHDR_ExposureIntensity3D_1st)
    MP_PROPERTY(float AutoHDR_ExposureIntensity3D_2nd MEMBER AutoHDR_ExposureIntensity3D_2nd)
    MP_PROPERTY(float AutoHDR_ExposureIntensity3D_3rd MEMBER AutoHDR_ExposureIntensity3D_3rd)
    MP_PROPERTY(unsigned char Score MEMBER Score)
    public:
        unsigned char HDRExposureNum;
    float AutoHDR_ExposureIntensity3D_1st;
    float AutoHDR_ExposureIntensity3D_2nd;
    float AutoHDR_ExposureIntensity3D_3rd;
    unsigned char Score;

    bool operator!=(const MPSizectorS_DynamicParameterStructType& other) {
        return (HDRExposureNum != other.HDRExposureNum) ||
                (AutoHDR_ExposureIntensity3D_1st != other.AutoHDR_ExposureIntensity3D_1st) ||
                (AutoHDR_ExposureIntensity3D_2nd != other.AutoHDR_ExposureIntensity3D_2nd) ||
                (AutoHDR_ExposureIntensity3D_3rd != other.AutoHDR_ExposureIntensity3D_3rd) ||
                (Score != other.Score);
    }
};

struct MPSizectorS_TemperatureFeedbackStructType_Preview
{
    MP_META
    MP_PROPERTY(bool SensorValid MEMBER SensorValid)
    MP_PROPERTY(signed char TempValueC MEMBER TempValueC)
    MP_PROPERTY(MPSizectorS_TemperatureFeedBackStateType_Preview State MEMBER State)
public:
    bool SensorValid;
    signed char TempValueC;
    MPSizectorS_TemperatureFeedBackStateType_Preview State;

    bool operator!=(const MPSizectorS_TemperatureFeedbackStructType_Preview& other) {
        return (SensorValid != other.SensorValid) || (TempValueC != other.TempValueC) ||
               (State != other.State);
    }
};

struct MPSizectorS_DeviceStateStructType
{
    MP_META
    MP_PROPERTY(MPSizectorS_TemperatureFeedbackStructType_Preview TempCore MEMBER TempCore)
    MP_PROPERTY(MPSizectorS_TemperatureFeedbackStructType_Preview Temp0 MEMBER Temp0)
    MP_PROPERTY(MPSizectorS_InterfaceType InterfaceType MEMBER InterfaceType)
    MP_PROPERTY(unsigned int ConnectionTimeMS MEMBER ConnectionTimeMS)
    MP_PROPERTY(unsigned int SnapCnt MEMBER SnapCnt)
    MP_PROPERTY(unsigned short TotalTransferRetryNum MEMBER TotalTransferRetryNum)
    MP_PROPERTY(unsigned short CurrentTransferRetryNum MEMBER CurrentTransferRetryNum)
    MP_PROPERTY(unsigned short TotalCaptureRetryNum MEMBER TotalCaptureRetryNum)
    public:
    MPSizectorS_TemperatureFeedbackStructType_Preview TempCore;
    MPSizectorS_TemperatureFeedbackStructType_Preview Temp0;
    MPSizectorS_InterfaceType InterfaceType;
    unsigned int ConnectionTimeMS;
    unsigned int SnapCnt;
    unsigned short TotalTransferRetryNum;
    unsigned short CurrentTransferRetryNum;
    unsigned short TotalCaptureRetryNum;

    bool operator!=(const MPSizectorS_DeviceStateStructType& other) {
        return (TempCore != other.TempCore) ||
                (Temp0 != other.Temp0) ||
                (InterfaceType != other.InterfaceType) ||
                (ConnectionTimeMS != other.ConnectionTimeMS) ||
                (SnapCnt != other.SnapCnt) ||
                (TotalTransferRetryNum != other.TotalTransferRetryNum) ||
                (CurrentTransferRetryNum != other.CurrentTransferRetryNum) ||
                (TotalCaptureRetryNum != other.TotalCaptureRetryNum);
    }
};

/// \~chinese
/// <summary>
/// 投影仪标定参数结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of projector calib param.
/// </summary>
struct MPSizectorS_ProjectorCalibParamStructType_Preview {

    MP_META
    MP_PROPERTY(float PF1 MEMBER PF1)
    MP_PROPERTY(float PF2 MEMBER PF2)
    MP_PROPERTY(float PC1 MEMBER PC1)
    MP_PROPERTY(float PC2 MEMBER PC2)
    MP_PROPERTY(float PSx MEMBER PSx)
    MP_PROPERTY(float PSy MEMBER PSy)
    MP_PROPERTY(float PKappa MEMBER PKappa)
    MP_PROPERTY(float PR00 MEMBER PR00)
    MP_PROPERTY(float PR01 MEMBER PR01)
    MP_PROPERTY(float PR02 MEMBER PR02)
    MP_PROPERTY(float PR10 MEMBER PR10)
    MP_PROPERTY(float PR11 MEMBER PR11)
    MP_PROPERTY(float PR12 MEMBER PR12)
    MP_PROPERTY(float PR20 MEMBER PR20)
    MP_PROPERTY(float PR21 MEMBER PR21)
    MP_PROPERTY(float PR22 MEMBER PR22)
    MP_PROPERTY(float PT0 MEMBER PT0)
    MP_PROPERTY(float PT1 MEMBER PT1)
    MP_PROPERTY(float PT2 MEMBER PT2)

public:
    /// \~chinese
    /// <summary>
    /// 投影侧焦距除以Sx,单位毫米。
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera principal distance.
    /// </summary>
    float PF1;

    /// \~chinese
    /// <summary>
    /// 投影侧焦距除以Sy,单位毫米。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection principal distance.
    /// </summary>
    float PF2;

    /// \~chinese
    /// <summary>
    /// 投影侧图像中主点的X坐标。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection column coordinate of the principal point in the image.
    /// </summary>
    float PC1;

    /// \~chinese
    /// <summary>
    /// 投影侧图像中主点的Y坐标。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection row coordinate of the principal point in the image.
    /// </summary>
    float PC2;

    /// \~chinese
    /// <summary>
    /// 投影侧传感器上两个相邻单元之间的水平距离。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection horizontal distance between two neighboring cells on the sensor.
    /// </summary>
    float PSx;

    /// \~chinese
    /// <summary>
    /// 投影侧传感器上两个相邻单元之间的垂直距离。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection vertical distance between two neighboring cells on the sensor.
    /// </summary>
    float PSy;

    /// \~chinese
    /// <summary>
    /// 投影侧畸变系数，用于模拟径向镜头的畸变。
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection distortion coefficient to model the radial lens distortions.
    /// </summary>
    float PKappa;

    /// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
    float PR00;

    /// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
    float PR01;

    /// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
    float PR02;

    /// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
    float PR10;

    /// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
    float PR11;

    /// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
    float PR12;

    /// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
    float PR20;

    /// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
    float PR21;

    /// \~chinese
    /// <summary>
    /// 投影侧旋转矩阵参数
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection rotation matrix param.
    /// </summary>
    float PR22;

    /// \~chinese
    /// <summary>
    /// 投影侧X方向偏移量
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection x-direction offset vector.
    /// </summary>
    float PT0;

    /// \~chinese
    /// <summary>
    /// 投影侧Y方向偏移量
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection y-direction offset vector
    /// </summary>
    float PT1;

    /// \~chinese
    /// <summary>
    /// 投影侧Z方向偏移量
    /// </summary>
    /// \~english
    /// <summary>
    /// Projection z-direction offset vector
    /// </summary>
    float PT2;

    bool operator!=(const MPSizectorS_ProjectorCalibParamStructType_Preview& other) {
        return  ((PF1 != other.PF1) || (PF2 != other.PF2) || (PC1 != other.PC1) || (PC2 != other.PC2) ||
                (PSx != other.PSx) || (PSy != other.PSy) || (PKappa != other.PKappa) ||
                (PR00 != other.PR00) || (PR01 != other.PR01) || (PR02 != other.PR02) ||
                (PR10 != other.PR10) || (PR11 != other.PR11) || (PR12 != other.PR12) ||
                (PR20 != other.PR20) || (PR21 != other.PR21) || (PR22 != other.PR22) ||
                (PT0 != other.PT0) || (PT1 != other.PT1) || (PT2 != other.PT2));
    }
};

/// \~chinese
/// <summary>
/// 标定参数结构体。
/// </summary>
/// \~english
/// <summary>
/// Structure of calib param.
/// </summary>
struct MPSizectorS_CalibParamStructType_Preview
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
    MP_PROPERTY(unsigned char ProjectorCount MEMBER ProjectorCount)
    MP_PROPERTY(std::vector<MPSizectorS_ProjectorCalibParamStructType_Preview> ProjectorParamVector READ ProjectorParamVector CONSTANT)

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
    /// 当前设备投影头的个数
    /// </summary>
    /// \~english
    /// <summary>
    /// Head Count
    /// </summary>
    unsigned char ProjectorCount;

    /// \~chinese
    /// <summary>
    /// 投影仪标定参数数组
    /// </summary>
    /// \~english
    /// <summary>
    /// Camera z-direction offset vector
    /// </summary>
    MPSizectorS_ProjectorCalibParamStructType_Preview ProjectorParam[4];

    std::vector<MPSizectorS_ProjectorCalibParamStructType_Preview> ProjectorParamVector() {
        return std::vector<MPSizectorS_ProjectorCalibParamStructType_Preview>(ProjectorParam, (ProjectorCount > 0 && ProjectorCount <= 4) ? ProjectorParam + ProjectorCount : ProjectorParam + 4);
    }

    bool operator!=(const MPSizectorS_CalibParamStructType_Preview& other) {
        return (CalibDate != other.CalibDate || ProjectorCount != other.ProjectorCount || CF1 != other.CF1 || CF2 != other.CF2 ||
                CC1 != other.CC1 || CC2 != other.CC2 || CSx != other.CSx ||
                CSy != other.CSy || CKappa != other.CKappa ||
                CR00 != other.CR00 || CR01 != other.CR01 || CR02 != other.CR02 ||
                CR10 != other.CR10 || CR11 != other.CR11 || CR12 != other.CR12 ||
                CR20 != other.CR20 || CR21 != other.CR21 || CR22 != other.CR22 ||
                CT0 != other.CT0 || CT1 != other.CT1 || CT2 != other.CT2 ||
                memcmp(ProjectorParam,other.ProjectorParam,sizeof(ProjectorParam)) != 0);
    }
};

struct MPSizectorS_ExternalExposureSettingsStructType_Preview
{
    MP_META
    MP_PROPERTY(unsigned char ExternalExposureEnable MEMBER ExternalExposureEnable)
    MP_PROPERTY(unsigned short ExternalExposureGain MEMBER ExternalExposureGain)
    MP_PROPERTY(unsigned short ExternalExposureTimeWhite_us MEMBER ExternalExposureTimeWhite_us)
    MP_PROPERTY(unsigned short ExternalExposureTimeRed_us MEMBER ExternalExposureTimeRed_us)
    MP_PROPERTY(unsigned short ExternalExposureTimeGreen_us MEMBER ExternalExposureTimeGreen_us)
    MP_PROPERTY(unsigned short ExternalExposureTimeBlue_us MEMBER ExternalExposureTimeBlue_us)

public:
    unsigned char ExternalExposureEnable;
    unsigned short ExternalExposureGain;
    unsigned short ExternalExposureTimeWhite_us;
    unsigned short ExternalExposureTimeRed_us;
    unsigned short ExternalExposureTimeGreen_us;
    unsigned short ExternalExposureTimeBlue_us;

    bool operator!=(const MPSizectorS_ExternalExposureSettingsStructType_Preview& other) {
        return  ((ExternalExposureEnable != other.ExternalExposureEnable) ||
                (ExternalExposureGain != other.ExternalExposureGain) ||
                (ExternalExposureTimeWhite_us != other.ExternalExposureTimeWhite_us) ||
                (ExternalExposureTimeRed_us != other.ExternalExposureTimeRed_us) ||
                (ExternalExposureTimeGreen_us != other.ExternalExposureTimeGreen_us) ||
                (ExternalExposureTimeBlue_us != other.ExternalExposureTimeBlue_us));
    }
};

struct MPSizectorS_MultiHeadSettingsStructType_Preview
{
    MP_META
    MP_PROPERTY(unsigned char ProjectionMode MEMBER ProjectionMode)
    MP_PROPERTY(unsigned char MergeParam0 MEMBER MergeParam0)
    MP_PROPERTY(unsigned char MergeParam1 MEMBER MergeParam1)
    MP_PROPERTY(unsigned char MergeParam2 MEMBER MergeParam2)
    MP_PROPERTY(unsigned char MergeThreshold MEMBER MergeThreshold)
    MP_PROPERTY(unsigned char MultiHeadExpoVarMode MEMBER MultiHeadExpoVarMode)
    MP_PROPERTY(unsigned char MultiHeadExpoVarRatio MEMBER MultiHeadExpoVarRatio)

public:
    unsigned char ProjectionMode;
    unsigned char MergeParam0;
    unsigned char MergeParam1;
    unsigned char MergeParam2;
    unsigned char MergeThreshold;
    unsigned char MultiHeadExpoVarMode;
    unsigned char MultiHeadExpoVarRatio;

    bool operator!=(const MPSizectorS_MultiHeadSettingsStructType_Preview& other) {
        return  ((ProjectionMode != other.ProjectionMode) ||
                (MergeParam0 != other.MergeParam0) ||
                (MergeParam1 != other.MergeParam1) ||
                (MergeParam2 != other.MergeParam2) ||
                (MergeThreshold != other.MergeThreshold) ||
                (MultiHeadExpoVarMode != other.MultiHeadExpoVarMode) ||
                (MultiHeadExpoVarRatio != other.MultiHeadExpoVarRatio));
    }
};

enum MPSizectorS_ExpROIShapeType_Preview
{
    Rect = 0,
    Circle = 1,
};
MP_ENUM_NS(MPSizectorS_ExpROIShapeType_Preview)

enum MPSizectorS_ExpROIPolarityType_Preview
{
    Negative = 0,
    Positive = 1,
};
MP_ENUM_NS(MPSizectorS_ExpROIPolarityType_Preview)

struct MPSizectorS_ExpROIStructType_Preview
{
    MP_META
    MP_PROPERTY(unsigned short ExpROIXCenter MEMBER ExpROIXCenter)
    MP_PROPERTY(unsigned short ExpROIYCenter MEMBER ExpROIYCenter)
    MP_PROPERTY(unsigned short ExpROIWidth MEMBER ExpROIWidth)
    MP_PROPERTY(unsigned short ExpROIHeight MEMBER ExpROIHeight)
    MP_PROPERTY(MPSizectorS_ExpROIShapeType_Preview ShapeType MEMBER ShapeType)
    MP_PROPERTY(bool IsBase MEMBER IsBase)
    MP_PROPERTY(MPSizectorS_ExpROIPolarityType_Preview Polarity MEMBER Polarity)

public:
    unsigned short ExpROIXCenter;
    unsigned short ExpROIYCenter;
    unsigned short ExpROIWidth;
    unsigned short ExpROIHeight;
    MPSizectorS_ExpROIShapeType_Preview ShapeType;
    bool IsBase;
    MPSizectorS_ExpROIPolarityType_Preview Polarity;

    bool operator!=(const MPSizectorS_ExpROIStructType_Preview& other) {
        return  ((ExpROIXCenter != other.ExpROIXCenter) ||
                (ExpROIYCenter != other.ExpROIYCenter) ||
                (ExpROIWidth != other.ExpROIWidth) ||
                (ExpROIHeight != other.ExpROIHeight) ||
                (ShapeType != other.ShapeType) ||
                (IsBase != other.IsBase) ||
                (Polarity != other.Polarity));
    }
};

struct MPSizectorS_ROISettingStructType_Preview
{
    MP_META
    MP_PROPERTY(unsigned char ROIX0Ratio MEMBER ROIX0Ratio)
    MP_PROPERTY(unsigned char ROIY0Ratio MEMBER ROIY0Ratio)
    MP_PROPERTY(unsigned char ROIWidthRatio MEMBER ROIWidthRatio)
    MP_PROPERTY(unsigned char ROIHeightRatio MEMBER ROIHeightRatio)
    MP_PROPERTY(unsigned char ExpROINum MEMBER ExpROINum)
    MP_PROPERTY(std::vector<MPSizectorS_ExpROIStructType_Preview> ExpROIVector READ ExpROIVector CONSTANT)

public:
    unsigned char ROIX0Ratio;
    unsigned char ROIY0Ratio;
    unsigned char ROIWidthRatio;
    unsigned char ROIHeightRatio;
    unsigned char ExpROINum;
    MPSizectorS_ExpROIStructType_Preview ExpROI[4];
    std::vector<MPSizectorS_ExpROIStructType_Preview> ExpROIVector() {
        return std::vector<MPSizectorS_ExpROIStructType_Preview>(ExpROI, ExpROI + 4);
    }
    bool operator!=(const MPSizectorS_ROISettingStructType_Preview& other) {
        for(int i = 0; i < 4; i++)
        {
            if(ExpROI[i] != other.ExpROI[i])
                return true;
        }

        return  ((ROIX0Ratio != other.ROIX0Ratio) ||
                (ROIY0Ratio != other.ROIY0Ratio) ||
                (ROIWidthRatio != other.ROIWidthRatio) ||
                (ROIHeightRatio != other.ROIHeightRatio) ||
                (ExpROINum != other.ExpROINum));
    }
};

struct MPSizectorS_SuppressExpoEnableStructType_preview
{
    MP_META
    MP_PROPERTY(bool SuppressExpo1Enable MEMBER SuppressExpo1Enable)
    MP_PROPERTY(bool SuppressExpo2Enable MEMBER SuppressExpo2Enable)
    MP_PROPERTY(bool SuppressExpo3Enable MEMBER SuppressExpo3Enable)

public:
    bool SuppressExpo1Enable;
    bool SuppressExpo2Enable;
    bool SuppressExpo3Enable;

    bool operator!=(const MPSizectorS_SuppressExpoEnableStructType_preview& other) {
        return  ((SuppressExpo1Enable != other.SuppressExpo1Enable) ||
                (SuppressExpo2Enable != other.SuppressExpo2Enable) ||
                (SuppressExpo3Enable != other.SuppressExpo3Enable));
    }
};

struct MPSizectorS_EpipolarRectificationParamStructType_preview
{
    MP_META
    MP_PROPERTY(unsigned char Enable MEMBER Enable)
    MP_PROPERTY(unsigned char Valid MEMBER Valid)
    MP_PROPERTY(float CR00 MEMBER CR00)
    MP_PROPERTY(float CR01 MEMBER CR01)
    MP_PROPERTY(float CR02 MEMBER CR02)
    MP_PROPERTY(float CR10 MEMBER CR10)
    MP_PROPERTY(float CR11 MEMBER CR11)
    MP_PROPERTY(float CR12 MEMBER CR12)
    MP_PROPERTY(float CR20 MEMBER CR20)
    MP_PROPERTY(float CR21 MEMBER CR21)
    MP_PROPERTY(float CR22 MEMBER CR22)
    MP_PROPERTY(float CF1 MEMBER CF1)
    MP_PROPERTY(float CF2 MEMBER CF2)
    MP_PROPERTY(float CC1 MEMBER CC1)
    MP_PROPERTY(float CC2 MEMBER CC2)

public:
    unsigned char Enable;
    unsigned char Valid;
    float CR00;
    float CR01;
    float CR02;
    float CR10;
    float CR11;
    float CR12;
    float CR20;
    float CR21;
    float CR22;
    float CF1;
    float CF2;
    float CC1;
    float CC2;

    bool operator!=(const MPSizectorS_EpipolarRectificationParamStructType_preview& other) {
        return  ((Enable != other.Enable) ||
                (Valid != other.Valid) ||
                (CR00 != other.CR00) ||
                (CR01 != other.CR01) ||
                (CR02 != other.CR02) ||
                (CR10 != other.CR10) ||
                (CR11 != other.CR11) ||
                (CR12 != other.CR12) ||
                (CR20 != other.CR20) ||
                (CR21 != other.CR21) ||
                (CR22 != other.CR22) ||
                (CF1 != other.CF1) ||
                (CF2 != other.CF2) ||
                (CC1 != other.CC1) ||
                (CC2 != other.CC2));
    }
};

struct MPSizectorS_DeviceInfoStructType
{
    MP_META
    MP_PROPERTY(float SDKVersion MEMBER SDKVersion)
    MP_PROPERTY(float FWVersion MEMBER FWVersion)
    MP_PROPERTY(unsigned int SensorWidth MEMBER SensorWidth)
    MP_PROPERTY(unsigned int SensorHeight MEMBER SensorHeight)
    MP_PROPERTY(bool BinningPossibility MEMBER BinningPossibility)
    MP_PROPERTY(float XMax MEMBER XMax)
    MP_PROPERTY(float YMax MEMBER YMax)
    MP_PROPERTY(float ZMax MEMBER ZMax)
    MP_PROPERTY(MPSizectorS_PointScaleSettingStructType PointScaleSetting MEMBER PointScaleSetting)
    MP_PROPERTY(MPSizectorS_CalibParamStructType_Preview CalibParam MEMBER CalibParam)
    MP_PROPERTY(MPSizectorS_ROISettingStructType_Preview ROISetting MEMBER ROISetting)
    MP_PROPERTY(MPSizectorS_ExternalExposureSettingsStructType_Preview ExternalExposureSetting MEMBER ExternalExposureSetting)
    MP_PROPERTY(MPSizectorS_MultiHeadSettingsStructType_Preview MultiHeadSettings MEMBER MultiHeadSettings)
    MP_PROPERTY(MPSizectorS_SuppressExpoEnableStructType_preview SuppressExpoEnable MEMBER SuppressExpoEnable)
    MP_PROPERTY(MPSizectorS_EpipolarRectificationParamStructType_preview EpipolarRectificationParam MEMBER EpipolarRectificationParam)

    public:
    float SDKVersion;
    float FWVersion;
    unsigned int SensorWidth;
    unsigned int SensorHeight;
    bool BinningPossibility;
    float XMax;
    float YMax;
    float ZMax;
    MPSizectorS_PointScaleSettingStructType PointScaleSetting;
    MPSizectorS_CalibParamStructType_Preview CalibParam;
    MPSizectorS_ROISettingStructType_Preview ROISetting;
    MPSizectorS_ExternalExposureSettingsStructType_Preview ExternalExposureSetting;
    MPSizectorS_MultiHeadSettingsStructType_Preview MultiHeadSettings;
    MPSizectorS_SuppressExpoEnableStructType_preview SuppressExpoEnable;
    MPSizectorS_EpipolarRectificationParamStructType_preview EpipolarRectificationParam;

    bool operator!=(const MPSizectorS_DeviceInfoStructType& other) {
        return (SDKVersion != other.SDKVersion) ||
                (FWVersion != other.FWVersion) ||
                (SensorWidth != other.SensorWidth) ||
                (SensorHeight != other.SensorHeight) ||
                (BinningPossibility != other.BinningPossibility) ||
                (XMax != other.XMax) ||
                (YMax != other.YMax) ||
                (ZMax != other.ZMax) ||
                (PointScaleSetting != other.PointScaleSetting) ||
                (CalibParam != other.CalibParam) ||
                (ROISetting != other.ROISetting) ||
                (ExternalExposureSetting != other.ExternalExposureSetting) ||
                (MultiHeadSettings != other.MultiHeadSettings) ||
                (SuppressExpoEnable != other.SuppressExpoEnable) ||
                (EpipolarRectificationParam != other.EpipolarRectificationParam);
    }
};

struct FrameInfoStruct
{
    MP_META
    MP_PROPERTY(std::vector<char16_t> DeviceName READ DeviceNameVector CONSTANT)
    MP_PROPERTY(std::vector<char16_t> DeviceSerialNumber READ DeviceSerialNumberVector CONSTANT)
    MP_PROPERTY(MPSizectorS_DataInfoStructType DataInfo MEMBER DataInfo)
    MP_PROPERTY(MPSizectorS_DeviceSettingsStructType DeviceSettings MEMBER DeviceSettings)
    MP_PROPERTY(MPSizectorS_DynamicParameterStructType DynamicParameter MEMBER DynamicParameter)
    MP_PROPERTY(MPSizectorS_DeviceStateStructType DeviceState MEMBER DeviceState)
    MP_PROPERTY(MPSizectorS_DeviceInfoStructType DeviceInfo MEMBER DeviceInfo)
    MP_PROPERTY(float SettingVersion MEMBER SettingVersion)

public:
    char16_t DeviceName[MPSIZECTORS_PRODUCT_NAME_MAX_LEN];
    char16_t DeviceSerialNumber[MPSIZECTORS_PRODUCT_SERIAL_NUMBER_MAX_LEN];
    MPSizectorS_DataInfoStructType DataInfo;
    MPSizectorS_DeviceSettingsStructType DeviceSettings;
    MPSizectorS_DynamicParameterStructType DynamicParameter;
    MPSizectorS_DeviceStateStructType DeviceState;
    MPSizectorS_DeviceInfoStructType DeviceInfo;
    float SettingVersion;

    std::vector<char16_t> DeviceNameVector() {
        return std::vector<char16_t>(DeviceName, DeviceName + MPSIZECTORS_PRODUCT_NAME_MAX_LEN);
    }
    std::vector<char16_t> DeviceSerialNumberVector() {
        return std::vector<char16_t>(DeviceSerialNumber, DeviceSerialNumber + MPSIZECTORS_PRODUCT_SERIAL_NUMBER_MAX_LEN);
    }
    bool operator!=(const FrameInfoStruct& other) {
        if (wcscmp(reinterpret_cast<const wchar_t*>(DeviceName), reinterpret_cast<const wchar_t*>(other.DeviceName)) != 0)
            return true;
        if (wcscmp(reinterpret_cast<const wchar_t*>(DeviceSerialNumber), reinterpret_cast<const wchar_t*>(other.DeviceSerialNumber)) != 0)
            return true;
        if (DataInfo != other.DataInfo)
            return true;
        if (DeviceSettings != other.DeviceSettings)
            return true;
        if (DynamicParameter != other.DynamicParameter)
            return true;
        if (DeviceState != other.DeviceState)
            return true;
        if (DeviceInfo != other.DeviceInfo)
            return true;
        return false;
    }

    void FrameInfo(MPSizectorS_HeadPackStructType headpack)
    {
        //DataInfo
        std::copy(std::begin(headpack.DeviceInfo.DeviceName), std::end(headpack.DeviceInfo.DeviceName), std::begin(this->DeviceName));
        std::copy(std::begin(headpack.DeviceInfo.DeviceSerialNumber), std::end(headpack.DeviceInfo.DeviceSerialNumber), std::begin(this->DeviceSerialNumber));
        this->DataInfo.DataNumber = headpack.DataInfo.DataNumber;
        this->DataInfo.DataFormat = (MPSizectorS_DataFormatType_Preview)headpack.DataInfo.DataFormat;
        this->DataInfo.DataTag = headpack.DataInfo.DataTag;
        unsigned int xPixStart, yPixStart, xPixWidth, yPixHeight = 0;
        MPSizectorS_Utils::TransformROISettingToROIPixel(headpack.DeviceInfo, headpack.BasicSettings.ROIX0Ratio, headpack.BasicSettings.ROIY0Ratio,
                                                        headpack.BasicSettings.ROIWidthRatio, headpack.BasicSettings.ROIHeightRatio,
                                                        &xPixStart, &yPixStart, &xPixWidth, &yPixHeight, headpack.BasicSettings.BinningState);

        this->DataInfo.XPixStart = xPixStart;
        this->DataInfo.YPixStart = yPixStart;
        this->DataInfo.XPixResolution = headpack.DataInfo.XPixResolution;
        this->DataInfo.YPixResolution = headpack.DataInfo.YPixResolution;
        this->DataInfo.PCTimeStamp = headpack.DataInfo.PCTimeStamp;
        this->DataInfo.TSN.SN = headpack.DataInfo.TSN.SN;
        this->DataInfo.TSN.Source = (MPSizectorS_TSNSourceType_Preview)headpack.DataInfo.TSN.Source;

        //DeviceSettings

        //Basic
        this->DeviceSettings.Basic.WorkingMode = (MPSizectorS_WorkingModeType_Preview)headpack.BasicSettings.WorkingMode;
        //Capture
        this->DeviceSettings.Capture.BinningMode = headpack.BasicSettings.BinningState;
        this->DeviceSettings.Capture.Intensity2D = headpack.ExposureSettings.ExposureIntensity2D;
        this->DeviceSettings.Capture.Mode = (MPSizectorS_ExposureModeType_Preview)headpack.ExposureSettings.ExposureBasicSetting.ExposureMode;
        this->DeviceSettings.Capture.AutoHDRPriority = headpack.ExposureSettings.ExposureBasicSetting.AutoHDRPriority;
        this->DeviceSettings.Capture.AutoPHDRQuality = headpack.ExposureSettings.ExposureBasicSetting.AutoPHDRQuality;
        this->DeviceSettings.Capture.ExposureMultiplier = headpack.ExposureSettings.ExposureBasicSetting.ExposureNumber;
        this->DeviceSettings.Capture.Intensity3D_1st = headpack.ExposureSettings.ExposureIntensity3D_1st;
        this->DeviceSettings.Capture.Intensity3D_2nd = headpack.ExposureSettings.ExposureIntensity3D_2nd;
        this->DeviceSettings.Capture.Intensity3D_3rd = headpack.ExposureSettings.ExposureIntensity3D_3rd;
        this->DeviceSettings.Capture.Gain = headpack.ExposureSettings.UserGain;
        this->DeviceSettings.Capture.AntiLampFlickerMode = headpack.ExpertSettings.AntiLampFlickerMode;
        //3D Reconstruction
        if(headpack.ReconstructionSettings.OverExposureFilterThreshold == 254)
            this->DeviceSettings.Reconstruction3D.OverExposureFilter = MPSizectorS_OverExposureFilterMode_Preview::OverExposureFilterMode_Auto;
        else
            this->DeviceSettings.Reconstruction3D.OverExposureFilter = MPSizectorS_OverExposureFilterMode_Preview::OverExposureFilterMode_Custom;
        this->DeviceSettings.Reconstruction3D.Threshold = headpack.ReconstructionSettings.OverExposureFilterThreshold;
        this->DeviceSettings.Reconstruction3D.ValidPointJudge = (MPSizectorS_HardwarePreprocessModeType_Preview)headpack.HardwarePreprocessModeList.ValidPointThreshold_PresetMode;
        this->DeviceSettings.Reconstruction3D.BrightnessThreshold = headpack.ReconstructionSettings.ValidPointThreshold0;
        this->DeviceSettings.Reconstruction3D.ContrastThreshold = headpack.ReconstructionSettings.ValidPointThreshold1;
        this->DeviceSettings.Reconstruction3D.BurrFilter = (MPSizectorS_HardwarePreprocessModeType_Preview)headpack.HardwarePreprocessModeList.BurrFilter_PresetMode;
        this->DeviceSettings.Reconstruction3D.LightSuppression = headpack.ReconstructionSettings.BurrFilterThreshold0;
        this->DeviceSettings.Reconstruction3D.ReflexSuppression = headpack.ReconstructionSettings.BurrFilterThreshold1;
        //Hardware Preprocess
        this->DeviceSettings.HardwarePreprocess.MeanFilter = (MPSizectorS_HardwarePreprocessModeType_Preview)headpack.HardwarePreprocessModeList.PreProcess_PresetMode;
        this->DeviceSettings.HardwarePreprocess.LoopNum = headpack.ReconstructionSettings.PreProcessLoopNum;
        this->DeviceSettings.HardwarePreprocess.Threshold = headpack.ReconstructionSettings.PreProcessThreshold;
        this->DeviceSettings.HardwarePreprocess.RangeCheck.RangeCheckEnableState = headpack.PostProcessSettings.RangeCheckEnableState;
        this->DeviceSettings.HardwarePreprocess.RangeCheck.RangeCheckSetting = headpack.PostProcessSettings.RangeCheckSetting;

        //Compensation
        this->DeviceSettings.CompensationParams.TemperatureCompensationParams.Enable = headpack.CompensationParams.LinearTemperatureDriftCompensationParam.Enable;
        this->DeviceSettings.CompensationParams.TemperatureCompensationParams.K = headpack.CompensationParams.LinearTemperatureDriftCompensationParam.K;

        //Softwareprepocess
        this->DeviceSettings.SoftwarePreprocessSettings.Number = headpack.SoftwarePreprocessList.Number;
        this->DeviceSettings.SoftwarePreprocessSettings.Enable = headpack.SoftwarePreprocessList.Enable;
        if(headpack.SoftwarePreprocessList.Number > 15 || headpack.SoftwarePreprocessList.Number < 0)
            this->DeviceSettings.SoftwarePreprocessSettings.Number = 0;
        for(int i = 0; i < this->DeviceSettings.SoftwarePreprocessSettings.Number; i++)
        {
            this->DeviceSettings.SoftwarePreprocessSettings.Item[i].Type = static_cast<MPSizectorS_SoftwarePreprocessType>(headpack.SoftwarePreprocessList.Preprocess[i].Type);
            this->DeviceSettings.SoftwarePreprocessSettings.Item[i].ModeType = static_cast<MPSizectorS_SoftwarePreprocessModeType>((headpack.SoftwarePreprocessList.Preprocess[i].VersionAndMode) & 0x0F);
            this->DeviceSettings.SoftwarePreprocessSettings.Item[i].Version = static_cast<MPSizectorS_SoftwarePreprocessModeType>(((headpack.SoftwarePreprocessList.Preprocess[i].VersionAndMode) & 0xF0 ) >> 4);
            memset(this->DeviceSettings.SoftwarePreprocessSettings.Item[i].Parameters, 0, sizeof(char) * 64);
            char* paramPtr = this->DeviceSettings.SoftwarePreprocessSettings.Item[i].Parameters;
            if(this->DeviceSettings.SoftwarePreprocessSettings.Item[i].ModeType == MPSizectorS_SoftwarePreprocessModeType_Custom)
            {
                unsigned char* addressPtr = (unsigned char*)&headpack.SoftwarePreprocessList.Parameters[headpack.SoftwarePreprocessList.Preprocess[i].Address - 160];

                if (headpack.SoftwarePreprocessList.Preprocess[i].Type == MPSizectorS_SoftwareProcessType_RemoveBurrs) {
                    processAddress(addressPtr, paramPtr, 6);
                }else if (headpack.SoftwarePreprocessList.Preprocess[i].Type == MPSizectorS_SoftwareProcessType_Mend) {
                    if(addressPtr[2] == 1)
                        processAddress(addressPtr, paramPtr, 3, 1);//根据修补方法跳过第二个参数
                    else
                        processAddress(addressPtr, paramPtr, 3);
                }else if (headpack.SoftwarePreprocessList.Preprocess[i].Type == MPSizectorS_SoftwareProcessType_Filtrate) {
                    processAddress(addressPtr, paramPtr, 3);
                }else if(headpack.SoftwarePreprocessList.Preprocess[i].Type == MPSizectorS_SoftwareProcessType_MedianFilter){
                    processAddress(addressPtr, paramPtr, 1);
                }
            }
            else
            {
                int preSetOffset = this->DeviceSettings.SoftwarePreprocessSettings.Item[i].ModeType - 1;
                switch(this->DeviceSettings.SoftwarePreprocessSettings.Item[i].Type)
                {
                    case MPSizectorS_SoftwarePreprocessType::MPSizectorS_SoftwareProcessType_RemoveBurrs:
                    processAddress((unsigned char*)(&headpack.SoftwarePreprocessPresetParamList.PresetParam[preSetOffset].RemoveBurrsPreset), paramPtr, 6);
                        break;
                    case MPSizectorS_SoftwarePreprocessType::MPSizectorS_SoftwareProcessType_Mend:
                        if(((unsigned char*)(&headpack.SoftwarePreprocessPresetParamList.PresetParam[preSetOffset].MendPreset))[2] == 1)
                            processAddress((unsigned char*)(&headpack.SoftwarePreprocessPresetParamList.PresetParam[preSetOffset].MendPreset), paramPtr, 3, 1);//根据修补方法跳过第二个参数
                        else
                            processAddress((unsigned char*)(&headpack.SoftwarePreprocessPresetParamList.PresetParam[preSetOffset].MendPreset), paramPtr, 3);
                        break;
                    case MPSizectorS_SoftwarePreprocessType::MPSizectorS_SoftwareProcessType_Filtrate:
                        processAddress((unsigned char*)(&headpack.SoftwarePreprocessPresetParamList.PresetParam[preSetOffset].FiltratePreset), paramPtr, 3);//跳过最后一个参数
                        break;
                    case MPSizectorS_SoftwarePreprocessType::MPSizectorS_SoftwareProcessType_MedianFilter:
                        processAddress((unsigned char*)(&headpack.SoftwarePreprocessPresetParamList.PresetParam[preSetOffset].MedianFilterPreset), paramPtr, 1);
                        break;
                    default:
                        break;
                }
            }
        }

        //DynamicParameter
        this->DynamicParameter.HDRExposureNum = headpack.AutoHDRResult.ExposureNum;
        this->DynamicParameter.AutoHDR_ExposureIntensity3D_1st = round(headpack.AutoHDRResult.AutoHDR_ExposureIntensity3D_1st * 10) / 10.f;
        this->DynamicParameter.AutoHDR_ExposureIntensity3D_2nd = round(headpack.AutoHDRResult.AutoHDR_ExposureIntensity3D_2nd * 10) / 10.f;
        this->DynamicParameter.AutoHDR_ExposureIntensity3D_3rd = round(headpack.AutoHDRResult.AutoHDR_ExposureIntensity3D_3rd * 10) / 10.f;
        this->DynamicParameter.Score = headpack.AutoHDRResult.Score;

        //DeviceState
        this->DeviceState.TempCore.State = (MPSizectorS_TemperatureFeedBackStateType_Preview)headpack.DebugInfo.TempCore.State;
        this->DeviceState.TempCore.TempValueC = headpack.DebugInfo.TempCore.TempValueC;
        this->DeviceState.TempCore.SensorValid = headpack.DebugInfo.TempCore.SensorValid;

        this->DeviceState.Temp0.State = (MPSizectorS_TemperatureFeedBackStateType_Preview)headpack.DebugInfo.Temp0.State;
        this->DeviceState.Temp0.TempValueC = headpack.DebugInfo.Temp0.TempValueC;
        this->DeviceState.Temp0.SensorValid = headpack.DebugInfo.Temp0.SensorValid;
        this->DeviceState.InterfaceType = headpack.DeviceInfo.InterfaceType;
        this->DeviceState.ConnectionTimeMS = headpack.DebugInfo.ConnectionTimeMS;
        this->DeviceState.SnapCnt = headpack.DebugInfo.SnapCnt;
        this->DeviceState.TotalTransferRetryNum = headpack.DebugInfo.TotalTransferRetryNum;
        this->DeviceState.CurrentTransferRetryNum = headpack.DebugInfo.CurrentTransferRetryNum;
        this->DeviceState.TotalCaptureRetryNum = headpack.DebugInfo.TotalCaptureRetryNum;

        //DeviceInfo
        this->DeviceInfo.SDKVersion = MPSIZECTORS_API_VER;
        this->DeviceInfo.FWVersion = headpack.DeviceInfo.FWVersion;
        this->DeviceInfo.SensorWidth = headpack.DeviceInfo.SensorWidth;
        this->DeviceInfo.SensorHeight = headpack.DeviceInfo.SensorHeight;
        this->DeviceInfo.BinningPossibility = headpack.DeviceInfo.BinningPossibility;
        this->DeviceInfo.XMax = headpack.DeviceInfo.XMax;
        this->DeviceInfo.YMax = headpack.DeviceInfo.YMax;
        this->DeviceInfo.ZMax = headpack.DeviceInfo.ZMax;
        this->DeviceInfo.PointScaleSetting = headpack.PostProcessSettings.PointScaleSetting;
        int headCount = headpack.DeviceInfo.MultiHeadConfig == MPSizectorS_MultiHeadConfigType::MPSizectorS_HeadConfigType_SingleHead ? 1 :
                            headpack.DeviceInfo.MultiHeadConfig == MPSizectorS_MultiHeadConfigType::MPSizectorS_HeadConfigType_TwoHead ? 2 : 4;
        this->DeviceInfo.CalibParam.ProjectorCount = headCount;
        memset(this->DeviceInfo.CalibParam.ProjectorParam, 0, sizeof(this->DeviceInfo.CalibParam.ProjectorParam));
        for(int headIndex = 0; headIndex < headCount; ++headIndex)
        {
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PF1 = headpack.CalibParam.PF1[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PF2 = headpack.CalibParam.PF2[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PC1 = headpack.CalibParam.PC1[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PC2 = headpack.CalibParam.PC2[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PSx = headpack.CalibParam.PSx[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PSy = headpack.CalibParam.PSy[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PKappa = headpack.CalibParam.PKappa[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PR00 = headpack.CalibParam.PR00[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PR01 = headpack.CalibParam.PR01[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PR02 = headpack.CalibParam.PR02[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PR10 = headpack.CalibParam.PR10[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PR11 = headpack.CalibParam.PR11[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PR12 = headpack.CalibParam.PR12[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PR20 = headpack.CalibParam.PR20[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PR21 = headpack.CalibParam.PR21[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PR22 = headpack.CalibParam.PR22[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PT0 = headpack.CalibParam.PT0[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PT1 = headpack.CalibParam.PT1[headIndex];
            this->DeviceInfo.CalibParam.ProjectorParam[headIndex].PT2 = headpack.CalibParam.PT2[headIndex];
        }
        memcpy(&this->DeviceInfo.CalibParam.CalibDate, &headpack.CalibParam.CalibDate, ((unsigned char*)(&this->DeviceInfo.CalibParam.ProjectorCount) - (unsigned char*)(&this->DeviceInfo.CalibParam.CalibDate)));
        this->DeviceInfo.ROISetting.ROIX0Ratio = headpack.BasicSettings.ROIX0Ratio;
        this->DeviceInfo.ROISetting.ROIY0Ratio = headpack.BasicSettings.ROIY0Ratio;
        this->DeviceInfo.ROISetting.ROIWidthRatio = headpack.BasicSettings.ROIWidthRatio;
        this->DeviceInfo.ROISetting.ROIHeightRatio = headpack.BasicSettings.ROIHeightRatio;
        this->DeviceInfo.ROISetting.ExpROINum = headpack.ExpertSettings.ExpROINum;
        for(int i = 0; i < 4; i++)
        {
            this->DeviceInfo.ROISetting.ExpROI[i].ExpROIXCenter = headpack.ExpertSettings.ExpROI[i].ExpROIXCenter;
            this->DeviceInfo.ROISetting.ExpROI[i].ExpROIYCenter = headpack.ExpertSettings.ExpROI[i].ExpROIYCenter;
            this->DeviceInfo.ROISetting.ExpROI[i].ExpROIWidth = headpack.ExpertSettings.ExpROI[i].ExpROIWidth;
            this->DeviceInfo.ROISetting.ExpROI[i].ExpROIHeight = headpack.ExpertSettings.ExpROI[i].ExpROIHeight;
            this->DeviceInfo.ROISetting.ExpROI[i].ShapeType = (MPSizectorS_ExpROIShapeType_Preview)headpack.ExpertSettings.ExpROI[i].ShapeType;
            this->DeviceInfo.ROISetting.ExpROI[i].IsBase = headpack.ExpertSettings.ExpROI[i].IsBase;
            this->DeviceInfo.ROISetting.ExpROI[i].Polarity = (MPSizectorS_ExpROIPolarityType_Preview)headpack.ExpertSettings.ExpROI[i].Polarity;
        }
        this->DeviceInfo.ExternalExposureSetting.ExternalExposureEnable = headpack.ExternalExposureSettings.ExternalExposureEnable;
        this->DeviceInfo.ExternalExposureSetting.ExternalExposureGain = headpack.ExternalExposureSettings.ExternalExposureGain;
        this->DeviceInfo.ExternalExposureSetting.ExternalExposureTimeWhite_us = headpack.ExternalExposureSettings.ExternalExposureTimeWhite_us;
        this->DeviceInfo.ExternalExposureSetting.ExternalExposureTimeRed_us = headpack.ExternalExposureSettings.ExternalExposureTimeRed_us;
        this->DeviceInfo.ExternalExposureSetting.ExternalExposureTimeGreen_us = headpack.ExternalExposureSettings.ExternalExposureTimeGreen_us;
        this->DeviceInfo.ExternalExposureSetting.ExternalExposureTimeBlue_us = headpack.ExternalExposureSettings.ExternalExposureTimeBlue_us;
        this->DeviceInfo.MultiHeadSettings.ProjectionMode = headpack.MultiHeadSettings.ProjectionMode;
        this->DeviceInfo.MultiHeadSettings.MergeParam0 = headpack.MultiHeadSettings.MergeParam0;
        this->DeviceInfo.MultiHeadSettings.MergeParam1 = headpack.MultiHeadSettings.MergeParam1;
        this->DeviceInfo.MultiHeadSettings.MergeParam2 = headpack.MultiHeadSettings.MergeParam2;
        this->DeviceInfo.MultiHeadSettings.MergeThreshold = headpack.MultiHeadSettings.MergeThreshold;
        this->DeviceInfo.MultiHeadSettings.MultiHeadExpoVarMode = headpack.ExposureSettings.MultiHeadExpoVarMode;
        this->DeviceInfo.MultiHeadSettings.MultiHeadExpoVarRatio = headpack.ExposureSettings.MultiHeadExpoVarRatio;
        this->DeviceInfo.SuppressExpoEnable.SuppressExpo1Enable = headpack.ExpertSettings.SuppressExpoEnable.SuppressExpo1Enable;
        this->DeviceInfo.SuppressExpoEnable.SuppressExpo2Enable = headpack.ExpertSettings.SuppressExpoEnable.SuppressExpo2Enable;
        this->DeviceInfo.SuppressExpoEnable.SuppressExpo3Enable = headpack.ExpertSettings.SuppressExpoEnable.SuppressExpo3Enable;
        this->DeviceInfo.EpipolarRectificationParam.Enable = headpack.EpipolarRectificationParam.Enable;
        this->DeviceInfo.EpipolarRectificationParam.Valid = headpack.EpipolarRectificationParam.Valid;
        this->DeviceInfo.EpipolarRectificationParam.CR00 = headpack.EpipolarRectificationParam.CR00;
        this->DeviceInfo.EpipolarRectificationParam.CR01 = headpack.EpipolarRectificationParam.CR01;
        this->DeviceInfo.EpipolarRectificationParam.CR02 = headpack.EpipolarRectificationParam.CR02;
        this->DeviceInfo.EpipolarRectificationParam.CR10 = headpack.EpipolarRectificationParam.CR10;
        this->DeviceInfo.EpipolarRectificationParam.CR11 = headpack.EpipolarRectificationParam.CR11;
        this->DeviceInfo.EpipolarRectificationParam.CR12 = headpack.EpipolarRectificationParam.CR12;
        this->DeviceInfo.EpipolarRectificationParam.CR20 = headpack.EpipolarRectificationParam.CR20;
        this->DeviceInfo.EpipolarRectificationParam.CR21 = headpack.EpipolarRectificationParam.CR21;
        this->DeviceInfo.EpipolarRectificationParam.CR22 = headpack.EpipolarRectificationParam.CR22;
        this->DeviceInfo.EpipolarRectificationParam.CF1 = headpack.EpipolarRectificationParam.CF1;
        this->DeviceInfo.EpipolarRectificationParam.CF2 = headpack.EpipolarRectificationParam.CF2;
        this->DeviceInfo.EpipolarRectificationParam.CC1 = headpack.EpipolarRectificationParam.CC1;
        this->DeviceInfo.EpipolarRectificationParam.CC2 = headpack.EpipolarRectificationParam.CC2;

        this->SettingVersion = headpack.SettingsVersion;
    }

    //参数读取内存首地址；参数字符列表首地址，参数byte数
    void processAddress(unsigned char* addressPtr, char* paramPtr, int numBytes, int skipByteIndex = -1) {
        if (numBytes <= 0 || paramPtr == nullptr) {
               return;
           }
        int paramOffset = 0;
        for (int j = 0; j < numBytes; j++) {
            if(j == skipByteIndex)
                continue;
            int value = addressPtr[j];
            if (value >= 100) {
                paramPtr[paramOffset * 4] = (char)((value / 100) + '0');
                paramPtr[paramOffset * 4 + 1] = (char)(((value / 10) % 10) + '0');
                paramPtr[paramOffset * 4 + 2] = (char)((value % 10) + '0');
            } else if (value >= 10) {
                paramPtr[paramOffset * 4] = ' ';
                paramPtr[paramOffset * 4 + 1] = (char)((value / 10) + '0');
                paramPtr[paramOffset * 4 + 2] = (char)((value % 10) + '0');
            } else {
                paramPtr[paramOffset * 4] = ' ';
                paramPtr[paramOffset * 4 + 1] = ' ';
                paramPtr[paramOffset * 4 + 2] = (char)(value + '0');
            }

            if (j < numBytes - 1) {
                paramPtr[paramOffset * 4 + 3] = ',';
            }
            paramOffset++;
        }

        paramPtr[numBytes * 4] = '\0';
    }
};
}
}

#endif //__MPSIZECTORS_PREVIEW_H__
