//
//  VPPeripheralBaseManage.h
//  VeepooBleSDK
//
//  Created by 张冲 on 17/9/20.
//  Copyright © 2017年 zc.All rights reserved.
//

#import <Foundation/Foundation.h>
#import "VPSNCodeError.h"
#import "VPPeripheralModel.h"
#import "VPPublicDefine.h"
#import "VPDeviceAlarmModel.h"
#import "VPDeviceLongSeatModel.h"
#import "VPDeviceHeartAlarmModel.h"
#import "VPDeviceRaiseHandModel.h"
#import "VPDeviceBrightModel.h"
#import "VPDeviceFemaleModel.h"
#import "VPDeviceCountDownModel.h"
#import "VPDeviceNewAlarmModel.h"
#import "VPDeviceTextAlarmModel.h"
#import "VPDevicePrivateBloodModel.h"
#import "VPScreenDurationModel.h"
#import "VPOxygenApneaRemindModel.h"
#import "VPECGTestDataModel.h"
#import "VPTCMTestDataModel.h"
#import "VPLowPowerModel.h"
#import "VPOxygenDisconnectTestModel.h"
#import "VPPttValueModel.h"
#import "VPSyncPersonalInfo.h"
#import "VPDialModel.h"
#import "VPPhotoDialModel.h"
#import "VPDeviceMarketDialModel.h"
#import "VPDeviceGPSModel.h"
#import "VPDeviceKAABAGPSModel.h"
#import "VPDeviceHadjCountModel.h"
#import "VPDeviceHealthRemindModel.h"
#import "VPG15QRCodeInfoModel.h"
#import "VPDeviceContactsModel.h"
#import "VPAutoMonitTestModel.h"
#import "VPDeviceMessageTypeModel.h"
#import "VPECGMultiLeadBLEDelegate.h"
#import "VPWorldClockModel.h"
#import "VPImageTransmissionModel.h"
#import "VPJH58PPGAccelerationModel.h"
#import "VPMicroTestModel.h"
#import "VPManualMeasurementMicroTestModel.h"
#import "VPAccelerationModel.h"
#import "VPHealthFunctionModel.h"
#import "VPGSRResultModel.h"
#import "VPHealthGlanceTestModel.h"
#import "VP4GFunctionConfigurationInfoModel.h"
#import "VPDeviceSportControlModel.h"
#import "VPDeviceSportWithGPSModel.h"
#import "VPDeviceSportModel.h"
#import "VPQH15SecurityProtectionModel.h"
#import "VPGameClockModel.h"


#import "VPQX17PublicDefine.h"
#import "VPQX17IMUModel.h"
#import "VPQX17GPSModel.h"
#import "VPQX17HeartRateModel.h"

#import "VPQH15HealthDataModel.h"
#import "VPQH15StepDataModel.h"
#import "VPReminderEventModel.h"
#import "VPAGPSDataModel.h"
@class JL_Assist,VPMultiBloodGlucoseModel,VPBodyCompositionValueModel,VPBloodAnalysisResultModel,VPManualTestDataModel;

@class JL_Assist,VPMultiBloodGlucoseModel,VPBodyCompositionValueModel,VPBloodAnalysisResultModel,VPManualTestDataModel;

@class JL_Assist,VPMultiBloodGlucoseModel,VPBodyCompositionValueModel,VPBloodAnalysisResultModel,VPManualTestDataModel,VPJE136PTCMModel;

@interface VPPeripheralBaseManage : NSObject<CBPeripheralDelegate>

//Connected device model 连接的设备模型
@property (nonatomic, strong) VPPeripheralModel *peripheralModel;

//杰理平台的协助类，内部使用
@property (nonatomic, strong) JL_Assist *mAssist;

//Receiving the bracelet to find the callback of the mobile phone, you can set this property to monitor. The device will call back every 4 seconds during the device search. The user can play a 3-second audio after receiving the callback.
//接收手环查找手机的回调，可以设置这个属性进行监听，设备查找手机过程中每4秒回调一次，使用者在接收回调后可以播放一个3秒钟的音频
@property (nonatomic, copy) void(^ReceiveDeviceSearchIphoneCommand)(void);

//When the bracelet is actively received after being tapped, the type is temporarily ignored. As long as there is a callback, the device is struck. Type 01 means click and 02 means double click.
//当手环被敲击后主动接收，type暂时不用管，只要有回调就证明设备被敲击了，type为01代表单击，02代表双击。
@property (nonatomic, copy) void(^ReceiveTapDeviceAlarm)(int type);

//After receiving the SOS help information, the callback is sent, and the help information is received, and the App can be set according to the customized scene.
//接收SOS求救信息后回调，接收到求救信息如何操作，App内部可根据自定义场景设置
@property (nonatomic, copy) void(^ReceiveDeviceSOSCommand)(void);

//Receive 50Hz green light data
//接收50Hz绿光数据
@property (nonatomic, copy) void(^ReceiveGreenLightData)(NSArray <NSNumber *>*values);

//Callback of device BT connection status change 设备BT连接状态改变的回调
@property (nonatomic, copy) void(^VPBTConnectStateChangeBlock)(VPDeviceBTState btState, BOOL btSwitchOpen, BOOL mediaSwitchOpen);

/// 设备端表盘信息变更监听
@property (nonatomic, copy) void(^deviceDialDidChangeBlock)(VPDeviceDialType, int);

//Create an instance
+ (instancetype)shareVPPeripheralManager;

/// 多导心电蓝牙响应代理
@property (nonatomic, weak) id<VPECGMultiLeadBLEDelegate> ecgMultiLeadBLEDelegate;

@property (nonatomic, assign) VPManualTestDataType supportManualTestType;

//Send firmware upgrade command, used internally by SDK
//发送固件升级命令，SDK内部使用
- (void)veepooSDKSendUpdateFirmCommand;

//发送固件升级命令,部分设备支持响应
- (void)veepooSDKSendUpdateFirmCommand:(void(^)(void))block;

//发送退出升级模式命令
- (void)veepooSDKSendExitUpdateFirmCommand;

/**
 GSensor, specific development use
   Note: When debugging GSensor, you should turn off the normal step test, otherwise GSensor will not have a return value.
 GSensor，特定开发使用
 注意：调试GSensor的时候要把正常的计步测试关闭掉，不然GSensor不会有返回值
 @param start Start or end 开始还是结束
 @param gSensorTestResult The result of the test callback, key: totalSteps total number of steps, x y z represent the current parameters on the axis 测试的结果回调，key：totalSteps总的记步数，x y z分别代表轴上的当前参数
 */
- (void)veepooSDKTestGSensorStart:(BOOL)start testResult:(void(^)(NSDictionary *gSensorParameter))gSensorTestResult;

- (void)veepooSDKTestGSensorADCStart:(BOOL)start testResult:(void(^)(NSData *gSensorADC))gSensorADCTestResult;

//Invalid interface 无效接口
- (void)veepooSDKSendData:(NSData *)commandData adcResult:(void(^)(NSData *gSensorADC))adcTestResult valueResult:(void(^)(NSData *gSensorADC))valueTestResult;

/// 同步时间，特殊情况使用，默认连接的时候会自动同步时间
/// @param year 年份
/// @param month 月份 1-12
/// @param day 日 1-31
/// @param hour 小时 0-23
/// @param min 分钟 0-59
/// @param sec 秒 0-59
/// @param system 0不设置 1是12小时 2是24小时 如果无用则需要通过开关设置中的制式再设置一遍
/// @param result 失败/成功结果回调，内部会置空
- (void)veepooSDKSettingTimeWithYear:(int)year
                               month:(int)month
                                 day:(int)day
                                hour:(int)hour
                              minute:(int)min
                              second:(int)sec
                          timeSystem:(int)system
                              result:(void(^)(BOOL success))result;


/// 同步手机当前时间给设备，时间参数由SDK内部自行获取手机当前数据
/// 本接口不可与 {@link veepooSDKSettingTimeWithYear:month:day:hour:minute:second:timeSystem:result:} 共用
/// 本接口时间制式设置无效，设置时间制式请调用 {@link veepooSDKSettingBaseFunctionType:settingState:completeBlock:}
/// @param result 失败/成功结果回调，内部会置空
- (void)veepooSDKSettingTimeWithResult:(void(^)(BOOL success))result;


/// 定制功能
/// 24-hour oxygen test switch, Special project functions
/// @param settingType Set type
/// @param settingResult Result after setting
- (void)veepooSDKSettingAllDayOxygenTest:(VPSettingFunctionState)settingType result:(void(^)(VPSettingFunctionCompleteState state))settingResult;

/// 定制功能 断开连接后测试的心率和血氧数据
/// Read the blood oxygen and heart rate data tested after disconnection
/// @param lastReadTime Read the data tested after this time format @"19-10-11 08:00:00"
/// @param readResult Returns the data for the test 0 reading, 1 read complete
- (void)veepooSDKReadDisconnectOxygenDataWithLastReadTime:(NSString *)lastReadTime result:(void(^)(VPOxygenDisconnectTestModel *testModel, NSInteger state))readResult;

//设置语言，如果设备上没有的语言，则默认显示英语, 建议使用自动SDK跟随手机语言设置，如使用此接口systemLanguage此值设为NO
//languageType 中文(1) 英文(2) 日语(3) 韩语(4) 德语(5) 俄语(6) 西班牙(7) 意大利(8) 法语(9) 越南语(10) 葡萄牙语(11) 中文繁体(12) 泰语(13) 波兰(14) 瑞典(15) 土耳其(16) 荷兰语(17) 捷克语(18) 阿拉伯(19) 匈牙利(20) 希腊(21) 罗马尼亚(22) 斯洛伐克(23) 印尼语(24) 巴西葡萄牙语(25) 克罗地亚(26) 立陶宛亚(27) 乌克兰(28) 印地语(29) 希伯来语(30) 丹麦语(31) 波斯语(32) 芬兰语(33) 马来语(34)
- (void)veepooSDKSettingLanguage:(UInt8)languageType result:(void(^)(BOOL success))settingLangueResult;

#pragma mark - KH70项目定制需求

/// 设备查找手机停止事件回调
/// {@link ReceiveDeviceSearchIphoneCommand} 一次操作只触发一次
@property (nonatomic, copy) void(^deviceSearchPhoneDidFinishBlock)(void);

/// 控制设备退出查找手机功能
- (void)veepooSDKSettingDeviceExitSearchPhone;

#pragma mark - 单兵SOS定制功能，App和设备只做简单指令交互，其他功能客户自己解决

//接受士兵的反馈,设置这个回调就可以，设备长按3秒侧按键，启动SOS功能，手环发送一条SOS指令到APP，APP收到后，反馈指令给手环，手环显示“SOS发送成功”
//Accept the soldier's feedback and set this callback
@property(nonatomic, strong) void(^receiveSoldierFeedback)(void);

//App发送一条指令给设备，紧急情况下，指挥员信息通知单兵（手机到手环）
//In an emergency, the commander informs the individual soldier (mobile phone to bracelet)
- (void)veepooSDKSendToSoldierCommand:(void(^)(BOOL sendSuccess))result;

/// 服务器可以主动推送一些文字消息，透过APP转发给手环，并在手环上显示消息并振动提醒。比如“全员撤退”之类的命令。
/// @param type 用来定义任务类型
/// @param taskMessage 用来显示服务器要推送的内容,内容长度不能超过100个字节
- (void)veepooSDKSendToSoldierSpecialTask:(int)type taskMessage:(NSString *)taskMessage andResult:(void(^)(BOOL success))sendResult;


#pragma mark - ECG PTT FUNCTION

/// 是否处于PTT模式下的监听
/// Monitor PTT status changes, Destroy the listener nil
/// @param pttListener 1 is in ptt mode
- (void)veepooSDKAddPTTStateListener:(void(^)(NSInteger pttState))pttListener;

/// PTT数据监听
/// @param start 是否开始
/// @param valueBlock 值回调
/// @param signalBlock 信号回调
- (void)veepooSDKPTTTest:(BOOL)start valueBlock:(void(^)(VPPttValueModel *valueModel))valueBlock signalBlock:(void(^)(NSArray <NSNumber *>*signals))signalBlock;


#pragma mark - The following are the basic function settings to ensure that Bluetooth is properly connected. 以下是基本功能的设置 要确保蓝牙正常连接
/**
 Set or read the status of the message reminder
 设置或者读取信息提醒的状态
 
 @param messageType Type of information to set and read 要设置和读取的信息类型
 @param settingState Set or read 设置还是读取
 @param settingCompleteBlock Set and read completed callbacks 设置和读取完成的回调
 */
- (void)veepooSDKSettingMessageType:(VPSettingMessageSwitchType)messageType
                       settingState:(VPSettingFunctionState)settingState
                      completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;

/// 消息推送(信息提醒) 批处理接口，内部会自动忽略设备不支持的推送类型
/// @param models 需要处理的推送类型数组
/// @param settingCompleteBlock 设置状态Block 内部会置空
- (void)veepooSDKBatchSettingWithMessageTypeModels:(NSArray<VPDeviceMessageTypeModel *> *)models
                                     completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;

- (void)veepooSDKSettingMessageWithData:(NSData *)settingData
                          completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;

/**
 The status of setting or reading the basic switch function includes: raising the screen at night to brighten the screen (only setting for 22:00-08:00 night, the rest of the time is to brighten the screen)
 设置或者读取基本开关功能的状态包括：夜间抬手亮屏幕(只对22：00-08：00夜间进行设置，其余的时间抬手都是亮屏幕的)、设备防丢失、佩戴检测、公英制转换开代表是公制、时间制式设置开代表24小时制、心率自动检测、血压自动检测、运动量过量提醒（耳机项目）、心率血氧血压语音播报（耳机项目）、手机查找页面是否显示、秒表界面是否显示、血氧过低通知、LED灯档位1为偏白人2为偏黑人（档位为黑人的时候，佩戴检测设置无效）、HRV夜间自动检测、来电自动接听（当耳机取出手环时，来电自动接听）、蓝牙断链提醒、SOS页面显示、血氧夜间自动检测(枚举值1000)（要设置此功能baseFunctionType必须传入对应的枚举值，或者1000）
 
 @param baseFunctionType Type of information to set and read 要设置和读取的信息类型
 @param settingState Set or read 设置还是读取
 @param settingCompleteBlock Set and read completed callbacks 设置和读取完成的回调
 */
- (void)veepooSDKSettingBaseFunctionType:(VPSettingBaseFunctionSwitchType)baseFunctionType
                            settingState:(VPSettingFunctionState)settingState
                           completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;

/// 设备端开关状态变更主动上报回调
@property (nonatomic, copy) void(^deviceFunctionSwitchDidChangeBlock)(void);


/// 读取设备自动测量的数据
/// - Parameter result: 数据回调
- (void)veepooSDKReadAutoMonitSwitchInfo:(void(^)(NSArray<VPAutoMonitTestModel *> *))result;

/// 设置设备自动测量
/// @param model 单个测量数据
/// @param result 设置结果回调
- (void)veepooSDKSetAutoMonitSwitchWithModel:(VPAutoMonitTestModel *)model
                                      result:(void(^)(BOOL success, VPAutoMonitTestModel *))result;

/**
 Read the battery level of your device
 读取设备的电池电量
 
 @param deviceBatteryPowerBlock The callback return value for reading power is 0-4, 0 means no power, 1-4 means 1-4 grid
 读取电量的回调返回值为0-4 0代表即将没电，1-4代表1-4格电量
 */
- (void)veepooSDKReadDeviceBatteryPower:(void(^)(NSUInteger batteryPower))deviceBatteryPowerBlock DEPRECATED_MSG_ATTRIBUTE("请使用 veepooSDKReadDeviceBatteryInfo:");

/**
 Read the battery level of your device
 读取设备的电池电量
 
 @param deviceBatteryInfoBlock The callback return battery Info
 读取电量的回调函数
 - isPercent 表示电量是否为百分比；mean device battery info is  [0, 100]] or [0, 4]
 - percenTypeIsLowBat 表示isPercent为真的情况下，设备是否为低电状态；mean if isPercent is true，device whether is low attery
 - battery 电池电量，如果为百分比电量，则范围为[0, 100] 否则表示电池的格数，[0, 4]
 */
- (void)veepooSDKReadDeviceBatteryInfo:(void(^)(BOOL isPercent, BOOL percenTypeIsLowBat, NSUInteger battery))deviceBatteryInfoBlock;

/**
 Read the battery level of your device
 读取设备的电池电量 带充电状态 与 {@link: veepooSDKReadDeviceBatteryInfo:} 不可共用，如果都调用，仅本接口的block生效
 
 @param deviceBatteryInfoBlock The callback return battery Info
 读取电量的回调函数
 - isPercent 表示电量是否为百分比；mean device battery info is  [0, 100]] or [0, 4]
 - chargeState 充电状态
 - percenTypeIsLowBat 表示isPercent为真的情况下，设备是否为低电状态；mean if isPercent is true，device whether is low attery
 - battery 电池电量，如果为百分比电量，则范围为[0, 100] 否则表示电池的格数，[0, 4]
 */
- (void)veepooSDKReadDeviceBatteryAndChargeInfo:(void(^)(BOOL isPercent, VPDeviceChargeState chargeState, BOOL percenTypeIsLowBat, NSUInteger battery))deviceBatteryInfoBlock;

/**
 Synchronize personal information, can not be read, it is recommended to call each time you connect the bracelet or change personal information, the distance and calorie obtained from the bracelet must be converted by the number of steps and the height of the set, the bracelet default Height 175
 同步个人信息，不能读取，建议每次连接手环或者变更个人信息后都要调用，从手环获取的距离和卡路里，都要通过手环的步数和设置的身高去转换，手环默认身高175
 
 @param stature User's height unit cm 用户的身高单位cm
 @param weight User's weight unit kg 用户的体重单位kg
 @param birth The user's birth year is 1995 用户的出生年如1995
 @param sex User's gender 0 stands for female 1 stands for male 用户的性别0代表女 1代表男
 @param targetStep User-defined target step number Target value range is 0-60000 steps 用户自定义的目标步数 目标值的范围为0-60000步 一定要在范围区间内
 @param synchronousPersonalInformationBlock Callback 0 after synchronization represents failure 1 represents success 同步后的回调0代表失败 1代表成功
 */
- (void)veepooSDKSynchronousPersonalInformationWithStature:(NSUInteger)stature weight:(NSUInteger)weight birth:(NSUInteger)birth sex:(NSUInteger)sex targetStep:(NSUInteger)targetStep result:(void(^)(NSUInteger settingResult))synchronousPersonalInformationBlock;

//可以使用下边的设置个人信息，使用personalInfo设置，需自己初始化
- (void)veepooSDKSynchronousPersonalInformation:(VPSyncPersonalInfo *)personalInfo result:(void(^)(NSUInteger settingResult))synchronousPersonalInformationBlock;

/**
 Set the private blood pressure mode, ensure that the high pressure is greater than the low pressure when setting. If the setting mode is read systolic pressure and diastolic pressure are transmitted 0
 设置私人血压模式，设置的时候确保高压大于低压 如果设置模式为读取收缩压和舒张压都传0
 
 @param privateBloodModel Model set or read, cannot be empty 设置或者读取的model，不能为空
 @param settingMode Set the way to read off 设置的方式为读取 关闭 或者开启私人模式
 @param personalBloodModeResutBlock Set a successful callback 设置成功的回调
 @param personalBloodModeFailureBlock Set failed callbacks 设置失败的回调
 */
- (void)veepooSDKSettingPersonalBloodWithModel:(VPDevicePrivateBloodModel *)privateBloodModel settingMode:(VPSettingFunctionState)settingMode successResult:(void(^)(VPDevicePrivateBloodModel *devicePrivateBloodModel))personalBloodModeResutBlock failureResult:(void(^)(void))personalBloodModeFailureBlock;


/**
 This interface has expired for the company's new product.
 闹钟设置 如果是读取三个闹钟模型给默认初始化就可以 但是不可以为nil
 备注:设置闹钟的时候 每当改变一个闹钟的时候其他的2个闹钟值也要跟着一起设置,也就是每次设置闹钟都是对三个闹钟进行重新设置
 
 @param alarmModel1 第一个闹钟
 @param alarmModel2 第二个闹钟
 @param alarmModel3 第三个闹钟
 @param settingMode 设置还是读取
 @param settingAlarmResultBlock 设置成功结果的回调
 @param settingAlarmFailureBlock 设置失败的回调
 */
- (void)veepooSDKSettingDeviceAlarmWithAlarmModel1:(VPDeviceAlarmModel *)alarmModel1 alarmModel2:(VPDeviceAlarmModel *)alarmModel2 alarmModel3:(VPDeviceAlarmModel *)alarmModel3 settingMode:(VPOperationAlarmMode)settingMode successResult:(void(^)(VPDeviceAlarmModel *alarmModel1,VPDeviceAlarmModel *alarmModel2,VPDeviceAlarmModel *alarmModel3))settingAlarmResultBlock failureResult:(void(^)(void))settingAlarmFailureBlock;


/// 读取世界时钟
/// @param models 本地缓存的世界时钟，应用层对返回数据进行缓存，内部会校验缓存数据是否需要更新，避免多次重复读取
/// @param result 回调结果
- (void)veepooSDKWorldClockReadWithModels:(NSArray<VPWorldClockModel *> *)models
                                   result:(void(^)(BOOL, NSArray<VPWorldClockModel *> *))result;

/// 添加世界时钟
/// @param model 单个世界时钟
/// @param result 回调结果
- (void)veepooSDKWorldClockAddWithModel:(VPWorldClockModel *)model result:(void(^)(BOOL))result;


/// 调整世界时钟的顺序
/// @param fromIndex 指定世界时钟在列表中的原顺序
/// @param toIndex 指定世界时钟在列表中的目标顺序
/// @param result 回调结果
- (void)veepooSDKWorldClockAdjustOrderFromArrIndex:(uint8_t)fromIndex
                                        toArrIndex:(uint8_t)toIndex
                                            result:(void(^)(BOOL))result;

/// 设备端操作世界时钟删除的订阅
/// @param deleteID 要删除的世界时钟的dataID
/// @param result 回调结果
- (void)veepooSDKWorldClockDeleteWithID:(uint8_t)deleteID result:(void(^)(BOOL))result;

/// 设备删除世界时钟状态订阅
/// @param result 回调结果
- (void)veepooSDKWorldClockDeviceDeleteSubscribe:(void (^)(uint8_t deleteID))result;

/**
 Set up and read sedentary data
 设置和读取久坐数据
 
 @param longSeatModel Sedentary model 久坐的模型
 @param settingMode Set sedentary mode 0 means turn off sedentary reminder 1 means turn on sedentary reminder 2 stand for reading equipment sedentary information 设置久坐的模式0代表关闭久坐提醒 1代表开启久坐提醒 2代表读设备久坐信息
 @param settingLongSeatResultBlock Callback after reading and setting success 读取和设置成功后的回调
 @param settingLongSeatFailureBlock Read and set failed callbacks 读取和设置失败的回调
 */
- (void)veepooSDKSettingDeviceLongSeatWithLongSeatModel:(VPDeviceLongSeatModel *)longSeatModel settingMode:(NSUInteger)settingMode successResult:(void(^)(VPDeviceLongSeatModel *longSeatModel))settingLongSeatResultBlock failureResult:(void(^)(void))settingLongSeatFailureBlock;


/**
 Set and read heart rate alarm data
 设置和读取心率报警数据
 
 @param heartAlarmModel Heart rate alarm model 心率报警模型
 @param settingMode Set the heart rate alarm mode 0 to turn off 1 to turn on 2 to read the device heart rate alarm information 设置心率报警的模式0代表关闭 1代表开启 2代表读设备心率报警信息
 @param settingHeartAlarmResultBlock Callback after reading and setting success 读取和设置成功后的回调
 @param settingHeartAlarmFailureBlock Read and set failed callbacks 读取和设置失败的回调
 */
- (void)veepooSDKSettingDeviceHeartAlarmWithHeartAlarmModel:(VPDeviceHeartAlarmModel *)heartAlarmModel settingMode:(NSUInteger)settingMode successResult:(void(^)(VPDeviceHeartAlarmModel *heartAlarmModel))settingHeartAlarmResultBlock failureResult:(void(^)(void))settingHeartAlarmFailureBlock;


/**
 Set and read the scrolling function
 设置和读取翻腕亮屏功能
 
 @param raiseHandModel Wrist wristscreen model 翻腕亮屏模型
 @param settingMode Set the mode of turning the wrist bright screen to 0 to turn off 1 to turn on 2 to read the device to turn the wrist bright information 设置翻腕亮屏的模式0代表关闭 1代表开启 2代表读设备翻腕亮屏信息
 @param settingRaiseHandResultBlock Callback after reading and setting success
 @param settingRaiseHandFailureBlock Read and set failed callbacks
 */
- (void)veepooSDKSettingRaiseHandWithRaiseHandModel:(VPDeviceRaiseHandModel *)raiseHandModel settingMode:(NSUInteger)settingMode successResult:(void(^)(VPDeviceRaiseHandModel *raiseHandModel))settingRaiseHandResultBlock failureResult:(void(^)(void))settingRaiseHandFailureBlock;

/**
 Set screen brightness adjustment
 设置屏幕亮度调节功能
 
 @param brightModel Brightness adjustment model 亮度调节的模型
 @param settingMode 1 stands for setting 2 stands for reading 1代表设置 2代表读取
 @param settingBrightResultBlock Successful setup with callback after successful setup
 @param settingBrightFailureBlock Set failed callbacks
 */
- (void)veepooSDKSettingBrightWithBrightModel:(VPDeviceBrightModel *)brightModel settingMode:(NSUInteger)settingMode successResult:(void(^)(VPDeviceBrightModel *brightModel))settingBrightResultBlock failureResult:(void(^)(void))settingBrightFailureBlock;

/// 健康提醒功能 读取和设置   Health Remind Feature
/// @param remindType 提醒类型 remindType
/// @param opCode 1表示设置 2表示读取，读取时remindModel可以传空。1 means Setting 2 means Read , remindModel can be nil if opCode is 2(Read)
/// @param remindModel 设置模型，仅在设置时有效
/// @param resultBlock 结果回调 result callbacks
/// @param deviceInfoDidChangeBlock 设备端信息存在变更时触发回调 device info did change will callbacks
- (void)veepooSDKSettingHealthRemindWithRemindType:(VPDeviceHealthRemindType)remindType
                                            opCode:(NSInteger)opCode
                                       remindModel:(VPDeviceHealthRemindModel *)remindModel
                                       resultBlock:(void(^)(BOOL success, BOOL complete, VPDeviceHealthRemindModel *successModel))resultBlock
                          deviceInfoDidChangeBlock:(void(^)(VPDeviceHealthRemindModel *changeModel))deviceInfoDidChangeBlock;

/// 设备通讯录功能 读取、设置、删除、移动  The device address book function read, add, delete, and move
/// @param opCode 操作类型
/// @param opModel opCode为读取时无效
/// @param toID 目标id 仅移动操作时有效
/// @param resultBlock 结果回调
- (void)veepooSDKSettingDeviceContactsWithOpCode:(VPDeviceContactsOpCode)opCode
                                         opModel:(VPDeviceContactsModel *)opModel
                                            toID:(int)toID
                                     resultBlock:(void(^)(VPDeviceContactsOpState state, NSArray<VPDeviceContactsModel *> *contactModels))resultBlock;

/// 通讯录的SOS电话拨打次数 Number of SOS calls made in the address book
/// @param opCode 操作类型  读取/设置
/// @param times 次数，请自行限制在 resultBlock 读取返回的[timesMin, timesMax]内，仅设置时有效
/// @param resultBlock 结果回调，设置操作时 返回的timesMin和timesMax为0
- (void)veepooSDKSettingDeviceContactsSOSInfoWithOpCode:(VPSOSOperationType)opCode
                                                  times:(int)times
                                            resultBlock:(void(^)(VPDeviceContactsOpState state, int times, int timesMin, int timesMax))resultBlock;

#pragma mark - User turn off the operation 用户开启关闭的操作
/**
 Set and monitor the camera, after entering the camera mode, you can listen to the user's camera action through the callback. After listening to the callback of the user VPCameraTypePhoto to start taking photos, you can call the system camera to take photos and save.
 设置和监听拍照，进入拍照模式后通过回调可以监听用户拍照动作，当监听到用户VPCameraTypePhoto开始拍照的回调后，可以调用系统相机进行拍照并保存
 
 @param settingType Enter or exit photo 进入还是退出拍照
 @param cameraBlock Set and listen for photo callbacks
 */
- (void)veepooSDKSettingCameraType:(VPCameraType)settingType settingAndMonitorResult:(void(^)(VPCameraType cameraType))cameraBlock;


/**
 Turning the heart rate test on or off, and finding the abnormal end state during the test means that the test has ended. The heart rate test is a dynamic test process. There are multiple result callbacks during the test. After the user finishes testing, you should call this method to end. test
 开启或者关闭心率测试，在测试过程中发现异常结束状态都代表此次测试已经结束，心率测试是一个动态测试过程，测试过程中会有多个结果回调，用户测试完毕后要主动调用此方法结束测试
 
 @param start Start or end
 @param testHeartResultBlock Callback of test results
 */
- (void)veepooSDKTestHeartStart:(BOOL)start testResult:(void(^)(VPTestHeartState testHeartState, NSUInteger heartValue))testHeartResultBlock;

/**
 Turn the blood oxygen test on or off. The principle of the test is the same as the heart rate, that is, there will be multiple sets of values in one test.
 开启或者关闭血氧测试，测试的原理与心率相同，即一次测试会有多组值
 
 @param start Start or end
 @param testOxygenResultBlock The callback of the test result, when the test is in the calibration state, the value is the calibration progress, and the other is the blood oxygen test value.  测试结果的回调，当测试为校准状态时，value为校准进度，其他时候为血氧测试值
 */
- (void)veepooSDKTestOxygenStart:(BOOL)start testResult:(void(^)(VPTestOxygenState testOxygenState, NSUInteger oxygenValue))testOxygenResultBlock;

//Blood Oxygen Test For special customization projects, use Fang FA above if not for special customization customers,  Method of Monitoring 50Hz Raw Data(ReceiveGreenLightData)
//开始测试血氧(特殊定制客户使用, 如非特殊定制客户请使用上面的方法),如需监测绿光请使用ReceiveGreenLightData此回调属性
- (void)veepooSDKTestOxygenAndHeartStart:(BOOL)start testResult:(void(^)(VPTestOxygenState testOxygenState, NSUInteger oxygenValue, NSUInteger heartValue))testOxygenResultBlock;

/**
 Test respiration rate
 测试呼吸率
 
 @param start Start or end
 @param testBreathingRateBlock Test the rate of breath rate 测试呼吸率的回调
 */
- (void)veepooSDKTestBreathingRateStart:(BOOL)start testResult:(void(^)(VPTestBreathingRateState testBreathingRateState, NSUInteger breathingRateProgress, NSUInteger breathingRateValue))testBreathingRateBlock;

/**
 Turning the blood pressure test on or off is different from the heart rate test. The blood pressure test takes about 50-55 seconds. The developer can customize the test progress according to this time. The result will be available at the end of each test. value
 开启或者关闭血压测试 血压测试与心率测试不同，血压测试一次大概需要50-55秒时间，开发者可以根据这个时间自定义测试进度，每次测试结束才会有结果，即一次测试只能有一组值
 
 @param start Start and End
 @param testMode The tested mode 0 represents the general mode, 1 represents the private mode, and the default is 0. 测试的模式0代表 通用模式，1代表私人模式，默认传0
 @param testBloodResultBlock Callback of test results including test status, test progress, high and low voltage values 测试结果的回调 包括测试状态、测试进度、高低压值
 */
- (void)veepooSDKTestBloodStart:(BOOL)start testMode:(NSUInteger)testMode testResult:(void(^)(VPTestBloodState testBloodState, NSUInteger testBloodProgress, NSUInteger highBlood, NSUInteger lowBlood))testBloodResultBlock;


/**
 The fatigue test is turned on and off. The fatigue test is the same as the blood pressure test. That is, there is only one set of values when not tested. The difference is that the device gives the progress of the fatigue test.
 开启和关闭疲劳度测试，疲劳度的测试和血压测试原理相同，即没测试一次最后只有一组值，不同的是设备给出了疲劳度测试的进度
 
 @param start Start and End
 @param testFatigueResultBlock
 The callback of the test results, the test return results include the test status, test progress, and test results. The test results are rated at 1-4. The corresponding levels are non-fatigue, mild fatigue, general fatigue, severe fatigue.
 测试结果的回调，测试返回结果包含测试状态、测试进度、和测试结果，测试结果等级为1-4分别对应的等级为 不疲劳、轻度疲劳、一般疲劳、重度疲劳
 */
- (void)veepooSDKTestFatigueStart:(BOOL)start testResult:(void(^)(VPTestFatigueState testFatigueState,NSUInteger testProgress, NSUInteger fatigueValue))testFatigueResultBlock;

/**
 Turning the ECG test on or off, and finding the abnormal end state during the test means that the test has ended. The ECG test is a dynamic test process. There are multiple result callbacks during the test. After the user finishes testing, you must call this method to end. test
 开启或者关闭ECG测试，在测试过程中发现异常结束状态都代表此次测试已经结束，ECG测试是一个动态测试过程，测试过程中会有多个结果回调，用户测试完毕后要主动调用此方法结束测试
 
 @param start Start and End
 @param testECGResultBlock Callback of test results
 */
- (void)veepooSDKTestECGStart:(BOOL)start testResult:(void(^)(VPTestECGState testECGState, NSUInteger testProgress, VPECGTestDataModel *testModel))testECGResultBlock;

/// 设备端测量离线存储ECG功能完成回调
@property (nonatomic, copy) void(^deviceTestOffStoreECGDidFinishBlock)(void);


/// 身体成分单次测量开启或关闭
/// - Parameters:
///   - start: 开始或关闭
///   - progress: 进度回调，lead 0表示导联过了(表示手在电极片上)，1表示导联没过
///   - testResult: 结果回调
- (void)veepooSDKTestBodyCompositionStart:(BOOL)start
                                 progress:(void(^)(NSInteger lead, NSProgress *progress))progress
                               testResult:(void(^)(VPDeviceBodyCompositionState state, VPBodyCompositionValueModel *model))testResult;

/// 设备端测量身体成分完成回调
@property (nonatomic, copy) void(^deviceTestBodyCompositionDidFinishBlock)(void);


/// 血液成分单次测量开启或关闭
/// @param start 开启/关闭
/// @param isPersonalModel 是否为私人模式
/// @param progress 进度回调
/// @param testResult 结果回调
- (void)veepooSDKTestBloodAnalysisStart:(BOOL)start
                        isPersonalModel:(BOOL)isPersonalModel
                               progress:(void(^)(NSProgress *progress))progress
                             testResult:(void(^)(VPDeviceBloodAnalysisState state, VPBloodAnalysisResultModel *model))testResult;

/// 血液成分私人模式设置
/// @param opCode  1为设置 2为读取
/// @param open 是否开启，开启后，则设备端自动测量的血液成分依据设置的私人模式值进行测量
/// @param model 要设置的私人模式值，读取时可为空
/// @param result 结果回调
- (void)veepooSDKBloodAnalysisPersonalWithOpCode:(NSInteger)opCode
                                            open:(BOOL)open
                                           model:(VPBloodAnalysisResultModel *)model
                                          result:(void(^)(BOOL success, BOOL open, VPBloodAnalysisResultModel *model))result;

/**
 Turning the Blood Glucose test on or off，The structure of the returned blood glucose value is: 0.00, and the reported value is 100 times. Handle it by yourself when displaying it
 开启或者关闭血糖测试，返回的血糖值结构为: 0.00，上报的value为100倍，显示的时候自行处理，
 血糖值单位转换，mmol/L => mg/dL, 公式：floor((X mmol/l ) *18 +0.5f) = Y mg/dl
 The level parameters were only working for bloodGlucoseType == 5
 血糖类型(bloodGlucoseType)为5情况下，level风险等级才有效
 
 @param start Start and End
 @param isPersonalModel 是否为私人模式
 @param testResult Callback of test results
 */
- (void)veepooSDKTestBloodGlucoseStart:(BOOL)start
                       isPersonalModel:(BOOL)isPersonalModel
                            testResult:(void(^)(VPDeviceBloodGlucoseTestState testState, NSUInteger testProgress, NSUInteger value, NSUInteger level))testResult;


/// 血糖校准读取/设置
/// @param opCode 1为设置 2为读取
/// @param value 血糖值 范围[3.00, 15.00]，不在该范围内会被强制修改为4.00 （读取时无效）
/// @param open 是否开启校准模式 0关闭 1开启（读取时无效）
/// @param result 回调
- (void)veepooSDKBloodGlucosePersonalWithOpCode:(NSInteger)opCode
                                          value:(CGFloat)value
                                           open:(BOOL)open
                                         result:(void(^)(BOOL success, CGFloat privateValue, NSInteger model))result;

/// 血糖多校准的设置/读取，与 {@link: veepooSDKBloodGlucosePersonalWithOpCode:value:open:result:} 互斥
/// 通过 bloodGlucoseType 判断是否支持多校准，多校准有6个时间段的血糖参考值
/// @param opCode 1为设置 2为读取
/// @param model 血糖多校准的模型
/// @param result 回调函数
- (void)veepooSDKBloodGlucoseMultiPersonalWithOpCode:(NSInteger)opCode
                                               model:(VPMultiBloodGlucoseModel *)model
                                              result:(void(^)(BOOL success, VPMultiBloodGlucoseModel * model))result;

//Send the mobile phone pairing command. When the device is successfully connected, the system will have a pop-up window for the user to select whether the device is paired with the mobile phone. If the user chooses to cancel, if you want to pair with the mobile phone during the connection process, you can send this command. There is no callback for this command. When the transmission is successful, the system will pop up the window to the user. Note: If the device and phone are already configured with this command, it is invalid.
//发送与手机配对指令，当设备连接成功后，系统会有一个弹窗让用户选择设备是否与手机配对，如果用户选择了取消，如果在连接过程中想与手机配对，则发送这个命令就可以了，此命令没有回调，当发送成功后系统会有弹窗给用户, 注意：如果设备和手机已经配对此命令无效

- (void)veepooSDKSendPairedWithIphoneCommand;


/**
 Set female features
 设置女性功能
 
 @param femaleModel Female project model 女性项目的model
 @param settingMode Setting mode 0 means off 1 means on 2 representative reading device female information 设置模式0代表关闭 1代表开启 2代表读设备女性信息
 @param settingFemaleResultBlock Set or read successfully 设置或者读取成功
 @param settingFemaleFailureBlock Set or read failed 设置或者读取失败
 */
- (void)veepooSDKSettingDeviceFemaleWithFemaleModel:(VPDeviceFemaleModel *)femaleModel settingMode:(NSUInteger)settingMode successResult:(void(^)(VPDeviceFemaleModel *deviceFemaleModel))settingFemaleResultBlock failureResult:(void(^)(void))settingFemaleFailureBlock;

/**
 Set countdown
 设置倒计时
 
 @param countDownModel
 Countdown Model, you can't nil at any time, you can initialize it when you read it.
 倒计时Model，任何时候不能nil，读取的时候给你初始化的就可以
 @param settingMode
 Setting mode 0 means canceling the countdown currently in progress, 1 means setting, 2 means reading
 设置模式0代表取消当前正在进行的倒计时、1代表设置、2代表读取
 @param settingCountDownResultBlock Set a successful callback 设置成功的回调
 @param settingCountDownFailureBlock Set failed callbacks 设置失败的回调
 */
- (void)veepooSDKSettingDeviceCountDownWithCountDownModel:(VPDeviceCountDownModel *)countDownModel settingMode:(NSUInteger)settingMode successResult:(void(^)(VPDeviceCountDownModel *countDownModel))settingCountDownResultBlock failureResult:(void(^)(void))settingCountDownFailureBlock;

/**
 Set or read a new alarm
 设置或者读取新闹钟
 
 @param alarmModel The model of the new alarm clock, can not be empty, the default when reading 新闹钟的Model，不能为空，读取的时候传默认
 @param settingMode 0 means delete this group of alarms, 1 means set (increase or modify) 2 means read 0代表删除这组闹钟，1代表设置（增加或者修改）2代表读取
 @param settingNewAlarmResultBlock Set or read successfully, return all current alarms 设置或者读取成功，返回当前所有的闹钟数
 @param settingNewAlarmFailureBlock Setting or reading an alarm failed 设置或者读取闹钟失败
 */
- (void)veepooSDKSettingDeviceNewAlarmWithNewAlarmModel:(VPDeviceNewAlarmModel *)alarmModel
                                            settingMode:(NSUInteger)settingMode
                                          successResult:(void(^)(NSArray *alarmArray))settingNewAlarmResultBlock
                                          failureResult:(void(^)(void))settingNewAlarmFailureBlock;

/**
 Set or read a text alarm
 设置或者读取文字闹钟
 
 @param alarmModel The model of the new alarm clock, can not be empty, the default when reading 文字闹钟对象，不能为空，读取的时候传默认
 @param settingMode 1 means delete this group of alarms, 2 means set (increase or modify) 3 means read ; 1代表删除这组闹钟，2代表设置（增加或者修改）3代表读取
 @param settingTextAlarmResultBlock  Set or read successfully, return all current alarms 设置或者读取成功，返回当前所有的闹钟数
 @param settingTextAlarmFailureBlock Setting or reading an alarm failed 设置或者读取闹钟失败
 */
- (void)veepooSDKSettingDeviceTextAlarmWithTextAlarmModel:(VPDeviceTextAlarmModel *)alarmModel
                                              settingMode:(VPDeviceTextAlarmSettingModel)settingMode
                                            successResult:(void(^)(NSArray *alarmArray))settingTextAlarmResultBlock
                                            failureResult:(void(^)(void))settingTextAlarmFailureBlock;
/**
 Set the device name
 设置设备的名称，注意⚠️修改成功之后，设备端已经改完了，但手机端的下一次扫描并不一定会马上变成修改完之后的名称，可能是手机系统蓝牙的缓存
 
 @param textString 设备的名称，会进行UTF8编码，转换之后的字节数量有限制，杰理平台最多18个字节，其它平台则为8字节
 @param resultBlock 结果回调，state 为0表示成功、1表示失败、2表示textString长度溢出、3表示textString长度不足
 */
- (void)veepooSDKSettingDeviceNameWithString:(NSString *)textString resultBlock:(void(^)(NSUInteger state))resultBlock;

/**
 Screen style setting, first get the range of screen style settings according to screenTypes in VPPeripheralModel. If it is 3, you can set 1-3. If it is 0, it does not have this function.
 屏幕风格设置，先根据VPPeripheralModel中的screenTypes获取屏幕风格设置的区间，如果为3代表可以设置1-3，如果为0代表没有此功能
 
 @param screenStyle Set the style, the interval is [1 screenTypes], when the reading is 0 设置的样式，区间为【1 screenTypes】，读取的时候传0
 @param settingMode 1 stands for setting, 2 stands for reading 1代表设置，2代表读取
 @param settingScreenStyleResultBlock
 Callback after setting, including setting success or failure and setting the style of the bracelet end
 设置后的回调，包括设置成功或者失败及设置后手环端的样式
 */
- (void)veepooSDKSettingDeviceScreenStyle:(int)screenStyle
                              settingMode:(NSUInteger)settingMode
                                   result:(void(^)(int screenStyle, BOOL settingSuccess))settingScreenStyleResultBlock DEPRECATED_MSG_ATTRIBUTE("Please use veepooSDKSettingDeviceScreenStyle:settingMode:dialType:result:");

/**
 Screen style setting, first get the range of screen style settings according to screenTypes in VPPeripheralModel. If it is 3, you can set 1-3. If it is 0, it does not have this function.
 屏幕风格设置，先根据VPPeripheralModel中的screenTypes获取屏幕风格设置的区间，如果为3代表可以设置1-3，如果为0代表没有此功能
 
 @param screenStyle Set the style, the interval is [1 screenTypes], when the reading is 0 设置的样式，区间为【1 screenTypes】，读取的时候传0
 @param settingMode 1 stands for setting, 2 stands for reading 1代表设置，2代表读取
 @param dialType 表盘类型
 @param settingScreenStyleWithDialTypeBlock
 Callback after setting, including setting success or failure and setting the style of the bracelet end
 设置后的回调，包括设置成功或者失败及设置后手环端的样式
 */
- (void)veepooSDKSettingDeviceScreenStyle:(int)screenStyle
                              settingMode:(NSUInteger)settingMode
                                 dialType:(VPDeviceDialType)dialType
                                   result:(void(^)(VPDeviceDialType dialType,int screenStyle, BOOL settingSuccess))settingScreenStyleWithDialTypeBlock;

/**
 Set the duration of the bright screen
 设置亮屏时长
 
 @param durationModel Set the screen duration model, you can read it without nil 设置屏幕时长模型，读取的时候不为nil就可以
 @param settingMode 1 stands for setting, 2 stands for reading 1代表设置，2代表读取
 @param settingResult Successful callback after setting 设置后成功的回调
 @param failureResult Failed callback 失败的回调
 */
- (void)veepooSDKSettingScreenDuration:(VPScreenDurationModel *)durationModel settingMode:(NSUInteger)settingMode successResult:(void(^)(VPScreenDurationModel *DurationModel))settingResult failureResult:(void(^)(void))failureResult;

/**
 Set the apnea reminder, this is a reminder that there is only one switch to replace the apnea when the blood oxygen type is 4.
 设置呼吸暂停提醒，这个是血氧类型为4的时候取代呼吸暂停只有一个开关的提醒
 
 @param remindModel Set the apnea reminder model 设置呼吸暂停提醒模型
 @param settingMode 1 stands for setting, 2 stands for reading 1代表设置，2代表读取
 @param successResult success
 @param failureResult failure
 */
- (void)veepooSDKSettingOxygenApneaRemind:(VPOxygenApneaRemindModel *)remindModel settingMode:(NSUInteger)settingMode successResult:(void(^)(VPOxygenApneaRemindModel *oxygenApneaRemindModel))successResult failureResult:(void(^)(void))failureResult;


/// 设备端结束一组运动并产生有效数据时回调
@property (nonatomic, copy) void(^deviceSportDidFinishBlock)(BOOL success);

/**
 Set and read the sport mode
   The normal use of this interface is to ensure that the current state is being operated each time the setting is turned on or off.
 设置和读取运动模式
 此接口正常的使用方式是，每次设置开启或者关闭的时候要确保当前的状态在做操作
 
 @param settingType
 0 is to turn off the sport mode, 1 is to turn on the sport mode, 2 is to read the current device sport mode
 0是关闭运动模式，1是开启运动模式，2是读取当前设备运动模式
 @param runningMode
 For specific reference enumeration, if not multi-motion is given to 0, the way to judge multi-motion is described in the runningType attribute of VPPeripheralModel.
 具体参考枚举, 如果不是多运动给0, 判断多运动的方式见VPPeripheralModel下的runningType属性说明
 @param runningResultBlock
 Set and read the results, The runningType is 0 for not in the sport mode, 1 for the sport mode, 2 for the other busy state, and 3 for the active mode to notify the App when the sport mode ends the connection state. This parameter is only used for reference when reading or setting fails, or in motion. When ending the active report
      settingSuccess Set or read successfully. If it fails, you can refer to the runningType type to see the reason. If the sport mode is already on, turn it back on, it will fail, or the device is doing other operations.
  设置和读取结果， runningType为0代表不在运动模式下，1代表运动模式中，2代表其他忙碌状态,3代表运动模式结束连接状态下主动告知App,此参数只有在读取或者设置失败的时候做参考，或者在运动结束主动上报的时候用
 settingSuccess 设置或读取是否成功，如果失败，可以参考runningType类型来看一下原因，如运动模式已经开启，再次开启，就会失败，或者设备在做其他操作
 */
- (void)veepooSDKSettingDeviceRunning:(int)settingType runMode:(VPDeviceRuningMode)runningMode result:(void(^)(int runningType, BOOL settingSuccess))runningResultBlock;


/**
 Set or read low power
 设置或读取低功耗
 
 @param settingMode
 Set the type, first read first, if you do not read the direct setting on or off may fail
 设置类型, 第一次要先读取, 如果不读直接设置开或关可能会失败
 @param lowPowerResultBlock Return result
 */
- (void)veepooSDKSettingLowPowerSettingMode:(VPSettingFunctionState)settingMode result:(void(^)(VPSettingFunctionCompleteState settingState))lowPowerResultBlock;

//Clear the data, the bracelet will automatically shut down after clearing the data, can not monitor whether the clear is successful, the shutdown will disconnect from the App
//恢复出厂 清除数据，清除数据后手环会自动关机，不能监听是否清除成功，关机后会与App断开连接
- (void)veepooSDKClearDeviceData;

//Reset the device, device will reload, data will not clear. this operation will disconnect.
//复位，设备会重新冷启动一遍，数据不会丢失。会与App断开连接
- (void)veepooSDKResetDeviceData;

// Power Off
// 关机
- (void)veepooSDKPowerOffDevice;

/// 读取已连接设备的RSSI值  ⚠️设备未连接时无效
/// @param block 回调函数
- (void)veepooSDKReadConnectedPeripheralRSSIValue:(VPReadRSSIBlock)block;

/// 清除事件，SDK内部调用（自内部SDK合并新增，V3子类override用）
- (void)clean;

#pragma mark - 设置功能的有无, 特殊开发者使用
- (void)veepooSDKSettingFunction:(VPOperationFuctionType)fuctionType settingType:(VPOperationType)settingType result:(void(^)(VPSettingFunctionCompleteState settingState))settingResult;


#pragma mark - Simple reading method, suitable for stand-alone version, data can be directly extracted from the SDK database after reading, by subclass VPPeripheralManage
#pragma mark 简易的读取方式，适用于单机版本，读取完成之后可直接从SDK的数据库中提取数据，由子类VPPeripheralManage实现

//Start reading all data
//开始读取所有数据（睡眠、计步、心率、血压、血氧值、HRV、血糖等基本数据）
//temperatureType == 5时，本接口包含读取体温数据
- (void)veepooSdkStartReadDeviceAllDataWithReadStateChangeBlock:(void(^)(VPReadDeviceBaseDataState readState, NSUInteger totalDay, NSUInteger currentReadDayNumber, NSUInteger readCurrentDayProgress))readStateChangeBlock;

//Read the step data. Call each time to get the number of steps in the current bracelet, used internally by the SDK.
//读取计步数据 调用每次获取当前手环的步数，SDK内部使用
- (void)veepooSdkSendStepCommand;

/**
 Start reading motion data
 开始读取运动数据
 
 @param readDeviceRunningBlock Read callbacks for successful or failed motion data 读取运动数据成功或者失败的回调
 */
- (void)veepooSDKStartReadDeviceRunningData:(void(^)(VPReadDeviceBaseDataState readState, NSUInteger totalTimes, NSUInteger currentReadTimes, NSUInteger readCurrentTimesProgress))readDeviceRunningBlock;

//Start reading blood oxygen data
//开始读取血氧数据
- (void)veepooSdkStartReadDeviceOxygenData:(void(^)(VPReadDeviceBaseDataState readState, NSUInteger totalDay, NSUInteger currentReadDayNumber, NSUInteger readCurrentDayProgress))readStateChangeBlock;

//Start reading Hrv data
//开始读取Hrv数据
- (void)veepooSdkStartReadDeviceHrvData:(void(^)(VPReadDeviceBaseDataState readState, NSUInteger totalDay, NSUInteger currentReadDayNumber, NSUInteger readCurrentDayProgress))readStateChangeBlock;

/// Start reading Temperature data。This method cannot be unsupported when temperatureType is 5
/// 开始读取体温数据, temperatureType为5时这个方法无法不被支持，使用{@link:veepooSdkStartReadDeviceAllDataWithReadStateChangeBlock:}
- (void)veepooSdkStartReadDeviceTemperatureData:(void(^)(VPReadDeviceBaseDataState readState, NSUInteger totalDay, NSUInteger currentReadDayNumber, NSUInteger readCurrentDayProgress))readStateChangeBlock;

#pragma mark - It is suitable for storing data by itself. It is more flexible in the development process, and the data is stored by itself. It is suitable for data uploading server and multi-account multi-handle development. It is implemented by subclass VPPeripheralAddManage, temporarily not implemented.
#pragma mark 适用于自己存储数据，开发过程中比较灵活，数据自己存储，适用于数据上传服务器和多账号多手环开发，由子类VPPeripheralAddManage实现
//特别说明：VPPeripheralAddManage此代理中设计到字典里边的key最好在自己程序中先写成全局常量，因不涉及到数据库等所以后边可能会根据具体情况改变，自己代码也最好不要获取数据后直接保存，最好自己转一下符合自己公司的key在保存，这样后边SDK改变，对应自己的程序只需要改变全局常量即可了
/**
 Read the count data for a certain day
 读取某一天的计步数据
 
 @param dayNumber 代表哪一天0代表今天，1代表昨天，2代表前天，不能大于VPPeripheralModel中属性saveDays的值
 @param readStepBlock 读取计步的回调，是一个字典，包含计步、距离和卡路里
 */
- (void)veepooSDK_readStepDataWithDayNumber:(NSInteger)dayNumber result:(void(^)(NSDictionary *stepDict))readStepBlock;

/**
 读取某一天的睡眠数据,因数据量比较少，所以没有进度
 
 @param dayNumber 同上 但是睡眠今天应该显示昨天的数据，所以读取睡眠的dayNumber区间应该是【1 saveDays】
 @param readSleepBlock 返回一天的睡眠数据，一天可能有多段睡眠所以是数组，目前结构和数据库中类VPDataBaseOperation的结构一致，可以去参考下
 */
- (void)veepooSDK_readSleepDataWithDayNumber:(NSInteger)dayNumber result:(void(^)(NSArray *sleepOneDayArray))readSleepBlock;

/**
 读取基本数据，一天的详细的计步、心率、血压数据，如每5分钟一次数据
 
 @param dayNumber 代表哪一天0代表今天，1代表昨天，2代表前天，不能大于
 @param maxPackage 一天的数据比较多，每次读取可以从选择的包数读取，如从上一次读取结束的最大包数 + 1 读取，如逻辑简单也可以每次从1开始读取，处理起来简单，增加了手环传输数据量
 @param readBasicDataBlock 返回一天的基本数据，一天多个5分钟或者10分钟所以是数组，目前结构和数据库中类VPDataBaseOperation的结构一致，可以去参考下,因数据比较多所以返回一个一共有多少包，当前读取到多少包了,当前包大于等于总包数，数据读取完成
 */
- (void)veepooSDK_readBasicDataWithDayNumber:(NSInteger)dayNumber maxPackage:(NSInteger)maxPackage result:(void(^)(NSArray *oneDayBasicArray,NSInteger totalPackage, NSInteger currentReadPackage))readBasicDataBlock;

/**
 读取一天的血氧数据 此接口无效
 
 @param dayNumber 代表哪一天0代表今天，1代表昨天，2代表前天，不能大于saveDays
 @param maxPackage 一天的数据比较多，每次读取可以从选择的包数读取，如从上一次读取结束的最大包数 + 1 读取，如逻辑简单也可以每次从1开始读取，处理起来简单，增加了手环传输数据量
 @param readOxygenDataBlock 返回一天的血氧数据，目前结构和数据库中类VPDataBaseOperation的结构一致，可以去参考下,因数据比较多所以返回一个一共有多少包，当前读取到多少包了,当前包大于等于总包数，数据读取完成
 */
- (void)veepooSDK_readOxygenDataWithDayNumber:(NSInteger)dayNumber maxPackage:(NSInteger)maxPackage result:(void(^)(NSArray *oneDayOxygenArray,NSInteger totalPackage, NSInteger currentReadPackage))readOxygenDataBlock;

//读取一天hrv数据，逻辑同血氧读取方式,不可用
- (void)veepooSDK_readHrvDataWithDayNumber:(NSInteger)dayNumber maxPackage:(NSInteger)maxPackage result:(void(^)(NSArray *oneDayHrvArray,NSInteger totalPackage, NSInteger currentReadPackage))readHrvDataBlock;

/**
 获取手环运动数据的CRC
 读取运动模式数据的时候为了重复读取数据，先获取手环运动数据的CRC，获取的array长度是多少就代表手环最多能够存储几组运动数据，如数据内为@[@(128),@(0),@(153698)],数组内的数据为NSNumber类型，数组长度为3，手环上最多存储3组数据，读取第几组就用数组的下标读取，如0 1 2 ，数据为0的位置如@(0)，这块里没有数据，要直接跳过，每次获取完crc数据后要和本地的运动模式数据对比，如果返回的crc在本地存在就不用读取直接跳过，第一组和第二组不用读取，那直接用数据的最后下标2去读取就可以了,比如第一组和第三组都要读取，那就调用两次获取运动数据的接口，要读取完一组后在去读取，（切记不要一组没有读取完毕，就直接读取下一组）
 
 @param readDeviceRunningCrcBlock 获取CRC数据后的回调
 */
- (void)veepooSDK_readDeviceRunningCrcResult:(void(^)(NSArray *crcValues))readDeviceRunningCrcBlock;


- (void)veepooSDK_readDeviceRunningDataWithBlockNumber:(NSInteger)blockNumber result:(void(^)(NSDictionary *runningDataDict,NSInteger totalPackage, NSInteger currentReadPackage))readDeviceRunningDataBlock;


/// 读取自动测量的体温数据
/// temperatureType类型为5时，不支持本接口，使用{@link: veepooSDK_readBasicDataWithDayNumber:}
/// @param dayNumber 代表哪一天0代表今天，1代表昨天，2代表前天，不能大于saveDays
/// @param maxPackage 一天的数据比较多，每次读取可以从选择的包数读取，仅当天有效
/// @param readDeviceTemperatureDataBlock 回调函数
- (void)veepooSDK_readDeviceAutoTestTemperatureDataWithDayNumber:(NSInteger)dayNumber maxPackage:(NSInteger)maxPackage result:(void (^)(NSArray *oneDayTempDataArray ,NSInteger totalPackage, NSInteger currentReadPackage))readDeviceTemperatureDataBlock;

#pragma mark - Dial Channel
// SDK 内部使用
- (void)veepooSDK_peripheralIsReadyToSendWriteWithoutResponseBlock:(void(^)(CBPeripheral *peripheral))block;

/// 表盘设置和读取接口
/// @param model 模式
/// @param dialType 类型
/// @param photoDialModel 照片表盘的模型 仅在 VPDialChannelModelSetupPhotoDial 模式下需要
/// @param result 回调函数，VPDialChannelModelSetupPhotoDial 模式下无效 不同的模式使用不同的模型
/// @param transformProgress 传输进度回调函数
- (void)veepooSDK_dialChannelWithChannelModel:(VPDialChannelModel)model
                                     dialType:(VPDeviceDialType)dialType
                               photoDialModel:(VPPhotoDialModel *)photoDialModel
                                       result:(void (^)(VPPhotoDialModel *photoDialModel, VPDeviceMarketDialModel *deviceMarketDialModel, NSError *error))result
                            transformProgress:(void (^)(double progress))transformProgress;

#pragma mark - search device function

/// 手机查找手环功能
/// @param open 开启or关闭
/// @param result 设备状态回调
- (void)veepooSDK_searchDeviceFuntionWithState:(BOOL)open result:(void (^)(BOOL open, VPSearchDeviceFunctionState state))result;

#pragma mark - gps 和 诵经

/// GPS和时区设置
/// @param model 传入的模型
/// @param result 结果，state 为0表示不支持，1成功 2失败
- (void)veepooSDK_setDeviceGPSAndTimezoneWithModel:(VPDeviceGPSModel *)model result:(void (^)(NSInteger state))result;


/// 诵经计数数据读取
/// @param timestamp 时间戳 读取哪个时间戳之后的数据
/// @param result 诵经结果 单包或多包
- (void)veepooSDK_readHadjCountWithTimestamp:(long)timestamp result:(void (^)(VPDeviceHadjCountModel *model))result;



/// 克尔白经纬度设置
/// @param model 传入的模型
/// @param result 结果 0表示不支持 1表示成功 2代表失败
- (void)veepooSDK_setKAABAGPSWithModel:(VPDeviceKAABAGPSModel *)model result:(void (^)(NSInteger state))result;


/// 设备克尔白经纬度实际上报
/// @param open 开启/关闭 上报
/// @param result 回调
- (void)veepooSDK_readDeviceRTGPSDataWithState:(BOOL)open result:(void (^)(BOOL start, VPDeviceKAABAGPSModel *model))result;


/// 读取设备星历信息
/// @param result 回调
-(void)veepooSDK_readDeviceAGPSDataResult:(void (^)(VPAGPSDataModel *model))result;

/// 获取星历传输的星历文件 -- 网络请求
- (void)veepooSDK_getAGPSFileUrl:(void(^_Nullable)(NSURL *fileUrl, NSURLResponse * _Nullable response ,NSError * _Nullable error))result ;


/// 星历数据传输V1 先通过 peripheralModel.agpsFunction 判定是否支持AGPS功能 -- 建议使用 - 带传输完成回调,传输完成后读取星历数据
/// @param fileUrl 星历文件（rtcm 格式）
/// @param timestamp 星历文件生成时间戳（网站获取）
/// @param result 结果，使用UI传输的方式所以 error有用
/// @param transformProgress 数据传输进度
/// @param transformCompleted 数据传输完成
- (void)veepooSDK_AGPSTransformV1WithFileUrl:(NSURL *_Nullable)fileUrl
                                 timestamp:(long)timestamp
                                      result:(void (^_Nullable)(NSError * _Nullable error))result
                           transformProgress:(void (^_Nullable)(double progress))transformProgress transformCompleted:(void (^_Nullable)(void))transformCompleted;

/// AGPS数据传输 先通过 peripheralModel.agpsFunction 判定是否支持AGPS功能
/// @param fileUrl 星历文件（rtcm 格式）
/// @param timestamp 星历文件生成时间戳（网站获取）
/// @param result 结果，使用UI传输的方式所以 photoDialModel和deviceMarketDialModel无效，仅error有用
/// @param transformProgress 数据传输进度
- (void)veepooSDK_AGPSTransformWithFileUrl:(NSURL *_Nullable)fileUrl
                                 timestamp:(long)timestamp
                                    result:(void(^_Nullable)(VPPhotoDialModel * _Nullable photoDialModel, VPDeviceMarketDialModel * _Nullable deviceMarketDialModel, NSError * _Nullable error))result
                         transformProgress:(void (^_Nullable)(double progress))transformProgress;


/// 设备主动要求APP(SDK)下发GPS数据  调用示例可参考SDK配套的Demo
/// @param block  回调函数，自身包含一个block参数，下发时使用这个参数进行下发
/// state 0x01 表示设备要求App 开始 下发GPS数据
///     0x02 表示设备要求App 结束 下发GPS数据
///
/// 嵌套的block
/// ackState 同 state 状态一致
/// GPSState  0x01 表示App GPS状态正常，model 的数据有效，可定时下发GPS数据
///         0x02 表示App GPS信号弱， model的数据有效
///         0x03 表示App GPS权限未开启， model的数据无效，SDK不会触发下发数据操作
/// model 海拔高度(altitude) 属性无效，其它属性有效
- (void)veepooSDK_sendGPSDataToDeviceWithBlock:(void(^)(NSInteger state, void(^ _Nullable sendTask)(NSInteger ackState, NSInteger GPSState, VPDeviceGPSModel * _Nullable model)))block;

#pragma mark - 体温功能

/// 手动测量体温
/// @param start 开启/关闭
/// @param result 回调函数
///   state 表示状态
///   enable 参数表示设备是否正忙
///   progress表示测量进度
///   tempValue表示体温值的10倍(单位摄氏度)
///   originalTempValue 表示原始温度值的10倍(单位摄氏度)，对应H Band中的体表温度
- (void)veepooSDK_temperatureTestStart:(BOOL)start
                                result:(void (^_Nullable)(VPTemperatureTestState state, BOOL enable, NSInteger progress, NSInteger tempValue, NSInteger originalTempValue))result;


#pragma mark - G15功能


/// 界面更换
/// @param image 所需更换的图片
/// @param type 更换类型
/// @param result   结果回调
/// @param transformProgress 传输进度回调
- (void)veepooSDK_G15TransformWithImage:(UIImage *_Nullable)image
                                   type:(VPG15DialViewTransformType)type
                                 result:(void (^_Nullable)(id _Nullable responseObject, NSError * _Nullable error))result
                      transformProgress:(void (^_Nullable)(double progress))transformProgress;

/// 二维码文本信息传输
/// @param model 二维码信息
/// @param result 结果回调
- (void)veepooSDK_G15QRCodeInfoWithModel:(VPG15QRCodeInfoModel *_Nullable)model
                                  result:(void (^_Nullable)(BOOL success, NSError * _Nullable error))result;

/// ECG 常开模式下 ECG值 与 波形 更新监听
/// 设备有值返回则会触发result回调
/// 如果不想建立监听，请传nil
/// @param result 结果回调
/// @param ecgDataResult 波形数据结果回调
- (void)veepooSDK_G15ECGValueMonitor:(void (^_Nullable)(NSInteger ecgValue, NSString * _Nullable dateStr))result ecgDataResult:(void (^_Nullable)(NSArray<NSNumber *> * _Nullable ecgDatas))ecgDataResult;

#pragma mark - RR逐跳原始数据读取

/// RR逐跳原始数据读取，每分钟产生1块数据，每块数据触发一次result回调，请自行作数据存储
/// 差异化读取，可自行控制blockNumber，减少数据被重复读取的次数
/// @param dayNumber  代表哪一天 0代表今天，1代表昨天，2代表前天 设备只支持3天数据读取
/// @param blockNumber  表示从哪一块数据开始读  从1开始，如传1，则表示读取从1及之后产生的数据      备注：1分钟产生一块数据，一天60*24块
/// @param result 结果回调，responseObject为VPRRIntervalDataModel对象，如果error不为空，表示失败。responseObject与progress 仅在error为空时有效
- (void)veepooSDK_readRRIntervalDataWithDayNumber:(NSInteger)dayNumber blockNumber:(NSInteger)blockNumber result:(void (^_Nullable)(id _Nullable responseObject, NSProgress *progress, NSError * _Nullable error))result;

#pragma mark - 打开设备BT开关

/// 打开设备的BT开关，如果设备与手机系统未配对，会触发配对请求。
/// BT的连接状态统一使用 {@link VPBTConnectStateChangeBlock} 进行判断
- (void)veepooSDK_openDeviceBTSwitch;

/// 设置设备的BT多媒体开关开启或关闭，如果是开启 && BT 未开启，会同时开启 BT 功能 {@link: veepooSDK_openDeviceBTSwitch}
/// BT的连接状态统一使用 {@link VPBTConnectStateChangeBlock} 进行判断
- (void)veepooSDK_setDeviceBTWithMediaSwitch:(BOOL)mediaSwitch;

#pragma mark - 多导心电测量接口

/// 开启/结束测量多导心电，只有支持这个项目才会触发代理的相应接口
/// - Parameter start: 是否开启
- (void)veepooSDK_ECGMultiLeadTestWithStart:(BOOL)start;

#pragma mark - G08W定制项目适用，非该项目调用下方接口无回调

/// G08W项目PPG原始信号订阅
/// - Parameter result: 回调结果，type[0,1,2]分别是[绿光，红光，红外]
- (void)veepooSDK_G08WProjectPPGSubscribe:(void (^)(int type, NSArray<NSNumber *> *valueArr))result;


/// 读取、设置数据警报，不可以与心率警报接口共用{@link: veepooSDKSettingDeviceHeartAlarmWithHeartAlarmModel:settingMode:successResult:failureResult:}
/// - Parameters:
///   - opCode: 操作类型，0是关闭，1是开启，2是读取
///   - type: 类型 [0,1,2,3] 分别是 ["心率报警", "血压(只针对收缩压)报警", "体温过高", "血氧过低"]
///   - upper: 上限值，血氧过低警报无效
///   - floor: 下限值，体温过高警报无效
- (void)veepooSDK_G08WProjectDataAlertWithOpCode:(int)opCode type:(int)type upper:(int)upper floor:(int)floor;

/// 数据警报读取和设置后的回调函数
/// - Parameter result: 结果回调
- (void)veepooSDK_G08WProjectDataAlertSubscribe:(void (^)(int type, int upper, int floor, bool open, NSError *error))result;

#pragma mark - 脉冲磁疗

/**
 定制功能-磁疗功能(非所有项目支持)
 回调使用 {@link:veepooSDK_pulseResultSubscribe:}，不支持该功能的设备回调无响应
 - Parameters:
 - open: 是否开启
 - type: 类型 0表示脉冲磁疗(辅助睡眠) 1表示常规磁疗
 - minute: 持续分钟时间 (1-15)，默认1
 - level: 档位强度 (1-7)，默认1
 
 Custom function-Magnetic therapy function(Not all projects supported)
 callback use {@link:veepooSDK_pulseResultSubscribe:}，the callback does not trigger if the device does not support this function
 - Parameters:
 - open: whether to open
 - type: Type 0 indicates pulsed magnetic therapy (sleep aid) and 1 indicates conventional magnetic therapy
 - minute: duration in minutes (1-15), default 1
 - level: gear strength (1-7), default 1
 */
- (void)veepooSDK_setPulseAction:(BOOL)open type:(int)type minute:(int)minute level:(int)level;

/**
 磁疗功能的响应回调
 - Parameter result: 响应回调
 - state: 操作类型
 - isDeviceChange: 是否为设备端主动上报
 - respType: 设备端响应类型
 - type: 类型 0表示脉冲磁疗(辅助睡眠) 1表示常规磁疗
 - level: 档位强度 (1-7)，默认1
 
 Callback of magnetic therapy function
 - Parameter result: callback
 - state: Pulse state
 - isDeviceChange: Whether device change
 - respType: Response type of the device
 - type: Type 0 indicates pulsed magnetic therapy (sleep aid) and 1 indicates conventional magnetic therapy
 - level: gear strength (1-7), default 1, value will change when device change
 */
- (void)veepooSDK_pulseResultSubscribe:(void (^)(VPDevicePulseState state, BOOL isDeviceChange, VPDevicePulseResponceType respType, int type, int level))result;

#pragma mark - JM19A定制项目适用，非该项目调用下方接口无回调

/// 原始数据订阅-注意在合适的时机取消订阅,否则其它测量可能会产生异常
/// - Parameter result: 回调结果，type[0,1,2]分别是[ppg1，ppg2，ppg3]
- (void)veepooSDK_JM19AProjectTCMPPGADCSubscribe:(void (^)(int type, NSArray<NSNumber *> *valueArr))result;

/// TCM测量开启与否
/// - Parameters:
///   - start: 开启/关闭
///   - testResultBlock: 结果回调
- (void)veepooSDK_JM19AProjectTCMTestWithStart:(BOOL)start
                                    testResult:(void(^)(VPTestECGState state, NSUInteger progress, VPTCMTestDataModel *))testResultBlock;

#pragma mark - 手动测量数据

/// 读取设备手动测量存储的数据
/// - Parameters:
///   - timestamp: 秒级时间戳，只返回时间戳之后的数据
///   - dataType: 需要返回的数据类型
///   - result: 结果回调
- (void)readManualTestDataWithTimestamp:(uint32_t)timestamp
                               dataType:(VPManualTestDataType)dataType
                                 result:(void(^)(VPManualTestDataModel *))result;


///文本传输
/// - Parameters:
///   - msg: 传输的文本
///   - sendResult: 结果回调
-(void)veepooSDKSendStartTransmissionMessage:(NSString*)msg AndResult:(void(^_Nonnull)(NSError * _Nullable error))sendResult;

//图片传输
/// - Parameters:
///   - image: 传输的图片
///   - sendResult: 结果回调
///   - progress: 传输进度回调
-(void)veepooSDKSendStartTransmissionImage:(UIImage*_Nullable)image andResult:(void(^_Nonnull)(NSError * _Nullable error))sendResult andProgress:(void(^_Nonnull)(double progress))progress;


//查询设备支持可传输图片的信息
/// - Parameters:
///   - sendResult: 结果回调
-(void)veepooSDKSendCheckDeviceSupportImageInfoAndResult:(void(^_Nonnull)(VPImageTransmissionModel * _Nonnull model))sendResult;


#pragma mark JH58项目定制功能

//获取测试模式开关状态
/// - Parameters:
///   - sendResult: 结果回调 state 测试模式 VPJH58MeasurementModeStateOff:全关 VPJH58MeasurementModeStateModeOne:模式1开 VPJH58MeasurementModeStateModeTwo:模式2开
-(void)veepooSDK_JH58GetMeasurementMode:(void(^_Nonnull)(VPJH58MeasurementModeState state))sendResult;


//设置测试模式开关状态
/// - Parameters:
///   - state: 测试模式 VPJH58MeasurementModeStateOff:全关 VPJH58MeasurementModeStateModeOne:模式1开 VPJH58MeasurementModeStateModeTwo:模式2开
///   - sendResult: 结果回调
-(void)veepooSDK_JH58SetMeasurementMode:(VPJH58MeasurementModeState)state andResult:(void(^_Nullable)(NSError * _Nullable error,VPJH58MeasurementModeState state))sendResult;

//监听设备测试模式开关变化状态上报 - 设备修改主动上报,APP修改不触发
/// - Parameters:
///   - state: 测试模式 VPJH58MeasurementModeStateOff:全关 VPJH58MeasurementModeStateModeOne:模式1开
-(void)veepooSDK_JH58MonitorMeasurementMode:(void(^_Nonnull)(VPJH58MeasurementModeState state))sendResult;

//读取原始数据
/// - Parameters:
///   - state 测试模式 VPJH58MeasurementModeStateModeOne:获取模式1的 VPJH58MeasurementModeStateModeTwo:获取模式2的
///   - timestamp:获取这个时间戳以后的数据,为0就是所有数据
///   - progressBlock:进度回调 group:第几组 DT:一组内第几包 DTS:一组内总包数
///   - sendResult:结果回调
-(void)veepooSDK_JH58GetPPGAndAccelerationRawDataWithMeasurementMode:(VPJH58MeasurementModeState)state andTimestamp:(NSTimeInterval)timestamp andProgress:(void(^_Nullable)(NSInteger group,NSInteger DT ,NSInteger DTS))progressBlock andResult:(void(^_Nullable)(NSError * _Nullable error,NSMutableArray<VPJH58PPGAccelerationModel*> * _Nullable array))sendResult;


//向设备请求实时传输
/// - Parameters:
///   - open :YES 请求开启 NO:请求关闭
///   - sendResult:结果回调
-(void)veepooSDK_JH58ReqRealTimeTransmission:(BOOL)open andResult:(void(^_Nullable)(BOOL success))sendResult;


//响应设备实时传输请求
/// - Parameters:
///   - agree :YES:同意开启,NO:拒绝开启
///   - sendResult:结果回调
-(void)veepooSDK_JH58ResDeviceRealTimeTransmission:(BOOL)agree;


//监听设备请求实时传输
/// - Parameters:
///   - sendResult:结果回调 YES:请求开启 NO:请求关闭
-(void)veepooSDK_JH58MonitorDeviceReqRealTimeTransmission:(void(^_Nullable)(BOOL open))sendResult;


//监听设备实时传输PPG数据
/// - Parameters:
///   - sendResult:结果回调
-(void)veepooSDK_JH58MonitorRealTimeTransmissionPPGData:(void(^_Nullable)(NSMutableArray * _Nullable array))sendResult;


//监听设备实时传输加速度数据
/// - Parameters:
///   - sendResult:结果回调
-(void)veepooSDK_JH58MonitorRealTimeTransmissionAccelerationData:(void(^_Nullable)(NSMutableArray <VPAccelerationModel*> * _Nullable array))sendResult;

// 主动开启测量
/// - Parameters:
///   - sendResult:结果回调
- (void)veepooSDK_JH58ActiveTestPPGAndAcceleration:(VPJH58ActiveMeasurementState)state andResult:(void(^_Nullable)(VPJH58ActiveMeasurementResultState state))sendResult;

// 开启测量后数据上报
/// - Parameters:
///   - sendResult:结果回调
- (void)veepooSDK_JH58ActiveTestPPGAndAccelerationReport:(void(^_Nullable)( NSMutableArray<VPJH58PPGAccelerationModel*> * _Nullable array))sendResult;

#pragma mark 微体检(定制项目)

//开启/关闭微体检
/// - Parameters:
///   - open:YES 开启 NO 关闭
///   - progressResult :进度回调
///   - failResult :失败回调
///   - successResult :结束成功回调
///   - heartRateBlock: 测量中心率数据回调
///   - ppgBlock: 测量中PPG数据回调
-(void)veepooSDKMicroTestOpenState:(BOOL)open andProgress:(void(^_Nullable)(int progress))progressResult andFail:(void(^_Nullable)(NSError * _Nullable error))failResult andSuccess:(void(^_Nullable)(BOOL endState,VPMicroTestModel * _Nullable miniCheckModel))successResult andHeartRate:(void(^_Nullable)(int heartRateStatus))heartRateBlock andPPG:(void(^_Nullable)(NSMutableArray * _Nullable ppgArray))ppgBlock;


//获取微体检手动测量数据
/// - Parameters:
///   - timestamp:秒级时间戳，只返回时间戳之后的数据
///   - sendBlock :结果回调
-(void)veepooSDKMicroTestManualMeasurement:(NSTimeInterval)timestamp andPPG:(void(^_Nullable)(NSMutableArray<VPManualMeasurementMicroTestModel*> * _Nullable microTestArray))sendBlock;


//合镁ZT163定制项目
// 设置设备常灭屏
/// - Parameters:
///   - open:YES:开启常灭屏,NO:关闭常灭屏
///   - sendResult :结果回调
- (void)veepooSDK_ZT163SetDeviceAlwaysOffScreen:(BOOL)open andResult:(void(^_Nullable)(BOOL success))sendResult;

// 获取设备常灭屏功能状态
/// - Parameters:
///   - sendResult :结果回调
- (void)veepooSDK_ZT163GetDeviceAlwaysOffScreenState:(void(^_Nullable)(VPZT163AlwaysOffScreenFunc state))sendResult;

#pragma mark - 压力功能

/// 手动测量压力
/// - Parameters:
///   - start: 开启/关闭
///   - result: 回调函数
- (void)veepooSDK_stressTestStart:(BOOL)start
                           result:(void (^_Nullable)(VPDeviceStressTestState state, NSInteger progress, NSInteger stress))result;

#pragma mark - 健康辅助功能控制

/// 读取健康辅助功能支持的列表类型
/// - Parameter result: 健康辅助功能列表回调
- (void)veepooSDK_readFuncAssessment:(void (^_Nullable)(NSArray<VPHealthFunctionModel *> *_Nullable))result;

/// 设置健康辅助功能，开启或关闭
/// - Parameters:
///   - type: 对应类型，从peripheralModel获取VPFuncAssessmentType
///   - open: 开启或关闭
///   - result: 结果，成功或失败
- (void)veepooSDK_setFuncAssessmentWithType:(VPFuncAssessmentType)type open:(BOOL)open result:(void(^_Nullable)(BOOL))result;

#pragma mark - 皮电功能

/// - Parameters:
///   - start:YES 开启 NO 关闭
///   - progress :进度回调
///   - testResult :结束成功回调
- (void)veepooSDKTestGSRStart:(BOOL)start
                     progress:(void(^_Nullable)(NSProgress * _Nullable progress))progress
                   testResult:(void(^_Nullable)(VPDeviceGSRState state, VPGSRResultModel * _Nullable model))testResult;

#pragma mark 微体检(公版)

//开启/关闭微体检
/// - Parameters:
///   - open:YES 开启 NO 关闭
///   - progressResult :进度回调
///   - result :结束成功回调
-(void)veepooSDK_healthGlanceTestStart:(BOOL)start andProgress:(void(^_Nullable)(NSInteger progress))progressResult andResult:(void(^_Nullable)(VPDeviceHealthGlanceState state,VPHealthGlanceTestModel * _Nullable healthGlanceModel))result;

#pragma mark - AI功能

//监听设备AI功能使用情况
- (void)veepooSDK_aiFuncOpusDataSubscribe:(void (^_Nullable)(VPCurrentAIFunctionType, NSData * _Nullable opusData))result;

// 发送语音转成文字的结果给设备
/// - Parameters:
///  - resultStr: 结果文字
- (void)veepooSDK_aiFuncSendSpeechConvertWithTextResult:(NSString *_Nullable)resultStr;

// 发送AI回答的结果给设备
/// - Parameters:
///  - resultStr: 结果文字
- (void)veepooSDK_aiFuncSendChatAnswerWithTextResult:(NSString *_Nullable)resultStr;

// 监听设备触发AI再次回答
/// - Parameters:
///  - askBlock: 结果文字
- (void)veepooSDK_aiFuncReceiveAnswerAgainSubscribe:(void (^_Nullable)(NSString *_Nullable))askBlock;

/// AI表盘 监听收到了设备获取图片
/// - Parameters:
///  - result: lastAsk:结果文字,style:图片风格
- (void)veepooSDK_aiFuncCanGetImageActionSubscribe:(void (^_Nullable)(NSString * _Nullable lastAsk, NSInteger style))result;

/// 发送AI表盘预览图
/// /// - Parameters:
///  - imageData: 图片转成NSData
- (void)veepooSDK_aiFuncSendImageData:(NSData *_Nullable)imageData;

/// 监听设备触发发送AI表盘
///  - result: start:是否开始,success:是否成功 image:发送的图片
- (void)veepooSDK_aiFuncImageTransformResultSubscribe:(void (^_Nullable)(BOOL start, BOOL success, UIImage * _Nullable image))result;

/// APP端AI流程异常主动下发中断，如网络异常，敏感词等
/// - Parameter type: 异常类型
- (void)veepooSDK_aiFuncProcessAnomalyWithType:(VPAIFunctionTaskStatusType)type;

/// 外部网络状态变更，赋值，保证AI流程在无网络情况下能正确结束和相应
/// - Parameter status: 网络状态
- (void)veepooSDK_aiFuncAINetworkStatus:(VPAINetworkStatus)status;

/// 各种异常情况，App主动下发【终止交互】指令
- (void)veepooSDK_aiFuncSendEndInteractionData;

/// APP 外部是否正在同步数据中
- (void)veepooSDK_aiFuncAppIsReadingHealthData:(BOOL)reading;

#pragma mark - 4G功能
/// 读取 4G 设备配置信息
- (void)veepooSDK_read4GDeviceConfigInfoSubscribe:(void (^_Nullable)(BOOL isReadAckInfo, VP4GFunctionConfigurationInfoModel * _Nullable deviceConfigInfo))result;
/// 发送 4G 设备信息核准成功
- (void)veepooSDK_sendVerifyInfoSucc;
/// 绑定设备
/// - Parameter account: App 账号
/// - Parameter password: App 随机生成的密码
/// - Parameter callback: 绑定结果
- (void)veepooSDK_bind4GDeviceAccount:(NSString *_Nullable)account password:(NSString *_Nullable)password callback:(void (^_Nullable)(BOOL isSucc))result;

/// 绑定设备，发送 App 账号是否在设备端生效
/// - Parameter state: 生效状态 （0 无效、1 有效）
/// - Parameter callback: 修改结果
- (void)veepooSDK_modifyAccountValidState:(NSInteger)state callback:(void (^_Nullable)(BOOL isSucc))result;

/// 修改移动网络开关启用状态
/// - Parameter state: 开启状态
/// - Parameter callback: 修改结果
- (void)veepooSDK_modify4GSwitchEnableState:(NSInteger)state callback:(void (^_Nullable)(BOOL isSucc))result;

/// 修改移动数据同步开关启用状态
/// - Parameter state: 开启状态
/// - Parameter callback: 修改结果
- (void)veepooSDK_modify4GSyncSwitchEnableState:(NSInteger)state callback:(void (^_Nullable)(BOOL isSucc))result;

/// 修改设备数据上报间隔时间
/// - Parameter time: 时间间隔
/// - Parameter callback: 修改结果
- (void)veepooSDK_modifySyncTimeInterval:(NSInteger)time callback:(void (^_Nullable)(BOOL isSucc))result;

/// 修改设备MQTT配置
/// - Parameter host: IP
/// - Parameter port: 端口
/// - Parameter callback: 修改结果
- (void)veepooSDK_modifyMQTTConfig:(NSString *_Nullable)host port:(NSInteger)port callback:(void (^_Nullable)(BOOL isSucc))result;

#pragma mark - 运动控制

/// 新运动数据读取接口是否正在进行（内部判断，避免与老接口重复处理同一包数据）
- (BOOL)veepooSDK_isReadingNewSportData;

/// 读取设备存储的运动模式数据CRC列表
/// - Parameter result: CRC数组回调，NSNumber 的类型是 uint16
- (void)readDeviceSportCRCArr:(void(^_Nullable)(bool success, NSArray<NSNumber *> * _Nullable))result;

/// 读取给定CRC列表的运动模式详情数据
/// - Parameters:
///   - crcArr: CRC列表，由读取接口获取，并在应用层过滤已经读取的CRC
///   - result: 读取结果回调
- (void)readDeviceSportWithCRC:(NSArray<NSNumber *> *_Nullable)crcArr result:(void(^_Nullable)(NSArray<VPDeviceSportModel *> * _Nullable, NSArray<VPDeviceSportWithGPSModel *> * _Nullable))result;

/// 读取当前设备的运动状态
- (void)veepooSDK_readDeviceSportState;

/// 订阅当前设备运动状态的变更接口
/// - Parameter result: callback
- (void)veepooSDK_deviceSportRunninStateSubscribe:(void (^_Nullable)(VPSportControlRunState))result;


/// 订阅当前设备运动信息的变更接口
/// - Parameter result: callback
- (void)veepooSDK_deviceSportInfoSubscribe:(void (^_Nullable)(VPDeviceSportControlModel *_Nullable))result;

/// 运动模式控制接口
/// - Parameters:
///   - code: 操作符
///   - type: 运动模式类型
- (void)veepooSDK_deviceSportControlWithCode:(VPDeviceSportControlOpCode)code type:(VPDeviceRuningMode)type;

/// 订阅当前设备App运动信息的变更接口 (注意 VPDeviceSportControlModel返回的数据只有心率有效,其他都是无数据)
/// - Parameter result: callback
- (void)veepooSDK_appSportInfoSubscribe:(void (^_Nullable)(VPDeviceSportControlModel *_Nullable))result;

#pragma mark QH15 亲情守护功能

/// 设置安全守护状态
/// - Parameters:
///     - isOpen: YES:开启 NO:关闭
///     - time: UTC时间戳
///     - result: callback
- (void)veepooSDK_QH15SetProtectionOpen:(BOOL)isOpen callBack:(void(^_Nullable)(VPQH15SetProtectionFuncAckState ackState))result;

/// 监听安全守护状态通知
/// - Parameters:
///     - result: callback
- (void)veepooSDK_QH15ProtectionResultSubscribe:(void(^_Nullable)(BOOL isOpen, uint32_t time))result;

/// 监听GNSS实时位置数据通知
/// - Parameters:
///     - result: callback
- (void)veepooSDK_QH15SecurityProtectionLocationResultSubscribe:(void(^_Nullable)(VPQH15SPType type, VPQH15SecurityProtectionModel * _Nullable locationModel))result;

/// 辅助信息配置，用以提升设备定位速度与精准度
/// - Parameter model: 位置模型
- (void)veepooSDK_QH15SendSecurityProtectionLocation:(VPQH15SecurityProtectionModel * _Nullable)model;

#pragma mark JE136P定制中医数据下发

/// Parameters:
///     - model: 下发的数据模型
///     - result: callback
- (void)veepooSDK_JE136PSendTCMCustomData:(VPJE136PTCMModel *_Nullable)model callBack:(void(^_Nullable)(uint32_t time))result;

/// HRV测量
/// Parameters:
///     - state: YES:开始 NO:关闭
///     - result: callBack
- (void)veepooSDK_HRVTest:(BOOL)state callBack:(void(^_Nullable)(int con, VPTestHRVState ack, int hrvValue))result;
/// 如果调用系统方法断开蓝牙有时没生效,可以先调用这个方法
- (void)disconnectPhone;


#pragma mark QX17 匹克球定制接口
/// 开启数据采集流
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_QX17StartDataAcquisition:(void(^_Nullable)(VPQX17DataAcqSetResult resultCode))result;

/// 关闭数据采集流
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_QX17StopDataAcquisition:(void(^_Nullable)(VPQX17DataAcqSetResult resultCode))result;

/// 继续数据采集流
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_QX17ContinueDataAcquisition:(void(^_Nullable)(VPQX17DataAcqSetResult resultCode))result;

/// 监听设备实时数据采集开启状态
/// - Parameters:
///     - result: callback
- (void)veepooSDK_QX17DataAcquitionStateSubscribe:(void(^_Nullable)(VPQX17DataAcqState dataAcqState))result;

/// 监听 IMU 实时数据通知
/// - Parameters:
///     - result: callback
- (void)veepooSDK_QX17IMUResultSubscribe:(void(^_Nullable)(NSArray<VPQX17IMUModel *> * _Nullable imuDatas))result;

/// 监听 GPS 实时数据通知
/// - Parameters:
///     - result: callback
- (void)veepooSDK_QX17GPSResultSubscribe:(void(^_Nullable)(NSArray<VPQX17GPSModel *> * _Nullable gpsDatas))result;

/// 监听心率实时数据通知
/// - Parameters:
///     - result: callback
- (void)veepooSDK_QX17HeartRateResultSubscribe:(void(^_Nullable)(NSArray<VPQX17HeartRateModel *> * _Nullable heartDatas))result;

/// 振动马达控制
/// - Parameters:
///   - mode : 振动模式
///   - duration : 自定义时长，单位为 10 毫秒，取值范围：0 到 255
///   - callback : 结果回调
- (void)veepooSDK_QX17SetVibrationMode:(VPQX17VibrationMode)mode
                              duration:(NSInteger)duration
                              callback:(void(^_Nullable)(VPQX17VibrationModeSetResultCode resultCode))result;

- (void)enterZKDfu;


- (void)sendZKDFU:(NSData*_Nullable)data;

- (void)zkReceiveData:(void(^_Nullable)(NSData * _Nullable data))receive zkCanSendNextAction:(void(^_Nullable)(void))canSend zkDidEnable:(void(^_Nullable)(void))enable;


#pragma mark QH15定制健康数据下发
/// - Parameters:
///   - model : 健康数据
///   - callback : 结果回调
- (void)veepooSDK_QH15SetHealthData:(VPQH15HealthDataModel *_Nullable)model callback:(void(^_Nullable)(BOOL success))result;

/// QH15定制读取上次设置健康数据时间戳
/// - Parameters:
///   - callback : 结果回调
- (void)veepooSDK_QH15GetHealthDataTimestamp:(void(^_Nullable)(uint32_t timestamp))result;

/// QH15定制读取当前的计步数据
/// - Parameters:
///   - callback : 结果回调
- (void)veepooSDK_QH15ReadStepData:(void(^_Nullable)(VPQH15StepDataModel * _Nullable model))result;

/// QH15定制设置当前健康目标达标事件到设备
/// - Parameters:
///   - callback : 结果回调
- (void)veepooSDK_QH15SetComplianceEvent:(AchievementType)type callback:(void(^_Nullable)(BOOL success))result;


#pragma mark 提醒事件

/// 监听提醒事件主动上报
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_listenReminderEventReport:(void (^_Nullable)(NSArray<VPReminderEventModel *> * _Nullable array))result;


/// 读取历史提醒事件
/// - Parameters:
///   - type: 事件类型
///   - time: 时间戳 (设备上报大于等于该时间戳的事件)
///   - result : 结果回调
- (void)veepooSDK_readHistoricalDataReminderEvents:(VPReminderEventType)type andTime:(uint32_t)time callBack:(void (^_Nullable)(NSArray<VPReminderEventModel *> * _Nullable array))result;

/// 主动触发消息提醒事件(仅用于测试)
- (void)veepooSDK_triggerReminderEvent;

/// 读取设备IMEI信息
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_readIMEIInfo:(void (^_Nullable)(NSString *_Nullable))result;


/// 梅脱测量
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_metTest:(BOOL)state callBack:(void(^_Nullable)(int con, VPTestMetState ack, int progress,int hrvValue))result;



/// 情绪测量
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_emotionTest:(BOOL)state callBack:(void(^_Nullable)(int con, VPTestEmotionState ack, int progress,NSInteger value))result;


/// 疲劳度测量
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_fatigueLevelTest:(BOOL)state callBack:(void(^_Nullable)(int con, VPTestFatigueLevelState ack, int progress,int value))result;


/// 读取健康灯状态
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDKReadHealthLightStatus:(void(^_Nullable)(VPHealthLightStatusType type))result;

/// 设置健康灯状态
/// - Parameters:
///   - type : 状态
///   - result : 结果回调
- (void)veepooSDKSetHealthLightStatus:(VPHealthLightStatusType)type callBack:(void(^_Nullable)(BOOL result, VPHealthLightStatusType type))result;

/// 监听健康灯状态变化
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDKListenHealthLightStatus:(void(^_Nullable)(VPHealthLightStatusType type))result;


#pragma mark JH151 ECG 单导测试时长

/// JH151-设置ECG单导测量时长
/// - Parameters:
///   - duration : 单导测量时长，单位秒（2字节，范围 0~65535，如 30/60/180）
///   - result : 结果回调，success 为设置是否成功，duration 为设备回显的当前值
- (void)veepooSDK_JH151SetECGSingleLeadTestDuration:(NSUInteger)duration callBack:(void(^_Nullable)(BOOL success, NSUInteger duration))result;

/// JH151-读取ECG单导测量时长
/// - Parameters:
///   - result : 结果回调，success 为读取是否成功，duration 为当前单导测量时长（秒）
- (void)veepooSDK_JH151ReadECGSingleLeadTestDuration:(void(^_Nullable)(BOOL success, NSUInteger duration))result;


#pragma mark SN码

/// 读取SN码
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_JH76ReadSNCode:(void(^_Nullable)(BOOL isSet, NSString * _Nullable string))result;

/// 设置SN码
/// - Parameters:
///   - code: SN码（只能为数字，固定 10 位）
///   - result : 结果回调，返回 VPJH76SNCodeErrorCode（0 成功，非 0 失败）
- (void)veepooSDK_JH76SetSNCode:(NSString *_Nullable)code callBack:(void(^_Nullable)(VPJH76SNCodeErrorCode errorCode))result;

/// 修改SN码
/// - Parameters:
///   - code: SN码（只能为数字，固定 10 位）
///   - result : 结果回调，返回 VPJH76SNCodeErrorCode（0 成功，非 0 失败）
- (void)veepooSDK_JH76ModifySNCode:(NSString *_Nullable)code callBack:(void(^_Nullable)(VPJH76SNCodeErrorCode errorCode))result;

/// 删除SN码
/// - Parameters:
///   - result : 结果回调，返回 VPJH76SNCodeErrorCode（0 成功，非 0 失败）
- (void)veepooSDK_JH76DeleteSNCode:(void(^_Nullable)(VPJH76SNCodeErrorCode errorCode))result;

#pragma mark YM23PRO 佩戴状态与测试状态定制协议

/// 佩戴状态主动上报（开启佩戴上报后持续回调：佩戴变更 / 每秒定时上报）。
/// - reportType: 1=佩戴状态变更上报 2=每秒定时上报
/// - isWear: 是否佩戴（YES=佩戴通过）
/// - heartRate: 心率 bpm（无效为 0）
@property (nonatomic, copy, nullable) void(^ym23ProWearReportResult)(NSInteger reportType, BOOL isWear, NSInteger heartRate);

/// 设置佩戴状态上报开关
/// - Parameters:
///   - open: YES 开启 / NO 关闭
///   - result: 开关应答回调（仅返回 ack：0不支持 1成功 2失败）
- (void)veepooSDK_YM23ProSetWearStatus:(BOOL)open callBack:(void(^_Nullable)(NSInteger ack))result;

/// 下发测试状态
/// - Parameters:
///   - status: YM23PRO 测试状态（见 VPM23ProTestStatus 枚举：0空闲/退出 1检测中 2修复中 3检测完成 4修复完成 5检测暂停 6修复暂停）
///   - result: 应答回调 (ack: 0不支持 1成功 2失败; currentStatus: 设备实际状态)
- (void)veepooSDK_YM23ProSendTest:(VPM23ProTestStatus)status callBack:(void(^_Nullable)(NSInteger ack, NSInteger currentStatus))result;

#pragma mark 佩戴方式

/// 读取佩戴方式
/// - result: 返回当前佩戴手 type(0不支持, 1 左手,2 右手)
- (void)veepooSDK_readWearConfig:(void(^_Nullable)(NSInteger type))result;

/// 设置佩戴方式
/// - type: 1 左手,2 右手
- (void)veepooSDK_setWearConfig:(int)type callBack:(void(^_Nullable)(BOOL success))result;

#pragma mark 马达震动

/// 读取马达震动强度
/// - result: 返回当前马达震动强度 type(1:弱, 2:中,3:强)
- (void)veepooSDK_readMotorVibrationType:(void(^_Nullable)(NSInteger type))result;

/// 设置马达震动强度
/// - type: 1:弱, 2:中,3:强
- (void)veepooSDK_setMotorVibrationType:(NSInteger)type callBack:(void(^_Nullable)(BOOL success))result;

#pragma mark ZT79定制项目适用，非该项目调用下方接口无回调

/// ZT79定制-读取游戏控制信息(总开关+时段列表)
/// - Parameters:
///   - mainSwitch: 宿主侧已知的总开关状态(0关/1开)，从未同步过传nil
///   - clockArr: 宿主侧当前持有的时段列表(用于与设备端数据一致性校验，首次传@[])
///   - result: readState见VPGameClockReadState；mainSwitch为设备侧总开关；
///             clockArr在FullData时为设备侧数据、Synced时原样返回入参、Empty时为@[]
- (void)veepooSDK_ZT79ReadGameClock:(NSNumber * _Nullable)mainSwitch
                           clockArr:(NSArray<VPGameClockModel *> * _Nonnull)clockArr
                             result:(void(^_Nullable)(VPGameClockReadState readState, NSInteger mainSwitch, NSArray<VPGameClockModel *> * _Nonnull clockArr))result;

/// ZT79定制-设置游戏控制总开关
/// - Parameters:
///   - state: 目标总开关状态
///   - temporary: 临时游戏时段，可为nil(crcClockArr需包含它)
///   - crcClockArr: 操作生效后的全量时段列表，用于与设备端数据一致性校验(本SDK不做持久化，状态由宿主维护)
///   - result: 设备应答(YES成功/NO失败)
- (void)veepooSDK_ZT79SetGameClockMainSwitch:(BOOL)state
                                   temporary:(VPGameClockModel * _Nullable)temporary
                                 crcClockArr:(NSArray<VPGameClockModel *> * _Nonnull)crcClockArr
                                    callBack:(void(^_Nullable)(BOOL success))result;

/// ZT79定制-设置、添加、修改游戏控制时段(支持批量)
/// - Parameters:
///   - setArr: 本次设置的时段条目(可单条可批量)
///   - mainSwitch: 宿主侧已知的总开关状态(0关/1开)，从未同步过传nil
///   - crcClockArr: 操作生效后的全量时段列表(需含setArr内容)，用于与设备端数据一致性校验
///   - result: 设备应答(YES成功/NO失败)
- (void)veepooSDK_ZT79SetGameClocks:(NSArray<VPGameClockModel *> * _Nonnull)setArr
                         mainSwitch:(NSNumber * _Nullable)mainSwitch
                        crcClockArr:(NSArray<VPGameClockModel *> * _Nonnull)crcClockArr
                           callBack:(void(^_Nullable)(BOOL success))result;

/// ZT79定制-删除游戏控制时段(支持批量按id删除)
/// - Parameters:
///   - idArr: 待删除的clockID数组(1~10)
///   - mainSwitch: 宿主侧已知的总开关状态(0关/1开)，从未同步过传nil
///   - crcClockArr: 删除后剩余的时段列表，用于与设备端数据一致性校验
///   - result: 设备应答(YES成功/NO失败)
- (void)veepooSDK_ZT79DeleteGameClocksWithIDs:(NSArray<NSNumber *> * _Nonnull)idArr
                                   mainSwitch:(NSNumber * _Nullable)mainSwitch
                                  crcClockArr:(NSArray<VPGameClockModel *> * _Nonnull)crcClockArr
                                     callBack:(void(^_Nullable)(BOOL success))result;

#pragma mark - 自定义协议数据（客户定制功能专用）

//Receive custom protocol data reported by the device on the standard data channel, the data is returned as-is with the header (0x04 + protocol number) included
//接收设备在标准数据通道上报的自定义协议数据，原样返回（含包头 0x04 + 协议编号），App根据协议编号和与嵌入式约定的协议格式解析
@property (nonatomic, copy) void(^ _Nullable veepooCustomDataReceiveBlock)(NSData * _Nullable customData);

//Receive custom protocol data reported by the device on the ADC channel, the data is returned as-is with the header (0x04 + protocol number) included
//接收设备在ADC通道上报的自定义协议数据，原样返回（含包头 0x04 + 协议编号），需先经 veepooSDKSetCustomDataADCNotify: 开启通道通知
@property (nonatomic, copy) void(^ _Nullable veepooCustomDataADCReceiveBlock)(NSData * _Nullable customData);

/**
 Send custom protocol data, only for customer-specific features 发送自定义协议数据（分包列表），仅用于客户定制功能

 Data format 数据格式（每个包）: 0x04(固定包头) + 协议编号(1字节) + 自定义内容
 - 入参为分包列表，逐包校验（防止误发标准协议指令导致设备异常）：每包长度 ≥ 2、必须以 0x04 开头、单包 ≤ 设备MTU（保底20字节，含包头，见 VPPeripheralModel.mtu）；任一包校验失败则整批拦截不发送，并回调对应错误码
 - 多包由SDK内部按 0.02s 间隔逐包下发（BLE单连接连发易丢包），宿主无需自行加间隔；分包（含协议的总包数/包号字段）仍由宿主按各端约定的协议自行组包
 - 全部校验通过并逐包写入后回调 Success；校验失败回调对应错误码（nil/空数组回调 VPCustomDataSendResultInvalidData）
 - 设备回复的数据按通道回调（原样返回，含包头）：标准通道走 veepooCustomDataReceiveBlock，ADC通道走 veepooCustomDataADCReceiveBlock
 - 具体协议内容由客户与嵌入式约定，SDK只校验包头，不做内容解析

 @param dataArr 要发送的完整分包列表（每包含包头） the full packets with header
 @param result 发送结果回调 the send result callback
 */
- (void)veepooSDKSendCustomData:(NSArray<NSData *> *_Nullable)dataArr result:(void(^_Nullable)(VPCustomDataSendResult result))result;

/**
 Enable/disable the notification of the custom protocol ADC data channel
 开启/关闭自定义协议的ADC数据通道通知
 自定义功能需要ADC数据（如原始波形）时使用：开启后固件可在ADC通道上以相同格式（0x04 + 协议编号 + 自定义内容）上报，
 SDK路由到 {@link veepooCustomDataADCReceiveBlock}（与标准数据通道的 {@link veepooCustomDataReceiveBlock} 相互独立）。
 用法同 {@link veepooSDKTestGSensorADCStart:testResult:}：发送开始指令前开启，结束后关闭
 @param enable YES开启 NO关闭
 */
- (void)veepooSDKSetCustomDataADCNotify:(BOOL)enable;


@end







