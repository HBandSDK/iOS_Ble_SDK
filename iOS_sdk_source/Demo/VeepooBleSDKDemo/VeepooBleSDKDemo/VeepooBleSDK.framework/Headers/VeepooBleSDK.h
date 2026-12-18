//
//  VeepooBleSDK.h
//  VeepooBleSDK
//
//  Created by 张冲 on 17/2/7.
//  Copyright © 2017年 zc.All rights reserved.

//  Developer qq: 2810503497, if there is a problem during the debugging process, you can contact qq, please add notes when using qq to use iOS Bluetooth SDK and company name

//  The reason why the -Objc is not supported in the SDK has been modified. The main reason is that the code writes repeatedly when the load is repeated.(已经修改SDK中不支持-Objc的原因，主要原因是代码写重复了加载的时候报重复错误)
// 在xcode11上因为代码@available的库编译 在11以下的xcode上跑不起来


#import <UIKit/UIKit.h>
#import "VPBleCentralManage.h"
#import "VPPeripheralManage.h"
#import "VPPeripheralAddManage.h"
#import "VPDataBaseOperation.h"
#import "VPPublicDefine.h"
#import "VPDFUOperation.h"
#import "VPPeripheralModel.h"
#import "VPSNCodeError.h"
#import "VPDeviceAlarmModel.h"
#import "VPDeviceLongSeatModel.h"
#import "VPDeviceHeartAlarmModel.h"
#import "VPDeviceRaiseHandModel.h"
#import "VPDeviceBrightModel.h"
#import "VPDeviceFemaleModel.h"
#import "VPDeviceCountDownModel.h"
#import "VPHRVPublicTool.h"
#import "VPHRVLorentAnalysisModel.h"
#import "VPOxygenAnalysisModel.h"
#import "VPLowPowerModel.h"
#import "VPDialModel.h"
#import "VPPhotoDialModel.h"
#import "VPPhotoDialConfigModel.h"
#import "VPPhotoDialView.h"
#import "VPDeviceMarketDialModel.h"
#import "VPServerMarketDialModel.h"
#import "VPMarketDialManager.h"
#import "VPOxygenDisconnectTestModel.h"
#import "VPPttValueModel.h"
#import "VPECGTestResutHandle.h"
#import "VPMultiBloodGlucoseModel.h"
#import "VPBodyCompositionValueModel.h"
#import "VPBloodAnalysisResultModel.h"
#import "VPDailyBloodAnalysisModel.h"
#import "VPECGMultiLeadModel.h"
#import "VPAutoMonitTestModel.h"
#import "VPManualTestDataModel.h"
#import "VPManualBloodPressureModel.h"
#import "VPManualBodyTempModel.h"
#import "VPManualBloodCompModel.h"
#import "VPManualHeartRateModel.h"
#import "VPManualBloodOxygenModel.h"
#import "VPManualBloodSugarModel.h"
#import "VPManualHealthGlanceModel.h"
#import "VPManualGSRModel.h"
#import "VPManualHRVModel.h"
#import "VPManualMetModel.h"
#import "VPManualStressModel.h"
#import "VPManualFatigueLevelModel.h"
#import "VPManualEmotionModel.h"
#import "VPManualHGBodyComModel.h"
#import "VPSyncPersonalInfo.h"

//Delegate
#import "VPECGMultiLeadBLEDelegate.h"

//测试UI使用
#import "VPHRVLorentView.h"
#import "VPOxygenCurveView.h"
#import "VPDashView.h"
#import "VPDashHRVView.h"
#import "VPDashOxygenView.h"
#import "VPHRVCurveView.h"
#import "VPOxygenDetailController.h"

#import "VPAnalysisViewFactory.h"
#import "VPOxygenAnalysisSectionResultView.h"
#import "VPOxygenAnalysisSectionOneView.h"
#import "VPOxygenAnalysisSectionTwoView.h"
#import "VPOxygenAnalysisSectionThreeView.h"
#import "VPOxygenAnalysisSectionFourView.h"

#import "VPWeatherConfigModel.h"
#import "VPWeatherServerModel.h"
#import "VPWeatherHandle.h"
#import "VPWeatherServerHourlyModel.h"
#import "VPWeatherServerForecastModel.h"

#import "WLWeatherModel.h"
#import "WLWeatherManager.h"

#import "VPRRIntervalDataModel.h"
#import "VPRRIntervalDataHRVHandle.h"

#import "VPImageTransmissionModel.h"
#import "VPFileHandleManager.h"
#import "VPOpusHandle.h"

#import "VPJE136PTCMModel.h"
#import "VPQH15HealthDataModel.h"
#import "VPLogManager.h"

//------ V3 设备数据读取（since 2.2.121.15）------
#import "VPPeripheralV3Manage.h"
#import "VPAccurateSleepModel.h"
#import "VPDailyDataModel.h"
#import "VPDailyFiveModel.h"
#import "VPDailySportModel.h"
#import "VPDailyTempModel.h"
#import "VPBodyComModel.h"
#import "VPDeviceECGModel.h"
#import "VPDevicePTTModel.h"

//! Project version number for VeepooBleSDK.
FOUNDATION_EXPORT double VeepooBleSDKVersionNumber;

//! Project version string for VeepooBleSDK.
FOUNDATION_EXPORT const unsigned char VeepooBleSDKVersionString[];

// In this header, you should import all the public headers of your framework using statements like #import <VeepooBleSDK/PublicHeader.h>



