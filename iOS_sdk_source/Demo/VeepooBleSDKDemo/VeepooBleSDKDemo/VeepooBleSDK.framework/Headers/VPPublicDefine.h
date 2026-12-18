//
//  VPPublicDefine.h
//  VPBleSdk
//
//  Created by 张冲 on 17/1/12.
//  Copyright © 2017年 zc.All rights reserved.
//

#import <Foundation/Foundation.h>
#import "VPPeripheralModel.h"
#ifndef __OPTIMIZE__
# define NSLog(...) NSLog(__VA_ARGS__)
#else
# define NSLog(...)
#endif

//SDK版本号
FOUNDATION_EXPORT NSString * const VeepooBleSDKVersion;

//System Bluetooth status change
//系统蓝牙状态改变
typedef NS_ENUM (NSInteger, VPCentralManagerState) {
    VPCentralManagerStateUnknown = 0,
    VPCentralManagerStateResetting,
    VPCentralManagerStateUnsupported,
    VPCentralManagerStateUnauthorized,
    VPCentralManagerStatePoweredOff,    //系统蓝牙关闭
    VPCentralManagerStatePoweredOn,     //系统蓝牙开启
};

//Bluetooth connection status change
//蓝牙连接状态改变
typedef NS_ENUM (NSInteger, VPDeviceConnectState) {
    VPDeviceConnectStateDisConnect = 0,         //断开连接
    VPDeviceConnectStateConnecting,             //蓝牙连接中
    VPDeviceConnectStateConnect,                //已经连接
    VPDeviceConnectStateVerifyPasswordSuccess,  //验证密码成功
    VPDeviceConnectStateVerifyPasswordFailure,  //验证密码失败
    VPDeviceDiscoverNewUpdateFirm,              //Discover new firmware that can be upgraded 发现可以升级的新固件
    VPDeviceConnectStateTimeout,                //连接超时，如果是自扫描连接，可能是SDK内部没有扫到相同的设备
    VPDeviceConfirmStateTimeout,                //用户没有在设备上确认是否连接超时
};

typedef NS_ENUM(NSInteger, DeviceConnectState) {
    BlePoweredOff = 0,                  //蓝牙没有打开
    BleConnecting = 1,                  //蓝牙连接中
    BleConnectSuccess = 2,              //蓝牙连接成功
    BleConnectFailed = 3,               //蓝牙连接失败
    BleVerifyPasswordSuccess = 4,       //验证密码成功
    BleVerifyPasswordFailure = 5,       //验证密码失败
    BleConnectTimeout = 6,              //连接超时，如果是自扫描连接，可能是SDK内部没有扫到相同的设备
    BleConfirmTimeout = 7,              //用户没有在设备上确认是否连接超时
};

typedef NS_ENUM(NSInteger, PasswordSynchronTpye) {
    PasswordValidationFailed = 0,       //密码验证失败
    PasswordValidationSuccess = 1,      //密码验证成功
    PasswordResetFailed = 2,            //重置密码失败
    PasswordResetSuccess = 3,           //重置密码成功
    PasswordReadFailed = 4,             //密码读取失败
    PasswordReadSuccess = 5,            //密码读取成功
    PasswordValidationAllSuccess = 6,   //密码验证成功和时间同步都成功，一般会返回这个
};

typedef NS_ENUM(NSInteger, SynchronousPasswordType) {
    VerifyPasswordType = 0,     //发送密码
    SettingPasswordType = 1,    //设置密码
};

typedef NS_ENUM(NSInteger, DeviceDFUState) {
    DeviceDFUFileNotExist = 0,  //升级文件不存在
    DeviceDFUStart,             //开始升级
    DeviceDFUUpdating,          //升级中
    DeviceDFUSuccess,           //升级成功
    DeviceDFUFailure,           //升级失败
    DeviceDFUPrepared,          //K系列设备的数据校验完成
    DeviceDFUReboot             //K系列设备重启
};

typedef NS_ENUM(NSInteger, VPDeviceBTState) {
    VPDeviceBTStateDisConnect = 0, //未连接
    VPDeviceBTStateConnected,      //已连接
    VPDeviceBTStateAdvertising,    //广播中
};

//接收扫描到的设备
typedef void(^ReceiveScanningDevice)(VPPeripheralModel *peripheralModel);
//接收扫描到的设备
typedef void(^DeviceConnectBlock)(DeviceConnectState connectState);

typedef void(^SynchronizationResultBlock)(PasswordSynchronTpye result);

typedef void(^VPReadRSSIBlock)(NSInteger rssiValue);

typedef NS_ENUM(NSInteger, VPReadDeviceBaseDataState) {//读取设备基本数据的状态变化
    VPReadDeviceBaseDataStart = 0,      //开始读取数据
    VPReadDeviceBaseDataReading = 1,    //读取中
    VPReadDeviceBaseDataComplete,       //读取全部完成
    VPReadDeviceBaseDataInvalid,        //SDK不提供使用
};

typedef NS_ENUM(NSUInteger, VPDeviceDataSyncState) {
    VPDeviceDataSyncStateIdle,    // 空闲
    VPDeviceDataSyncStateReading, // 读取中
    VPDeviceDataSyncStateSuccess, // 成功
    VPDeviceDataSyncStateFailure, // 失败
    VPDeviceDataSyncStateTimeout, // 超时
};

#pragma mark - 基本功能设置的状态
typedef NS_ENUM(NSInteger, VPSettingMessageSwitchType) {//关于来电提醒的类型选择
    VPSettingUnkonw = 1,                //未知类型
    VPSettingCall = 2,                  //来电设置
    VPSettingSMS,                       //短信设置
    VPSettingWechat,
    VPSettingQQ,
    VPSettingSina,
    VPSettingFaceBook,
    VPSettingTwitter,                   //X(原Twitter)
    VPSettingFlickr,
    VPSettingLinkedln,
    VPSettingwhatsapp,
    VPSettingLine,
    VPSettingInstagram,
    VPSettingSnapchat,
    VPSettingSkype,
    VPSettingGMail,
    VPSettingDingTalk,
    VPSettingWeChatWork,
    VPSettingOtherPlatform = 19,
    // 第二包
    VPSettingOtherTikTok = 20,
    VPSettingOtherTelegram = 21,
    VPSettingOtherConnected2 = 22,
    VPSettingKakaoTalk = 23,
    VPSettingJingYou = 24, // 警右 APP
    VPSettingMessenger = 25,
    VPSettingAll = 100,//设置所有, 读取的使用不能使用这个
};

typedef NS_ENUM(NSInteger, VPSettingBaseFunctionSwitchType) {//关于来电提醒的类型选择
    VPSettingRaiseHand = 0,                     //设置抬手亮屏幕
    VPSettingDeviceLose = 1,                    //设备防丢失
    VPSettingWearDetection = 2,                 //佩戴检测
    VPSettingMetric = 3,                        //设置公英制
    VPSettingTimeFormat,                        //设置时间制式
    VPSettingAutomaticHRTest,                   //设置自动心率检测
    VPSettingAutomaticBPTest,                   //设置自动血压检测
    VPSettingExercise,                          //设置运动量过量提醒，主要用在耳机项目上
    VPSettingVoiceAnnouncements,                //心率、血压、血氧等语音播报，主要用在耳机项目上
    VPSettingSearchPhoneInterFace,              //设置搜索手机界面是否在手环上显示
    VPSettingStopwatchInterFace,                //设置秒表界面是否在手环上显示
    VPSettingOxygenLowerRemind,                 //设置血氧过低后警告
    VPSettingLedGrade,                          //设置Led灯的等级，关闭是黑人档位，开启是正常肤色档位
    VPSettingAutomaticHRVTest,                  //设置HRV自动检测开关是否开启
    VPSettingAutoAnswer,                        //设置来电自动接听开关，耳机有效
    VPSettingDisconnectRemind,                  //设置断链提醒
    VPSettingSOSRemind,                         //SOS，类似查找手机功能
    VPSettingAutomaticPPGTest,                  //脉率自动检测开关,主要是ECG手环使用
    VPSettingAccurateSleep,                     //精准睡眠开关, 暂时无效, 目前使用VPSettingAutomaticPPGTest这个控制, 关闭的同时精准睡眠也会被关闭
    VPSettingMusicControl = 19,                 //音乐控制
    
    //下边是第二包
    VPSettingLongpressUnlock = 22,              //长按解锁
    VPSettingMessageScreenLight = 23,           //消息亮屏
    VPSettingAutomaticTemperatureTest = 24,     //体温自动检测开关
    VPSettingTemperatureUnit = 25,              //体温单位设置 1表示摄氏度 2表示华氏度
    VPSettingECGNormallyOpen = 26,              //ECG 常开功能
    VPSettingAutomaticBloodGlucoseTest = 27,    //血糖自动检测开关
    VPSettingMet = 28,                          //梅脱自动检测开关(梅脱跟随运动量，该标志位暂无作用)
    VPSettingStress = 29,                       //压力自动检测开关
    VPSettingBloodGlucoseUnit = 30,             //血糖单位设置 1表示mmol/L 2表示mg/dl
    VPSettingAutomaticBloodCompTest = 31,       //血液成分自动检测开关
    VPSettingUricAcidUnit = 32,                 //尿酸单位设置 1表示μmol/L 2表示mg/dl
    VPSettingLipidUnit = 33,                    //血脂单位设置 1表示mmol/L 2表示mg/dl
    VPSettingFallDetection = 34,                //跌倒检测
    VPSettingPowerAbnormalHeartRateTrend = 35,  //异常心率趋势
    VPSettingPowerGSRUnit = 36,          //皮电单位设置 1表示μg/dL 2表示nmol/l
    VPSettingPowerVoiceBroadcast = 37,          //开关机语音设置
    VPSettingPowerManualMeasurementDetectionPromptSound = 38,  //手动测量检测提示音
    //其他指令
    VPSettingAutomaticOxygenTest = 1000,//血氧夜间自动检测
};

typedef NS_ENUM(NSInteger, VPSettingFunctionState) {//设置获取读取某个功能
    VPReadFunctionState = 0,        //读取某个功能的开关和有无
    VPSettingFunctionOpen = 1,      //打开某个功能
    VPSettingFunctionClose = 2,     //关闭某个功能
    VPSettingFunctionCancel = 3,    //现在仅动态血压校准有效
    VPSettingFunction = 4,          //设置某个功能
};

typedef NS_ENUM(NSInteger, VPSettingFunctionCompleteState) {//设置某个功能完成之后的状态
    VPFunctionCompleteUnknown = 0,      //设备没有此功能
    VPFunctionCompleteOpen = 1,         //此功能已经打开
    VPFunctionCompleteClose = 2,        //此功能已经关闭
    VPFunctionCompleteFailure = 3,      //设置或者读取失败
    VPFunctionCompleteComplete = 4,     //设置完成，针对Data设置的回复
};


typedef NS_ENUM(NSInteger,VPCameraType) {
    VPCameraTypeExit = 0,       //退出拍照
    VPCameraTypeEnter = 1,      //进入拍照
    VPCameraTypePhoto = 2       //开始拍照
};

//可设置某个功能在设备上显示或隐藏
typedef NS_ENUM(NSInteger,VPOperationFuctionType) {
    VPOperationFuctionTypeBlood = 0,//血压
};

typedef NS_ENUM(NSInteger, VPOperationType) {//设置获取读取某个功能
    VPOperationTypeOpen = 1,    //打开某个功能
    VPOperationTypeClose = 2,   //关闭某个功能
    VPOperationTypeRead = 3,    //读取某个功能的开关和有无
};

#pragma mark - 心率、血压、血氧、疲劳度的测试

typedef NS_ENUM(NSInteger,VPTestHeartState) {//测试心率过程中的状态变化
    VPTestHeartStateStart = 0,       //开始检测心率，还没有测出结果
    VPTestHeartStateTesting = 1,     //正在检测心率，已经测出心率值
    VPTestHeartStateNotWear = 2,     //佩戴检测没有通过，测试已经结束
    VPTestHeartStateDeviceBusy = 3,  //设备正忙不能测试了，测试已经结束
    VPTestHeartStateOver = 4,        //测试正常结束，人为结束
};

/// 测试血氧过程中的状态变化
typedef NS_ENUM(NSInteger,VPTestOxygenState) {
    VPTestOxygenStateStart = 0,                //开始检测血氧，还没有测出结果
    VPTestOxygenStateTesting = 1,              //正在检测血氧，已经测出血氧值
    VPTestOxygenStateNotWear = 2,              //佩戴检测没有通过，测试已经结束
    VPTestOxygenStateDeviceBusy = 3,           //设备正忙不能测试了，测试已经结束
    VPTestOxygenStateOver = 4,                 //测试正常结束，人为结束
    VPTestOxygenStateNoFunction = 5,           //设备没有血氧功能
    VPTestOxygenStateCalibration = 6,          //血氧校准中
    VPTestOxygenStateCalibrationComplete = 7,  //血氧校准完成
    VPTestOxygenStateInvalid = 8,              //血氧功能暂时不可用
};

typedef NS_ENUM(NSInteger,VPTestBreathingRateState) {//测试呼吸率过程中的状态变化
    VPTestBreathingRateStateStart = 0,          //开始检测呼吸率，还没有测出结果
    VPTestBreathingRateStateTesting = 1,        //正在检测呼吸率
    VPTestBreathingRateStateNotWear = 2,        //佩戴检测没有通过，测试已经结束
    VPTestBreathingRateStateDeviceBusy = 3,     //设备正忙不能测试了，测试已经结束
    VPTestBreathingRateStateOver = 4,           //测试正常结束，人为结束
    VPTestBreathingRateStateComplete = 5,       //测试完成
    VPTestBreathingRateStateFailure = 6,        //测试无效，即为测试失败
    VPTestBreathingRateStateNoFunction = 7,     //设备没有血氧功能
};

typedef NS_ENUM(NSInteger,VPTestBloodState) {//测试血压过程中的状态变化
    VPTestBloodStateTesting = 0,        //开始检测血压，还没有测出结果
    VPTestBloodStateDeviceBusy = 1,     //设备忙，测试结束
    VPTestBloodStateTestFail = 2,       //测试无效，即为测试失败
    VPTestBloodStateTestInterrupt = 3,  //测试被人为结束
    VPTestBloodStateComplete = 4,       //测试已经完成
    VPTestBloodStateNoFunction = 5,     //设备没有血压功能
};

typedef NS_ENUM(NSInteger,VPTestFatigueState) {//测试心率过程中的状态变化
    VPTestFatigueStateTesting = 0,          //开始检测疲劳度，还没有测出结果
    VPTestFatigueStateDeviceBusy = 1,       //设备忙，测试结束
    VPTestFatigueStateTestFail = 2,         //测试无效，即为测试失败
    VPTestFatigueStateTestInterrupt = 3,    //测试被人为结束
    VPTestFatigueStateComplete = 4,         //测试已经完成
    VPTestFatigueStateNoFunction = 5,       //设备没有疲劳度功能
};

typedef NS_ENUM(NSInteger,VPTestECGState) {//测试ECG过程中的状态变化
    VPTestECGStateStart = 0,            //开始检测ECG，还没有测出结果
    VPTestECGStateTesting = 1,          //正在检测ECG，已经测出心率值
    VPTestECGStateNotLead = 2,          //导联脱落
    VPTestECGStateDeviceBusy = 3,       //设备正忙不能测试了，测试已经结束
    VPTestECGStateOver = 4,             //测试正常结束，人为结束
    VPTestECGStateFailure,              //测试失败
    VPTestECGStateComplete,             //测试已经完成
    VPTestECGStateNoFunction,           //设备没有此功能
    VPTestECGStateFrequency = 8,        //返回了波形频率（内部SDK原插入为1，为保持既有成员值不变按三禁末尾追加）
};

typedef NS_ENUM(NSInteger, VPTestPTTState) {//测试PTT过程中的状态变化（自内部SDK合并新增，2.2.118.0）
    VPTestPTTStateStart = 0,            //开始检测PTT，还没有测出结果
    VPTestPTTStateFrequency = 1,        //返回了波形频率
    VPTestPTTStateTesting = 2,          //正在检测PTT，已经测出心率值
    VPTestPTTStateNotLead = 3,          //导联脱落
    VPTestPTTStateDeviceBusy = 4,       //设备正忙不能测试了，测试已经结束
    VPTestPTTStateOver = 5,             //测试正常结束，人为结束
    VPTestPTTStateComplete = 6,         //测试已经完成，有诊断
    VPTestPTTStateNoFunction = 7,       //设备没有此功能
};

typedef NS_OPTIONS(NSUInteger, VPManualTestDataType) {
    VPManualTestDataNone = 0,
    VPManualTestDataBloodPressure = 1 << 0,
    VPManualTestDataHeartRate = 1 << 1,
    VPManualTestDataBloodSugar  = 1 << 2,
    VPManualTestDataStress  = 1 << 3,
    VPManualTestDataBloodOxygen  = 1 << 4,
    VPManualTestDataTemperature = 1 << 5,
    VPManualTestDataMet = 1 << 6,
    VPManualTestDataHRV = 1 << 7,
    VPManualTestDataBloodComponents = 1 << 8,
    VPManualTestDataHealthGlance = 1 << 9,
    VPManualTestDataEmotion = 1 << 10,
    VPManualTestDataFatigueLevel = 1 << 11,
    VPManualTestDataGSR = 1 << 12,
    VPManualTestDataAll = 0xFFFFFFFF
};

typedef NS_ENUM(NSInteger,VPTestHRVState) {//测试HRV过程中的状态变化
    VPTestHRVStateTesting = 0,       //开始检测HRV中
    VPTestHRVStateAlreadyStarted = 1, //设备已经在测试HRV,正忙
    VPTestHRVStateLowPower = 2,         //低电
    VPTestHRVStateDeviceBusy = 3,  //设备正忙正在测试其他功能
    VPTestHRVStateNotWear = 4,     //佩戴检测没有通过
};

typedef NS_ENUM(NSInteger,VPTestMetState) {//测试梅脱过程中的状态变化
    VPTestMetStateTesting = 0,       //开始检测梅脱中
    VPTestMetStateAlreadyStarted = 1, //设备已经在测试梅脱,正忙
    VPTestMetStateLowPower = 2,         //低电
    VPTestMetStateDeviceBusy = 3,  //设备正忙正在测试其他功能
    VPTestMetStateNotWear = 4,     //佩戴检测没有通过
};

typedef NS_ENUM(NSInteger,VPTestEmotionState) {//测试情绪过程中的状态变化
    VPTestEmotionStateTesting = 0,       //开始检测情绪中
    VPTestEmotionStateAlreadyStarted = 1, //设备已经在测试情绪,正忙
    VPTestEmotionStateLowPower = 2,         //低电
    VPTestEmotionStateDeviceBusy = 3,  //设备正忙正在测试其他功能
    VPTestEmotionStateNotWear = 4,     //佩戴检测没有通过
};

typedef NS_ENUM(NSInteger,VPTestFatigueLevelState) {//测试疲劳度过程中的状态变化
    VPTestFatigueLevelStateTesting = 0,       //开始检测疲劳度中
    VPTestFatigueLevelStateAlreadyStarted = 1, //设备已经在测试疲劳度,正忙
    VPTestFatigueLevelStateLowPower = 2,         //低电
    VPTestFatigueLevelStateDeviceBusy = 3,  //设备正忙正在测试其他功能
    VPTestFatigueLevelStateNotWear = 4,     //佩戴检测没有通过
};

#pragma mark - SDK 1.7后新添加
typedef NS_ENUM(NSInteger,VPDeviceFemaleState) {//女性项目属于哪个生理期
    VPDeviceFemaleStateNone = 0,        //没有设置生理期
    VPDeviceFemaleStateMenstrual,       //月经期
    VPDeviceFemaleStatePregnancy,       //备孕期
    VPDeviceFemaleStateGestation,       //怀孕期
    VPDeviceFemaleStateBaoma,           //辣妈期
};

typedef NS_ENUM(NSInteger,VPDeviceRuningMode) {//运动模式类型
    VPDeviceRuningModeCommon = 0,               //普通的单运动模式
    VPDeviceRuningModeOutdoorRun,               //户外跑步
    VPDeviceRuningModeOutdoorWalk,              //户外步行
    VPDeviceRuningModeIutdoorRun,               //室内跑步
    VPDeviceRuningModeIutdoorWalk,              //室内步行
    VPDeviceRuningModeHiking,                   //徒步
    VPDeviceRuningModeStairStepper,             //踏步机
    VPDeviceRuningModeOutdoorCycle,             //户外骑行
    VPDeviceRuningModeStationaryBike,           //室内骑行
    VPDeviceRuningModeElliptical,               //椭圆机
    VPDeviceRuningModeRowingMachine,            //划船机
    VPDeviceRuningModeMountaineering,           //登山
    VPDeviceRuningModeSwim,                     //游泳
    VPDeviceRuningModeSitUps,                   //仰卧起坐
    VPDeviceRuningModeSki,                      //滑雪
    VPDeviceRuningModeJumpRope,                 //跳绳
    VPDeviceRuningModeYoga,                     //瑜伽
    VPDeviceRuningModePingpong,                 //乒乓球
    VPDeviceRuningModeBasketball,               //篮球
    VPDeviceRuningModeVolleyball,               //排球
    VPDeviceRuningModeFootball,                 //足球
    VPDeviceRuningModeBadminton,                //羽毛球
    VPDeviceRuningModeTennis,                   //网球
    VPDeviceRuningModeClimbStairs,              //爬楼梯
    VPDeviceRuningModeFitness,                  //健身
    VPDeviceRuningModeWeightlifting,            //举重
    VPDeviceRuningModeDiving,                   //潜水
    VPDeviceRuningModeBoxing,                   //拳击
    VPDeviceRuningModeGymBall,                  //健身球
    VPDeviceRuningModeSquatTraining,            //深蹲训练
    VPDeviceRuningModeTriathlon,                //铁人三项
    VPDeviceRuningModeDance,                    //舞蹈
    VPDeviceRuningModeHIIT,                     //HIIT
    VPDeviceRuningModeRockClimbing,             //攀岩
    VPDeviceRuningModeSports,                   //竞技
    VPDeviceRuningModeBalls,                    //球类
    VPDeviceRuningModeFitnessGame,              //健身游戏
    VPDeviceRuningModeFreeTime,                 //自由活动
    VPDeviceRuningModeAerobics,                 //健美操
    VPDeviceRuningModeGymnastics,               //体操
    VPDeviceRuningModeFloorExercise,            //自由体操
    VPDeviceRuningModeHorizontalBar,            //单杠
    VPDeviceRuningModeParallelBars,             //双杠
    VPDeviceRuningModeTrampoline,               //蹦床
    VPDeviceRuningModeTrackAndField,            //田径
    VPDeviceRuningModeMarathon,                 //马拉松
    VPDeviceRuningModePushUps,                  //俯卧撑
    VPDeviceRuningModeDumbbel,                  //哑铃
    VPDeviceRuningModeRugbyFootball,            //橄榄球
    VPDeviceRuningModeHandball,                 //手球
    VPDeviceRuningModeBaseballSoftball,         //棒垒球
    VPDeviceRuningModeBaseball,                 //棒球
    VPDeviceRuningModeHockey,                   //曲棍球
    VPDeviceRuningModeGolf,                     //高尔夫球
    VPDeviceRuningModeBowling,                  //保龄球
    VPDeviceRuningModeBilliards,                //台球
    VPDeviceRuningModeRowing,                   //赛艇
    VPDeviceRuningModeSailboat,                 //帆船
    VPDeviceRuningModeSkate,                    //滑冰
    VPDeviceRuningModeCurling,                  //冰壶
    VPDeviceRuningModePuck,                     //冰球
    VPDeviceRuningModeSled,                     //雪橇
    VPDeviceRuningModeStrongWalk,               //健走
    VPDeviceRuningModeTreadmill,                //跑步机
    VPDeviceRuningModeTrailRunning,             //越野跑
    VPDeviceRuningModeRaceWalking,              //竞走
    VPDeviceRuningModeMountainBiking,           //山地骑行
    VPDeviceRuningModeBmx,                      //小轮车
    VPDeviceRuningModeOrienteering,             //定向越野
    VPDeviceRuningModeFishing,                  //钓鱼
    VPDeviceRuningModeHunt,                     //打猎
    VPDeviceRuningModeSkateboard,               //滑板
    VPDeviceRuningModeRollerSkating,            //轮滑
    VPDeviceRuningModeParkour,                  //跑酷
    VPDeviceRuningModeAtv,                      //沙滩车
    VPDeviceRuningModeMotocross,                //越野摩托
    VPDeviceRuningModeClimbingMachine,          //爬楼机
    VPDeviceRuningModeSpinningBike,             //动感单车
    VPDeviceRuningModeIndoorFitness,            //室内健身
    VPDeviceRuningModeMixedAerobic,             //混合有氧
    VPDeviceRuningModeCrossTraining,            //交叉训练
    VPDeviceRuningModeBodybuildingExercise,     //健身操
    VPDeviceRuningModeGroupGymnastics,          //团体操
    VPDeviceRuningModeKickboxing,               //搏击操
    VPDeviceRuningModeStrengthTraining,         //力量训练
    VPDeviceRuningModeSteppingTraining,         //踏步训练
    VPDeviceRuningModeCoreTraining,             //核心训练
    VPDeviceRuningModeFlexibilityTraining,      //柔韧训练
    VPDeviceRuningModeFreeTraining,             //自由训练
    VPDeviceRuningModePilates,                  //普拉提
    VPDeviceRuningModeBattleRope,               //战绳
    VPDeviceRuningModeStretch,                  //拉伸
    VPDeviceRuningModeSquareDance,              //广场舞
    VPDeviceRuningModeBallroomDancing,          //交际舞
    VPDeviceRuningModeBellyDance,               //肚皮舞
    VPDeviceRuningModeBallet,                   //芭蕾舞
    VPDeviceRuningModeHipHop,                   //街舞
    VPDeviceRuningModeZumba,                    //尊巴
    VPDeviceRuningModeLatinDance,               //拉丁舞
    VPDeviceRuningModeJazz,                     //爵士舞
    VPDeviceRuningModeHipHopDance,              //嘻哈舞
    VPDeviceRuningModePoleDancing,              //钢管舞
    VPDeviceRuningModeBreakDance,               //霹雳舞
    VPDeviceRuningModeNationalDance,            //民族舞
    VPDeviceRuningModeModernDance,              //现代舞
    VPDeviceRuningModeDisco,                    //迪斯科
    VPDeviceRuningModeTapDance,                 //踢踏舞
    VPDeviceRuningModeWrestling,                //摔跤
    VPDeviceRuningModeMartialArts,              //武术
    VPDeviceRuningModeTaiChi,                   //太极
    VPDeviceRuningModeMuayThai,                 //泰拳
    VPDeviceRuningModeJudo,                     //柔道
    VPDeviceRuningModeTaekwondo,                //跆拳道
    VPDeviceRuningModeKarate,                   //空手道
    VPDeviceRuningModeFreeSparring,             //自由搏击
    VPDeviceRuningModeSwordsmanship,            //剑术
    VPDeviceRuningModeJujitsu,                  //柔术
    VPDeviceRuningModeFencing,                  //击剑
    VPDeviceRuningModeBeachSoccer,              //沙滩足球
    VPDeviceRuningModeBeachVolleyball,          //沙滩排球
    VPDeviceRuningModeSoftball,                 //垒球
    VPDeviceRuningModeSquash,                   //壁球
    VPDeviceRuningModeCroquet,                  //门球
    VPDeviceRuningModeCricket,                  //板球
    VPDeviceRuningModePolo,                     //马球
    VPDeviceRuningModeWallball,                 //墙球
    VPDeviceRuningModeTakrawBall,               //藤球
    VPDeviceRuningModeDodgeball,                //躲避球
    VPDeviceRuningModeWaterPolo,                //水球
    VPDeviceRuningModeShuttlecock,              //毽球
    VPDeviceRuningModeIndoorSoccer,             //室内足球
    VPDeviceRuningModeSandbagBall,              //沙包球
    VPDeviceRuningModeBocceBall,                //地掷球
    VPDeviceRuningModeJaileyball,               //回力球
    VPDeviceRuningModeFloorball,                //地板球
    VPDeviceRuningModeOutdoorBoating,           //户外划船
    VPDeviceRuningModeKayak,                    //皮划艇
    VPDeviceRuningModeDragonBoat,               //龙舟
    VPDeviceRuningModePaddleBoard,              //桨板冲浪
    VPDeviceRuningModeIndoorFillingWaves,       //室内充浪
    VPDeviceRuningModeDrifting,                 //漂流
    VPDeviceRuningModeWaterSkiing,              //滑水
    VPDeviceRuningModeSnowboarding,             //双板滑雪
    VPDeviceRuningModeSnowboard,                //单板滑雪
    VPDeviceRuningModeAlpineSkiing,             //高山滑雪
    VPDeviceRuningModeCrossCountrySkiing,       //越野滑雪
    VPDeviceRuningModeOrienteeringSki,          //定向滑雪
    VPDeviceRuningModeBathlon,                  //冬季两项
    VPDeviceRuningModeOutdoorSkating,           //户外滑冰
    VPDeviceRuningModeIndoorSkating,            //室内滑冰
    VPDeviceRuningModeSnowCar,                  //雪车
    VPDeviceRuningModeSnowmobile,               //雪地摩托
    VPDeviceRuningModeSnowshoeing,              //雪鞋健行
    VPDeviceRuningModeHulaHoop,                 //呼啦圈
    VPDeviceRuningModeFrisbee,                  //飞盘
    VPDeviceRuningModeDart,                     //飞镖
    VPDeviceRuningModeFlyAKite,                 //放风筝
    VPDeviceRuningModeTugOfWar,                 //拔河
    VPDeviceRuningModeShuttlecockKicking,       //踢毽子
    VPDeviceRuningModeESports,                  //电子竞技
    VPDeviceRuningModeWanderingMachine,         //漫步机
    VPDeviceRuningModeSwing,                    //秋千
    VPDeviceRuningModeShuffleboard,             //沙狐球
    VPDeviceRuningModeTableSoccer,              //桌上足球
    VPDeviceRuningModeSomatosensoryGame,        //体感游戏
    VPDeviceRuningModeInternationalChess,       //国际象棋
    VPDeviceRuningModeDraughts,                 //国际跳棋
    VPDeviceRuningModeGo,                       //围棋
    VPDeviceRuningModeBridge,                   //桥牌
    VPDeviceRuningModeBoardGame,                //桌游
    VPDeviceRuningModeArchery,                  //射箭
    VPDeviceRuningModeEquestrianSports,         //马术运动
    VPDeviceRuningModeClimbingTheStairs,        //爬楼
    VPDeviceRuningModeDrive,                    //驾车
    VPDeviceRuningModeSeatedPush,               //坐姿推举
    VPDeviceRuningModeSeatedChestPress,         //坐姿胸部推举
    VPDeviceRuningModeBarbell,                  //杠铃
    VPDeviceRuningModeLongDistanceRunning,      //长跑
    VPDeviceRuningModeFullSpeedRun,             //全速跑
    VPDeviceRuningModeVariableSpeedRun,         //变速跑
    VPDeviceRuningModeRaceRiding,               //赛场骑行
    VPDeviceRuningModeMilitaryChess,            //军棋
    VPDeviceRuningModeMahjong,                  //麻将
    VPDeviceRuningModePoker,                    //扑克
    VPDeviceRuningModeGobang,                   //五子棋
    VPDeviceRuningModeChineseChess,             //中国象棋
    VPDeviceRuningModeHighJump,                 //跳高
    VPDeviceRuningModeLongJump,                 //跳远
    VPDeviceRuningModeSpinningTop,              //打陀螺
};


// 手机查找手环状态
typedef NS_ENUM(NSUInteger, VPSearchDeviceFunctionState) {
    VPSearchDeviceFunctionStateUnsupported,   // 功能不支持
    VPSearchDeviceFunctionStateEnter,         // 设备进入了查找状态
    VPSearchDeviceFunctionStateExit,          // 设备推出了查找状态
    VPSearchDeviceFunctionStateTimeout,       // 设备查找超时
};

// 体温手动测试/自动监测开关状态
typedef NS_ENUM(NSUInteger, VPTemperatureTestState) {
    VPTemperatureTestStateUnsupported,
    VPTemperatureTestStateOpen,
    VPTemperatureTestStateClose,
    VPTemperatureTestStateNotWear = 0x09,
};

// 赛米加G15定制需求 界面的传输类型
typedef NS_ENUM(NSUInteger, VPG15DialViewTransformType) {
    VPG15DialViewTransformTypeAppQRCode = 0xA2,         //下载App二维码信息
    VPG15DialViewTransformTypePersonalProfile = 0xA3,   //个人信息
    VPG15DialViewTransformTypePictureTheme1 = 0xA4,     //图片主题1
    VPG15DialViewTransformTypePictureTheme2 = 0xA5,     //图片主题2
};

// 文字闹钟的设置模式
typedef NS_ENUM(NSUInteger, VPDeviceTextAlarmSettingModel) {
    VPDeviceTextAlarmSettingModelDelete = 1,
    VPDeviceTextAlarmSettingModelAddOrChange,
    VPDeviceTextAlarmSettingModelRead
};

// 血糖功能指令测试状态
typedef NS_ENUM(NSUInteger, VPDeviceBloodGlucoseTestState) {
    VPDeviceBloodGlucoseTestStateUnsupported,      // 设备不支持
    VPDeviceBloodGlucoseTestStateOpen,             // 开启测量
    VPDeviceBloodGlucoseTestStateClose,            // 关闭测量
    VPDeviceBloodGlucoseTestStateLowPower,         // 设备低电
    VPDeviceBloodGlucoseTestStateDeviceBusy,       // 设备正忙
    VPDeviceBloodGlucoseTestStateNotWear           // 设备佩戴检测未通过
};

// 健康提醒功能类型
typedef NS_ENUM(NSUInteger, VPDeviceHealthRemindType) {
    VPDeviceHealthRemindTypeAll,             // 所有
    VPDeviceHealthRemindTypeLongSeat,        // 久坐
    VPDeviceHealthRemindTypeDrinkWater,      // 喝水
    VPDeviceHealthRemindTypeLookFarAway,     // 远眺
    VPDeviceHealthRemindTypeSport,           // 运动
    VPDeviceHealthRemindTypeTakeMedicine,    // 吃药
    VPDeviceHealthRemindTypeRead,            // 看书
    VPDeviceHealthRemindTypeTrip,            // 出行
    VPDeviceHealthRemindTypeWashHands,       // 洗手
};

// 设备通讯录操作类型
typedef NS_ENUM(NSUInteger, VPDeviceContactsOpCode) {
    VPDeviceContactsOpCodeRead = 0,    // 读取
    VPDeviceContactsOpCodeAdd,         // 添加
    VPDeviceContactsOpCodeDelete,      // 删除
    VPDeviceContactsOpCodeMove,        // 移动
    VPDeviceContactsOpCodeEdit         // 编辑 操作是否开启SOS
};

// 通讯录操作状态
typedef NS_ENUM(NSUInteger, VPDeviceContactsOpState) {
    VPDeviceContactsOpStateNoFunction = 0,  // 不支持该功能
    VPDeviceContactsOpStateReading,         // 读取中
    VPDeviceContactsOpStateComplete,        // 操作成功
    VPDeviceContactsOpStateFailure          // 操作失败
};

// SOS的操作类型
typedef NS_ENUM(NSUInteger, VPSOSOperationType) {
    VPSOSOperationTypeSetting,     // 设置
    VPSOSOperationTypeRead         // 读取
};

// 设备的充电状态
typedef NS_ENUM(NSUInteger, VPDeviceChargeState) {
    VPDeviceChargeStateNormal = 0,      // 设备在正常使用，没有充电
    VPDeviceChargeStateCharging,        // 充电中
    VPDeviceChargeStateLowPressure,     // 低压状态，已被废弃
    VPDeviceChargeStateFull             // 充满状态，不可靠
};

// 设备身体成分测量状态
typedef NS_ENUM(NSUInteger, VPDeviceBodyCompositionState) {
    VPDeviceBodyCompositionStateNoFunction,    // 设备没有此功能
    VPDeviceBodyCompositionStateDeviceBusy,    // 设备正忙不能开始测试
    VPDeviceBodyCompositionStateOver,          // 测试正常结束，人为结束
    VPDeviceBodyCompositionStateLowPower,      // 设备低电
    VPDeviceBodyCompositionStateFailure,       // 测试失败
    VPDeviceBodyCompositionStateComplete,      // 测试已经完成
};

// 血液成分测量状态
typedef NS_ENUM(NSUInteger, VPDeviceBloodAnalysisState) {
    VPDeviceBloodAnalysisStateNoFunction,    // 设备没有此功能
    VPDeviceBloodAnalysisStateDeviceBusy,    // 设备正忙不能开始测试
    VPDeviceBloodAnalysisStateOver,          // 测试正常结束，人为结束
    VPDeviceBloodAnalysisStateLowPower,      // 设备低电
    VPDeviceBloodAnalysisStateFailure,       // 测试失败
    VPDeviceBloodAnalysisStateNotWear,       // 设备佩戴检测未通过
    VPDeviceBloodAnalysisStateComplete,      // 测试已经完成
};

// 设备压力测量状态
typedef NS_ENUM(NSUInteger, VPDeviceStressTestState) {
    VPDeviceStressTestStateNoFunction,    // 设备没有此功能
    VPDeviceStressTestStateDeviceBusy,    // 设备正忙不能开始测试
    VPDeviceStressTestStateOver,          // 测试正常结束，人为结束
    VPDeviceStressTestStateLowPower,      // 设备低电
    VPDeviceStressTestStateNotWear,       // 设备佩戴检测未通过
    VPDeviceStressTestStateComplete,      // 测试已经完成
};

/// 多导心电导联类型
typedef NS_ENUM(NSUInteger, VPECGMultiLeadType) {
    VPECGMultiLeadTypeI = 0x01,  // I 导联
    VPECGMultiLeadTypeII,        // II 导联
    VPECGMultiLeadTypeIII,       // III 导联
    VPECGMultiLeadTypeaVR,       // aVR 导联
    VPECGMultiLeadTypeaVL,       // aVL 导联
    VPECGMultiLeadTypeaVF,       // aVF 导联
};

/// 设备磁疗功能状态枚举
typedef NS_ENUM(NSUInteger, VPDevicePulseState) {
    VPDevicePulseStateNoFunction,   // 不支持该功能
    VPDevicePulseStateOpen,         // 开启
    VPDevicePulseStateClose,        // 关闭
};

/// 设备磁疗功能状态枚举
typedef NS_ENUM(NSUInteger, VPDevicePulseResponceType) {
    VPDevicePulseResponceTypeNuknown,      // 未知
    VPDevicePulseResponceTypeSuccess,      // 成功
    VPDevicePulseResponceTypeFailure,      // 失败
    VPDevicePulseResponceTypeDeviceBusy,   // 设备正忙，指设备正在测量数据或者运动中
    VPDevicePulseResponceTypeCharging,     // 充电中
    VPDevicePulseResponceTypeNotWear,      // 佩戴检测未通过
    VPDevicePulseResponceTypeLowBattery,   // 设备低电量，不允许开启
};

// 世界时钟协议操作类型
typedef NS_ENUM(NSUInteger, VPWorldClockCommand) {
    VPWorldClockCommandAdd = 0x01,
    VPWorldClockCommandRead = 0x02,
    VPWorldClockCommandAdjustOrder = 0x03,
    VPWorldClockCommandDelete = 0x04,
    VPWorldClockCommandDeviceDeleteReport = 0x05
};


// 测量模式类型
typedef NS_ENUM(NSUInteger, VPJH58MeasurementModeState) {
    VPJH58MeasurementModeStateOff = 0x01,
    VPJH58MeasurementModeStateModeOne = 0x02,
    VPJH58MeasurementModeStateModeTwo = 0x03,
    VPJH58MeasurementModeStateActiveTest = 0x04,
};

typedef NS_ENUM(NSUInteger, VPJH58ActiveMeasurementState) {
    VPJH58ActiveMeasurementStateRealTime = 0x01,      // 开启测量，实时传输
    VPJH58ActiveMeasurementStateResume = 0x02,        // 开启测量，断点传输（重连后补传断联前5分钟数据，再切实时）
    VPJH58ActiveMeasurementStateOff = 0x03,           // 关闭测量
};

typedef NS_ENUM(NSUInteger, VPJH58ActiveMeasurementResultState) {
    VPJH58ActiveMeasurementResultStateSuccess = 0x01,      // 成功
    VPJH58ActiveMeasurementResultStateBusy = 0x02,        // 设备正在手动测量，App显示设备正忙
    VPJH58ActiveMeasurementResultStateLowBattery = 0x03,           // 设备处于低电状态
};

// 常灭屏功能状态
typedef NS_ENUM(NSUInteger, VPZT163AlwaysOffScreenFunc) {
    VPZT163AlwaysOffScreenFuncNoSup = 0x00,
    VPZT163AlwaysOffScreenFuncClose = 0x01,
    VPZT163AlwaysOffScreenFuncOpen = 0x02
};

// 皮电测量状态
typedef NS_ENUM(NSUInteger, VPDeviceGSRState) {
    VPDeviceGSRStateNoFunction,    // 设备没有此功能
    VPDeviceGSRStateDeviceBusy,    // 设备正忙不能开始测试
    VPDeviceGSRStateOver,          // 测试正常结束，人为结束
    VPDeviceGSRStateLowPower,      // 设备低电
    VPDeviceGSRStateFailure,       // 测试失败
    VPDeviceGSRStateNotWear,       // 设备佩戴检测未通过
    VPDeviceGSRStateComplete,      // 测试已经完成
};

// 微体检测量状态(公版)
typedef NS_ENUM(NSUInteger, VPDeviceHealthGlanceState) {
    VPDeviceHealthGlanceStateNoFunction,    // 设备没有此功能
    VPDeviceHealthGlanceStateDeviceBusy,    // 设备正忙不能开始测试
    VPDeviceHealthGlanceStateOver,          // 测试正常结束，人为结束
    VPDeviceHealthGlanceStateLowPower,      // 设备低电
    VPDeviceHealthGlanceStateFailure,       // 测试失败
    VPDeviceHealthGlanceStateNotWear,       // 设备佩戴检测未通过
    VPDeviceHealthGlanceStateComplete,      // 测试已经完成
    VPDeviceHealthGlanceStateNotLead,      // 导联脱落
};

// 微体检支持的功能(公版)
typedef NS_OPTIONS(NSUInteger, VPHealthGlanceType) {
    VPHealthGlanceTypeNone             = 0,        // 不支持
    VPHealthGlanceTypeHeartValue       = 1 << 0,   // 心率
    VPHealthGlanceTypeBloodOxy         = 1 << 1,   // 血氧
    VPHealthGlanceTypePpgBp            = 1 << 2,   // 光电血压
    VPHealthGlanceTypeCuffBp           = 1 << 3,   // 气泵血压
    VPHealthGlanceTypeBloodGlucose     = 1 << 4,   // 血糖
    VPHealthGlanceTypeBodyTemp         = 1 << 5,   // 体温
    VPHealthGlanceTypeStress           = 1 << 6,   // 压力
    VPHealthGlanceTypeEmotion          = 1 << 7,   // 情绪
    VPHealthGlanceTypeFatigue          = 1 << 8,   // 疲劳度
    VPHealthGlanceTypeHRV              = 1 << 9,  // HRV
    VPHealthGlanceTypeGSR              = 1 << 10,  // 皮电
    VPHealthGlanceTypeBloodComp        = 1 << 11,  // 血液成分
    VPHealthGlanceTypeBodyComp         = 1 << 12,  // 身体成分
    VPHealthGlanceTypeECGNormal        = 1 << 13,  // ECG-单诊断
    VPHealthGlanceTypeECGMulDia        = 1 << 14,  // ECG-多诊断
};

// 当前AI事件类型
typedef NS_ENUM(NSUInteger, VPCurrentAIFunctionType){
    VPCurrentAIFunctionTypeEndInteraction,          // 非AI功能进行中
    VPCurrentAIFunctionTypeDeviceAIChatUsing,       // 设备端正在使用AI问答功能
    VPCurrentAIFunctionTypeDeviceAIDialUsing,       // 设备端正在使用AI表盘功能
    VPCurrentAIFunctionTypeAppAIChatUsing,          // App端正在使用AI问答功能
    VPCurrentAIFunctionTypeAppAIDialUsing,          // App端正在使用AI表盘功能
};

// 事件状态，成功、失败、没有网络（如语音识别、问答、文生图）
typedef NS_ENUM(uint8_t, VPAIFunctionTaskStatusType){
    VPAIFunctionTaskStatusTypeSuccess,                        // 成功
    VPAIFunctionTaskStatusTypeFailure,                        // 失败
    VPAIFunctionTaskStatusTypeNetworkError,                   // 网络错误
    VPAIFunctionTaskStatusTypeSensitiveWords,                 // 敏感词
    VPAIFunctionTaskStatusTypeSpeechRecognitionFailure,       // 语言识别失败
};

typedef NS_ENUM(uint8_t, VPAINetworkStatus){
    VPAINetworkStatusNotReachable,              // 不可用
    VPAINetworkStatusReachableViaWiFi,
    VPAINetworkStatusReachableViaWWAN
};

// 运动模式控制操作符
typedef NS_ENUM(NSUInteger, VPDeviceSportControlOpCode) {
    VPDeviceSportControlOpCodeApp = 0,
    VPDeviceSportControlOpCodeStart = 0x01,
    VPDeviceSportControlOpCodePause = 0x02,
    VPDeviceSportControlOpCodeContinue = 0x03,
    VPDeviceSportControlOpCodeStop = 0x04,
};

// JE136P 定制
typedef NS_OPTIONS(uint32_t, JE136PTCMOption) {
    JE136PTCMOptionTimesstamp      = 1 << 0,  // 0x00: 时间戳
    JE136PTCMOptionBloodStasis     = 1 << 1,  // 0x01：血瘀
    JE136PTCMOptionDampHeat        = 1 << 2,  // 0x02：湿热
    JE136PTCMOptionSpecialAllergy  = 1 << 3,  // 0x03：特禀
    JE136PTCMOptionYangDeficiency  = 1 << 4,  // 0x04：阳虚
    JE136PTCMOptionYinDeficiency   = 1 << 5,  // 0x05：阴虚
    JE136PTCMOptionPhlegmDampness  = 1 << 6,  // 0x06：痰湿
    JE136PTCMOptionBalanced        = 1 << 7,  // 0x07：平和
    JE136PTCMOptionQiStagnation    = 1 << 8,  // 0x08：气郁
    JE136PTCMOptionQiDeficiency    = 1 << 9,  // 0x09：气虚
    JE136PTCMOptionLargeIntestine  = 1 << 10, // 0x0A：大肠
    JE136PTCMOptionGallbladder     = 1 << 11, // 0x0B：胆
    JE136PTCMOptionLiver           = 1 << 12, // 0x0C：肝
    JE136PTCMOptionSpleen          = 1 << 13, // 0x0D：脾
    JE136PTCMOptionLung            = 1 << 14, // 0x0E：肺
    JE136PTCMOptionSmallIntestine  = 1 << 15, // 0x0F：小肠
    JE136PTCMOptionSanjiaoBladder  = 1 << 16, // 0x10：三焦膀胱
    JE136PTCMOptionKidney          = 1 << 17, // 0x11：肾
    JE136PTCMOptionStomach         = 1 << 18, // 0x12：胃
    JE136PTCMOptionHeart           = 1 << 19, // 0x13：心脏
};


typedef NS_OPTIONS(uint8_t, VPReminderEventType) {
    VPReminderEventTypeAll = 1,
    VPReminderEventTypeFall,
    VPReminderEventTypeSedentary,
};

typedef NS_ENUM(NSUInteger, VPHealthLightStatusType) {
    VPHealthLightStatusTypeOff = 0,
    VPHealthLightStatusTypeSlowFlash,
    VPHealthLightStatusTypeContinuousFlashing,
    VPHealthLightStatusTypeStayOn
};

// YM23PRO 测试状态
typedef NS_ENUM(NSInteger, VPM23ProTestStatus) {
    VPM23ProTestStatusIdle = 0,            // 空闲/退出
    VPM23ProTestStatusDetecting = 1,       // 检测中
    VPM23ProTestStatusRepairing = 2,       // 修复中
    VPM23ProTestStatusDetectComplete = 3,  // 检测完成
    VPM23ProTestStatusRepairComplete = 4,  // 修复完成
    VPM23ProTestStatusDetectPaused = 5,    // 检测暂停
    VPM23ProTestStatusRepairPaused = 6,    // 修复暂停
};

// ZT79定制项目-读取游戏控制信息的应答类型
typedef NS_ENUM(NSInteger, VPGameClockReadState) {
    VPGameClockReadStateFullData = 0,  // 设备回传了全量数据, clockArr为设备侧数据
    VPGameClockReadStateSynced = 1,    // 设备数据与宿主传入数据一致, 未重传, 宿主沿用自己持有的数据(clockArr原样返回请求时入参)
    VPGameClockReadStateEmpty = 2,     // 设备无时段数据, 仅回传总开关(clockArr为空)
};

// ZT79定制项目-游戏时段类型
typedef NS_ENUM(uint8_t, VPGameClockType) {
    VPGameClockTypeWeeklyRepeat = 1,  // 星期重复
    VPGameClockTypeSingle,            // 单次不重复
    VPGameClockTypeTemporary,         // 临时
};

// ZT79定制项目-游戏时段重复星期（bit0~bit6 对应周一~周日）
typedef NS_OPTIONS(uint8_t, VPGameClockWeekday) {
    VPGameClockWeekdayNone      = 0,
    VPGameClockWeekdayMonday    = 1 << 0,
    VPGameClockWeekdayTuesday   = 1 << 1,
    VPGameClockWeekdayWednesday = 1 << 2,
    VPGameClockWeekdayThursday  = 1 << 3,
    VPGameClockWeekdayFriday    = 1 << 4,
    VPGameClockWeekdaySaturday  = 1 << 5,
    VPGameClockWeekdaySunday    = 1 << 6,
    VPGameClockWeekdayEveryDay  = 0x7F, // 每天
};

#pragma mark - 自定义协议数据（客户定制功能专用）

// 自定义协议数据发送结果，协议格式为 0x04(固定包头) + 协议编号(1字节) + 自定义内容；接口入参为分包列表，逐包校验（任一包失败整批不发送），单包最大长度按设备MTU计算（含包头），MTU不可用时保底20字节
typedef NS_ENUM(NSUInteger, VPCustomDataSendResult) {
    VPCustomDataSendResultSuccess = 0,      //已发送（整批分包全部写入）
    VPCustomDataSendResultInvalidData = 1,  //数据无效：列表为空，或存在包不以 0x04 + 协议编号 开头/长度不足，整批未发送
    VPCustomDataSendResultTooLong = 2,      //数据超长：存在包超过单包最大长度（含包头，按设备MTU），整批未发送
    VPCustomDataSendResultNotConnected = 3, //设备未连接，未发送
    VPCustomDataSendResultInDFUMode = 4,    //设备处于DFU/资源传输模式，未发送
};
