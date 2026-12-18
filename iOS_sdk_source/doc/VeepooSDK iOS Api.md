# VeepooSDK iOS API 文档

| 版本  | 修改内容                                                     | 修改日期   |
| ----- | ------------------------------------------------------------ | ---------- |
| 1.0.0 | SDK初版                                                      | 2023.05.15 |
| 1.0.1 | 添加语言设置文档                                             | 2023.06.06 |
| 1.0.2 | 添加公英制单位切换、12/24小时切换、以及其他个性化设置文档    | 2023.06.26 |
| 1.0.3 | 添加部分功能状态监听接口、新增127种运动枚举、体温支持获取原始温度(体表温度)、支持自扫描连接、添加设备时间设置接口等 | 2023.08.24 |
| 1.0.4 | 添加获取设备充电状态和电量接口                               | 2023.09.07 |
| 1.0.5 | 表盘传输和OTA添加电池电量限制等相关描述                      | 2023.09.11 |
| 1.0.6 | 添加身体成分、血液成分、血糖多校准、联系人SOS设置、ECG离线存储等相关文档 | 2023.10.31 |
| 1.0.7 | 添加血糖风险等级、体温整合到日常数据接口中相关文档           | 2024.04.15 |
| 1.0.8 | 添加肤色多档位设置、血糖手动测量支持私人模式                 | 2024.12.02 |
| 1.0.9 | Z系列(中科)平台兼容                                          | 2024.12.30 |
| 1.1.0 | 添加世界时钟、自动测量检测时间设置、手动测量-气泵血压相关接口 | 2025.06.11 |
| 1.1.1 | 添加文本传输和图片传输 JH58定制原始数据上报                  | 2025.10.27 |
| 1.1.2 | 添加微体检（定制）开启/关闭，获取微体检（定制）手动测量数据  | 2025.11.03 |
| 1.1.3 | 添加ZT163的常灭屏功能                                        | 2025.12.26 |
| 1.1.4 | 添加梅脱功能，压力功能                                       | 2025.12.27 |
| 1.1.5 | 添加健康辅助功能，皮电和微体检（公版）功能                   | 2025.12.30 |
| 1.1.6 | 添加4G功能和APP开启戒指的运动功能                            | 2026.01.05 |
| 1.1.7 | 添加AI功能                                                   | 2026.01.07 |
| 1.1.8 | 添加心率 血压 体温 血氧 血液成分 血糖手动测量数据获取        | 2026.04.02 |
| 1.1.9 | 添加Nordic OTA和控制设备是否弹框连接确认                     | 2026.04.16 |
| 1.2.0 | JE136P定制功能中医数据下发, HRV测量，修改蓝牙名称            | 2026.04.23 |
| 1.2.1 | QX17匹克球定制功能，实时数据采集（IMU、GPS、心率）、振动模式修改 | 2026.04.27 |
| 1.2.2 | 中科系列固件升级，后续版本会把不同平台固件升级整合           | 2026.05.20 |
| 1.2.3 | QH15定制健康数据下发                                         | 2026.06.01 |
| 1.2.4 | 事件响应，获取运动状态数据                                   | 2026.06.17 |
| 1.2.5 | 新增梅脱测量，情绪测量，健康灯                               | 2026.07.01 |
| 1.2.6 | 新增JH58定制主动测量                                         | 2026.07.23 |
| 1.2.7 | 新增星历数据读取，下载和传输                                 | 2026.08.28 |
| 1.2.8 | 新增定制JH76SN码设置                                         | 2026.09.23 |
| 1.2.9 | 新增YM23PRO定制佩戴状态上报与测试状态功能                    | 2026.09.24 |
| 1.3.0 | 新增QH15定制亲情守护功能接口                                 | 2026.09.29 |
| 1.3.1 | 新增JH151 ECG单导测量时长设置和读取                          | 2026.10.22 |
| 1.3.2 | 新增佩戴方式和马达震动强度设置接口，自动测量里新增跌倒监测和低氧提醒 | 2026.10.27 |
| 1.3.3 | 新增ZT79定制游戏控制接口 | 2026.11.06 |
| 1.3.4 | 新增自定义协议数据接口 | 2026.11.12 |
| 1.3.5 | 新增恢复出厂、复位与关机接口                             | 2026.12.07 |
| 1.3.6 | 新增V3设备数据读取（VPPeripheralV3Manage）接口            | 2026.12.16 |

# SDK初始化

## [VPBleCentralManager sharedBleManager]

* VPBleCentralManager: SDK主入口
* sharedBleManager: 获取单例对象，SDK接口以单例形式存在

* 先初始化VPBleCentralManage，也可以在主控制器中初始化，总之在使用蓝牙功能前初始化

**注意⚠️，SDK内部数据接口不支持并发操作，例如读取日常数据的过程中，不支持操作设备的开关状态。出现并发情况，无法保证指令操作的正常响应。应用层需自行考虑并发场景下的交互逻辑处理。**

**注意⚠️，iOS因为系统原因，允许多个应用同时连接同一个外围设备，如果您的手机中存在H Band或SDK DEMO，请勿同时连接同一个设备，可能回触发读取数据的死循环，引起异常。**

设备端自动测量产生的数据，可以通过SDK的相关接口将这些数据读取到APP端。读取这些自动测量产生的数据，SDK提供了两套方式，一种是SDK内部的DB持久化，用户调用 **【日常数据读取接口】等** 完成之后，从DB中获取持久化的数据对象。另一种是直接通过接口读取数据，由SDK外部自行进行持久化操作。

建议使用SDK持久化的方式，集成难度较低，大多数客户都选择该种方式。

SDK持久化方式：

```swift
// VPPeripheralManage
VPBleCentralManage.sharedBleManager().peripheralManage = VPPeripheralManage.shareVPPeripheralManager()
```

应用层自行持久化方式：

```swift
// VPPeripheralAddManage
VPBleCentralManage.sharedBleManager().peripheralManage = VPPeripheralAddManage.shareVPPeripheralManager()
```



## SDK版本号获取

`VPPublicDefine.h -> VeepooBleSDKVersion`



# 扫描设备

### 前提

当确保手机系统蓝牙开启的状态下，如果进入扫描设备扫描界面调用如下代码，扫描到设备后会有设备模型的回调，一个设备可能会被扫描到多次，所以展示的时候要根据模型VPPeripheralModel的设备地址属性deviceAddress进行重复性过滤，可以根据模型的属性值进行用户展示

 ### 类名

  `VPBleCentralManager`

### 接口

```objective-c
- (void)veepooSDKStartScanDeviceAndReceiveScanningDevice:(ReceiveScanningDevice)scanningDevice;
```

### 参数解释

| 参数           | 参数类型                                     | 备注     |
| -------------- | -------------------------------------------- | -------- |
| scanningDevice | void(^）(VPPeripheralModel *peripheralModel) | 设备模型 |

### 自定义扫描

当需要集成多家SDK场景时，无法使用内部扫描情况下使用。

参数`CBPeripheral` 由外界的 `CBCentralManager` 实现扫描委托方法中得到，相关代码可以参考Demo中的`VPCustomScanManage` 类

内部会重新执行扫描，扫到相同UUID的 `CBPeripheral` 才发起连接

```objective-c
///自行实现扫描连接设备时使用，适合集成多家SDK场景，连接状态使用：VPBleConnectStateChangeBlock
///不可与 {@link veepooSDKConnectDevice:deviceConnectBlock:} 混用
- (void)veepooSDKSelfScanConnectDevice:(CBPeripheral *)peripheral
                    deviceConnectBlock:(DeviceConnectBlock)connectBlock;
```



# 停止扫描

### 前提

* 当确保手机系统蓝牙开启的状态下，如果离开扫描界面、准备连接设备以及其他需要停止扫描的情况下，务必调用此接口

 ### 类名

  `VPBleCentralManager`

### 接口

```objective-c
- (void)veepooSDKStopScanDevice;
```

### 使用举例

```swift
VPBleCentralManage.sharedBleManager().veepooSDKStopScanDevice()
```



# 连接设备

### 前提

当确保手机系统蓝牙开启的状态下

### 类名

`VPBleCentralManager`

### 接口

```objective-c
- (void)veepooSDKConnectDevice:(VPPeripheralModel *)peripheralModel deviceConnectBlock:(DeviceConnectBlock)connectBlock;
```

### 参数解释

| 参数            | 参数类型                                 | 备注         |
| --------------- | ---------------------------------------- | ------------ |
| peripheralModel | VPPeripheralModel                        | 外设模型     |
| connectBlock    | void(^)(DeviceConnectState connectState) | 回调连接状态 |

```objc
typedef NS_ENUM(NSInteger, DeviceConnectState) {
    BlePoweredOff = 0,//蓝牙没有打开
    BleConnecting = 1,//蓝牙连接中
    BleConnectSuccess = 2, //蓝牙连接成功
    BleConnectFailed = 3, //蓝牙连接失败
    BleVerifyPasswordSuccess = 4,//验证密码成功
    BleVerifyPasswordFailure = 5,//验证密码失败
};
```

# 断开连接

### 前提

* 断开连接，不再自动连接，人为断开连接SDK不再负责帮助自动重连

 ### 类名

  `VPBleCentralManager`

### 接口

```objective-c
- (void)veepooSDKDisconnectDevice;
```

### 使用举例

```swift
VPBleCentralManage.sharedBleManager().veepooSDKDisconnectDevice()
```



# 读取设备电池电量

特别注意⚠️：表盘传输和OTA过程会有较大功耗，需要增加电量限制。手表电量很低时，如果发起表盘传输，在传输过程中手表可能会因低电关机，重新充电后，表盘会变黑。 建议每次传输前，先读取一遍手表当前电量，如果电量状态为低电，则禁止传输。

OTA过程较长，建议电池电量在30%以上，才允许升级。

### 前提

设备已连接

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**`

### 接口

```objc
// 读取设备的电池电量
- (void)veepooSDKReadDeviceBatteryInfo:(void(^)(BOOL isPercent, BOOL percenTypeIsLowBat, NSUInteger battery))deviceBatteryInfoBlock;

// 带充电状态的接口
- (void)veepooSDKReadDeviceBatteryAndChargeInfo:(void(^)(BOOL isPercent, VPDeviceChargeState chargeState, BOOL percenTypeIsLowBat, NSUInteger battery))deviceBatteryInfoBlock
```

### 参数解释

| 参数               | 参数类型   | 备注                                                         |
| ------------------ | ---------- | ------------------------------------------------------------ |
| isPercent          | BOOL       | 表示电量是否为百分比                                         |
| percenTypeIsLowBat | BOOL       | 表示isPercent为真的情况下，设备是否为低电状态；              |
| battery            | NSUInteger | 电池电量，如果为百分比电量，则范围为[0, 100] 否则表示电池的格数，[0, 4] |

| 参数        | 参数类型            | 备注                           |
| ----------- | ------------------- | ------------------------------ |
| chargeState | VPDeviceChargeState | 设备充电状态，枚举类型详见下方 |

```objective-c
// 设备的充电状态
typedef NS_ENUM(NSUInteger, VPDeviceChargeState) {
    VPDeviceChargeStateNormal = 0,      // 设备在正常使用，没有充电
    VPDeviceChargeStateCharging,        // 充电中
    VPDeviceChargeStateLowPressure,     // 低压状态，已被废弃
    VPDeviceChargeStateFull             // 充满状态，不可靠
};
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKReadDeviceBatteryInfo { isPercent, percenTypeIsLowBat, battery in
            let str = isPercent ? "电量" : "电压"
            let percentSign = isPercent ? "%" : ""
            weakSelf.vpDeviceBatteryLevelLabel.text = "电池" + str + ":" + String(battery) + percentSign
        }
```

带充电状态的示例

```swift
veepooBleManager.peripheralManage.veepooSDKReadDeviceBatteryAndChargeInfo { [weak self]isPercent, chargeState, percenTypeIsLowBat, battery in
            let str = isPercent ? "电量" : "电压"
            var state = "正常使用"
            if chargeState == .charging {
                state = "充电中"
            }
            if chargeState == .full {
                state = "已充满"
            }
            print("充电状态：\(state)")
            let percentSign = isPercent ? "%" : ""
            self?.vpDeviceBatteryLevelLabel.text = "电池" + str + ":" + String(battery) + percentSign
        }
```

# 同步个人信息到设备

### 前提

* 设备已连接

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

###  接口

身高体重的设置，会影响卡路里的计算结果

```objective-c
- (void)veepooSDKSynchronousPersonalInformation:(VPSyncPersonalInfo *)personalInfo result:(void(^)(NSUInteger settingResult))synchronousPersonalInformationBlock;
```

### 参数解释

|     参数     |             参数类型              |                             备注                             |
| :----------: | :-------------------------------: | :----------------------------------------------------------: |
| personalInfo |        VPSyncPersonalInfo         | 需要同步的个人信息Model，具体释义如下， 建议本地存储一份用户数据，每次信息变更或者设备连接时同步给设备 |
|    result    | void(^)(NSUInteger settingResult) |   settingResult = 1时 代表设置成功，其余情况则代表设置失败   |

```objective-c
@interface VPSyncPersonalInfo : NSObject

//身高， 单位cm
@property(nonatomic, assign) int status;

//体重， 单位kg
@property(nonatomic, assign) int weight;

//年龄 (current yeart - birth year） 当前年 - 用户出生年
@property(nonatomic, assign) int age;

//性别 0代表 female， 1代表male
@property(nonatomic, assign) int sex;

//目标步数 单位步（step）
@property(nonatomic, assign) int targetStep;

//目标睡眠时长 单位分钟（minute）要确认项目中是否有这个功能，如果没有也可以设置
@property(nonatomic, assign) int targetSleepDuration;

@end
```

### 示例代码

```swift
public func synchoronusPersonlInfo(personalInfo: UserModel, result: ((Bool) -> Void)?) {
    guard bleCentralM.isConnected else {
        return
    }
    vpPeripheralManager.veepooSDKSynchronousPersonalInformation(personalInfo.vpSyncPersonalInfo) { settingResult in

        result?(settingResult == 1 ? true : false)
    }
}
```



# 设置设备语言

设置语言，如果设备上没有的语言，则默认显示英语。

建议使用自动SDK跟随手机语言设置。

如果使用此接口务必将 `VPBleCentralManage`中的`systemLanguage`此值设为 **NO**

### 前提

* 设备已连接

### 类名

`VPPeripheralBaseManage`

### 接口

```objective-c
- (void)veepooSDKSettingLanguage:(UInt8)languageType result:(void(^)(BOOL success))settingLangueResult;
```

### 参数解释

|        参数         |       参数类型        |                             备注                             |
| :-----------------: | :-------------------: | :----------------------------------------------------------: |
|    languageType     |         UInt8         | 中文(1) 英文(2) 日语(3) 韩语(4) 德语(5) 俄语(6) 西班牙(7) 意大利(8) 法语(9) 越南语(10) 葡萄牙语(11) 中文繁体(12) 泰语(13) 波兰(14) 瑞典(15) 土耳其(16) 荷兰语(17) 捷克语(18) 阿拉伯(19) 匈牙利(20) 希腊(21) 罗马尼亚(22) 斯洛伐克(23) 印尼语(24) 巴西葡萄牙语(25) 克罗地亚(26) 立陶宛亚(27) 乌克兰(28) 印地语(29) 希伯来语(30) 丹麦语(31) 波斯语(32) 芬兰语(33) 马来语(34) |
| settingLangueResult | void(^)(BOOL success) |                        设置的回调结果                        |



#  设备公英制单位切换与读取

### 前提

* 设备已连接

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDKSettingBaseFunctionType:(VPSettingBaseFunctionSwitchType)baseFunctionType settingState:(VPSettingFunctionState)settingState completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;
```

### 参数解释

|         参数         |            参数类型             |                             备注                             |
| :------------------: | :-----------------------------: | :----------------------------------------------------------: |
|   baseFunctionType   | VPSettingBaseFunctionSwitchType |                     传入VPSettingMetric                      |
|     settingState     |     VPSettingFunctionState      | 公制：传入VPSettingFunctionOpen   英制：传入VPSettingFunctionClose                           读取：传入VPReadFunctionState |
| settingCompleteBlock | VPSettingFunctionCompleteState  |              设置或者读取某个功能完成之后的状态              |

```objective-c
typedef NS_ENUM(NSInteger, VPSettingFunctionCompleteState) {//设置某个功能完成之后的状态
    VPFunctionCompleteUnknown = 0, //设备没有此功能
    VPFunctionCompleteOpen = 1,//（公制）
    VPFunctionCompleteClose = 2,//（英制）
    VPFunctionCompleteFailure = 3,//设置或者读取失败
    VPFunctionCompleteComplete = 4,//设置完成，针对Data设置的回复
};
```

### 使用举例

```swift
   peripheralM.baseFunctionType(type: .metric, settingState: .init(rawValue: (preferenceM.preference.metricImperialUnit.rawValue + 1)) ?? .settingFunctionOpen, completeBlock: nil)
```





# 设备12/24小时切换与读取

### 前提

* 设备已连接

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDKSettingBaseFunctionType:(VPSettingBaseFunctionSwitchType)baseFunctionType settingState:(VPSettingFunctionState)settingState completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;
```

### 参数解释

|         参数         |            参数类型             |                             备注                             |
| :------------------: | :-----------------------------: | :----------------------------------------------------------: |
|   baseFunctionType   | VPSettingBaseFunctionSwitchType |                   传入VPSettingTimeFormat                    |
|     settingState     |     VPSettingFunctionState      | 24小时：传入VPSettingFunctionOpen   12小时：传入VPSettingFunctionClose                           读取：传入VPReadFunctionState |
| settingCompleteBlock | VPSettingFunctionCompleteState  |                  设置某个功能完成之后的状态                  |

```objective-c
typedef NS_ENUM(NSInteger, VPSettingFunctionCompleteState) {//设置某个功能完成之后的状态
    VPFunctionCompleteUnknown = 0, //设备没有此功能
    VPFunctionCompleteOpen = 1,//（24小时）
    VPFunctionCompleteClose = 2,//（12小时）
    VPFunctionCompleteFailure = 3,//设置或者读取失败
    VPFunctionCompleteComplete = 4,//设置完成，针对Data设置的回复
};
```

### 使用举例

```swift
 peripheralM.baseFunctionType(type: .timeFormat, settingState: .init(rawValue: sysHourFormat.rawValue) ?? .settingFunctionOpen, completeBlock: nil)
```

# 设备时间设置

### 前提

* 设备已经连接

### 类名

`VPPeripheralBaseManage`

### 接口

```objective-c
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
```

```objective-c
/// 同步手机当前时间给设备，时间参数由SDK内部自行获取手机当前数据
/// 本接口不可与 {@link veepooSDKSettingTimeWithYear:month:day:hour:minute:second:timeSystem:result:} 共用
/// 本接口时间制式设置无效，设置时间制式请调用 {@link veepooSDKSettingBaseFunctionType:settingState:completeBlock:}
/// @param result 失败/成功结果回调，内部会置空
- (void)veepooSDKSettingTimeWithResult:(void(^)(BOOL success))result;
```

### 参数解释

无

### 使用举例

```swift
veepooBleManager.peripheralManage.veepooSDKSettingTime(withYear: 2023, month: 08, day: 15, hour: 18, minute: 00, second: 00, timeSystem: 0) { success in
            print(success)
        }
```

```swift
veepooBleManager.peripheralManage.veepooSDKSettingTime { success in
            print(success)
        }
```

# 设备其他个性化设置与读取

### 前提

* 设备已连接

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDKSettingBaseFunctionType:(VPSettingBaseFunctionSwitchType)baseFunctionType settingState:(VPSettingFunctionState)settingState completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;
```

设备端状态变更监听

```objective-c
/// 设备端开关状态变更主动上报回调
@property (nonatomic, copy) void(^deviceFunctionSwitchDidChangeBlock)(void);
```

### 参数解释

|         参数         |            参数类型             |                  备注                  |
| :------------------: | :-----------------------------: | :------------------------------------: |
|   baseFunctionType   | VPSettingBaseFunctionSwitchType |       各项个性化设置，枚举值如下       |
|     settingState     |     VPSettingFunctionState      |    设置或者读取某个功能，枚举值如下    |
| settingCompleteBlock | VPSettingFunctionCompleteState  | 设置某个功能完成之后的状态，枚举值如下 |

#### VPSettingBaseFunctionSwitchType

备注栏里标 "/" 的，settingState传VPSettingFunctionOpen 为 打开此功能，传VPSettingFunctionClose为关闭此工功能，其他特殊情况见非"/" 备注

|                参数                |                        释义                         |                             备注                             |
| :--------------------------------: | :-------------------------------------------------: | :----------------------------------------------------------: |
|         VPSettingRaiseHand         |                   设置抬手亮屏幕                    |                              /                               |
|        VPSettingDeviceLose         |                     设备防丢失                      |                              /                               |
|       VPSettingWearDetection       |                      佩戴检测                       |                              /                               |
|      VPSettingAutomaticHRTest      |                  设置自动心率检测                   |                              /                               |
|      VPSettingAutomaticBPTest      |                  设置自动血压检测                   |                              /                               |
|         VPSettingExercise          |       设置运动量过量提醒，主要用在耳机项目上        |                              /                               |
|    VPSettingVoiceAnnouncements     |   心率、血压、血氧等语音播报，主要用在耳机项目上    |                              /                               |
|   VPSettingSearchPhoneInterFace    |          设置搜索手机界面是否在手环上显示           |                              /                               |
|    VPSettingStopwatchInterFace     |            设置秒表界面是否在手环上显示             |                              /                               |
|     VPSettingOxygenLowerRemind     |                 设置血氧过低后警告                  |                              /                               |
|         VPSettingLedGrade          | 设置Led灯的等级，关闭是黑人档位，开启是正常肤色档位 |                              /                               |
|     VPSettingAutomaticHRVTest      |           设置HRV夜间自动检测开关是否开启           |                              /                               |
|        VPSettingAutoAnswer         |           设置来电自动接听开关，耳机有效            |                              /                               |
|     VPSettingDisconnectRemind      |                    设置断链提醒                     |                              /                               |
|         VPSettingSOSRemind         |                SOS，类似查找手机功能                |                              /                               |
|     VPSettingAutomaticPPGTest      |         脉率自动检测开关,主要是ECG手环使用          |                              /                               |
|       VPSettingAccurateSleep       |                    精准睡眠开关                     | 暂时无效, 目前使用VPSettingAutomaticPPGTest这个控制, 关闭的同时精准睡眠也会被关闭 |
|       VPSettingMusicControl        |                      音乐控制                       |                              /                               |
|      VPSettingLongpressUnlock      |                      长按解锁                       |                              /                               |
|    VPSettingMessageScreenLight     |                      消息亮屏                       |                              /                               |
| VPSettingAutomaticTemperatureTest  |                  体温自动检测开关                   |                              /                               |
|      VPSettingTemperatureUnit      |                    体温单位设置                     |                   1表示摄氏度 2表示华氏度                    |
|      VPSettingECGNormallyOpen      |                    ECG 常开功能                     |                              /                               |
| VPSettingAutomaticBloodGlucoseTest |                  血糖自动检测开关                   |                              /                               |
|            VPSettingMet            |                    梅脱功能开关                     |                              /                               |
|          VPSettingStress           |                    压力功能开关                     |                              /                               |
|     VPSettingBloodGlucoseUnit      |                    血糖单位设置                     |                    1表示mmol/L 2表示mg/dl                    |
|    VPSettingAutomaticOxygenTest    |                  血氧夜间自动检测                   |                              /                               |

#### VPSettingFunctionState

```objective-c
typedef NS_ENUM(NSInteger, VPSettingFunctionState) {//设置获取读取某个功能
    VPReadFunctionState = 0, //读取某个功能的开关和有无
    VPSettingFunctionOpen = 1,//打开某个功能
    VPSettingFunctionClose = 2,//关闭某个功能
    VPSettingFunctionCancel = 3,//现在仅动态血压校准有效
    VPSettingFunction = 4,//设置某个功能
};

```

#### VPSettingFunctionCompleteState

```objective-c
typedef NS_ENUM(NSInteger, VPSettingFunctionCompleteState) {//设置某个功能完成之后的状态
    VPFunctionCompleteUnknown = 0, //设备没有此功能
    VPFunctionCompleteOpen = 1,//此功能已经打开 
    VPFunctionCompleteClose = 2,//此功能已经关闭
    VPFunctionCompleteFailure = 3,//设置或者读取失败
    VPFunctionCompleteComplete = 4,//设置完成，针对Data设置的回复
};
```

### 使用举例

```swift
 @objc func baseFunctionOpenOrCloseRemindAction(sender: UISwitch)  {//开始设置信息提醒的开关功能
        if VPBleCentralManage.sharedBleManager().isConnected == false {
            print();
            _ = AppDelegate.showHUD(message: "设备未连接,设置失败", hudModel: MBProgressHUDModeText, showView: view)
            self.perform(#selector(settingBaseFunctionRemindFarilure(sender:)), with: sender, afterDelay: 0.5)
            return
        }
         VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingBaseFunctionType(VPSettingBaseFunctionSwitchType(rawValue: sender.tag)!, settingState: VPSettingFunctionState(rawValue: sender.isOn ? 1 : 2)!) {[weak self] (settingFunctionCompleteState) in
            if self == nil {
                return
            }
            switch settingFunctionCompleteState {
            case .functionCompleteUnknown:
                _ = AppDelegate.showHUD(message: "没有此功能", hudModel: MBProgressHUDModeText, showView: (self?.view)!)
                fallthrough
            case .functionCompleteFailure:
                self?.perform(#selector(self?.settingBaseFunctionRemindFarilure(sender:)), with: sender, afterDelay: 0.5)
                _ = AppDelegate.showHUD(message: "设置失败", hudModel: MBProgressHUDModeText, showView: (self?.view)!)
            case .functionCompleteOpen:
                _ = AppDelegate.showHUD(message: "设置成功，已经开启", hudModel: MBProgressHUDModeText, showView: (self?.view)!)
            case .functionCompleteClose:
                _ = AppDelegate.showHUD(message: "设置成功，已经关闭", hudModel: MBProgressHUDModeText, showView: (self?.view)!)
            case .functionCompleteComplete:
                _ = AppDelegate.showHUD(message: "设置完成闭", hudModel: MBProgressHUDModeText, showView: (self?.view)!)
            }
        }
    }
```

**多档位肤色设置用例**

```swift
// let support = VPPeripheralModel.skinType == 2
// rawValue is [1, 6], 1为最靠近白色肤色，6为最靠近黑色肤色，5和6都是原来的黑人模式，1-4佩戴有不同的阈值
let state = VPSettingFunctionState(rawValue: 6) ?? .settingFunctionOpen
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingBaseFunctionType(.ledGrade, settingState: state) { state in
    print(state)
}
```



# 计步数据获取

指的是设备的计步、距离和卡路里，本接口返回的数据是实时的，与日常数据中的步数有差别，日常数据中的步数是每5分钟的汇总体现，存在滞后性。如果应用层需要同步获取设备端的步数，需要固定频率调用本接口获取数据。

### 前提

* 设备已连接

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

SDK持久化方式：

```objective-c
// 
+ (void)veepooSDKGetStepDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID changeUserStature:(NSUInteger)userStature result:(void(^)(NSDictionary *stepDict))resultBlock;
```

应用层自行持久化方式：

```objc
// 如果是当天的数据，设备一直在产生数据，需要应用层自行控制读取的时机。非当天的数据是幂等的，每次读取都是一样的结果，应用层可以自行持久化，已持久化数据避免重复获取。
// dayNumber代表哪一天0代表今天，1代表昨天，2代表前天，不能大于VPPeripheralModel中属性saveDays的值
- (void)veepooSDK_readStepDataWithDayNumber:(NSInteger)dayNumber result:(void(^)(NSDictionary *stepDict))readStepBlock;
```

### 回调参数解释

|    参数     |   参数类型   |                             备注                             |
| :---------: | :----------: | :----------------------------------------------------------: |
|  queryDate  |   NSString   |                要查询的日期，格式为yyyy-MM-dd                |
|   tableID   |   NSString   |           查询数据的ID 传想要获取数据设备的MAC地址           |
| userStature |  NSUInteger  | 用户的身高，通过此参数把步数转换为距离和卡路里，身高要和传给设备的个人信息一致，设备默认身高为175 |
| resultBlock | NSDictionary |    返回的格式以具体的名称为key 具体的数值为value 格式如下    |

```objective-c
{
 Step = 5000;//一天总的步数
 Dis = 80.00;//转换后的距离单位为km
 Cal = 1600.0;//转换后的卡路里单位为kcal（千卡）
}
```

### 示例代码

```swift
 /// 获取手环当前的计步数据，与设备的显示的计步数据同步
    @objc func startRealTimeStep() {
        if veepooBleManager.isConnected == false {
            return
        }
        if stepTimer == nil {
            stepTimer = Timer.scheduledTimer(timeInterval: 5.0, target: self, selector: #selector(self.startRealTimeStep), userInfo: nil, repeats: true)
        }
        unowned let weakSelf = self
        VPDataBaseOperation .veepooSDKGetStepData(withDate: 0.getOneDayDateString(), andTableID: veepooBleManager.peripheralModel.deviceAddress, changeUserStature: veepooBleManager.peripheralModel.deviceStature) { (stepDict) in
            
            guard  let deviceStepDict = stepDict  else {
                return
            }
            if deviceStepDict["Step"] != nil && deviceStepDict["Dis"] != nil && deviceStepDict["Cal"] != nil {
                weakSelf.vpDeviceCurrentStepLabel.text = "实时步数:" + (deviceStepDict["Step"] as! String) + "  " + (deviceStepDict["Dis"] as! String) + "km  " + (deviceStepDict["Cal"] as! String) + "kcal  "
            }
        }
    }
```



# 日常数据读取功能

### 前提

* 设备已连接

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

简易的读取方式，适用于单机版本，读取完成之后可直接从SDK的数据库中提取数据

```objective-c
- (void)veepooSdkStartReadDeviceAllDataWithReadStateChangeBlock:(void(^)(VPReadDeviceBaseDataState readState, NSUInteger totalDay, NSUInteger currentReadDayNumber, NSUInteger readCurrentDayProgress))readStateChangeBlock;
```

### 回调参数解释

|          参数          |         参数类型          |                    备注                    |
| :--------------------: | :-----------------------: | :----------------------------------------: |
|       readState        | VPReadDeviceBaseDataState | 读取设备基本数据的状态变化，所有枚举值如下 |
|        totalDay        |        NSUInteger         |            设备保存了数据的天数            |
|  currentReadDayNumber  |        NSUInteger         |             当前读取的天数下标             |
| readCurrentDayProgress |        NSUInteger         |             当前天数的读取进度             |

```objective-c
typedef NS_ENUM(NSInteger, VPReadDeviceBaseDataState) {//读取设备基本数据的状态变化
    VPReadDeviceBaseDataIdle = 0, // 未开始读取状态
    VPReadDeviceBaseDataStart = 1, //开始读取数据
    VPReadDeviceBaseDataReading = 2, //读取中
    VPReadDeviceBaseDataComplete,//读取全部完成
    VPReadDeviceBaseDataInvalid,//SDK不提供使用
};
```

### 示例代码

```swift
//验证密码成功后开始读取手环的数据（睡眠、计步、心率、血压、血氧值、血糖、血液成分等基本数据）
//体温类型为5时，也在本接口中触发读取
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSdkStartReadDeviceAllData {[weak self] (readDeviceBaseDataState, totalDay, currentReadDayNumber, readCurrentDayProgress) in
    switch readDeviceBaseDataState {
    case .start: //开始读取数据
        hud.show(true)
        hud.labelText = "开始读取"
    case .reading://正在读取数据
        let progressString: String = String(currentReadDayNumber) + "/" + String(totalDay) + "  " + String(readCurrentDayProgress) + "%"
        hud.labelText = progressString
    case .complete://读取数据完成
        hud.labelText = "读取完成"
        hud.hide(true, afterDelay: 1.0)
        self?.readOxygenData()
    default:
        break
    }
}
```



# 心率功能

## 判断设备是否有心率功能

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel**

### 接口

```objective-c
@property (nonatomic, strong) NSData *deviceFuctionData;
```

### 示例代码

```swift
  if let data = model?.deviceFuctionData {

      if data[18] != 1 {

        result.append(.heartRate)

  }
```





## 心率测量 

### 前提

* 设备已连接且支持该功能
* 全部日常数据读取完毕后进行测量否则设备会报设备正忙的错误回调
* 开启或者关闭心率测试，在测试过程中发现异常结束状态都代表此次测试已经结束，心率测试是一个动态测试过程，测试过程中会有多个结果回调，用户测试完毕后要主动调用此方法结束测试

### 类名

`VPPeripheralBaseManage` 

获取途径：**[VPBleCentralManage sharedBleManager].peripheralManage**

### 接口

```objective-c
- (void)veepooSDKTestHeartStart:(BOOL)start testResult:(void(^)(VPTestHeartState testHeartState, NSUInteger heartValue))testHeartResultBlock;
```

### 参数解释

| 参数                 | 参数类型                                                     | 备注                                                         |
| -------------------- | ------------------------------------------------------------ | ------------------------------------------------------------ |
| start                | BOOL                                                         | 开启或者关闭心率测试，在测试过程中发现异常结束状态都代表此次测试已经结束，心率测试是一个动态测试过程，测试过程中会有多个结果回调，用户测试完毕后要主动调用此方法结束测试 |
| testHeartResultBlock | void(^)(VPTestHeartState testHeartState, NSUInteger heartValue) | VPTestHeartState: 测试心率过程中的状态变化，heartValue: 测量到的瞬时心率值 |

```objective-c
typedef NS_ENUM(NSInteger,VPTestHeartState) {//测试心率过程中的状态变化
    VPTestHeartStateStart = 0,//开始检测心率，还没有测出结果
    VPTestHeartStateTesting = 1,//正在检测心率，已经测出心率值
    VPTestHeartStateNotWear = 2,//佩戴检测没有通过，测试已经结束
    VPTestHeartStateDeviceBusy = 3,//设备正忙不能测试了，测试已经结束
    VPTestHeartStateOver = 4,//测试正常结束，人为结束
};
```



## 获取心率原始数据

### 前提

*  设备已连接且支持该功能
* 调用日常数据读取完成之后，从SDK数据库中获取心率数据

### 类名

 `VPDataBaseOperation`

### 接口

```objective-c
+ (NSDictionary *)veepooSDKGetOriginalDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID;
```

获取某一天原始数据 一般是每隔5分钟或者10分钟的 如果间隔时间长就是在设备中没有读取到数据，原始数据主要作为数据分析，保存到自己的服务器，一般不给用户展示

### 参数解释

| 参数      | 参数类型 | 备注                                     |
| --------- | -------- | ---------------------------------------- |
| queryDate | NSString | 要查询的日期 格式为2017-02-09            |
| tableID   | NSString | 查询数据的ID 传想要获取数据设备的MAC地址 |

### 返回数据

```objc
{
 "10:40" = {
 diastolic = 0;//高压值
 systolic = 0;//低压值
 heartValue = 0;//心率值
 sportValue = 17;//运动量
 stepValue = 0;//步数
 calValue = 0;//卡路里
 disValue = 0;//距离
 ppgs = [数组]; //使用的时, 如果有heartValue用heartValue,如果没有则优先使用ecgs,如果heartValue和ecgs都没有就用ppgs, ppgs和ecgs是这个时间段的心率数组
 ecgs = [数组];
 met = 0.9;// 梅脱
 stress = 1;// 压力 
 };
 "10:45" = {
 diastolic = 0;
 systolic = 0;
 heartValue = 0;
 sportValue = 25;
 stepValue = 0;
 calValue = 0;
 disValue = 0;
 ppgs = [数组]; 
 ecgs = [数组];
 met = 0.9;// 梅脱
 stress = 1;// 压力 
 };
 }
```



## 获取半小时心率平均值数据

### 前提

* 设备已连接且支持该功能

* 调用日常数据读取完成之后，从SDK数据库中获取心率数据

### 类名

`VPDataBaseOperation`

### 接口

> 半小时心率获取，注意不同的设备自动测量心率的频率不一样，频率最高的情况为一分钟一次，本接口返回的是所有心率数据处理成每半小时心率平均值的字典数组。

```objective-c
+ (NSDictionary *)veepooSDKGetOriginalChangeHalfHourDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID;
```



### 参数解释

| 参数      | 参数类型 | 备注                                     |
| --------- | -------- | ---------------------------------------- |
| queryDate | NSString | 要查询的日期 格式为2017-02-09            |
| tableID   | NSString | 查询数据的ID 传想要获取数据设备的MAC地址 |

### 返回数据

> 特别说明: 心率平均值：10：30 就是10：30-11：00的平均值 11：00就是11：00-11：30的平均值，运动量和步数是半小时内所有值累加的

```objc
{
 "10:30" = {
 heartValue = 0;//半小时心率平均值
 sportValue = 108;//半小时运动量累加值
 stepValue = 0;//半小时计步数累加值
 calValue = 0;//半小时卡路里累加值
 disValue = 0;//半小时距离累加值
 };
 "11:00" = {
 heartValue = 0;
 sportValue = 33;
 stepValue = 0;
 calValue = 0;//半小时卡路里累加值
 disValue = 0;//半小时距离累加值
 };
 }
```

### 使用举例



## 心率自动监测开关设置

### 前提

设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDKSettingBaseFunctionType:(VPSettingBaseFunctionSwitchType)baseFunctionType settingState:(VPSettingFunctionState)settingState completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;
```

### 参数解释

| 参数                 | 参数类型                                              | 备注                       |
| -------------------- | ----------------------------------------------------- | -------------------------- |
| baseFunctionType     | VPSettingBaseFunctionSwitchType                       | 要设置和读取的信息类型     |
| settingState         | VPSettingFunctionState                                | 设置还是读取               |
| settingCompleteBlock | void(^)(VPSettingFunctionCompleteState completeState) | 设置某个功能完成之后的状态 |

### 示例代码

```swift
 VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingBaseFunctionType(.automaticHRTest, settingState: .readFunctionState) { [weak self] state in
        if state == .functionCompleteUnknown || state == .functionCompleteFailure {
            monitorHeight = 0
        } else {
            self?.monitorSW.isOn = state == .functionCompleteOpen
        }

    }
```



##  设置和读取心率报警数据

### 前提

设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDKSettingDeviceHeartAlarmWithHeartAlarmModel:(VPDeviceHeartAlarmModel *)heartAlarmModel settingMode:(NSUInteger)settingMode successResult:(void(^)(VPDeviceHeartAlarmModel *heartAlarmModel))settingHeartAlarmResultBlock failureResult:(void(^)(void))settingHeartAlarmFailureBlock;
```

### 参数解释

| 参数                          | 参数类型                                          | 备注                                                         |
| ----------------------------- | ------------------------------------------------- | ------------------------------------------------------------ |
| heartAlarmModel               | VPDeviceHeartAlarmModel                           | 心率报警模型 (ps: 当settingMode为2 时 传入VPDeviceHeartAlarmModel()) |
| settingMode                   | NSUInteger                                        | 设置心率报警的模式0代表**关闭** 1代表**开启** 2代表**读取**设备心率报警信息 |
| settingHeartAlarmResultBlock  | void(^)(VPDeviceHeartAlarmModel *heartAlarmModel) | 读取和设置成功后的回调                                       |
| settingHeartAlarmFailureBlock | void(^)(void)                                     | 读取和设置失败的回调                                         |

### 示例代码

```swift
    
    // MARK: - 心率提醒
    /// 读取设备心率提醒数据
    public func getHeartRate(successResult: @escaping ((VPDeviceHeartAlarmModel?) -> Void), failureResult: @escaping (() -> Void)) {
        vpPeripheralManager.veepooSDKSettingDeviceHeartAlarm(with: VPDeviceHeartAlarmModel(), settingMode: 2, successResult: successResult, failureResult: failureResult)
    }
    
    /// 设置设备心率提醒数据
    /// - Parameters:
    ///   - model: 心率提醒model
    public func setHearRate(model: VPDeviceHeartAlarmModel, successResult: @escaping ((VPDeviceHeartAlarmModel?) -> Void), failureResult: @escaping (() -> Void)) {
        vpPeripheralManager.veepooSDKSettingDeviceHeartAlarm(with: model, settingMode: model.isOpen ? 1 : 0, successResult: successResult, failureResult: failureResult)
    }
    
```



# 体温功能
## 判断设备是否有体温功能

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel**

### 接口

> 体温功能  0: 表示没有  1: 有体温但无自动测量  2/4/5: 有体温且有自动测量
>
> 体温类型5的自动测量数据读取被整合到日常数据读取中了，不需要调用单独的接口去触发读。

```objective-c
@property (nonatomic, assign) NSUInteger temperatureType;
```





## 手动体温测量功能

### 前提

* 设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDK_temperatureTestStart:(BOOL)start result:(void (^)(VPTemperatureTestState state, BOOL enable, NSInteger progress, NSInteger tempValue, NSInteger originalTempValue))result;
```

### 参数解释

| 参数   | 参数类型                                                     | 备注              |
| ------ | ------------------------------------------------------------ | ----------------- |
| start  | Bool                                                         | YES 开启/ NO 关闭 |
| result | void (^)(VPTemperatureTestState state, BOOL enable, NSInteger progress, NSInteger tempValue, NSInteger originalTempValue) | 结果回调          |

### 回调参数解释

| 参数              | 参数类型               | 备注                                                     |
| ----------------- | ---------------------- | -------------------------------------------------------- |
| state             | VPTemperatureTestState | YES 开启/ NO 关闭                                        |
| enable            | BOOL                   | 参数表示设备是否正忙                                     |
| progress          | NSInteger              | 表示测量进度（0~100）                                    |
| tempValue         | NSInteger              | 表示体温值的10倍(单位摄氏度)                             |
| originalTempValue | NSInteger              | 表示原始温度值的10倍(单位摄氏度)，对应H Band中的体表温度 |

```objective-c
// 体温手动测试/自动监测开关状态
typedef NS_ENUM(NSUInteger, VPTemperatureTestState) {
    VPTemperatureTestStateUnsupported, // 不支持体温监测功能
    VPTemperatureTestStateOpen, // 体温监测打开
    VPTemperatureTestStateClose, // 体温监测关闭
};
```



## 读取设备体温数据

### 前提

* 读取数据完成后存储在数据库中，直接从数据库中拿数据
* 注意⚠️不要与hrv/血氧/日常数据等并发读取
* 体温类型(temperatureType)为5时，不支持本接口

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSdkStartReadDeviceTemperatureData:(void(^)(VPReadDeviceBaseDataState readState, NSUInteger totalDay, NSUInteger currentReadDayNumber, NSUInteger readCurrentDayProgress))readStateChangeBlock{}
```

### 回调参数解释

| 参数                   | 参数类型                  | 备注                  |
| ---------------------- | ------------------------- | --------------------- |
| readState              | VPReadDeviceBaseDataState | 枚举定义如下代码      |
| totalDay               | NSUInteger                | 设备保存体温的天数    |
| currentReadDayNumber   | NSUInteger                | 当前读取的天数        |
| readCurrentDayProgress | NSUInteger                | 当天读取进度（0~100） |

```objective-c
typedef NS_ENUM(NSInteger, VPReadDeviceBaseDataState) {//读取设备基本数据的状态变化
    VPReadDeviceBaseDataIdle = 0, // 未开始读取状态
    VPReadDeviceBaseDataStart = 1, //开始读取数据
    VPReadDeviceBaseDataReading = 2, //读取中
    VPReadDeviceBaseDataComplete,//读取全部完成
    VPReadDeviceBaseDataInvalid,//SDK不提供使用
};
```



##   获取设备某一天的体温自动测量数据

### 前提

* 设备已连接且支持体温功能

* 体温读取数据完成后存储在数据库中，直接从数据库中拿数据

### 类名

`VPDataBaseOperation`

### 接口

```objective-c
+ (NSArray *)veepooSDKGetDeviceTemperatureDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID;
```

### 参数解释

| 参数      | 参数类型 | 备注                              |
| --------- | -------- | --------------------------------- |
| queryDate | NSString | 要查询的日期格式为2021-06-07      |
| tableID   | NSString | 设备的mac地址，获取哪个设备的数据 |

### 返回数据

```objective-c
 /* 获取一天体温自动测量数据的数组，数组内是每5分钟的字典，格式如下
 NSDictionary *dataDic =  {
 VPDeviceTemperatrueDataMonthKey: month, 月份
 VPDeviceTemperatrueDataDayKey: day, 日
 VPDeviceTemperatrueDataHourKey: hour, 小时
 VPDeviceTemperatrueDataMinuteKey: minute, 分钟
 VPDeviceTemperatrueDataValueKey: value, 温度值（摄氏度）
 VPDeviceTemperatrueDataOriginalValueKey: riginalValue, 体表温度值（摄氏度）皮肤温度
 }
 */
```





## 体温单位切换

### 前提

* 设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDKSettingBaseFunctionType:(VPSettingBaseFunctionSwitchType)baseFunctionType settingState:(VPSettingFunctionState)settingState completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;
```

### 参数解释

| 参数                 | 参数类型                                              | 备注                                            |
| -------------------- | ----------------------------------------------------- | ----------------------------------------------- |
| baseFunctionType     | VPSettingBaseFunctionSwitchType                       | 功能类型， 传入此枚举值VPSettingTemperatureUnit |
| settingState         | VPSettingFunctionState                                | 设置或者读取某个功能，所有枚举值如下            |
| settingCompleteBlock | void(^)(VPSettingFunctionCompleteState completeState) | 回调中的状态枚举值如下                          |

```objective-c
typedef NS_ENUM(NSInteger, VPSettingFunctionState) {//设置获取读取某个功能
    VPReadFunctionState = 0, //读取某个功能的开关和有无
    VPSettingFunctionOpen = 1,//打开某个功能
    VPSettingFunctionClose = 2,//关闭某个功能
    VPSettingFunctionCancel = 3,//现在仅动态血压校准有效
    VPSettingFunction = 4,//设置某个功能
};

typedef NS_ENUM(NSInteger, VPSettingFunctionCompleteState) {//设置某个功能完成之后的状态
    VPFunctionCompleteUnknown = 0, //设备没有此功能
    VPFunctionCompleteOpen = 1,//此功能已经打开
    VPFunctionCompleteClose = 2,//此功能已经关闭
    VPFunctionCompleteFailure = 3,//设置或者读取失败
    VPFunctionCompleteComplete = 4,//设置完成，针对Data设置的回复
};
```



## 体温自动监测开关

### 前提

* 设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDKSettingBaseFunctionType:(VPSettingBaseFunctionSwitchType)baseFunctionType settingState:(VPSettingFunctionState)settingState completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;
```

### 参数解释

| 参数                 | 参数类型                                              | 备注                                                     |
| -------------------- | ----------------------------------------------------- | -------------------------------------------------------- |
| baseFunctionType     | VPSettingBaseFunctionSwitchType                       | 功能类型， 传入此枚举值VPSettingAutomaticTemperatureTest |
| settingState         | VPSettingFunctionState                                | 设置获取读取某个功能，所有枚举值如下                     |
| settingCompleteBlock | void(^)(VPSettingFunctionCompleteState completeState) | 回调中的状态枚举值如下                                   |

```objective-c
typedef NS_ENUM(NSInteger, VPSettingFunctionState) {//设置获取读取某个功能
    VPReadFunctionState = 0, //读取某个功能的开关和有无
    VPSettingFunctionOpen = 1,//打开某个功能
    VPSettingFunctionClose = 2,//关闭某个功能
    VPSettingFunctionCancel = 3,//现在仅动态血压校准有效
    VPSettingFunction = 4,//设置某个功能
};

typedef NS_ENUM(NSInteger, VPSettingFunctionCompleteState) {//设置某个功能完成之后的状态
    VPFunctionCompleteUnknown = 0, //设备没有此功能
    VPFunctionCompleteOpen = 1,//此功能已经打开
    VPFunctionCompleteClose = 2,//此功能已经关闭
    VPFunctionCompleteFailure = 3,//设置或者读取失败
    VPFunctionCompleteComplete = 4,//设置完成，针对Data设置的回复
};
```





# ECG功能

## 判断设备是否支持ECG

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel**

### 接口

 `0`：代没有此功能

 `1`：代表**E**系列

 `2`：代表**G**系列

```objective-c
@property (nonatomic, assign) NSInteger ecgType;
```





## ECG PTT(胸口模式)功能

### PTT状态改变监听

#### 前提

* 设备已连接且支持该功能

#### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

#### 接口

```objective-c
- (void)veepooSDKAddPTTStateListener:(void(^)(NSInteger pttState))pttListener;
```

#### 回调参数解释

| 参数     | 参数类型  | 备注                                               |
| -------- | --------- | -------------------------------------------------- |
| pttState | NSInteger | 0代表设备未处于PTT模式下, 1代表设备正处于PTT模式下 |

#### 示例代码

```swift
 //监听设备是否处于PTT模式下
  VPBleCentralManage.sharedBleManager()?
      .peripheralManage.veepooSDKAddPTTStateListener({[weak self] (state) in
      self?.pttStateLabel.text = state == 1 ? "设备已进入PTT模式" : "设备未进入PTT模式"
  })
```



###  PTT数据监听

#### 前提

* 设备已连接且支持该功能

#### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

#### 接口

```objective-c
- (void)veepooSDKPTTTest:(BOOL)start valueBlock:(void(^)(VPPttValueModel *valueModel))valueBlock signalBlock:(void(^)(NSArray <NSNumber *>*signals))signalBlock;
```

#### 参数解释

| 参数  | 参数类型 | 备注                |
| ----- | -------- | ------------------- |
| start | BOOL     | 开启或者关闭PTT测试 |

#### 返回数据

| 参数       | 参数类型        | 备注        |
| ---------- | --------------- | ----------- |
| valueModel | VPPttValueModel | PPT数据     |
| signals    | <NSNumber *>    | PPT信号变化 |

#### 示例代码

```swift
VPBleCentralManage.sharedBleManager()?
    .peripheralManage.veepooSDKPTTTest(sender.isSelected, valueBlock: {[weak self] (valueModel) in
        self?.handleValue(valueModel)
    }, signal: {[weak self] (signals) in
        self?.handleSignals(signals)
    })

 func handleValue(_ model: VPPttValueModel?) {
        switch model!.testState {
        case .normal:
            valueLabel.text = "心率:\(model!.heart)    HRV:\(model!.hrv)    QT:\(model!.qt)"
        case .busy:
            valueLabel.text = "设备在处理其他事情"
        case .leadFail:
            valueLabel.text = "设备导联脱落"
        default:
            valueLabel.text = ""
        }
    }
    
    func handleSignals(_ signals: [NSNumber]?) {
        guard let deviceSignals = signals else {
            return;
        }
        signalLabel.text = ""
        for signal in deviceSignals {
            signalLabel.text = (signalLabel.text)! + "    " +  "\(signal)"
        }
    }
```





## ECG测量


### 前提

* 设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

 开启或者关闭ECG测试，在测试过程中发现异常结束状态都代表此次测试已经结束，ECG测试是一个动态测试过程，测试过程中会有多个结果回调，用户测试完毕后要主动调用此方法结束测试

```objective-c
- (void)veepooSDKTestECGStart:(BOOL)start testResult:(void(^)(VPTestECGState testECGState, NSUInteger testProgress, VPECGTestDataModel *testModel))testECGResultBlock;
```

### 参数解释

| 参数                 | 参数类型                                                     | 备注                                 |
| -------------------- | ------------------------------------------------------------ | ------------------------------------ |
| start                | Bool                                                         | 开启或者关闭ECG测试                  |
| testECGResultBlock   | VPSettingFunctionState                                       | 设置获取读取某个功能，所有枚举值如下 |
| settingCompleteBlock | void(^)(VPTestECGState testECGState, NSUInteger testProgress, VPECGTestDataModel *testModel) | 回调中的参数解释如下                 |

### 回调参数解释

| 参数         | 参数类型           | 备注                                   |
| ------------ | ------------------ | -------------------------------------- |
| testECGState | VPTestECGState     | 测试过程中的状态变化，枚举值如下       |
| testProgress | NSUInteger         | 测试进度（0-100）                      |
| testModel    | VPECGTestDataModel | 测试中的数据返回，注意返回的是全量数据 |

```objective-c
typedef NS_ENUM(NSInteger,VPTestECGState) {//测试ECG过程中的状态变化
    VPTestECGStateStart = 0,//开始检测ECG，还没有测出结果
    VPTestECGStateTesting = 1,//正在检测ECG，已经测出心率值
    VPTestECGStateNotLead = 2,//导联脱落
    VPTestECGStateDeviceBusy = 3,//设备正忙不能测试了，测试已经结束
    VPTestECGStateOver = 4,//测试正常结束，人为结束
    VPTestECGStateFailure,//测试失败
    VPTestECGStateComplete,//测试已经完成
    VPTestECGStateNoFunction,//设备没有此功能
};
```

## ECG设备端离线存储数据获取

设备端离线存储数据读取被穿插带日常数据读取接口中

已连接状态下，SDK有监听设备离线测量完成的接口，可以订阅该接口，在触发回调的同时，去触发日常数据读取接口

### 前提

设备支持ECG离线存储功能

### 类名

`VPDataBaseOperation` && `VPPeripheralBaseManage`

### 接口

```objective-c
/// 获取设备某一天的所有设备端离线存储的ECG数据
/// @param queryDate 要查询的日期格式为2021-06-07
/// @param tableID 设备的mac地址，获取哪个设备的数据
+ (NSArray<VPECGTestDataModel *> *)veepooSDKGetDeviceOffStoreECGWithDate:(NSString *)queryDate andTableID:(NSString *)tableID;
```

设备测量离线存储完成回调接口

```objective-c
/// 设备端测量离线存储ECG功能完成回调
@property (nonatomic, copy) void(^deviceTestOffStoreECGDidFinishBlock)(void);
```

### 参数解释



### 示例代码

```swift
private func subscribe() {
        // 订阅设备端ECG离线测量完成事件
        VPBleCentralManage.sharedBleManager().peripheralManage.deviceTestOffStoreECGDidFinishBlock = {[weak self] in
            // 这里调用读取全部日常数据即可
            self?.reReadAllData()
        }
    }
    
private func reReadAllData() {
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSdkStartReadDeviceAllData {
            [weak self] (readDeviceBaseDataState, totalDay, currentReadDayNumber, readCurrentDayProgress) in
            if readDeviceBaseDataState == .complete {
                print("读取成功")
            }
        }
    }
```



# HRV功能

## 判断设备是否有HRV功能

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel**

### 接口

> 非0代表有hrv功能

```objective-c
@property (nonatomic, assign) NSInteger hrvType;
```





## 获取某天的HRV数据

### 前提

* 设备有HRV功能

### 类名

`VPDataBaseOperation`

### 接口

 ```objective-c
 + (NSArray *)veepooSDKGetDeviceHrvDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID;
 ```

### 参数解释

| 参数      | 参数类型 | 备注                                     |
| --------- | -------- | ---------------------------------------- |
| queryDate | NSString | 要查询的日期 格式为2017-02-09            |
| tableID   | NSString | 查询数据的ID 传想要获取数据设备的MAC地址 |

### 返回数据

```objective-c
// 获取一天hrv数据的数组，数组内是每一分钟的字典，格式如下
NSDictionary *riginalDic = @{
 VPHRVTimeKey:hrvTime, 时间
 VPHRVValueKey:hrvValue, hrv值
 VPHRVTempKey:hrvTemp1, 预留参数
 VPHRVHeartsKey:@[这里是字符串数组，代表一分钟内所有的rr间期值，每一个数乘以10代表一个rr间期值，洛伦兹散点图就是根据这个画的，要把所有分钟的rr间期值组合到一起]
 };
```

### 示例代码

```swift
public func getHRVDataFromDB(date: Date) -> [[String : Any]] {
        guard record.deviceAddress.isNotEmpty else {
            return []
        }
        
        guard let dicArray = VPDataBaseOperation.veepooSDKGetDeviceHrvData(withDate: date.hf.toString(formatter: .yyyy_MM_dd_v), andTableID: record.deviceAddress) as? [[String : Any]] else {
            return []
        }
        return dicArray
    }
```





# 睡眠功能

## 判断设备支持的睡眠功能类型

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel**

### 接口

`0`代表普通睡眠  

`2`代表无睡眠  

`其它`代表精准睡眠

```objective-c
@property (nonatomic, assign) NSInteger sleepType;
```



## 获取某一天的普通睡眠数据

### 前提

* 设备支持普通
* 睡眠功能

### 类名

`VPDataBaseOperation`

### 接口

 获取某一天睡眠的数据 一天可能有多段睡眠如 晚上睡一觉 白天睡一觉 而每一段睡眠又可能有多次的起夜

```objective-c
+ (NSArray *)veepooSDKGetSleepDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID;
```

### 参数解释

| 参数      | 参数类型 | 备注                                     |
| --------- | -------- | ---------------------------------------- |
| queryDate | NSString | 要查询的日期 格式为2017-02-09            |
| tableID   | NSString | 查询数据的ID 传想要获取数据设备的MAC地址 |

### 返回数据

```objective-c
 (
 {
 "DEEP_HOUR" = "2.833";//深睡的时间，单位小时
 HeartBasic = 1;//暂时无用
 "LIGHT_HOUR" = "3.667";//浅睡的时间，单位小时
 "SLEEP_LEVEL" = 3;//睡眠等级区间1-5个等级为:差 一般 好 很好 完美,也可以自定义语言
 "SLEEP_TIME" = "2017/02/09 01:15";//睡眠开始时间
 "SLE_HOUR" = 6;//睡眠总的小时，单位小时
 "SLE_MINUTE" = 30;//睡眠总的分钟，单位分钟 SLE_HOUR + SLE_MINUTE 或者 DEEP_HOUR + LIGHT_HOUR 为总的睡眠时间  或者用WAKE_TIME - SLEEP_TIME 选择用哪个计算总的睡眠时间都可以
 "SLE_LINE" = 010000011111111011111111000001110020000001100200000000000001111111111100001100;//深浅睡眠曲线，0代表浅睡 1代表深睡 2代表苏醒起夜  每个值代表5分钟睡眠时间，如第一个0 就是睡眠的头5分钟 第二个1就是头5-10分钟的睡眠 第三个0就是10-15分钟的睡眠 以此类推 根据此字符串 自定义深浅睡眠曲线或者图形
 "WAKE_TIME" = "2017/02/09 03:45";//睡眠结束时间
 WakeUpTime = 0;//每段睡眠的苏醒次数
 }
 {
 "DEEP_HOUR" = "2.833";
 HeartBasic = 1;
 "LIGHT_HOUR" = "3.667";
 "SLEEP_LEVEL" = 3;
 "SLEEP_TIME" = "2017/02/09 04:15";
 "SLE_HOUR" = 6;
 "SLE_MINUTE" = 30;
 "SLE_LINE" = 000000011111111011111111000001110000000001100000000000000001111111111100001100;
 "WAKE_TIME" = "2017/02/09 07:45";
 WakeUpTime = 0;
 }
 )
```





## 获取某一天的精准睡眠数据

### 前提

* 设备支持精准睡眠功能

### 类名

`VPDataBaseOperation`

### 接口

获取某一天睡眠的数据 一天可能有多段睡眠如 晚上睡一觉 白天睡一觉 而每一段睡眠又可能有多次的起夜

```
+ (NSArray <VPAccurateSleepModel *>*)veepooSDKGetAccurateSleepDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID
```

### 参数解释

| 参数      | 参数类型 | 备注                                     |
| --------- | -------- | ---------------------------------------- |
| queryDate | NSString | 要查询的日期 格式为2017-02-09            |
| tableID   | NSString | 查询数据的ID 传想要获取数据设备的MAC地址 |

### 返回数据

```objective-c
@interface VPAccurateSleepModel : NSObject
//Type of sleep, upload A7 command sleep flag(睡眠的类型，上传A7指令睡眠标记位)
@property (nonatomic, strong) NSString *sleepType;
//Sleep time 入睡时间
@property (nonatomic, strong) NSString *sleepTime;
//Wake up time 起床时间
@property (nonatomic, strong) NSString *wakeTime;
//Sleep sign 睡眠标志
@property (nonatomic, strong) NSString *sleepTag;
//get up score 起夜得分
@property (nonatomic, strong) NSString *getUpScore;
//Deep sleep score 深睡得分
@property (nonatomic, strong) NSString *deepScore;
//Sleep efficiency score, efficiency score from night to deep sleep 睡眠效率得分，起夜到深睡的效率得分
@property (nonatomic, strong) NSString *sleepEfficiencyScore;
//Sleeping efficiency score, from the start of sleep to the first time into the deep sleep 入睡效率得分，从开始睡眠到第一次进入深睡的效率
@property (nonatomic, strong) NSString *fallAsleepScore;

//睡眠时长得分
@property (nonatomic, strong) NSString *sleepTimeScore;
//退出睡眠的模式
@property (nonatomic, strong) NSString *exitSleepMode;
//睡眠质量0到4, 依次代表1到5颗星
@property (nonatomic, strong) NSString *sleepQuality;
//起夜次数
@property (nonatomic, strong) NSString *getUpTimes;
//深浅睡眠模式
@property (nonatomic, strong) NSString *deepAndLightMode;
//睡眠总时长，单位分钟
@property (nonatomic, strong) NSString *sleepDuration;
//深睡时间，单位分钟
@property (nonatomic, strong) NSString *deepDuration;
//浅睡时间，单位分钟
@property (nonatomic, strong) NSString *lightDuration;
//起夜时间，单位分钟, 苏醒时长
@property (nonatomic, strong) NSString *getUpDuration;
//其他睡眠时间，单位分钟, 快速眼动期
@property (nonatomic, strong) NSString *otherDuration;
//第一次进入深睡时间，入睡效率
@property (nonatomic, strong) NSString *firstDeepDuration;
//起夜到深睡时间的平均值，睡眠效率
@property (nonatomic, strong) NSString *getUpToDeepAve;
//曲线上一个点代表的时间，单位秒，现在是60s
@property (nonatomic, strong) NSString *onePointDuration;
//精准睡眠类型, 1是精准睡眠, 0是普通睡眠
@property (nonatomic, strong) NSString *accurateType;
//失眠标志
@property (nonatomic, strong) NSString *insomniaTag;
//失眠得分
@property (nonatomic, strong) NSString *insomniaScore;
//失眠次数
@property (nonatomic, strong) NSString *insomniaTimes;
//beginTime开始时间,具体开始入睡多少分钟,endTime结束时间,具体开始入睡多少分钟
@property (nonatomic, strong) NSArray *insomniaRecord;
//睡眠曲线，16进制的字符串，客户端解析的时候在转换成数据流，每两个字节代表一个点(一分钟), 高位在前,低位在后, 其中高3个比特代表睡眠的状态,深睡(0)、浅睡(1)、快速眼动(2)、失眠(3)、苏醒(4) 如0x1000这个数, 取高三位0x1000>>13, 得到的值看是0到4中的哪个。
@property (nonatomic, strong) NSString *sleepLine;

//根据曲线转换的失眠时长
@property (nonatomic, strong) NSString *insomniaDuration;

//这两个字段, 如果lastType == 1 就代表要和上一段睡眠拼接, 如果nextType==1就代表要和下一段睡眠也拼接, 拼接后除了入睡、起床要修改, 曲线要拼接, 其他都用最后一段的
@property (nonatomic, strong) NSString *lastType;
@property (nonatomic, strong) NSString *nextType;
@property (nonatomic, strong) NSString *mac;
@end
```

睡眠曲线解析方法:

`VPAccurateSleepModel`

```objective-c
/* 
 sleepLine 睡眠曲线的解析方法，处理成字典对象，数据结构为
 @{
    @"index": 0, //NSNumber类型 下标，对应第几分钟的数据
    @"type": 0   //NSNumber类型 当前下标的睡眠状态，深睡(0)、浅睡(1)、快速眼动(2)、失眠(3)、苏醒(4)
 }
 注：KH系列没有【快速眼动(2)、失眠(3)】两种状态
 */
- (NSArray<NSDictionary *> *)parseSleepLine;
```




# 表盘功能

## 获取设备各种类型表盘个数

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel**

### 接口

```objective-c
// 普通表盘个数
@property (nonatomic, assign) NSUInteger dialCount;

// 市场表盘个数
@property (nonatomic, assign) NSUInteger marketDialCount;

// 照片表盘个数
@property (nonatomic, assign) NSUInteger photoDialCount;
```

>值为0 则代表不支持此功能
>
>比如 marketDialCount =0. 则意味着设备无表盘市场功能





## 表盘设置和读取接口

### 前提

* 设备已连接
* 设备不处于同步日常数据状态
* 如果主控是杰理平台，参考《Veepoo_iOS_2.2.XX集成文档.png》导入厂商所需的库
* ⚠️注意，如果是中科平台，需要引入ABParTool.framework

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDK_dialChannelWithChannelModel:(VPDialChannelModel)model
                                     dialType:(VPDeviceDialType)dialType
                               photoDialModel:(VPPhotoDialModel *)photoDialModel
                                       result:(void (^)(VPPhotoDialModel *photoDialModel, VPDeviceMarketDialModel *deviceMarketDialModel, NSError *error))result
                            transformProgress:(void (^)(double progress))transformProgress;
```



### 参数解释

| 参数              | 参数类型                                                     | 备注                                                         |
| ----------------- | ------------------------------------------------------------ | ------------------------------------------------------------ |
| model             | VPDialChannelModel                                           | 模式，枚举定义如下                                           |
| dialType          | VPDeviceDialType                                             | 表盘类型,枚举定义如下                                        |
| photoDialModel    | VPPhotoDialModel                                             | 照片表盘的模型 仅在 VPDialChannelModelSetupPhotoDial 模式下需要 |
| result            | void (^)(VPPhotoDialModel *photoDialModel, VPDeviceMarketDialModel *deviceMarketDialModel, NSError *error) | 回调函数，在VPDialChannelModelSetupPhotoDial 模式下无效 不同的模式使用不同的模型 |
| transformProgress | void (^)(double progress)                                    | 传输进度回调函数，仅在VPDialChannelModelSetupPhotoDial时有效 |

```objective-c
typedef NS_ENUM(NSUInteger, VPDialChannelModel) {
    VPDialChannelModelSetup = 1,        // 设置模式 内部用
    VPDialChannelModelRead,             // 读取模式
    VPDialChannelModelSetupPhotoDial,   // 照片表盘设置元素模式
};

typedef NS_ENUM(NSUInteger, VPDeviceDialType) {
    VPDeviceDialTypeDefault = 0,        // 默认烧录表盘
    VPDeviceDialTypeMarket,             // 市场表盘
    VPDeviceDialTypePhoto,              // 照片表盘
};
```

### 回调参数解释

| 参数                  | 参数类型                | 备注             |
| --------------------- | ----------------------- | ---------------- |
| photoDialModel        | VPPhotoDialModel        | 设备照片表盘数据 |
| deviceMarketDialModel | VPDeviceMarketDialModel | 设备市场表盘数据 |
| progress              | double                  | 照片表盘设置进度 |
| error                 | NSError                 | 失败结果回调     |

### 示例代码

```swift
  @IBAction func readPhotoDialDetailInfo(_ sender: UIButton) {
        VPBleCentralManage.sharedBleManager()?.peripheralManage.veepooSDK_dialChannel(with: .read, dialType: .photo, photoDialModel: nil, result: { [weak self](photoDialModel, deviceMarketDialModel, error) in
            self?.photoDialModel = photoDialModel! as VPPhotoDialModel
        }, transformProgress: nil);
    }
```





## 获取 Veepoo 服务器中的市场表盘

### 前提

* 需要提前获取到设备市场表盘数据 VPDeviceMarketDialModel
* 如果主控是杰理平台，参考《Veepoo_iOS_2.2.XX集成文档.png》导入厂商所需的库
* ⚠️注意，如果是中科平台，需要引入ABParTool.framework

### 类名

`VPMarketDialManager`

### 接口

```objective-c
- (void)getVeepooServerAllMarketDialsWithDeviceInfo:(VPDeviceMarketDialModel *)model
                                            success:(void(^)(NSArray<VPServerMarketDialModel *> * _Nullable response))success
                                            failure:(void(^)(NSError * _Nullable error, NSInteger errorcode))fairlure
```

### 参数解释

| 参数     | 参数类型                                                     | 备注             |
| -------- | ------------------------------------------------------------ | ---------------- |
| model    | VPDeviceMarketDialModel                                      | 设备市场表盘数据 |
| success  | void(^)(NSArray<VPServerMarketDialModel *> * _Nullable response) | 成功回调         |
| fairlure | void(^)(NSError * _Nullable error, NSInteger errorcode)      | 失败回调         |

### 示例代码

```swift
VPMarketDialManager.share().marketDialManager.getVeepooServerAllMarketDials(withDeviceInfo: deviceMarketDialModel) { [weak self](marketDialArray) in
    guard  let marketDialArray = marketDialArray  else {
        return
    }
    self?.marketDialArray = marketDialArray
    if marketDialArray.count > 0 {
        var str = ""
        for item in marketDialArray {
            str = str.appending("\(item.fileUrl) \n")
        }
        self?.textView.text = str
    }
} failure: { (error, code) in      
```



## 下载市场表盘的bin文件

### 前提

* 需要提前获取指定的`市场表盘模型`以及`设备的读取上来的市场表盘信息`

### 类名

`VPMarketDialManager`

### 接口

```objective-c
- (void)downloadMarketDialBinFileWithModel:(VPServerMarketDialModel *)model
                     deviceMarketDialModel:(VPDeviceMarketDialModel *)deviceMarketDialModel
                                   success:(void(^)(NSURL * _Nullable filePath))success
                                   failure:(void(^)(NSError * _Nullable error, NSInteger errorcode))fairlure;
```



### 参数解释

| 参数                  | 参数类型                                                | 备注                          |
| --------------------- | ------------------------------------------------------- | ----------------------------- |
| model                 | VPServerMarketDialModel                                 | 指定的市场表盘模型            |
| deviceMarketDialModel | VPDeviceMarketDialModel                                 | 设备的读取上来的信息 用来校验 |
| success               | void(^)(NSURL * _Nullable filePath)                     | 成功回调，返回 filePath       |
| fairlure              | void(^)(NSError * _Nullable error, NSInteger errorcode) | 失败回调                      |

### 示例代码

```swift
 VPMarketDialManager.share().downloadMarketDialBinFile(with: marketDialArray.first!, deviceMarketDialModel: deviceMarketDialModel) { [weak self](filePath) in
            self?.filePath = filePath!
            print("下载成功!")
        } failure: { (error, code) in
            
      }
```





## 开始传输市场表盘的bin文件到设备

### 前提

* 需提前获取到 bin 文件的路径
* bin 文件路径 从 downloadMarketDialBinFileWithModel:success:failure:（下载市场表盘bin文件） 中的success回调获取
* 注意⚠️表盘文件的文件名不允许修改，手表底层会进行校验
* 手表电量充足。注意⚠️ 表盘传输需要增加一个异常保护场景：手表电量很低时，如果发起表盘传输，在传输过程中手表可能会因低电关机，重新充电后，表盘会变黑。 我们建议每次传输前，先读取一遍手表当前电量，如果电量状态为低电，则禁止传输。

### 类名

`VPMarketDialManager`

### 接口

```objective-c
- (void)startTransferWithFilePath:(NSURL *)filePath transformProgress:(void(^)(double progress))transformProgress failure:(void(^)(NSError * _Nullable error))fairlure;
```

### 参数解释

| 参数              | 参数类型                           | 备注                                                         |
| ----------------- | ---------------------------------- | ------------------------------------------------------------ |
| filePath          | NSURL                              | bin 文件的路径  从 downloadMarketDialBinFileWithModel:success:failure: 中的success回调获取 |
| transformProgress | void(^)(double progress)           | 传输进度回调                                                 |
| fairlure          | void(^)(NSError * _Nullable error) | 错误回调                                                     |

### 示例代码

```swift
   VPMarketDialManager.share().startTransfer(withFilePath: filePath) { (progress) in
        print("进度: \(progress * 100) %")
    } failure: { (error) in
        if error != nil{
            print(error! as NSError)
        }
    }
```



## 屏幕风格设置与读取

### 前提

* 先根据VPPeripheralModel中的screenTypes获取屏幕风格设置的区间，如果为3代表可以设置1-3，如果为0代表没有此功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
/// 设备端表盘信息变更监听
@property (nonatomic, copy) void(^deviceDialDidChangeBlock)(VPDeviceDialType, int);
```

```
- (void)veepooSDKSettingDeviceScreenStyle:(int)screenStyle
                              settingMode:(NSUInteger)settingMode
                                 dialType:(VPDeviceDialType)dialType
                                   result:(void(^)(VPDeviceDialType dialType,int screenStyle, BOOL settingSuccess))settingScreenStyleWithDialTypeBlock;
```



### 参数解释

| 参数                                | 参数类型                                                     | 备注                                                       |
| ----------------------------------- | ------------------------------------------------------------ | ---------------------------------------------------------- |
| screenStyle                         | int                                                          | 市场表盘/照片表盘从1开始，默认表盘的从0开始; 读取的时候传0 |
| settingMode                         | NSUInteger                                                   | 1代表设置，2代表读取                                       |
| dialType                            | VPDeviceDialType                                             | 表盘类型：0 默认表盘 1 市场表盘 2 照片表盘                 |
| settingScreenStyleWithDialTypeBlock | void(^)(VPDeviceDialType dialType,int screenStyle, BOOL settingSuccess) | 设置后的回调，包括设置成功或者失败及设置后手环端的样式     |

### 示例代码

```swift
 VPBleCentralManage.sharedBleManager()?.peripheralManage.veepooSDKSettingDeviceScreenStyle(0, settingMode: 2, dialType: .market, result: { [weak self](dialType, screenStyle, settingSuccess) in
//            print("读取>> screenStyle: \(screenStyle), settingSuccess:\(settingSuccess)")
            self?.dialTypeLabel.text = "\(dialType.rawValue) - \(screenStyle)"
        })
```



## 开启杰理的文件系统

### 前提

* K(杰理)系列设备使用，开启杰理的文件系统，外设模型中CPUType==1表示K(杰理)系列

### 类名

`VPMarketDialManager`

### 接口

```objective-c
- (void)openJLDialFileSystemWithAction:(void(^)(BOOL success))action;
```

### 参数解释

| 参数   | 参数类型              | 备注       |
| ------ | --------------------- | ---------- |
| action | void(^)(BOOL success) | 成功或失败 |

### 示例代码

```swift
  func openJLDialFileSystem(result: @escaping ((Bool) -> Void)) {
        VPMarketDialManager.share().openJLDialFileSystem { isOpen in
            result(isOpen)
        }
    }
```



## 获取杰里文件系统中的文件列表

### 前提

* K(杰理)系列设备使用，外设模型中CPUType==1表示K(杰理)系列
* 注意⚠️请先调用{@link openJLDialFileSystemWithAction:}开启文件系统

### 类名

`VPMarketDialManager`

### 接口

```objective-c
- (void)getJLWatchNamesWithAction:(void(^)(NSArray<NSString *> * _Nullable array))action
```

### 参数解释

| 参数   | 参数类型                                       | 备注         |
| ------ | ---------------------------------------------- | ------------ |
| action | void(^)(NSArray<NSString *> * _Nullable array) | 文件名字列表 |



## 获取杰里芯片设备当前照片表盘和市场表盘名称

### 前提

* K(杰理)系列设备使用，外设模型中CPUType==1表示K(杰理)系列

### 类名

`VPMarketDialManager`

### 接口

```objective-c
- (void)getJLCurrentPhotoAndMarketWatchNameWithArray:(NSArray<NSString *> *)array
                                              result:(void(^)(NSString *_Nullable photoWatchName, NSString * _Nullable marketWatchName))result;
```

### 参数解释

| 参数   | 参数类型                                                     | 备注                                                         |
| ------ | ------------------------------------------------------------ | ------------------------------------------------------------ |
| array  | NSArray<NSString *> *                                        | 文件列表，请确保传输的数组不为空且包含WATCH的元素            |
| result | void(^)(NSString *_Nullable photoWatchName, NSString * _Nullable marketWatchName) | 照片表盘和市场表盘的结果回调，照片表盘为空表示该项目无照片表盘，市场表盘为空表示设备当前未传输过照片表盘 |





# 联系人功能

## 判断设备是否支持添加联系人

### 前提

* 设备已连接
* 支持BT功能

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel**

### 接口

```objective-c
// 通讯录类型 1代表有 0表示没有
@property (nonatomic, assign) NSUInteger contactType;
```



## 操作设备联系人

### 前提

* 设备已连接
* BT已连接
* 设备支持联系人功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDKSettingDeviceContactsWithOpCode:(VPDeviceContactsOpCode)opCode
                                         opModel:(VPDeviceContactsModel *)opModel
                                            toID:(int)toID
                                     resultBlock:(void(^)(VPDeviceContactsOpState state, NSArray<VPDeviceContactsModel *> *contactModels))resultBlock;
```

### 参数解释

| 参数        | 参数类型                                                     | 备注                     |
| ----------- | ------------------------------------------------------------ | ------------------------ |
| opCode      | VPDeviceContactsOpCode                                       | 操作类型，所有枚举值如下 |
| opModel     | VPDeviceContactsModel                                        | opCode为读取时无效       |
| toID        | Int                                                          | 目标id 仅移动操作时有效  |
| resultBlock | void(^)(VPDeviceContactsOpState state, NSArray<VPDeviceContactsModel *> *contactModels) | 结果回调                 |

```objective-c
// 设备通讯录操作类型
typedef NS_ENUM(NSUInteger, VPDeviceContactsOpCode) {
    VPDeviceContactsOpCodeRead = 0,    // 读取
    VPDeviceContactsOpCodeAdd,         // 添加
    VPDeviceContactsOpCodeDelete,      // 删除
    VPDeviceContactsOpCodeMove         // 移动
};
```



### 结果回调参数解释

| 参数          | 参数类型                         | 备注                             |
| ------------- | -------------------------------- | -------------------------------- |
| state         | VPDeviceContactsOpState          | 通讯录操作状态                   |
| contactModels | NSArray<VPDeviceContactsModel *> | 设备返回的操作后的联系人模型数组 |

```objective-c
// 通讯录操作状态
typedef NS_ENUM(NSUInteger, VPDeviceContactsOpState) {
    VPDeviceContactsOpStateNoFunction = 0,  // 不支持该功能
    VPDeviceContactsOpStateReading,         // 读取中
    VPDeviceContactsOpStateComplete,        // 操作成功
    VPDeviceContactsOpStateFailure          // 操作失败
};
```

## SOS联系人功能

本功能依附于联系人，将联系人设置为SOS联系人，可在设备上触发SOS拨打

### 前提

有联系人功能且支持SOS功能，可通过 `VPBleCentralManage.sharedBleManager().peripheralModel.contactType == 2` 判断

### 类名

`VPPeripheralBaseManage`

### 接口

```objective-c
/// 通讯录的SOS电话拨打次数 Number of SOS calls made in the address book
/// @param opCode 操作类型  读取/设置
/// @param times 次数，请自行限制在 resultBlock 读取返回的[timesMin, timesMax]内，仅设置时有效
/// @param resultBlock 结果回调，设置操作时 返回的timesMin和timesMax为0
- (void)veepooSDKSettingDeviceContactsSOSInfoWithOpCode:(VPSOSOperationType)opCode
                                                  times:(int)times
                                            resultBlock:(void(^)(VPDeviceContactsOpState state, int times, int timesMin, int timesMax))resultBlock;
```

### 参数解释

| 参数        | 参数类型           | 备注               |
| ----------- | ------------------ | ------------------ |
| opCode      | VPSOSOperationType | 操作类型           |
| times       | int                | 次数，仅设置时有效 |
| resultBlock | Block              | 结果回调           |

```objective-c
// SOS的操作类型
typedef NS_ENUM(NSUInteger, VPSOSOperationType) {
    VPSOSOperationTypeSetting,     // 设置
    VPSOSOperationTypeRead         // 读取
};
```

### 使用举例

读取

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingDeviceContactsSOSInfo(withOpCode: .read, times: 0) { (state, curTime, timesMin, timesMax) in
            if state == .complete {
                print("curTime:\(curTime), timesMin:\(timesMin), timesMax:\(timesMax)")
            }
        }
```

设置

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingDeviceContactsSOSInfo(withOpCode: .setting, times: 2) { (state, curTime, timesMin, timesMax) in
            if state == .complete {
                print("curTime:\(curTime), timesMin:\(timesMin), timesMax:\(timesMax)")
            }
        }
```



# 手环查找手机功能

### 前提

设备已连接且支持该功能，设备点击查找手机按钮后，下方接口会触发事件，应用层播放一段音频。

事件触发的频率为4秒一次，播放的音频每次不宜超过3秒钟。**部分设备会每秒触发一次**。

### 类名

`VPPeripheralBaseManage`

### 接口

```objective-c
//接收手环查找手机的回调，可以设置这个属性进行监听，设备查找手机过程中每4秒回调一次，使用者在接收回调后可以播放一个3秒钟的音频
@property (nonatomic, copy) void(^ReceiveDeviceSearchIphoneCommand)(void);
```

### 参数解释

无

### 返回数据

无

### 使用举例

```swift
// swift
VPBleCentralManage.sharedBleManager().peripheralManage.receiveDeviceSearchIphoneCommand = {
   print("播放一段3秒的音乐")
}
```



# 手机查找设备功能

## 判断设备是否支持手机查找设备功能

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel**

### 接口

手机查找手环功能  `0`代表没有，`1`代表有

```objective-c
@property (nonatomic, assign) NSUInteger searchDeviceFunction;
```



## 手机查找设备功能

### 前提

* 设备已连接
* 设备支持手机查找手环功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDK_searchDeviceFuntionWithState:(BOOL)open result:(void (^)(BOOL open, VPSearchDeviceFunctionState state))result;
```

### 参数解释

| 参数   | 参数类型                                               | 备注                                                     |
| ------ | ------------------------------------------------------ | -------------------------------------------------------- |
| open   | BOOL                                                   | 开启或者关闭手机查找设备功能                             |
| result | void (^)(BOOL open, VPSearchDeviceFunctionState state) | open: 是否开启   state: 手机查找手环状态, 枚举值列表如下 |

```objective-c
// 手机查找手环状态
typedef NS_ENUM(NSUInteger, VPSearchDeviceFunctionState) {
    VPSearchDeviceFunctionStateUnsupported,   // 功能不支持
    VPSearchDeviceFunctionStateEnter,         // 设备进入了查找状态
    VPSearchDeviceFunctionStateExit,          // 设备退出了查找状态
    VPSearchDeviceFunctionStateTimeout,       // 设备查找超时
};
```

### 示例代码

 ```swift
  VPBleCentralManage.sharedBleManager()?.peripheralManage.veepooSDK_searchDeviceFuntion(withState: !sender.isSelected, result: { [weak self](start, state) in
             print("state: \(state.rawValue)")
             if state.rawValue == 2 || state.rawValue == 3 {//设备主动退出或查找超时
                 self?.searchDeviceBtn.isSelected = false
             }
         })
 
 ```





# 消息通知功能

### 前提

* 设备已连接

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
- (void)veepooSDKSettingMessageType:(VPSettingMessageSwitchType)messageType settingState:(VPSettingFunctionState)settingState completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;
```

### 批处理接口

```objective-c
/// 消息推送(信息提醒) 批处理接口，内部会自动忽略设备不支持的推送类型
/// @param models 需要处理的推送类型数组
/// @param settingCompleteBlock 设置状态Block 内部会置空
- (void)veepooSDKBatchSettingWithMessageTypeModels:(NSArray<VPDeviceMessageTypeModel *> *)models
                                     completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;
```

### 参数解释

| 参数                 | 参数类型                                              | 备注                                                       |
| -------------------- | ----------------------------------------------------- | ---------------------------------------------------------- |
| messageType          | VPSettingMessageSwitchType                            | 要设置和读取的信息类型.所有值如下                          |
| settingState         | VPSettingFunctionState                                | 设置还是读取                                               |
| settingCompleteBlock | void(^)(VPSettingFunctionCompleteState completeState) | 设置和读取完成的回调，VPSettingFunctionCompleteState值如下 |

```objc
typedef NS_ENUM(NSInteger, VPSettingMessageSwitchType) {//关于来电提醒的类型选择
    VPSettingUnkonw = 1, //未知类型
    VPSettingCall = 2, //来电设置
    VPSettingSMS,//短信设置
    VPSettingWechat,
    VPSettingQQ,
    VPSettingSina,
    VPSettingFaceBook,
    VPSettingTwitter,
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
}

typedef NS_ENUM(NSInteger, VPSettingFunctionState) {//设置获取读取某个功能
    VPReadFunctionState = 0, //读取某个功能的开关和有无
    VPSettingFunctionOpen = 1,//打开某个功能
    VPSettingFunctionClose = 2,//关闭某个功能
    VPSettingFunctionCancel = 3,//现在仅动态血压校准有效
    VPSettingFunction = 4,//设置某个功能
};

typedef NS_ENUM(NSInteger, VPSettingFunctionCompleteState) {//设置某个功能完成之后的状态
    VPFunctionCompleteUnknown = 0, //设备没有此功能
    VPFunctionCompleteOpen = 1,//此功能已经打开
    VPFunctionCompleteClose = 2,//此功能已经关闭
    VPFunctionCompleteFailure = 3,//设置或者读取失败
    VPFunctionCompleteComplete = 4,//设置完成，针对Data设置的回复
};
```

### 示例代码

```swift
unowned let weakSelf = self
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingMessageType(VPSettingMessageSwitchType.settingAll, settingState: VPSettingFunctionState(rawValue: sender.tag)!) { (settingFunctionCompleteState) in
    switch settingFunctionCompleteState {
    case .functionCompleteUnknown:
        _ = AppDelegate.showHUD(message: "没有此功能", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
    case .functionCompleteFailure:
        _ = AppDelegate.showHUD(message: "设置失败", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
    case .functionCompleteOpen:
        _ = AppDelegate.showHUD(message: "设置成功，已经开启", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
        weakSelf.messageRemindTableView?.reloadData()
    case .functionCompleteClose:
        _ = AppDelegate.showHUD(message: "设置成功，已经关闭", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
        weakSelf.messageRemindTableView?.reloadData()
    case .functionCompleteComplete:
        _ = AppDelegate.showHUD(message: "设置完成", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
        weakSelf.messageRemindTableView?.reloadData()
    }
}
```





# 蓝牙通话功能

## 判断设备是否支持蓝牙通话

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel**

### 接口

> 设备的芯片类型 从杰理系列开始有 1表示杰理系列
>
> CPUType =`1` 代表支持蓝牙通, 其余情况则代表不支持

```objective-c
@property (nonatomic, assign) NSUInteger CPUType;
```





## 打开设备BT开关

### 前提

* 设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

 打开设备的BT开关，如果设备与手机系统未配对，会触发配对请求。

 BT的连接状态统一使用 {@link VPBTConnectStateChangeBlock} 进行判断

```objective-c
- (void)veepooSDK_openDeviceBTSwitch;
```



设置设备的BT多媒体开关开启或关闭，如果是开启 && BT 未开启，会同时开启 BT 功能 {@link: veepooSDK_*openDeviceBTSwitch}*

BT的连接状态统一使用 {@link VPBTConnectStateChangeBlock} 进行判断

```objective-c
- (void)veepooSDK_setDeviceBTWithMediaSwitch:(BOOL)mediaSwitch;
```

## 设备BT连接状态改变的回调

### 前提

* 设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

设备BT连接状态改变的回调

```objective-c
@property (nonatomic, copy) void(^VPBTConnectStateChangeBlock)(VPDeviceBTState btState, BOOL btSwitchOpen, BOOL mediaSwitchOpen);
```

### 回调参数解释

| 参数            | 参数类型        | 备注                         |
| --------------- | --------------- | ---------------------------- |
| btState         | VPDeviceBTState | BT连接状态                   |
| btSwitchOpen | BOOL            | 设备的BT开关是否开启 |
| mediaSwitchOpen | BOOL            | 是否通过设备播放手机媒体音频 |

```objective-c
typedef NS_ENUM(NSInteger, VPDeviceBTState) {
    VPDeviceBTStateDisConnect = 0, //未连接
    VPDeviceBTStateConnected,      //已连接
    VPDeviceBTStateAdvertising,    //广播中
};
```





# OTA升级

注意⚠️：

* SDK使用用户需自行集成产品所属的厂商DFU库

* OTA过程较长，如果电池电量不足，传输过程可能会因低电关机，建议电池电量在30%以上，才允许升级；

## 获取当前固件版本号

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralModel**

### 接口

```objective-c
//设备的显示版本，告知用户当前的版本是多少
@property (nonatomic, strong, readonly) NSString *deviceVersion;
```

### 示例代码

```swift
currentVersionLabel.text = "当前版本: " + VPBleCentralManage.sharedBleManager().peripheralModel.deviceVersion
```



## 获取新固件版本号以及升级描述

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：**VPBleCentralManage.sharedBleManager().peripheralModel**

### 接口

```objective-c
//设备网络升级版本，当用户收到有新固件版本的时候，告知用户升级的版本是多少
@property (nonatomic, strong, readonly) NSString *deviceNetVersion;

//设备升级更新版本描述，多个描述以$这个符号分隔，可以通过$进行拆分多个描述
@property (nonatomic, strong) NSString *deviceNetVersionDes;
```



### 示例代码

```swift
if VPBleCentralManage.sharedBleManager().peripheralModel.deviceNetVersion == nil {
    updateVersionLabel.text = "升级版本: " + "没有新版本"
}else {
    // 升级版本和升级新固件描述
    updateVersionLabel.text = "升级版本: " + VPBleCentralManage.sharedBleManager().peripheralModel.deviceNetVersion
    updateDesTextView.text = VPBleCentralManage.sharedBleManager().peripheralModel.deviceNetVersionDes.replacingOccurrences(of: "$", with: "\n")
}
```



## 远程固件OTA升级

### 前提

* 设备已连接
* 有新固件可供升级

### 类名

`VPDFUOperation`

### 接口

```objective-c
/// 检查当前设备是否有新固件版本，生产环境请使用本接口，测试可以使用{@link checkDeviceOTAInfoWithDebug:downloadProgress:completionHandler:}
/// @param downloadProgressBlock 固件下载进度
/// @param completionHandler 请求完成处理器，newVersion不为空表示有新固件
- (void)checkDeviceOTAInfoWithDownloadProgress:(void (^)(NSProgress *downloadProgress))downloadProgressBlock
                             completionHandler:(void (^)(NSString *newVersion, NSString *des, NSError *error))completionHandler;

/// 检查当前设备是否有新固件版本
/// @param debug 是否为测试环境，⚠️注意生产环境不能使用yes
/// @param downloadProgressBlock 固件下载进度
/// @param completionHandler 请求完成处理器，newVersion不为空表示有新固件
- (void)checkDeviceOTAInfoWithDebug:(BOOL)debug
                   downloadProgress:(void (^)(NSProgress *downloadProgress))downloadProgressBlock
                  completionHandler:(void (^)(NSString *newVersion, NSString *des, NSError *error))completionHandler;
```



```objective-c
/**
 升级调用的接口，SDK从我司服务器自动获取固件直接升级就可以

 @param dfuBlock 返回的状态和进度的block
 */
- (void)veepooSDKStartDfu:(DeviceDFUBlock)dfuBlock;
```

### 回调block参数解释

```objective-c
typedef void(^DeviceDFUBlock)(double progress, DeviceDFUState deviceDFUState);
```

| 参数           | 参数类型       | 备注                     |
| -------------- | -------------- | ------------------------ |
| progress       | double         | 升级进度                 |
| deviceDFUState | DeviceDFUState | 升级状态，所有枚举值如下 |

```objective-c
typedef NS_ENUM(NSInteger, DeviceDFUState) {
    DeviceDFUFileNotExist = 0,  //升级文件不存在
    DeviceDFUStart,             //开始升级
    DeviceDFUUpdating,          //升级中
    DeviceDFUSuccess,           //升级成功
    DeviceDFUFailure,           //升级失败
    DeviceDFUPrepared,          //K系列设备的数据校验完成
    DeviceDFUReboot             //K系列设备重启
};
```



### 示例代码

```swift
VPDFUOperation.dfuOperationShare().veepooSDKStartDfu { (dfuProgress, deviceDFUState) in
          switch deviceDFUState {
          case .fileNotExist:
              sender.isSelected = false
              _ = AppDelegate.showHUD(message: "升级文件不存在，不能升级", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
          case .start:
              _ = AppDelegate.showHUD(message: "开始升级", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
          case .updating:
              weakSelf.dfuProgressLabel.text = "升级进度: " + String(dfuProgress) + "%"
          case .success:
              sender.isSelected = false
              _ = AppDelegate.showHUD(message: "升级成功", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
          case .failure:
              sender.isSelected = false
              _ = AppDelegate.showHUD(message: "升级失败", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
          }
      }
```





## 本地固件OTA

### 前提

* 设备已连接

### 类名

`VPDFUOperation`

### 接口

```objective-c
/// 开发者自己传入升级文件路径升级
/// @param dfuBlock 升级回调,文件路径不存在或者文件格式不对都返回文件路径不存在
- (void)veepooSDKStartDfuWithFilePath:(NSString *)filePath result:(DeviceDFUBlock)dfuBlock;
```

### 参数解释

| 参数     | 参数类型                                                     | 备注                                  |
| -------- | ------------------------------------------------------------ | ------------------------------------- |
| filePath | NSString                                                     | 升级文件路径                          |
| dfuBlock | void(^DeviceDFUBlock)(double progress, DeviceDFUState deviceDFUState) | 具体释义同远程OTA接口中的回调参数解释 |

### 示例代码

```swift
VPDFUOperation.dfuOperationShare().veepooSDKStartDfu(withFilePath: filePath) { (dfuProgress, deviceDFUState) in
    switch deviceDFUState {
    case .fileNotExist:
        sender.isSelected = false
        _ = AppDelegate.showHUD(message: "升级文件不存在，不能升级", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
    case .start:
        _ = AppDelegate.showHUD(message: "开始升级", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
    case .updating:
        weakSelf.dfuProgressLabel.text = "升级进度: " + String(dfuProgress) + "%"
    case .success:
        sender.isSelected = false
        _ = AppDelegate.showHUD(message: "升级成功", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
    case .failure:
        sender.isSelected = false
        _ = AppDelegate.showHUD(message: "升级失败", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
    }
}
```



# 久坐功能

### 前提

设备已连接且支持该功能。

注意本接口无标志位判断设备是否支持久坐，要判断设备是否支持久坐，可以使用接口读取一遍信息，如果触发失败的回调，则表示设备不支持本接口

### 类名

`VPPeripheralBaseManage`

### 接口

```objective-c
- (void)veepooSDKSettingDeviceLongSeatWithLongSeatModel:(VPDeviceLongSeatModel *)longSeatModel
                                            settingMode:(NSUInteger)settingMode
                                          successResult:(void(^)(VPDeviceLongSeatModel *longSeatModel))settingLongSeatResultBlock
                                          failureResult:(void(^)(void))settingLongSeatFailureBlock;
```

### 参数解释

| 参数名                      | 类型                  | 备注                          |
| --------------------------- | --------------------- | ----------------------------- |
| longSeatModel               | VPDeviceLongSeatModel | 久坐的模型实例，见下表        |
| settingMode                 | NSUInteger            | 设置模式，0关闭、1开启、2读取 |
| settingLongSeatResultBlock  | Block                 | 成功结果回调                  |
| settingLongSeatFailureBlock | Block                 | 失败回调                      |

`VPDeviceLongSeatModel`

| 参数名              | 类型       | 备注                                       |
| ------------------- | ---------- | ------------------------------------------ |
| longSeatStartHour   | NSUInteger | 久坐提醒开始的小时 区间为0-23              |
| longSeatStartMinute | NSUInteger | 久坐提醒开始的分钟 区间为0-59              |
| longSeatEndHour     | NSUInteger | 久坐提醒结束的小时 区间为0-23              |
| longSeatEndMinute   | NSUInteger | 久坐提醒结束的分钟 区间为0-59              |
| longSeatGateValue   | NSUInteger | 久坐提醒的闸值 为多少分钟 区间为【30 240】 |
| longSeatState       | NSUInteger | 此为久坐提醒的状态，0代表关闭 1代表开启    |

### 返回数据

成功会触发`settingLongSeatResultBlock`

失败会触发`settingLongSeatFailureBlock`

### 使用举例

```swift
// swift
//初始化久坐模型
let longSeatModel = VPDeviceLongSeatModel(longSeatStartHour: 2, longSeatStartMinute: 30, longSeatEndHour: 18, longSeatEndMinute: 50, longSeatGateValue: 30, longSeatState: 1)

//设置
unowned let weakSelf = self;
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingDeviceLongSeat(with: longSeatModel, settingMode: 1, successResult: { (longSeatModel) in
    _ = AppDelegate.showHUD(message: "久坐设置成功", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
}) {
    _ = AppDelegate.showHUD(message: "久坐设置失败", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
}
```



# 闹钟功能

注意设备的闹钟功能存在多种版本，不同版本的闹钟不会同时存在，例如设备支持场景闹钟则不支持文字闹钟

## 文字闹钟

文字闹钟允许在设备端进行操作开关、时间设置等，但无法输入文字。

### 前提

设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`，可以参考SDK DEMO的 `VPTextAlarmClockSettingController` 类实现

### 接口

设备最多支持10组闹钟，应用层因增加限制添加闹钟个数的逻辑处理，否则设备可能会出现异常。

settingTextAlarmResultBlock不为空的情况下，在设备端操作闹钟状态，会触发回调，将数据同步到应用层

```objective-c
- (void)veepooSDKSettingDeviceTextAlarmWithTextAlarmModel:(VPDeviceTextAlarmModel *)alarmModel
                                              settingMode:(VPDeviceTextAlarmSettingModel)settingMode
                                            successResult:(void(^)(NSArray *alarmArray))settingTextAlarmResultBlock
                                            failureResult:(void(^)(void))settingTextAlarmFailureBlock;
```

### 参数解释

| 参数名                       | 类型                          | 备注                                                  |
| ---------------------------- | ----------------------------- | ----------------------------------------------------- |
| alarmModel                   | VPDeviceTextAlarmModel        | 文字闹钟对象，不能为空，读取的时候传初始化的默认对象  |
| settingMode                  | VPDeviceTextAlarmSettingModel | 1代表删除这组闹钟，2代表设置（增加或者修改）3代表读取 |
| settingTextAlarmResultBlock  | Block                         | 设置或者读取成功，返回当前所有的闹钟数                |
| settingTextAlarmFailureBlock | Block                         | 设置或者读取闹钟失败                                  |

```objective-c
// 文字闹钟的设置模式
typedef NS_ENUM(NSUInteger, VPDeviceTextAlarmSettingModel) {
    VPDeviceTextAlarmSettingModelDelete = 1,
    VPDeviceTextAlarmSettingModelAddOrChange,
    VPDeviceTextAlarmSettingModelRead
};
```

### 返回数据

文字闹钟对象数组

| 参数名      | 类型     | 备注                             |
| ----------- | -------- | -------------------------------- |
| alarmHour   | NSString | 闹钟小时                         |
| alarmMinute | NSString | 闹钟分钟                         |
| alarmState  | NSString | 闹钟状态，0代表关闭 1代表开启    |
| alarmID     | NSString | 闹钟ID，增删改查都需要用到这个   |
| repeatState | NSString | 闹钟重复状态，详情见表格下方释义 |
| alarmText   | NSString | 闹钟提醒的文字，最长支持60字节   |
| alarmDate   | NSString | 闹钟提醒的日期，无效字段         |

> 闹钟重复状态，0代表不重复要设置一个闹钟提醒的日期，其他情况是由8位2进制转换成10进制的字符串如：00000011，代表重复星期是周一和周二，repeatState就是3；二进制从后边往前推，开头的第一位一直为0，其他的一次代表周一至周日，第2位是周日，最后一位是周一，1代表重复，0代表这个星期不重复

### 使用举例

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingDeviceTextAlarm(with: VPDeviceTextAlarmModel(), settingMode: .read) { arr in
    // 成功返回
} failureResult: {
    // 失败
}
```

## 场景闹钟(新闹钟)

新闹钟是相对旧的闹钟设计而言，并非是最新版本闹钟的意思。等同于场景闹钟、标签闹钟

### 类名

`VPPeripheralBaseManage` 参考 SDK Demo `VPEditNewAlarmController` 的实现

### 接口

```objective-c
- (void)veepooSDKSettingDeviceNewAlarmWithNewAlarmModel:(VPDeviceNewAlarmModel *)alarmModel
                                            settingMode:(NSUInteger)settingMode
                                          successResult:(void(^)(NSArray *alarmArray))settingNewAlarmResultBlock
                                          failureResult:(void(^)(void))settingNewAlarmFailureBlock;
```

### 参数解释

| 参数名                      | 类型                  | 备注                                                  |
| --------------------------- | --------------------- | ----------------------------------------------------- |
| alarmModel                  | VPDeviceNewAlarmModel | 新闹钟的Model，不能为空，读取的时候传默认             |
| settingMode                 | NSUInteger            | 0代表删除这组闹钟，1代表设置（增加或者修改）2代表读取 |
| settingNewAlarmResultBlock  | Block                 | 设置或者读取成功，返回当前所有的闹钟数                |
| settingNewAlarmFailureBlock | Block                 | 设置或者读取闹钟失败                                  |

### 返回数据

场景闹钟对象数组

| 参数名      | 类型     | 备注                                                         |
| ----------- | -------- | ------------------------------------------------------------ |
| alarmHour   | NSString | 闹钟小时                                                     |
| alarmMinute | NSString | 闹钟分钟                                                     |
| alarmState  | NSString | 闹钟状态，0代表关闭 1代表开启                                |
| alarmID     | NSString | 闹钟ID，增删改查都需要用到这个                               |
| repeatState | NSString | 闹钟重复状态，详情见表格下方释义                             |
| alarmScene  | NSString | 闹钟提醒的场景，1-20，场景闹钟的icon从Demo中获取，不要混用，手环端是根据这个一一对应的 |
| alarmDate   | NSString | 闹钟提醒的日期，对单次提醒有效，重复星期提醒的默认给0000-00-00，所有格式都是这样的 |

> 闹钟重复状态，0代表不重复要设置一个闹钟提醒的日期，其他情况是由8位2进制转换成10进制的字符串如：00000011，代表重复星期是周一和周二，repeatState就是3；二进制从后边往前推，开头的第一位一直为0，其他的一次代表周一至周日，第2位是周日，最后一位是周一，1代表重复，0代表这个星期不重复

### 使用举例

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingDeviceNewAlarm(with: VPDeviceNewAlarmModel(), settingMode: 1) { arr in
    // 成功返回
} failureResult: {
    // 失败
}
```



# 女性功能

### 前提

设备已连接且支持该功能，女性功能为SDK的限制功能，需要先与我司商务联系，进行商务对接。

在权限未开启情况下，相应接口的职能无法生效。

### 类名

`VPPeripheralBaseManage`，参考SDK Demo `VPSettingFemaleRelatedController` 类实现

### 接口

```objective-c
- (void)veepooSDKSettingDeviceFemaleWithFemaleModel:(VPDeviceFemaleModel *)femaleModel
                                        settingMode:(NSUInteger)settingMode
                                      successResult:(void(^)(VPDeviceFemaleModel *deviceFemaleModel))settingFemaleResultBlock
                                      failureResult:(void(^)(void))settingFemaleFailureBlock;
```

### 参数解释

| 参数名                    | 类型                | 备注                                            |
| ------------------------- | ------------------- | ----------------------------------------------- |
| femaleModel               | VPDeviceFemaleModel | 女性功能对象实例化，见下表                      |
| settingMode               | NSUInteger          | 设置模式0代表关闭 1代表开启 2代表读设备女性信息 |
| settingFemaleResultBlock  | Block               | 设置或者读取成功                                |
| settingFemaleFailureBlock | Block               | 设置或者读取失败                                |

`VPDeviceFemaleModel`

| 参数名                   | 类型                | 备注                                                         |
| ------------------------ | ------------------- | ------------------------------------------------------------ |
| femaleState              | VPDeviceFemaleState | 处于哪个生理期                                               |
| lastMenstrualDate        | NSString            | 最后经期日期格式yyyy-MM-dd                                   |
| menstrualCircle          | NSInteger           | 经期周期                                                     |
| menstrualDays            | NSInteger           | 经期天数                                                     |
| currentMenstrualDays     | NSInteger           | 当前经期的时间天数，menstrualDays是一个人常规的经期天数，比如5天，但是这个月可能少一天也可能多一天，所以都了个此属性，此属性在彩屏项目上有效 |
| expectedDateOfChildbirth | NSString            | 预产期                                                       |
| babyBirthday             | NSString            | 宝宝的生日格式yyyy-MM-dd                                     |
| isGirl                   | BOOL                | 宝宝是否为女                                                 |

```objective-c
typedef NS_ENUM(NSInteger,VPDeviceFemaleState) {//女性项目属于哪个生理期
    VPDeviceFemaleStateNone = 0,//没有设置生理期
    VPDeviceFemaleStateMenstrual,//月经期
    VPDeviceFemaleStatePregnancy,//备孕期
    VPDeviceFemaleStateGestation,//怀孕期
    VPDeviceFemaleStateBaoma,//辣妈期
};
```

### 返回数据

成功触发`settingFemaleResultBlock`回调，失败触发`settingFemaleFailureBlock`回调

### 使用举例

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingDeviceFemale(with: femaleModel, settingMode: 2, successResult: { (deviceFemaleModel) in
    guard let deviceFemaleModel = deviceFemaleModel else {
        return
    }
    weakSelf.femaleModel = deviceFemaleModel
    weakSelf.femaleRelatedTableView?.reloadData()
    _ = AppDelegate.showHUD(message: "读取成功", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
}) {
    _ = AppDelegate.showHUD(message: "读取失败", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
}
```



# 拍照功能

### 前提

设备已连接且支持该功能，本功能需要客户自行设计并实现应用内拍照功能。手环的主要作用是控制拍照时刻，进入拍照后，点击手环端的拍照按钮或摇一摇，SDK端会收到一个拍照触发事件，应用层触发拍照即可。

### 类名

`VPPeripheralBaseManage`

### 接口

```objective-c
- (void)veepooSDKSettingCameraType:(VPCameraType)settingType settingAndMonitorResult:(void(^)(VPCameraType cameraType))cameraBlock;
```

### 参数解释

| 参数名      | 类型         | 备注             |
| ----------- | ------------ | ---------------- |
| settingType | VPCameraType | VPCameraType枚举 |
| cameraBlock | Block        | 结果回调         |

```objective-c
typedef NS_ENUM(NSInteger,VPCameraType) {
    VPCameraTypeExit = 0,//退出拍照
    VPCameraTypeEnter = 1,//进入拍照
    VPCameraTypePhoto = 2//开始拍照
};
```

### 返回数据

设备如果支持拍照，则会触发cameraBlock回调

### 使用举例

```swift
// swift
VPPeripheralManage.shareVPPeripheralManager().veepooSDKSettingCameraType(.enter) { type in
	  print(type.rawValue)
}
```





# 手环运动功能

## 手环运动历史数据获取

### 前提

设备已连接且支持该功能

### 类名

`VPDataBaseOperation` 、`VPPeripheralBaseManage`

### 接口

```objc
// 先调用这个接口将数据从设备同步到SDK
- (void)veepooSDKStartReadDeviceRunningData:(void(^)(VPReadDeviceBaseDataState readState, NSUInteger totalTimes, NSUInteger currentReadTimes, NSUInteger readCurrentTimesProgress))readDeviceRunningBlock;
// 从SDK数据库中读取数据
+ (NSArray *)veepooSDKGetDeviceRunningDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID;
```

### 参数解释

| 参数名    | 类型     | 备注                            |
| --------- | -------- | ------------------------------- |
| queryDate | NSString | 要查询的日期，格式为:yyyy-MM-dd |
| tableID   | NSString | 设备的mac地址                   |

### 返回数据

```objc
[{
    aerobTime = 1260;
    averHeart = 81;
    averPace = 0;
    beginTime = "2023-05-17 20:16:25";
    crcValue = 47136;
    endTime = "2023-05-17 20:37:33";
    isHide = 0;
    oneMinuteData =     (
                {
            calValue = 0;
            disValue = 0;
            heartValue = 86;
            isPause = 0;
            packageCount = 00001;
            sportValue = 5;
            stepValue = 0;
        }
    );
    pauseCount = 0;
    pauseTotalTime = 0;
    recordCount = 5376;
    totalCal = 0;
    totalDis = 0;
    totalSport = 124;
    totalStep = 0;
    totalTime = 1268;
    type = 1;
}]
```

| 参数名         | 类型               | 备注                     |
| -------------- | ------------------ | ------------------------ |
| beginTime      | NSString           | 开始时间                 |
| endTime        | NSString           | 结束时间                 |
| averHeart      | NSString           | 平均心率                 |
| averPace       | NSString           | 平均配速                 |
| pauseCount     | NSString           | 暂停次数                 |
| pauseTotalTime | NSString           | 暂停时长                 |
| recordCount    | NSString           | 记录                     |
| totalCal       | NSString           | 总卡路里数，单位cal      |
| totalDis       | NSString           | 总路程，单位m            |
| totalSport     | NSString           | 总的运动量               |
| totalStep      | NSString           | 总的步数                 |
| totalTime      | NSString           | 运动总的时间             |
| type           | VPDeviceRuningMode | 运动类型                 |
| oneMinuteData  | NSArray            | 数组，每一分钟的数据结构 |
| crcValue       | NSString           | 运动的crc值              |

每一分钟的数据结构

| 参数名       | 类型     | 备注               |
| ------------ | -------- | ------------------ |
| heartValue   | NSString | 心率               |
| disValue     | NSString | 里程               |
| calValue     | NSString | 卡路里             |
| isPause      | NSString | 是否暂停           |
| packageCount | NSString | 当前包号，无需处理 |
| sportValue   | NSString | 运动量             |
| stepValue    | NSString | 步数               |

### 使用举例

```swift
// 读取运动数据
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_readDeviceRunningData(withBlockNumber: 0) { (deviceRunningDict, totalPackage, currentPackage) in
            if currentPackage >= totalPackage {
                print(deviceRunningDict ?? "没有运动数据")
            }else {
                print("totalPackage:\(totalPackage) currentPackage:\(currentPackage)")
            }
        }
```

```objc
// 从数据库拿单天的运动数据
let arr = VPDataBaseOperation.veepooSDKGetDeviceRunningData(withDate: 0.getOneDayDateString(), andTableID: VPBleCentralManage.sharedBleManager().peripheralModel.deviceAddress)
```

## 手环运动模式开启与读取

### 前提

设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`

### 接口

注意，设备中存在的运动类型并不是全部，不同的项目存在不同的运动类型。并且运动模式需一一对应。

```objc
- (void)veepooSDKSettingDeviceRunning:(int)settingType
                              runMode:(VPDeviceRuningMode)runningMode
                               result:(void(^)(int runningType, BOOL settingSuccess))runningResultBlock;
```

监听设备端手环运动结束事件，block触发回调，可以调用读取数据接口

```objective-c
/// 设备端结束一组运动并产生有效数据时回调
@property (nonatomic, copy) void(^deviceSportDidFinishBlock)(BOOL success);
```

### 参数解释

| 参数名             | 类型               | 备注                                                         |
| ------------------ | ------------------ | ------------------------------------------------------------ |
| settingType        | int                | 0是关闭运动模式，1是开启运动模式，2是读取当前设备运动模式    |
| runningMode        | VPDeviceRuningMode | 具体参考枚举, 如果不是多运动给0, 判断多运动的方式见VPPeripheralModel下的runningType属性说明 |
| runningResultBlock | Block              | 设置和读取结果                                               |

```objc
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
```

### 返回数据

`runningResultBlock`

| 参数名         | 类型 | 备注                                                         |
| -------------- | ---- | ------------------------------------------------------------ |
| runningType    | int  | runningType为0代表不在运动模式下，1代表运动模式中，2代表其他忙碌状态,3代表运动模式结束连接状态下主动告知App,此参数只有在读取或者设置失败的时候做参考，或者在运动结束主动上报的时候用 |
| settingSuccess | BOOL | 设置或读取是否成功，如果失败，可以参考runningType类型来看一下原因，如运动模式已经开启，再次开启，就会失败，或者设备在做其他操作 |

### 使用举例

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingDeviceRunning(1, run: VPDeviceRuningMode.outdoorRun ) { type, success in
            // to do ...
        }
```

# 天气功能

### 前提

设备已连接且支持该功能，应用层需自行接入第三方天气数据源，SDK内部仅负责进行数据传输。

我司使用的第三方天气数据源为和风天气 https://www.qweather.com/

### 类名

`VPWeatherHandle`

### 接口

应用层先读取设备的天气开关等信息，然后请求第三方天气数据源

```objective-c
typedef void(^VPSyncWeatherResult)(VPWeatherSettingState state);
typedef void(^VPSettingWeatherResult)(VPWeatherSettingState state);
typedef void(^VPReadWeatherResult)(VPWeatherSettingState state, VPWeatherConfigModel * _Nullable cofigModel);

//SDK使用人，主要调用以下3个方法即可，Model自己配置好下发
//同步App的天气数据给设备
- (void)syncWeatherDataToDeviceWithWeatherServerModel:(VPWeatherServerModel *)serverModel result:(VPSyncWeatherResult)result;
//读取天气开关和单位
- (void)readWeatherInfo:(VPReadWeatherResult)result;
//设置天气开关和单位
- (void)settingWeatherInfo:(VPWeatherConfigModel *)settingModel result:(VPSettingWeatherResult)result;
```

### 参数解释

| 参数名       | 类型                 | 备注                             |
| ------------ | -------------------- | -------------------------------- |
| serverModel  | VPWeatherServerModel | 要传输给设备的天气数据实例化对象 |
| result       | VPSyncWeatherResult  | 天气同步结果                     |
| settingModel | VPWeatherConfigModel | 天气相关配置的实例化对象         |

* VPWeatherServerModel

| 参数名   | 类型                                    | 备注                            |
| -------- | --------------------------------------- | ------------------------------- |
| lon      | double                                  | 经度                            |
| lat      | double                                  | 纬度                            |
| city     | NSString                                | 温度的城市或区域                |
| update   | NSString                                | 最后更新时间2020-05-09 09:08:34 |
| hourly   | NSArray<VPWeatherServerHourlyModel *>   | 逐3小时天气数组                 |
| forecast | NSArray<VPWeatherServerForecastModel *> | 未来逐天的天气数组              |

* VPWeatherServerHourlyModel

| 参数名  | 类型     | 备注                                      |
| ------- | -------- | ----------------------------------------- |
| time    | NSString | 时间，格式2020-02-28 05:00                |
| temp    | double   | 温度华氏度                                |
| uvi     | NSNumber | 紫外线强度指数                            |
| code    | Int      | 天气状态码 下方注释有详细对应天气状态关系 |
| wind_sc | NSString | 风向等级1-2                               |
| vis     | NSNumber | 能见度                                    |

* VPWeatherServerForecastModel

| 参数名    | 类型     | 备注                 |
| --------- | -------- | -------------------- |
| date      | NSString | 日期，格式2020-02-28 |
| maxTemp   | double   | 最高温度华氏度       |
| minTemp   | double   | 最低温度华氏度       |
| uvi       | NSNumber | 紫外线强度指数       |
| dayCode   | NSNumber | 白天天气状态码       |
| nightCode | NSNumber | 夜间天气状态码       |
| wind_sc   | NSString | 风向等级1-2          |
| vis       | NSNumber | 能见度               |

```objc
/** VPWeatherServerHourlyModel
 天气状态码对应天气状态关系 逐小时的状态与此关系一致
 “()” 表示不包含
 "[]" 表示包含
 
 [0,   4]          表示 - 晴天
 (4, 12]          表示 - 晴转多云
 (12, 16]        表示 - 阴天
 (16, 20]        表示 - 阵雨
 (20, 24]        表示 - 雷阵雨
 (24, 32]        表示 - 冰雹
 (32, 40]        表示 - 小雨
 (40, 48]        表示 - 中雨
 (48, 56]        表示 - 大雨
 (56, 72]        表示 - 暴雨
 (72, 84]        表示 - 小雪
 (84, 100]      表示 - 大雪
 (100, 155]    表示 - 多云
 其它 - 未知
 */
```

### 返回数据

* VPWeatherConfigModel

| 参数名      | 类型     | 备注                                                    |
| ----------- | -------- | ------------------------------------------------------- |
| switchState | int      | 0是关，1是开                                            |
| weatherUnit | int      | 0是摄氏度，1华氏度                                      |
| crc         | uint16_t | 设备当前天气的CRC，做来比对应用层存储的天气数据是否过期 |

```objc
typedef NS_ENUM(NSInteger, VPWeatherSettingState) {
    VPWeatherSettingStateNone = 0, //没有此功能
    VPWeatherSettingStateSuccess,  //成功
    VPWeatherSettingStateFailure,  //失败
};
```

### 使用举例

```objc
[[VPWeatherHandle share] readWeatherInfo:^(VPWeatherSettingState state, VPWeatherConfigModel * _Nullable cofigModel) {
        if (state == 1) {//读取成功
            // todo...
        }
    }];
```



# 血糖功能

## 血糖自动测量历史数据获取

血糖值值域为：**[3.00, 15.00]**

血糖风险等级需要设备的血糖类型值为5才支持；`bloodGlucoseType == 5`

### 前提

设备已连接且支持该功能，调用日常数据读取完成之后，从SDK数据库中获取血糖历史数据

###  类名

`VPDataBaseOperation`

### 接口

本接口返回到是每5分钟到血糖历史数据，应用层要怎么显示可以自行对返回的数据进行加工处理。

对于当天来说，数据是持续产生的，每次读取返回的数据数量不定。

```objective-c
+ (NSArray *)veepooSDKGetDeviceBloodGlucoseDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID;
```

### 参数解释

| 参数名    | 类型     | 备注                            |
| --------- | -------- | ------------------------------- |
| queryDate | NSString | 要查询的日期，格式为:yyyy-MM-dd |
| tableID   | NSString | 设备的mac地址                   |

### 返回数据

字典数组

```objective-c
NSDictionary *dataDic = {
    "time" = "16:30";
    "bloodGlucoses" =  [@"0.00"]; // 每5分钟的血糖值数组，数组中元素最少1个，至多5个。
    "bloodGlucoseLevels" = [@"0"];//血糖值对应的风险等级，1-3分别为低、中、高，设备的血糖类型(bloodGlucoseType)为5才支持，如果有则与血糖值是一一对应的。注意这个Key使用前需要做非空判断
}
```

| 参数名             | 类型     | 备注                               |
| ------------------ | -------- | ---------------------------------- |
| time               | NSString | 时间，格式：HH:mm                  |
| bloodGlucoses      | NSArray  | 血糖值数组                         |
| bloodGlucoseLevels | NSArray  | 血糖风险等级数组，与血糖值一一对应 |

### 使用举例

```swift
@IBAction func readDataBtnAction(_ sender: UIButton) {
    let tableID = VPBleCentralManage.sharedBleManager()?.peripheralModel.deviceAddress;
    let dateFormatter = DateFormatter.init()
    dateFormatter.dateFormat = "yyyy-MM-dd"
    dateFormatter.timeZone = TimeZone.init(identifier: "Asia/Shanghai")
    let dateStr = dateFormatter.string(from: Date.init())
    
    let arr = VPDataBaseOperation.veepooSDKGetDeviceBloodGlucoseData(withDate: dateStr, andTableID: tableID)
    print(arr as Any)
}
```

## 单项测量

### 类名

`VPPeripheralBaseManage`

### 接口

返回的血糖值结构为: 0.00，上报的value为100倍，显示的时候自行处理， 血糖值单位转换如下：`mmol/L => mg/dL`

公式：`floor((X mmol/L ) * 18 +0.5f) = Y mg/dL`

**血糖类型(bloodGlucoseType)为5情况下，level风险等级才有效**

```objective-c
- (void)veepooSDKTestBloodGlucoseStart:(BOOL)start
                       isPersonalModel:(BOOL)isPersonalModel
                            testResult:(void(^)(VPDeviceBloodGlucoseTestState testState, NSUInteger testProgress, NSUInteger value, NSUInteger level))testResult;
```

### 参数解释

| 参数名          | 类型  | 备注           |
| --------------- | ----- | -------------- |
| start           | BOOL  | 开始或结束测量 |
| isPersonalModel | BOOL  | 是否为私人模式 |
| testResult      | Block | 测量结果回调   |

```objective-c
// 血糖功能指令测试状态
typedef NS_ENUM(NSUInteger, VPDeviceBloodGlucoseTestState) {
    VPDeviceBloodGlucoseTestStateUnsupported,      // 设备不支持
    VPDeviceBloodGlucoseTestStateOpen,             // 开启测量
    VPDeviceBloodGlucoseTestStateClose,            // 关闭测量
    VPDeviceBloodGlucoseTestStateLowPower,         // 设备低电
    VPDeviceBloodGlucoseTestStateDeviceBusy,       // 设备正忙
    VPDeviceBloodGlucoseTestStateNotWear           // 设备佩戴检测未通过
};
```

### 使用举例

```swift
@IBAction func manualTestDataBtnAction(_ sender: UIButton) {
    sender.isSelected = !sender.isSelected
    VPBleCentralManage.sharedBleManager()?.peripheralManage.veepooSDKTestBloodGlucoseStart(sender.isSelected, isPersonalModel:false, testResult: { [weak self](state, progress, value, level) in
        var txt = ""
        if state == .unsupported{
            txt = "设备不支持该功能"
        }
        if state == .close {
            txt = "测量结束"
        }
        if state == .lowPower {
            txt = "设备低电"
        }
        if state == .deviceBusy {
            txt = "设备正忙"
        }
        if state == .notWear {
            txt = "设备佩戴检测失败"
        }
        if state == .open {
            txt = "进度：\(progress) % 值：\(value) 等级：\(level)"
        }        
        _ = AppDelegate.showHUD(message: txt, hudModel: MBProgressHUDModeText, showView: self!.view)
    });
}
```

## 血糖私人模式

### 前提

设备已连接且支持该功能

血糖私人模式需要用户先设置一个基准血糖值，涉及读取和设置血糖基准值

血糖私人模式打开之后，血糖自动测量的数据则以私人模式进行测量

### 类名

`VPPeripheralBaseManage`

### 接口

```objective-c
- (void)veepooSDKBloodGlucosePersonalWithOpCode:(NSInteger)opCode
                                          value:(CGFloat)value
                                           open:(BOOL)open
                                         result:(void(^)(BOOL success, CGFloat privateValue, NSInteger model))result;
```

### 参数解释

| 参数名 | 类型      | 备注                                                         |
| ------ | --------- | ------------------------------------------------------------ |
| opCode | NSInteger | 1为设置 2为读取                                              |
| value  | CGFloat   | 血糖值范围[3.00, 15.00]，不在该范围内会被强制修改为4.00 （读取时无效） |
| open   | BOOL      | 是否开启校准模式 0关闭 1开启（读取时无效）                   |
| result | Block     | 回调                                                         |

### 返回数据

| 参数名       | 类型      | 备注                     |
| ------------ | --------- | ------------------------ |
| success      | BOOL      | 成功/失败                |
| privateValue | CGFloat   | 血糖基准值               |
| model        | NSInteger | 是否开启，0未开启，1开启 |

### 使用举例

```swift
VPBleCentralManage.sharedBleManager()?.peripheralManage
            .veepooSDKBloodGlucosePersonal(withOpCode: 2, value: 0, open: true, result: {  [weak self](success, value, isOpen) in
        _ = AppDelegate.showHUD(message: "读取 \(success), \(value), \(isOpen)", hudModel: MBProgressHUDModeText, showView: self!.view)
        })
```

## 血糖多校准功能

单校准和多校准互斥，同一项目不会出现都有的情况

### 前提

血糖功能的类型为4/5/7(后期可能添加不同的类型，根据具体项目包含的功能判断)

### 类名

`VPPeripheralBaseManage`

### 接口

```objective-c
/// 血糖多校准的设置/读取，与 {@link: veepooSDKBloodGlucosePersonalWithOpCode:value:open:result:} 互斥
/// 通过 bloodGlucoseType 判断是否支持多校准，多校准有6个时间段的血糖参考值
/// @param opCode 1为设置 2为读取
/// @param model 血糖多校准的模型
/// @param result 回调函数
- (void)veepooSDKBloodGlucoseMultiPersonalWithOpCode:(NSInteger)opCode
                                               model:(VPMultiBloodGlucoseModel *)model
                                              result:(void(^)(BOOL success, VPMultiBloodGlucoseModel * model))result;
```

### 参数解释

| 参数名 | 类型                     | 备注                             |
| ------ | ------------------------ | -------------------------------- |
| opCode | NSInteger                | 1为设置 2为读取                  |
| model  | VPMultiBloodGlucoseModel | 多校准的参数模型，读取时可以不传 |
| result | Block                    | 回调                             |

VPMultiBloodGlucoseModel

| 参数名          | 类型                         | 备注                                      |
| --------------- | ---------------------------- | ----------------------------------------- |
| open            | BOOL                         | 是否已开启私人模式                        |
| beforeBreakfast | VPMultiBloodGlucoseItemModel | 早餐前，只能设置在凌晨2:00点到12:00点之间 |
| afterBreakfast  | VPMultiBloodGlucoseItemModel | 早餐后                                    |
| beforeLunch     | VPMultiBloodGlucoseItemModel | 午餐前                                    |
| afterLunch      | VPMultiBloodGlucoseItemModel | 午餐后                                    |
| beforeDinner    | VPMultiBloodGlucoseItemModel | 晚餐前                                    |
| afterDinner     | VPMultiBloodGlucoseItemModel | 晚餐后                                    |

VPMultiBloodGlucoseItemModel

| 参数名 | 类型     | 备注                                                 |
| ------ | -------- | ---------------------------------------------------- |
| hour   | uint8_t  | 小时，24制式，[0, 23]                                |
| minute | uint8_t  | 分钟，[0, 59]                                        |
| value  | uint16_t | 对应的血糖值，值域[300, 1500]，实际值域为[3.0, 15.0] |

### 使用举例

```swift
// setting 设置
        let model:VPMultiBloodGlucoseModel = .init()
        model.open = true
        model.beforeBreakfast = VPMultiBloodGlucoseItemModel(hour: 8, minute: 0, value: 8)
        
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKBloodGlucoseMultiPersonal(withOpCode: 1, model: model) { success, model in
            if success {
                guard let model = model else { return }
                print(model)
            }
        }
```



## 血糖单位切换

### 前提

设备已连接且支持该功能，可以参考`VPBaseFunctionRemindController`类中的实现

### 类名

`VPPeripheralBaseManage`

### 接口

```objective-c
- (void)veepooSDKSettingBaseFunctionType:(VPSettingBaseFunctionSwitchType)baseFunctionType
                            settingState:(VPSettingFunctionState)settingState
                           completeBlock:(void(^)(VPSettingFunctionCompleteState completeState))settingCompleteBlock;
```

### 参数解释

| 参数名               | 类型                            | 备注                                              |
| -------------------- | ------------------------------- | ------------------------------------------------- |
| baseFunctionType     | VPSettingBaseFunctionSwitchType | 要设置或读取的类型，使用VPSettingBloodGlucoseUnit |
| settingState         | VPSettingFunctionState          | 设置/读取                                         |
| settingCompleteBlock | Block                           | 回调                                              |

```objective-c
typedef NS_ENUM(NSInteger, VPSettingFunctionState) {//设置获取读取某个功能
    VPReadFunctionState = 0, //读取某个功能的开关和有无
    VPSettingFunctionOpen = 1,//打开某个功能
    VPSettingFunctionClose = 2,//关闭某个功能
    VPSettingFunctionCancel = 3,//现在仅动态血压校准有效
    VPSettingFunction = 4,//设置某个功能
};
```

### 返回数据

```objective-c
typedef NS_ENUM(NSInteger, VPSettingFunctionCompleteState) {//设置某个功能完成之后的状态
    VPFunctionCompleteUnknown = 0, //设备没有此功能
    VPFunctionCompleteOpen = 1,//此功能已经打开
    VPFunctionCompleteClose = 2,//此功能已经关闭
    VPFunctionCompleteFailure = 3,//设置或者读取失败
    VPFunctionCompleteComplete = 4,//设置完成，针对Data设置的回复
};
```

### 使用举例

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingBaseFunctionType(.bloodGlucoseUnit, settingState: .readFunctionState) { state in
		// todo...
}
```



# 血压功能

## 血压历史数据获取

### 前提

设备已连接且支持该功能，调用日常数据读取完成之后，从SDK数据库中获取血压数据

### 类名

`VPDataBaseOperation` , 参考SDK Demo `VPTestBloodController` 类实现

### 接口

获取某一天的血压历史数据，默认每10分钟一条血压数据。如果为10分钟一条，则一天至多有144条数据。

不同系列的设备，测量的频率不一致。

```objective-c
+ (NSArray *)veepooSDKGetBloodDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID;
```

### 参数解释

| 参数名    | 类型     | 备注                       |
| --------- | -------- | -------------------------- |
| queryDate | NSString | 查询日期，格式为yyyy-MM-dd |
| tableID   | NSString | 数据ID，传设备的MAC地址    |

### 返回数据

```objective-c
[
 {
    Time = "07:05";
    diastolic = "106";
    isManual = "N";
    systolic = "71";
    vein = "0";
 },
 {
    Time = "08:05";
    diastolic = "101";
    isManual = "N";
    systolic = "65";
    vein = "0";
 }
]
```

| 参数名    | 类型     | 备注                      |
| --------- | -------- | ------------------------- |
| Time      | NSString | 测量时间                  |
| diastolic | NSString | 舒张压(低压)              |
| isManual  | NSString | 是不是手动测量，固定为“N” |
| systolic  | NSString | 收缩压(高压)              |
| vein      | NSString | 无效字段                  |

### 使用举例

```swift
func obtainOneDayBloodData() {
        self.bloodDateLabel.text = bloodDayIndex.getOneDayDateString()
        let bloodDataBaseArray = VPDataBaseOperation.veepooSDKGetBloodData(withDate: self.bloodDateLabel.text, andTableID: VPBleCentralManage.sharedBleManager().peripheralModel.deviceAddress)
        
        guard let bloodDataArray = bloodDataBaseArray else {
            self.bloodArray = [[String: String]]()
            testBloodTableView.reloadData()
            return
        }
        
        self.bloodArray = bloodDataArray as! Array<[String : String]>
        
        testBloodTableView.reloadData()
    }
```

## 血压单项测试

### 类名

`VPPeripheralBaseManage`, 参考SDK Demo `VPTestBloodController` 类实现

### 接口

开启或者关闭血压测试 血压测试与心率测试不同，血压测试一次大概需要50-55秒时间，开发者可以根据这个时间自定义测试进度，每次测试结束才会有结果，即一次测试只能有一组值

```objective-c
- (void)veepooSDKTestBloodStart:(BOOL)start
                       testMode:(NSUInteger)testMode
                     testResult:(void(^)(VPTestBloodState testBloodState, NSUInteger testBloodProgress, NSUInteger highBlood, NSUInteger lowBlood))testBloodResultBlock;
```

### 参数解释

| 参数名               | 类型       | 备注                                         |
| -------------------- | ---------- | -------------------------------------------- |
| start                | BOOL       | 开始/结束测量                                |
| testMode             | NSUInteger | 测量模式，0通用模式，1私人模式，默认通用模式 |
| testBloodResultBlock | Block      | 测试结果的回调                               |

### 返回数据

**testBloodResultBlock**

```objc
typedef NS_ENUM(NSInteger,VPTestBloodState) {//测试血压过程中的状态变化
    VPTestBloodStateTesting = 0,//开始检测血压，还没有测出结果
    VPTestBloodStateDeviceBusy = 1,//设备忙，测试结束
    VPTestBloodStateTestFail = 2,//测试无效，即为测试失败
    VPTestBloodStateTestInterrupt = 3,//测试被人为结束
    VPTestBloodStateComplete = 4,//测试已经完成
    VPTestBloodStateNoFunction = 5,//设备没有血压功能
};
```

| 参数名            | 类型             | 备注            |
| ----------------- | ---------------- | --------------- |
| testBloodState    | VPTestBloodState | 测量状态        |
| testBloodProgress | NSUInteger       | 测量进度，0-100 |
| highBlood         | NSUInteger       | 高压值          |
| lowBlood          | NSUInteger       | 低压值          |

### 使用举例

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKTestBloodStart(sender.isSelected, testMode: 0) { (testBloodState, progress, systolic, diastolic) in
            if sender.isSelected {
                weakSelf.testProgressLabel.text = "测试进度:" + String(progress) + "%"
                weakSelf.systolicLabel.text = "高压:" + String(systolic)
                weakSelf.diastolicLabel.text = "低压:" + String(diastolic)
                switch testBloodState {
                case .testing://正在测试中
                    print("正在测试中")
                case .deviceBusy:
                    _ = AppDelegate.showHUD(message: "设备正忙，结束测试", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                    sender.isSelected = false
                case .testFail:
                    _ = AppDelegate.showHUD(message: "测试失败", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                    sender.isSelected = false
                case .testInterrupt:
                    _ = AppDelegate.showHUD(message: "人为结束测试", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                    sender.isSelected = false
                case .complete:
                    _ = AppDelegate.showHUD(message: "测试已经完成", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                    sender.isSelected = false
                case .noFunction:
                    _ = AppDelegate.showHUD(message: "设备暂时没有此功能", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                    sender.isSelected = false
                }
            }
        }
```

## 血压私人模式

血压私人模式需要用户先设置一个基准高低血压值，涉及读取和设置血压高低基准值

血压私人模式打开之后，血压自动测量的数据则以私人模式进行测量

### 类名

`VPPeripheralBaseManage`

### 接口

设置私人血压模式，设置的时候确保高压大于低压 如果设置模式为读取收缩压和舒张压都传0

```objective-c
- (void)veepooSDKSettingPersonalBloodWithModel:(VPDevicePrivateBloodModel *)privateBloodModel
                                   settingMode:(VPSettingFunctionState)settingMode
                                 successResult:(void(^)(VPDevicePrivateBloodModel *devicePrivateBloodModel))personalBloodModeResutBlock
                                 failureResult:(void(^)(void))personalBloodModeFailureBlock;
```

### 参数解释

| 参数名                        | 类型                      | 备注               |
| ----------------------------- | ------------------------- | ------------------ |
| privateBloodModel             | VPDevicePrivateBloodModel | 私人血压实例化对象 |
| settingMode                   | VPSettingFunctionState    | 设置模式           |
| personalBloodModeResutBlock   | Block                     |                    |
| personalBloodModeFailureBlock | Block                     |                    |

**VPDevicePrivateBloodModel**

| 参数名              | 类型       | 备注                                                         |
| ------------------- | ---------- | ------------------------------------------------------------ |
| systolicPressure    | NSUInteger | 收缩压即为高压                                               |
| diastolicPressure   | NSUInteger | 舒张压即为低压                                               |
| privateMode         | NSUInteger | 私人模式状态, 0为关闭 1为开启                                |
| dynamicCalibration  | BOOL       | 是否是需要动态校准的私人模式                                 |
| settingState        | NSUInteger | 0 是设置失败，1是设置成功，6是动态校准中，7是校准失败，8是校准成功，9是设备在被使用也属于校准失败的一种 |
| calibrationProgress | NSUInteger | 校准进度，仅带有动态校准功能的设备有用                       |

**VPSettingFunctionState**

```objc
typedef NS_ENUM(NSInteger, VPSettingFunctionState) {//设置获取读取某个功能
    VPReadFunctionState = 0, //读取某个功能的开关和有无
    VPSettingFunctionOpen = 1,//打开某个功能
    VPSettingFunctionClose = 2,//关闭某个功能
    VPSettingFunctionCancel = 3,//现在仅动态血压校准有效
    VPSettingFunction = 4,//设置某个功能
};
```

### 返回数据

设置/读取成功会触发`personalBloodModeResutBlock`回调，失败触发`personalBloodModeFailureBlock`

### 使用举例

```swift
//要先读取一下手环的数据，这个App显示一般以手环为主
        unowned let weakSelf = self
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingPersonalBlood(with: VPDevicePrivateBloodModel(), settingMode: .readFunctionState, successResult: { (devicePrivateModel) in
            weakSelf.privateBloodModel = devicePrivateModel
            if devicePrivateModel?.systolicPressure == 0 && devicePrivateModel?.diastolicPressure == 0 {
                _ = AppDelegate.showHUD(message: "手环还没有设置此功能", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
            }else {//展示给用户当前手环的值
                _ = AppDelegate.showHUD(message: "读取血压私人模式成功", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                weakSelf.systolicSlider.value = Float((devicePrivateModel?.systolicPressure)!)
                weakSelf.diastolicSlider.value = Float((devicePrivateModel?.diastolicPressure)!)
                weakSelf.bloodModeSegControl.selectedSegmentIndex = Int((devicePrivateModel?.privateMode)!)
                weakSelf.systolicLabel.text = "高压:" + String((devicePrivateModel?.systolicPressure)!)
                weakSelf.diastolicLabel.text = "低压:" + String((devicePrivateModel?.diastolicPressure)!)
                weakSelf.modeLabel.text = devicePrivateModel?.privateMode == 0 ? "模式:通用" : "模式:私人"
            }
        }) { 
            _ = AppDelegate.showHUD(message: "读取血压私人模式失败", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
        }
```





# 血氧功能

## 血氧自动测量历史数据获取

### 前提

设备已连接且支持该功能，调用日常数据读取完成之后，从SDK数据库中获取血氧历史数据

注意，血氧功能为SDK的限制功能，需要先与我司商务联系，进行商务对接。在被限制情况下，仅返回血氧值

### 类名

`VPDataBaseOperation` , 参考SDK Demo `VPTestOxygenController` 类实现

### 接口

注意，接口返回的数据是全天血氧的，但是设备的血氧数据只在**0-7点有效**，此为算法与产品及测量条件综合评估做的限制。

```objective-c
+ (NSArray *)veepooSDKGetDeviceOxygenDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID;
```

### 参数解释

| 参数名    | 类型     | 备注                            |
| --------- | -------- | ------------------------------- |
| queryDate | NSString | 要查询的日期，格式为:yyyy-MM-dd |
| tableID   | NSString | 设备的mac地址                   |

### 返回数据

字典数组

```objective-c
 NSDictionary *riginalDic = @{
        ApneaResult = 0;
        CardiacLoad = 0;
        HRV = 0;
        HeartValue = 65;
        Hypopnea = 0;
        HypoxiaTime = 0;
        IsHypoxia = 0;
        OxygenValue = 0;
        RespirationRate = 255;
        SportValue = 0;
        StepValue = 0;
        Temp1 = 75;
        Time = "00:00";
        protocolType = 2;
    };
```

| 参数名          | 类型     | 备注                                 |
| --------------- | -------- | ------------------------------------ |
| Time            | NSString | 时间                                 |
| OxygenValue     | NSString | 血氧值，限制模式下，仅返回本字段的值 |
| ApneaResult     | NSString | 呼吸暂停次数                         |
| CardiacLoad     | NSString | 心脏负荷                             |
| HRV             | NSString | HRV心率变异性                        |
| HeartValue      | NSString | 心率                                 |
| Hypopnea        | NSString | 低通气                               |
| HypoxiaTime     | NSString | 缺氧时间                             |
| IsHypoxia       | NSString | 是否缺氧                             |
| RespirationRate | NSString | 呼吸率                               |
| SportValue      | NSString | 运动量                               |
| StepValue       | NSString | 步数                                 |
| Temp1           | NSString | 调试参数                             |
| protocolTyp     | NSString | 协议版本                             |

### 使用举例

```objc
VPDataBaseOperation.veepooSDKGetDeviceOxygenData(withDate: "2020-05-27", andTableID: VPBleCentralManage.sharedBleManager().peripheralModel.deviceAddress)
```

## 单项测量

### 前提

设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`

### 接口

开启或者关闭血氧测试，测试的原理与心率相同，即一次测试会有多组值

```objective-c
- (void)veepooSDKTestOxygenStart:(BOOL)start
                      testResult:(void(^)(VPTestOxygenState testOxygenState, NSUInteger oxygenValue))testOxygenResultBlock;
```

### 参数解释

| 参数名                | 类型  | 备注          |
| --------------------- | ----- | ------------- |
| start                 | BOOL  | 开启/关闭测量 |
| testOxygenResultBlock | Block | 测量结果回调  |

### 返回数据

测试结果的回调，当测试为校准状态时，value为校准进度，其他时候为血氧测试值

```objc
typedef NS_ENUM(NSInteger,VPTestOxygenState) {//测试血氧过程中的状态变化
    VPTestOxygenStateStart = 0,//开始检测血氧，还没有测出结果
    VPTestOxygenStateTesting = 1,//正在检测血氧，已经测出血氧值
    VPTestOxygenStateNotWear = 2,//佩戴检测没有通过，测试已经结束
    VPTestOxygenStateDeviceBusy = 3,//设备正忙不能测试了，测试已经结束
    VPTestOxygenStateOver = 4,//测试正常结束，人为结束
    VPTestOxygenStateNoFunction = 5,//设备没有血氧功能
    VPTestOxygenStateCalibration = 6,//血氧校准中
    VPTestOxygenStateCalibrationComplete = 7,//血氧校准完成
    VPTestOxygenStateInvalid = 8,//血氧功能暂时不可用
};
```

### 使用举例

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKTestOxygenStart(sender.isSelected) { (testOxygenState, oxygenValue) in
            if  sender.isSelected {
                switch testOxygenState {
                case .start:
                    _ = AppDelegate.showHUD(message: "正在做测试准备，请保持正确姿势", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                case .testing: //正在检测血氧，已经测出血氧值
                    weakSelf.currentOxygenValueLabel.text = "当前血氧值:" + String(oxygenValue) + "%"
                case .notWear: //佩戴检测没有通过，测试已经结束
                    _ = AppDelegate.showHUD(message: "佩戴检测未通过", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                    sender.isSelected = false
                case .deviceBusy: //设备正忙不能测试了，测试已经结束
                    _ = AppDelegate.showHUD(message: "设备端正在操作", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                    sender.isSelected = false
                case .over: //测试正常结束，人为结束
                    _ = AppDelegate.showHUD(message: "测试结束", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                    sender.isSelected = false
                case .noFunction: //设备没有此功能
                    _ = AppDelegate.showHUD(message: "设备没有此功能", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                    sender.isSelected = false
                case .calibration: //校准中
                    weakSelf.currentOxygenValueLabel.text = "校准进度:" + String(oxygenValue) + "%"
                case .calibrationComplete: //校准完成
                    weakSelf.currentOxygenValueLabel.text = "校准进度:" + String(oxygenValue) + "%"
                default:
                    break
                }
            }else {
                if testOxygenState == .over {
                    _ = AppDelegate.showHUD(message: "测试结束", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
                }
            }
        }
```



# 翻(转)腕亮屏功能

### 前提

设备已连接且支持该功能

```
var tbyte:[UInt8] = Array(repeating: 0x00, count: 20)
        VPBleCentralManage.sharedBleManager().peripheralModel.deviceFuctionData.copyBytes(to: &tbyte, count: tbyte.count)
        if tbyte[11] != 1 {//先判断一下是否有这个功能
            _ = AppDelegate.showHUD(message: "手环没有翻腕亮屏功能", hudModel: MBProgressHUDModeText, showView: view)
            return
        }
```

### 类名

`VPPeripheralBaseManage`，参考SDK `VPRaiseHandSettingController` 类实现

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objc
- (void)veepooSDKSettingRaiseHandWithRaiseHandModel:(VPDeviceRaiseHandModel *)raiseHandModel
                                        settingMode:(NSUInteger)settingMode
                                      successResult:(void(^)(VPDeviceRaiseHandModel *raiseHandModel))settingRaiseHandResultBlock
                                      failureResult:(void(^)(void))settingRaiseHandFailureBlock;
```

### 参数解释

| 参数                         | 参数类型               | 备注                                                         |
| ---------------------------- | ---------------------- | ------------------------------------------------------------ |
| raiseHandModel               | VPDeviceRaiseHandModel | 翻腕亮屏模型                                                 |
| settingMode                  | NSUInteger             | 设置翻腕亮屏的模式0代表关闭 1代表开启 2代表读设备翻腕亮屏信息 |
| settingRaiseHandResultBlock  | Block                  | 成功回调                                                     |
| settingRaiseHandFailureBlock | Block                  | 失败回调                                                     |

* VPDeviceRaiseHandModel

| 参数                 | 参数类型   | 备注                                                         |
| -------------------- | ---------- | ------------------------------------------------------------ |
| raiseHandStartHour   | NSUInteger | 翻腕亮屏开始的小时 区间为0-23                                |
| raiseHandStartMinute | NSUInteger | 翻腕亮屏开始的分钟 区间为0-59                                |
| raiseHandEndHour     | NSUInteger | 翻腕亮屏结束的小时 区间为0-23                                |
| raiseHandEndMinute   | NSUInteger | 翻腕亮屏结束的分钟 区间为0-59                                |
| raiseHandState       | NSUInteger | 此为翻腕亮屏的状态，0代表关闭 1代表开启，开启的时候在设置时间内有效 |
| sensitive            | NSUInteger | 手环当前灵敏度                                               |
| defaultSensitive     | NSUInteger | 手环默认灵敏度，如果没有则代表没有灵敏度设置功能             |

### 示例代码

```swift
@IBAction func startSettingLongseatAction(_ sender: UIButton) {
        //建立模型
        let raiseHandModel = VPDeviceRaiseHandModel(raiseHandStartHour: UInt(startHourSlider.value), raiseHandStartMinute: UInt(startMinuteSlider.value), raiseHandEndHour: UInt(endHourSlider.value), raiseHandEndMinute: UInt(endMinuteSlider.value), raiseHandState: UInt(stateSegControl.selectedSegmentIndex), raiseHandSensitive: UInt(sensitiveSlider.value))
        
        //开始设置
        unowned let weakSelf = self;
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingRaiseHand(with: raiseHandModel, settingMode: UInt(stateSegControl.selectedSegmentIndex), successResult: { (raiseHandModel) in
            _ = AppDelegate.showHUD(message: "翻腕亮屏设置成功", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
        }) { 
            _ = AppDelegate.showHUD(message: "翻腕亮屏设置失败", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
        }
    }
```



# 屏幕亮度调节功能

### 前提

设备已连接且支持该功能

```
var tbyte:[UInt8] = Array(repeating: 0x00, count: 20)
        VPBleCentralManage
            .sharedBleManager().peripheralModel.deviceFuctionData.copyBytes(to: &tbyte, count: tbyte.count)
        if tbyte[13] != 1 {//先判断一下是否有这个功能
            _ = AppDelegate.showHUD(message: "手环没有亮度调节功能", hudModel: MBProgressHUDModeText, showView: view)
            return
        }
```

### 类名

`VPPeripheralBaseManage`，参考SDK `VPSettingBrightController` 类实现

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

> 比如你设置一个作用时间段为22:00-8:00 档位为firstBrightValue 其他时间段的亮度档位为otherBrightValue，那手环在22:00-8:00这个时间段按照firstBrightValue的档位显示亮度，其他时间显示otherBrightValue这个档位的亮度
>
>  如果设置为自动，会根据不同设备在不同时间段显示不同的档位，这个具体由手环决定
>
>  每个设备的最大档位也是不同的

```objc
- (void)veepooSDKSettingBrightWithBrightModel:(VPDeviceBrightModel *)brightModel
                                  settingMode:(NSUInteger)settingMode
                                successResult:(void(^)(VPDeviceBrightModel *brightModel))settingBrightResultBlock
                                failureResult:(void(^)(void))settingBrightFailureBlock;
```

### 参数解释

| 参数                      | 参数类型            | 备注                |
| ------------------------- | ------------------- | ------------------- |
| brightModel               | VPDeviceBrightModel | 亮度调节的模型      |
| settingMode               | NSUInteger          | 1代表设置 2代表读取 |
| settingBrightResultBlock  | Block               | 成功回调            |
| settingBrightFailureBlock | Block               | 失败回调            |

* VPDeviceBrightModel

| 参数                   | 参数类型  | 备注                                       |
| ---------------------- | --------- | ------------------------------------------ |
| firstBrightStartHour   | NSInteger | 第一个档位作用开始小时                     |
| firstBrightStartMinute | NSInteger | 第一个档位作用开始分钟                     |
| firstBrightEndHour     | NSInteger | 第一个档位作用结束小时                     |
| firstBrightEndMinute   | NSInteger | 第一个档位作用结束分钟                     |
| firstBrightValue       | NSInteger | 设置时间段的第一个档位                     |
| otherBrightValue       | NSInteger | 其他时间段亮度档位                         |
| isAutomatic            | BOOL      | 是否自动调节                               |
| maxBrightValue         | NSInteger | 最大的亮度调节档位                         |
| lastManualBrightValue  | NSInteger | 每次连接手动设置的otherBrightValue最后档位 |

### 示例代码

```swift
@IBAction func startSettingLongseatAction(_ sender: UIButton) {
        //建立亮度调节模型
        let brightModel = VPDeviceBrightModel(startHour: Int(brightStartHourSlider.value), startMinute: Int(brightStartMinuteSlider.value), endHour: Int(brightEndHourSlider.value), endMinute: Int(brightEndMinuteSlider.value), firstBrightValue: Int(firstBrightValueSlider.value), otherBrightValue: Int(otherBrightValueSlider.value))
        
        //开始设置
        unowned let weakSelf = self;
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingBright(with: brightModel, settingMode: 1, successResult: { (deviceBrightModel) in
            _ = AppDelegate.showHUD(message: "亮度调节设置成功", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
        }) { 
            _ = AppDelegate.showHUD(message: "亮度调节设置失败", hudModel: MBProgressHUDModeText, showView: weakSelf.view)
        }
    }
```



# 亮屏时长调节功能

### 前提

设备已连接且支持该功能

```swift
//1.先判断有没有此功能
let type = VPBleCentralManage.sharedBleManager().peripheralModel.screenDurationType
if type == 0 {
    _ = AppDelegate.showHUD(message: "该设备没有亮屏时长设置功能", hudModel: MBProgressHUDModeText, showView: view)
    return
}
```

### 类名

`VPPeripheralBaseManage`，参考SDK `VPSettingScreenDurationController` 类实现

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objc
- (void)veepooSDKSettingScreenDuration:(VPScreenDurationModel *)durationModel
                           settingMode:(NSUInteger)settingMode
                         successResult:(void(^)(VPScreenDurationModel *DurationModel))settingResult
                         failureResult:(void(^)(void))failureResult;
```

### 参数解释

| 参数          | 参数类型              | 备注                                      |
| ------------- | --------------------- | ----------------------------------------- |
| durationModel | VPScreenDurationModel | 设置屏幕时长模型，读取的时候不为nil就可以 |
| settingMode   | NSUInteger            | 1代表设置 2代表读取                       |
| settingResult | Block                 | 成功回调                                  |
| failureResult | Block                 | 失败回调                                  |

* VPScreenDurationModel

| 参数            | 参数类型  | 备注                     |
| --------------- | --------- | ------------------------ |
| currentDuration | NSInteger | 当前的亮屏时长           |
| defaultDuration | NSInteger | 设备默认的亮屏时长       |
| minDuration     | NSInteger | 设备可设置最小的亮屏时长 |
| maxDuration     | NSInteger | 设备可设置最大的亮屏时长 |

### 示例代码

```swift
//2.读取当前设备亮屏时长的信息
        VPBleCentralManage.sharedBleManager()
            .peripheralManage.veepooSDKSettingScreenDuration(VPScreenDurationModel(), settingMode: 2, successResult: {[weak self] (durationModel) in
                _ = AppDelegate.showHUD(message: "读取信息成功", hudModel: MBProgressHUDModeText, showView: (self?.view)!)
                self?.durationModel = durationModel!
                self?.updateUI()
        }) {[weak self] in
                _ = AppDelegate.showHUD(message: "读取信息失败", hudModel: MBProgressHUDModeText, showView: (self?.view)!)
        }
```



# 健康提醒功能

### 前提

设备已连接且支持该功能

### 类名

`VPPeripheralBaseManage`，参考SDK `VPDeviceHealthRemindViewController` 类实现

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objc
- (void)veepooSDKSettingHealthRemindWithRemindType:(VPDeviceHealthRemindType)remindType
                                            opCode:(NSInteger)opCode
                                       remindModel:(VPDeviceHealthRemindModel *)remindModel
                                       resultBlock:(void(^)(BOOL success, VPDeviceHealthRemindModel *successModel))resultBlock
                          deviceInfoDidChangeBlock:(void(^)(VPDeviceHealthRemindModel *changeModel))deviceInfoDidChangeBlock;
```

### 参数解释

| 参数                     | 参数类型                  | 备注                                           |
| ------------------------ | ------------------------- | ---------------------------------------------- |
| remindType               | VPDeviceHealthRemindType  | 提醒类型                                       |
| opCode                   | NSInteger                 | 1表示设置 2表示读取，读取时remindModel可以传空 |
| remindModel              | VPDeviceHealthRemindModel | 设置模型，仅在设置时有效                       |
| resultBlock              | Block                     | 结果回调                                       |
| deviceInfoDidChangeBlock | Block                     | 设备端信息存在变更时触发回调                   |

```objc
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
```

* VPDeviceHealthRemindModel

| 参数           | 参数类型                 | 备注                                     |
| -------------- | ------------------------ | ---------------------------------------- |
| type           | VPDeviceHealthRemindType | 提醒类型                                 |
| startHour      | NSInteger                | 开始时间-小时，请自行限制范围在[0,23]内  |
| startMinute    | NSInteger                | 开始时间-分钟，请自行限制范围在[0, 59]内 |
| endHour        | NSInteger                | 结束时间-小时，请自行限制范围在[0,23]内  |
| endMinute      | NSInteger                | 结束时间-分钟，请自行限制范围在[0, 59]内 |
| remindInterval | NSInteger                | 提醒间隔时长                             |
| open           | BOOL                     | 提醒是否开启                             |

### 示例代码

```swift
// 读取
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingHealthRemind(with: .all, opCode: 2, remindModel: nil) { [weak self]success, model in
            if (success) {
                if let model = model {
                    let index = Int(model.type.rawValue)
                    let start = String(format: "%02d:%02d", model.startHour, model.startMinute)
                    let end = String(format: "%02d:%02d", model.endHour, model.endMinute)
                    print("type:\(NameStrArr[index]), 起始:\(start), 结束- \(end), 间隔- \(model.remindInterval), 开启:\(model.open)")
                    _ = AppDelegate.showHUD(message: "读取成功", hudModel: MBProgressHUDModeText, showView: self!.view)
                    self!.mArr.append(model)
                    self!.tableView.reloadData()
                }
            }
        } deviceInfoDidChange: { [weak self] model in
            self!.deviceDidChange(model: model)
        }
```



# 身体成分功能

身体成分功能依赖于ECG，与ECG测量姿态一致，在手表正常佩戴情况下，无法自动测量。故该功能只有手动测量，分为指令开启测量和设备端离线测量。

离线测量指该次测量结果存储在手表端中，具有持久化的效果，连接状态下，可以将该数据通过[日常数据读取接口](#日常数据读取功能)读取到SDK中.

### 前提

支持该功能，可通过 `VPBleCentralManage.sharedBleManager().peripheralModel.bodyCompositionType` 判断

### 类名

`VPPeripheralBaseManage`，参考SDK `VPBodyCompositionViewController` 类实现

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

```objective-c
/// 身体成分单次测量开启或关闭
/// - Parameters:
///   - start: 开始或关闭
///   - progress: 进度回调，lead 0表示导联过了(表示手在电极片上)，1表示导联没过
///   - testResult: 结果回调
- (void)veepooSDKTestBodyCompositionStart:(BOOL)start
                                 progress:(void(^)(NSInteger lead, NSProgress *progress))progress
                               testResult:(void(^)(VPDeviceBodyCompositionState state, VPBodyCompositionValueModel *model))testResult;
```

```objective-c
/// 设备端测量身体成分完成回调
@property (nonatomic, copy) void(^deviceTestBodyCompositionDidFinishBlock)(void);
```

### 参数解释

| 参数       | 参数类型 | 备注               |
| ---------- | -------- | ------------------ |
| start      | BOOL     | 开始或关闭         |
| progress   | Block    | 进度和导联状态回调 |
| testResult | Block    | 结果回调           |

```objective-c
// 设备身体成分测量状态
typedef NS_ENUM(NSUInteger, VPDeviceBodyCompositionState) {
    VPDeviceBodyCompositionStateNoFunction,    // 设备没有此功能
    VPDeviceBodyCompositionStateDeviceBusy,    // 设备正忙不能开始测试
    VPDeviceBodyCompositionStateOver,          // 测试正常结束，人为结束
    VPDeviceBodyCompositionStateLowPower,      // 设备低电
    VPDeviceBodyCompositionStateFailure,       // 测试失败
    VPDeviceBodyCompositionStateComplete,      // 测试已经完成
};
```

VPBodyCompositionValueModel 的参数解释及值域范围 

身高、体重、性别 SDK 内部没有持久化数据，需应用层自行处理

| 参数 | 参数类型 | -               | -                                | -                                  | -                                  | -                                  |
| ---- | -------- | ---- | ---- | ---- | ---- | ---- |
|date| 测量日期 yyyy-MM-dd | - | - | - | - | - |
|testTime| 测量时间(结束时间) HH:mm:ss | **有效范围** | **偏低范围** | **正常范围** | **偏高范围** | **过高范围** |
|bmi| BMI | [4,1114] kg/m2 | [4,18.5)偏低 | [18.5,24.0)正常 | [24.0,28.0)超重 | [28.0,1114]肥胖 |
|bodyFatPercentage| 体脂率 | [2,48]% | 男 [2,17], 女 [2,25], 偏低 | 男 [18,22], 女 [26,31], 正常 | 男 [23,29], 女 [32,39], 超重 | 男 [30,48], 女 [40,48], 肥胖 |
|fatMass| 脂肪量 | [10,248] kg |  |  |  |  |
|leanBodyMass| 去脂体重 | [1,132] kg | [1,45.8)偏低 | [45.8,55.9], 标准 | (55.9,132], 优秀 |  |
|muscleRate| 肌肉率 | [39,90]% | [39,68.1), 偏低 | [68.1,84.8], 标准 | (84.8,90], 优秀 |  |
|muscleMass| 肌肉量 | [9,248] kg | [9,40.8), 偏低 | [40.8,50.8], 标准 | (50.8,248], 优秀 |  |
|subcutaneousFat| 皮下脂肪 | [1,47]% | [1,8.6), 偏低 | [8.6,16.7], 正常 | (16.7,47], 偏高 |  |
|bodyMoisture| 体内水分 | [28,79]% | [28,53.4), 偏低 | [53.4,66.6], 标准 | (66.6,79], 优秀 |  |
|waterContent| 含水量 | [7,217] kg |                                  |                                    |                                    |  |
|skeletalMuscleRate| 骨骼肌率 | [13,69]% | [13,25), 偏低 | [25,35], 标准 | (35,69], 优秀 |  |
|boneMass| 骨量 | [2.3,4.8] kg | [2.3,2.9), 偏低 | [2.9,3.7], 标准 | (3.7,4.8], 优秀 |  |
|proportionOfProtein| 蛋白质占比 | [4,26]% | [4,14.1), 偏低 | [14.1,17.7], 标准 | (17.7,26], 优秀 |  |
|proteinAmount| 蛋白质量 | [1,71] kg |  |  |  |  |
|basalMetabolicRate| 基础代谢率 | [25,14995] kcal | [25,1619), 偏低 | [1619,14995], 优秀 |  |  |



### 示例代码

测量

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKTestBodyCompositionStart(true) { lead, progress in
            if let progress = progress {
                print("lead = \(lead), progress = \(progress)")
            }
        } testResult: { [weak self]state, model in
            if state == .complete {
                if let model = model {
                    print(model)
                }
            }
            if state == .failure {
                print("测量失败")
            }
            if state == .over {
                print("手动结束")
            }
            self?.opButton.isSelected = false
        }
```

离线存储数据获取

```swift
let tableID = VPBleCentralManage.sharedBleManager()?.peripheralModel.deviceAddress;
        var date = "2023-09-22"
        let arr = VPDataBaseOperation.veepooSDKGetDeviceOffStoreBodyComposition(withDate: date, andTableID: tableID)
        
        guard let arr = arr else {
            print("没有数据")
            return
        }
        if arr.isEmpty {
            print("没有数据")
            return
        }
        print(arr)
```



# 血液成分功能

血液成分功能支持校准逻辑，同血压校准类似

有日常数据

### 前提

支持该功能，可通过 `VPBleCentralManage.sharedBleManager().peripheralModel.bloodAnalysisType` 判断

### 类名

`VPPeripheralBaseManage`，参考SDK `VPBloodAnalysisViewController` 类实现

获取途径：**VPBleCentralManage.sharedBleManager().peripheralManage**

### 接口

单次测量

```objective-c
/// 血液成分单次测量开启或关闭
/// @param start 开启/关闭
/// @param isPersonalModel 是否为私人模式
/// @param progress 进度回调
/// @param testResult 结果回调
- (void)veepooSDKTestBloodAnalysisStart:(BOOL)start
                        isPersonalModel:(BOOL)isPersonalModel
                               progress:(void(^)(NSProgress *progress))progress
                             testResult:(void(^)(VPDeviceBloodAnalysisState state, VPBloodAnalysisResultModel *model))testResult;
```

私人模式

```objective-c
/// 血液成分私人模式操作
/// @param opCode  1为设置 2为读取
/// @param open 是否开启，开启后，则设备端自动测量的血液成分依据设置的私人模式值进行测量
/// @param model 要设置的私人模式值，读取时可为空
/// @param result 结果回调
- (void)veepooSDKBloodAnalysisPersonalWithOpCode:(NSInteger)opCode
                                            open:(BOOL)open
                                           model:(VPBloodAnalysisResultModel *)model
                                          result:(void(^)(BOOL success, BOOL open, VPBloodAnalysisResultModel *model))result;
```

日常数据

```objective-c
/// 获取设备某一天的血液成分自动测量数据
/// @param queryDate 要查询的日期格式为2021-06-07
/// @param tableID 设备的mac地址，获取哪个设备的数据
+ (NSArray<VPDailyBloodAnalysisModel *> *)veepooSDKGetDeviceBloodAnalysisDataWithDate:(NSString *)queryDate
                                                                           andTableID:(NSString *)tableID;
```

### 参数解释

| 参数            | 参数类型 | 备注           |
| --------------- | -------- | -------------- |
| start           | BOOL     | 开始或关闭     |
| isPersonalModel | BOOL     | 是否为私人模式 |
| progress        | Block    | 进度回调       |
| testResult      | Block    | 结果回调       |

```objective-c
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
```

VPBloodAnalysisResultModel

| 参数                        | 参数类型 | 备注                                 | 有效范围      | 正常范围                                       |
| --------------------------- | -------- | ------------------------------------ | ------------- | ---------------------------------------------- |
| uricAcidValue               | double   | 尿酸 ，一位小数点，单位μmol/L        | [90.0,1000.0] | 男[150.0,420.0]μmol/L<br/>女[90.0,360.0]μmol/L |
| totalCholesterolValue       | double   | 总胆固醇，二位小数点，单位mmol/L     | [0.01,20.00]  | [2.8,5.17]mmol/L                               |
| triglycerideValue           | double   | 甘油三酸酯，二位小数点，单位mmol/L   | [0.01,20.00]  | [2.8,5.17]mmol/L                               |
| highDensityLipoproteinValue | double   | 高密度脂蛋白，二位小数点，单位mmol/L | [0.01,20.00]  | [2.8,5.17]mmol/L                               |
| lowDensityLipoproteinValue  | double   | 低密度脂蛋白，二位小数点，单位mmol/L | [0.01,20.00]  | [2.8,5.17]mmol/L                               |

单位转换公式:

| 参数                        | 参数名称     | 单位切换        | 转换公式               |
| --------------------------- | ------------ | --------------- | ---------------------- |
| uricAcidValue               | 尿酸         | μmol/L => mg/dL | 1μmol/L = 59.5 mg/dL   |
| totalCholesterolValue       | 总胆固醇     | mmol/L => mg/dL | 38.67mmol/L = 1 mg/dL  |
| triglycerideValue           | 甘油三酸酯   | mmol/L => mg/dL | 88.545mmol/L = 1 mg/dL |
| highDensityLipoproteinValue | 高密度脂蛋白 | mmol/L => mg/dL | 38.67mmol/L = 1 mg/dL  |
| lowDensityLipoproteinValue  | 低密度脂蛋白 | mmol/L => mg/dL | 38.67mmol/L = 1 mg/dL  |

### 示例代码

测量

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKTestBloodAnalysisStart(ture, isPersonalModel: false, progress: { progress in
            if let progress = progress {
                print("progress = \(progress)")
            }
        }, testResult: { [weak self]state, model in
            if state == .complete {
                if let model = model {
                    print(model)
                }
            }
            if state == .failure {
                print("测量失败")
            }
            if state == .over {
                print("手动结束")
            }
            self?.opButton.isSelected = false
        })
```

校准

```swift
let setModel:VPBloodAnalysisResultModel = .init()
        setModel.uricAcidValue = 9.4
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKBloodAnalysisPersonal(withOpCode: 1, open: false, model: nil) { success, openState, model in
            if let model = model {
                print(model)
            }
        }
```

日常数据

```swift
let tableID = VPBleCentralManage.sharedBleManager()?.peripheralModel.deviceAddress;
        let arr = VPDataBaseOperation.veepooSDKGetDeviceBloodAnalysisData(withDate: "2023-10-18", andTableID: tableID)
        
        guard let arr = arr else {
            print("当日没有血液成分数据")
            return
        }
```

# 世界时钟功能

### 前提

有该功能，通过VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.worldClockType判断，为0表示不支持

### 类名

VPPeripheralBaseManage

### 接口

```objective-c
/// 添加世界时钟
/// @param models 本地缓存的世界时钟，应用层对返回数据进行缓存，内部会校验缓存数据是否需要更新，避免多次重复读取
/// @param result 回调结果
- (void)veepooSDKWorldClockReadWithModels:(NSArray<VPWorldClockModel *> *)models
                                   result:(void(^)(BOOL, NSArray<VPWorldClockModel *> *))result;

/// 调整世界时钟的顺序
/// @param model 单个世界时钟
/// @param result 回调结果
- (void)veepooSDKWorldClockAddWithModel:(VPWorldClockModel *)model result:(void(^)(BOOL))result;


/// 删除世界时钟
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
```

### 参数解释

VPWorldClockModel

| 参数                   | 参数类型 | 备注                                                         |
| ---------------------- | -------- | ------------------------------------------------------------ |
| cityName               | NSString | 城市/地区名 下发时使用UTF-8编码                              |
| dataID                 | uint8_t  | ID 从1开始，最大为10（世界时钟最多添加10个）                 |
| standardTimeZoneDiffer | NSNumber | 时区的值(相较GMT时区有多少个15分钟，使用时转为int8_t类型，有正负 |

### 示例代码

```swift
// 读取
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKWorldClockRead(with: []) { success, models in
    guard let models = models else {
        return
    }
    if success {
        print("\(models.count)")
    }
}
```

# 自动测量时间间隔

### 前提

有该功能，通过VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.autoMonitSwitchType判断，为0表示不支持

注意，如果支持自动测量时间间隔设置，以心率为例，则不应该与下方接口混用

> veepooSDKSettingBaseFunctionType:settingState:completeBlock

### 科学睡眠配置说明

心率的配置，起始和结束时间一致，时间间隔为 0，则表示科学睡眠开启。

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPAutoMonitSwitchVC`的实现

### 接口

```objective-c
/// 读取设备自动测量的数据
/// - Parameter result: 数据回调
- (void)veepooSDKReadAutoMonitSwitchInfo:(void(^)(NSArray<VPAutoMonitTestModel *> *))result;

/// 设置设备自动测量
/// @param model 单个测量数据
/// @param result 设置结果回调
- (void)veepooSDKSetAutoMonitSwitchWithModel:(VPAutoMonitTestModel *)model
                                      result:(void(^)(BOOL success, VPAutoMonitTestModel *))result;
```

### 参数解释

```objective-c
// 类型枚举
typedef NS_ENUM(NSUInteger, VPAutoMonitTestType) {
    VPAutoMonitTestTypeHeartRate = 0x00,    // 脉率
    VPAutoMonitTestTypeBloodPressure,       // 血压
    VPAutoMonitTestTypeBloodGlucose,        // 血糖
    VPAutoMonitTestTypeStress,              // 压力
    VPAutoMonitTestTypeBloodOxygen,         // 血氧
    VPAutoMonitTestTypeBodyTemperature,     // 体温
    VPAutoMonitTestTypeLorentz,             // 洛伦兹
    VPAutoMonitTestTypeHRV,                 // HRV
    VPAutoMonitTestTypeBloodComponents      // 血液成分
    VPAutoMonitTestTypeFallReminder,      // 跌倒提醒
};
```

VPAutoMonitTestModel

| 参数             | 参数类型            | 备注                     |
| ---------------- | ------------------- | ------------------------ |
| type             | VPAutoMonitTestType | 数据类型                 |
| on               | BOOL                | 是否开启                 |
| minStepValue     | uint16_t            | 最小的步进               |
| supportRangeTime | BOOL                | 是否支持时间范围调整     |
| startHourRef     | uint8_t             | 开始时间参考-小时        |
| startMinuteRef   | uint8_t             | 开始时间参考-分钟        |
| endHourRef       | uint8_t             | 结束时间参考-小时        |
| endMinuteRef     | uint8_t             | 结束时间参考-分钟        |
| timeInterval     | uint16_t            | 当前的测量时间间隔，分钟 |
| startHour        | uint8_t             | 当前的开始测量时间-小时  |
| startMinute      | uint8_t             | 当前的开始测量时间-分钟  |
| endHour          | uint8_t             | 当前的结束测量时间-小时  |
| endMinute        | uint8_t             | 当前的结束测量时间-分钟  |
| sensitivity      | uint8_t             | 跌倒感应的灵敏度         |
| lowOxyOpen       | BOOL                | 低氧提醒开关状态         |
| isSupLowOxy      | BOOL                | 是否支持低氧提醒         |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKReadAutoMonitSwitchInfo { [weak self] models in
            guard let someModels = models else {
                return
            }
            self?.dataSource = someModels
            print(">>> \(someModels.count)")
        }
```

# 手动测量存储数据

### 前提

支持该功能，通过VPBleCentralManage.sharedBleManager().peripheralManage.supportManualTestType判断

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPManualTestDataVC`的实现

### 接口

```objective-c
/// 读取设备手动测量存储的数据
/// - Parameters:
///   - timestamp: 秒级时间戳，只返回时间戳之后的数据
///   - dataType: 需要返回的数据类型
///   - result: 结果回调
- (void)readManualTestDataWithTimestamp:(uint32_t)timestamp
                               dataType:(VPManualTestDataType)dataType
                                 result:(void(^)(VPManualTestDataModel *))result;
```



### 参数解释

VPManualTestDataType，通过supportManualTestType是否包含以下类型判断是否支持读取对应功能手动测量存储数据。同样通过以下类型查询对应的数据

| 参数                            | 参数类型   | 备注     |      |
| ------------------------------- | ---------- | -------- | ---- |
| VPManualTestDataBloodPressure   | NSUInteger | 血压     |      |
| VPManualTestDataHeartRate       | NSUInteger | 心率     |      |
| VPManualTestDataBloodSugar      | NSUInteger | 血糖     |      |
| VPManualTestDataStress          | NSUInteger | 压力     |      |
| VPManualTestDataBloodOxygen     | NSUInteger | 血氧     |      |
| VPManualTestDataTemperature     | NSUInteger | 体温     |      |
| VPManualTestDataMet             | NSUInteger | 梅脱     |      |
| VPManualTestDataHRV             | NSUInteger | HRV      |      |
| VPManualTestDataBloodComponents | NSUInteger | 血液成分 |      |
| VPManualTestDataHealthGlance    | NSUInteger | 微体检   |      |
| VPManualTestDataEmotion         | NSUInteger | 情绪     |      |
| VPManualTestDataFatigueLevel    | NSUInteger | 疲劳度   |      |
| VPManualTestDataGSR             | NSUInteger | 皮电     |      |
| VPManualTestDataAll             | NSUInteger | 所有     |      |



VPManualTestDataModel

| 参数             | 参数类型                                | 备注         |
| ---------------- | --------------------------------------- | ------------ |
| mac              | NSString                                | 设备MAC      |
| bloodPressureArr | NSArray<VPManualBloodPressureModel *> * | 血压数据数组 |
| bodyTempArr      | NSArray<VPManualBodyTempModel *> *      | 体温数组     |
| bloodCompArr     | NSArray<VPManualBloodCompModel *> *     | 血液成分数组 |
| heartRateArr     | NSArray<VPManualHeartRateModel *> *     | 心率数组     |
| bloodOxygenArr   | NSArray<VPManualBloodOxygenModel *> *   | 血氧数组     |
| bloodSugarArr    | NSArray<VPManualBloodSugarModel *> *    | 血糖数组     |
| healthGlanceArr  | NSArray<VPManualHealthGlanceModel *>    | 微体检数组   |
| hrvArr           | NSArray<VPManualHRVModel *>             | HRV数组      |
| gsrArr           | NSArray<VPManualGSRModel *>             | 皮电数组     |
| emotionArr       | NSArray<VPManualEmotionModel *>         | 情绪数组     |
| fatigueLevelArr  | NSArray<VPManualFatigueLevelModel *>    | 疲劳度数组   |
| stressArr        | NSArray<VPManualStressModel *>          | 压力数组     |
| metArr           | NSArray<VPManualMetModel *>             | 梅脱数组     |

VPManualBloodPressureModel

| 参数        | 参数类型 | 备注                                                         |
| ----------- | -------- | ------------------------------------------------------------ |
| timestamp   | uint32_t | 测量时间戳，秒级                                             |
| testModel   | uint8_t  | 测量模式 0光电，1气囊                                        |
| heart       | uint8_t  | 心率                                                         |
| h_bp        | uint16_t | 收缩压                                                       |
| l_bp        | uint16_t | 舒张压                                                       |
| state       | uint8_t  | 测试状态，2 测量完成，测量姿势错误，9 测量完成，期间未保持静止 |
| credibility | uint8_t  | 结果可信度                                                   |
| height      | uint8_t  | 身高                                                         |
| weight      | uint8_t  | 体重                                                         |
| age         | uint8_t  | 年龄                                                         |
| sex         | uint8_t  | 性别 0:女 1:男                                               |
| protocol    | uint8_t  | 0普通血压，1气囊血压 (普通血压参数只有 收缩压和舒张压)       |

VPManualBodyTempModel

| 参数      | 参数类型 | 备注              |
| --------- | -------- | ----------------- |
| timestamp | uint32_t | 测量时间戳，秒级  |
| bodyTemp  | uint16_t | 体温              |
| origTemp  | uint16_t | 原始温度-皮肤温度 |

VPManualBloodCompModel

| 参数                   | 参数类型 | 备注                   |
| ---------------------- | -------- | ---------------------- |
| timestamp              | uint32_t | 测量时间戳，秒级       |
| totalCholesterol       | uint16_t | 总胆固醇（umol/L）     |
| triglyceride           | uint16_t | 甘油三酯（mmol/L）     |
| highDensityLipoprotein | uint16_t | 高密度脂蛋白（mmol/L） |
| lowDensityLipoprotein  | uint16_t | 低密度脂蛋白（mmol/L） |
| uricAcid               | uint16_t | 尿酸值（mmol/L）       |

VPManualHeartRateModel

| 参数       | 参数类型 | 备注             |
| ---------- | -------- | ---------------- |
| timestamp  | uint32_t | 测量时间戳，秒级 |
| heartArray | NSArray  | 心率数组         |

VPManualBloodOxygenModel

| 参数             | 参数类型 | 备注             |
| ---------------- | -------- | ---------------- |
| timestamp        | uint32_t | 测量时间戳，秒级 |
| bloodOxygenArray | NSArray  | 血氧数组         |

VPManualBloodSugarModel

| 参数            | 参数类型 | 备注                          |
| --------------- | -------- | ----------------------------- |
| timestamp       | uint32_t | 测量时间戳，秒级              |
| bloodSugarValue | uint16_t | 血糖值                        |
| haveLevel       | BOOL     | 是否有血糖风险等级            |
| bloodSugarLevel | uint8_t  | 血糖风险等级 (1,2,3 低 中 高) |

VPManualHealthGlanceModel

| 参数                   | 参数类型               | 备注                                               |
| :--------------------- | :--------------------- | :------------------------------------------------- |
| timestamp              | uint32_t               | 测量时间戳                                         |
| heartRate              | UInt8                  | 心率                                               |
| bloodOxygen            | UInt8                  | 血氧                                               |
| stress                 | UInt8                  | 压力                                               |
| fatigueLevel           | UInt8                  | 疲劳度                                             |
| bloodSugar             | double                 | 血糖                                               |
| haveLevel              | BOOL                   | 是否有血糖风险等级                                 |
| bloodSugarLevel        | uint8_t                | 血糖风险等级 (1=低, 2=中, 3=高)                    |
| bodyTemperature        | double                 | 体温                                               |
| orgTemperature         | double                 | 原始体温                                           |
| h_bp                   | uint16_t               | 收缩压                                             |
| l_bp                   | uint16_t               | 舒张压                                             |
| hrv                    | UInt8                  | 心率变异性                                         |
| emotionLevel           | NSInteger              | 情绪等级 (范围 [-10, 10])                          |
| healthGlanceId         | NSInteger              | 微体检ID                                           |
| protocol               | NSInteger              | 协议目前有 0 ，1 ，2，protocol == 2 才会有以下数据 |
| functionSupport        | NSUInteger             | 支持哪些功能 根据VPHealthGlanceType 判断           |
| totalCholesterol       | uint16_t               | 总胆固醇（umol/L）                                 |
| triglyceride           | uint16_t               | 甘油三酯（mmol/L）                                 |
| highDensityLipoprotein | uint16_t               | 高密度脂蛋白（mmol/L）                             |
| lowDensityLipoprotein  | uint16_t               | 低密度脂蛋白（mmol/L）                             |
| uricAcid               | uint16_t               | 尿酸值（mmol/L）                                   |
| cuffBloodPressureHigh  | UInt8                  | 气泵血压 高                                        |
| cuffBloodPressureLow   | UInt8                  | 气泵血压 低                                        |
| weight                 | UInt8                  | 体重 kg                                            |
| height                 | UInt8                  | 身高 cm                                            |
| age                    | UInt8                  | 年龄                                               |
| gender                 | UInt8                  | 性别，0女，1男                                     |
| bodyComModel           | VPManualHGBodyComModel | 身体成分                                           |
| skinMoisture           | UInt8                  | 皮肤含水量 [1,99]                                  |
| depressionRisk         | UInt8                  | 抑郁症风险 [0,2] 0:低风险 1:中风险 2:高风险        |
| snsActivation          | UInt8                  | 交感神经活跃度 [1,99]                              |
| cortisolValue          | UInt16                 | 皮质醇浓度，有效范围 [0,500]ug/L                   |

VPManualGSRModel

| 参数           | 参数类型  | 备注                                        |
| -------------- | --------- | ------------------------------------------- |
| timestamp      | uint32_t  | 测量时间戳，秒级                            |
| emotionLevel   | NSInteger | 情绪 [-10,10]                               |
| skinMoisture   | UInt8     | 皮肤含水量 [1,99]                           |
| depressionRisk | UInt8     | 抑郁症风险 [0,2] 0:低风险 1:中风险 2:高风险 |
| snsActivation  | UInt8     | 交感神经活跃度 [1,99]                       |
| cortisolValue  | UInt16    | 皮质醇浓度，有效范围 [0,500]ug/L            |

VPManualHRVModel

| 参数      | 参数类型  | 备注             |
| --------- | --------- | ---------------- |
| timestamp | uint32_t  | 测量时间戳，秒级 |
| hrvArray  | NSInteger | hrv值            |

VPManualMetModel

| 参数      | 参数类型  | 备注             |
| --------- | --------- | ---------------- |
| timestamp | uint32_t  | 测量时间戳，秒级 |
| value     | NSInteger | 梅脱值           |

VPManualStressModel

| 参数      | 参数类型  | 备注             |
| --------- | --------- | ---------------- |
| timestamp | uint32_t  | 测量时间戳，秒级 |
| value     | NSInteger | 压力值           |

VPManualFatigueLevelModel

| 参数      | 参数类型  | 备注             |
| --------- | --------- | ---------------- |
| timestamp | uint32_t  | 测量时间戳，秒级 |
| value     | NSInteger | 疲劳度[0,99]     |

VPManualEmotionModel

| 参数      | 参数类型  | 备注             |
| --------- | --------- | ---------------- |
| timestamp | uint32_t  | 测量时间戳，秒级 |
| value     | NSInteger | 情绪值[-10,10]   |



### 示例代码

```swift
// 可以从DB中获取当前设备最近的同步过的时间戳
let timestamp: UInt32 = UInt32(self.checkTimeInterval)
VPBleCentralManage.sharedBleManager().peripheralManage.readManualTestData(withTimestamp: timestamp,
                                                                          dataType: dataType) { [weak self] model in
    self?.btnEnabled(true)
    guard let someModel = model else {
        self?.logTextView.text += "\n" + "无数据"
        return
    }

    // 将日志内容输出到 UITextView 中
    var logText = ""
    if !someModel.bloodPressureArr.isEmpty {
        logText += "\n" + "血压 = \(someModel.bloodPressureArr)"
    }

    if !someModel.bodyTempArr.isEmpty {
        logText += "\n" + "体温 = \(someModel.bodyTempArr)"
    }

    if !someModel.bloodCompArr.isEmpty {
        logText += "\n" + "血液成分 = \(someModel.bloodCompArr)"
    }

    if !someModel.heartRateArr.isEmpty {
        logText += "\n" + "心率 = \(someModel.heartRateArr)"
    }

    if !someModel.bloodOxygenArr.isEmpty {
        logText += "\n" + "血氧 = \(someModel.bloodOxygenArr)"
    }

    if !someModel.bloodSugarArr.isEmpty {
        logText += "\n" + "血糖 = \(someModel.bloodSugarArr)"
    }
    if !someModel.healthGlanceArr.isEmpty {
        logText += "\n" + "微体检 = \(someModel.healthGlanceArr)" 
    }

    if !someModel.stressArr.isEmpty {
        logText += "\n" + "压力 = \(someModel.stressArr)"
    }

    if !someModel.gsrArr.isEmpty {
        logText += "\n" + "皮电 = \(someModel.gsrArr)"
    }

    if !someModel.hrvArr.isEmpty {
        logText += "\n" + "HRV = \(someModel.hrvArr)"
    }

    if !someModel.emotionArr.isEmpty {
        logText += "\n" + "情绪 = \(someModel.emotionArr)"
    }

    if !someModel.fatigueLevelArr.isEmpty {
        logText += "\n" + "疲劳度 = \(someModel.fatigueLevelArr)"
    }

    if !someModel.metArr.isEmpty {
        logText += "\n" + "梅脱 = \(someModel.metArr)"
    }                                                                                          

    if let existingText = self?.logTextView.text {
        self?.logTextView.text = existingText + logText
    } else {
        self?.logTextView.text = logText
    }
}
```

# 文本传输

### 前提

支持该功能，通过VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.textAndImageTransmissionType判断，为1表示支持文本传输。传入的文本内容不能为空

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPTextImageTransmissionViewController`的实现

### 接口

```objective-c
///文本传输
/// - Parameters:
///  - msg: 传输的文本
///  - sendResult: 结果回调
-(void)veepooSDKSendStartTransmissionMessage:(NSString*)msg AndResult:(void(^)(BOOL success))sendResult
```

### 参数解释

| 参数 | 参数类型 | 备注       |
| ---- | -------- | ---------- |
| msg  | NSString | 传输的文本 |

### 示例代码

```swift
				let text = "你好"
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSendStartTransmissionMessage(text) { success in
            success ? print("完成") : print("失败")
        }
```

# 查询设备支持传输图片的尺寸

### 前提

支持该功能，通过VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.textAndImageTransmissionType判断，为1表示支持查询传输图片的尺寸。

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPTextImageTransmissionViewController`的实现

### 接口

```objective-c
//查询设备支持可传输图片的尺寸
/// - Parameters:
///   - sendResult: 结果回调
-(void)veepooSDKSendCheckDeviceSupportImageInfoAndResult:(void(^_Nonnull)(VPImageTransmissionModel * _Nonnull model))sendResult;
```

### 参数解释

VPImageTransmissionModel

| 参数       | 参数类型  | 备注                   |
| ---------- | --------- | ---------------------- |
| dataLength | NSInteger | 可传输的图片的最大长度 |
| width      | NSInteger | 可传输的图片的宽       |
| height     | NSInteger | 可传输的图片的高       |

### 示例代码

```swift
//
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSendCheckDeviceSupportImageInfoAndResult { model in
            print("可传输的图片的最大长度:" + String(model.dataLength) + "可传输的图片的宽:" + String(model.width) + "可传输的图片的高:" + String(model.height))
        }
```



# 图片传输

### 前提

支持该功能，通过VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.textAndImageTransmissionType判断，为1表示支持图片传输。传入的图片内容不能为空,这个接口调用会判断传入的图片尺寸是否合规。

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPTextImageTransmissionViewController`的实现

### 接口

```objective-c
//图片传输
/// - Parameters:
///   - image: 传输的图片
///   - sendResult: 结果回调
///   - progress: 传输进度回调
-(void)veepooSDKSendStartTransmissionImage:(UIImage*)image andResult:(void(^_Nonnull)(NSError * _Nullable error))sendResult andProgress:(void(^_Nonnull)(double progress))progress;
```

### 参数解释

| 参数  | 参数类型 | 备注       |
| ----- | -------- | ---------- |
| image | UIImage  | 传输的图片 |

### 示例代码

```swift
//图片传输
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSendStartTransmissionImage(UIImage(named: "")) { error in
            guard let er = error as? NSError else {return}
            print(er)
        } andProgress: { [weak self] progress in
            guard let weakself = self else { return }
            DispatchQueue.main.async {
                weakself.progressLabel.text = "传输进度:" + String(format: "%.0f", progress*100) + "%"
            }
        }
```

# 获取测试模式状态

### 前提

JH58定制功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPPPGAccelerationViewController`的实现

### 接口

```objective-c
//获取测试模式开关状态
/// - Parameters:
///   - sendResult: 结果回调 state 测试模式 VPJH58MeasurementModeStateOff:全关 VPJH58MeasurementModeStateModeOne:模式1开 VPJH58MeasurementModeStateModeTwo:模式2开
-(void)veepooSDK_JH58GetMeasurementMode:(void(^_Nonnull)(VPJH58MeasurementModeState state))sendResult
```

### 参数解释

VPJH58MeasurementModeState

| 参数                              | 参数类型   | 备注  |
| --------------------------------- | ---------- | ----- |
| VPJH58MeasurementModeStateOff     | NSUInteger | 全关  |
| VPJH58MeasurementModeStateModeOne | NSUInteger | 模式1 |
| VPJH58MeasurementModeStateModeTwo | NSUInteger | 模式2 |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58GetMeasurementMode { [weak self] state in
            guard let weakSelf = self else {return}
 }
```

# 设置测试模式

### 前提

JH58定制功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPPPGAccelerationViewController`的实现

### 接口

```objective-c
//设置测试模式状态
/// - Parameters:
///   - state: 测试模式 VPJH58MeasurementModeStateOff:全关 VPJH58MeasurementModeStateModeOne:模式1开 VPJH58MeasurementModeStateModeTwo:模式2开
///   - sendResult: 结果回调
-(void)veepooSDK_JH58SetMeasurementMode:(VPJH58MeasurementModeState)state andResult:(void(^)(NSError *error,VPJH58MeasurementModeState state))sendResult;
```

### 参数解释

VPJH58MeasurementModeState

| 参数                              | 参数类型   | 备注  |
| --------------------------------- | ---------- | ----- |
| VPJH58MeasurementModeStateOff     | NSUInteger | 全关  |
| VPJH58MeasurementModeStateModeOne | NSUInteger | 模式1 |
| VPJH58MeasurementModeStateModeTwo | NSUInteger | 模式2 |

### 示例代码

```swift
let state :VPJH58MeasurementModeState = .off
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58SetMeasurementMode(state) { [weak self] error ,backState in
            guard let weakSelf = self else {return}
            
        }
```

# 获取PPG和加速度原始数据

### 前提

JH58定制功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPPPGAccelerationViewController`的实现

### 接口

```objective-c
//读取原始数据
/// - Parameters:
///   - state 测试模式 VPJH58MeasurementModeStateModeOne:获取模式1的 VPJH58MeasurementModeStateModeTwo:获取模式2的
///   - timestamp:获取这个时间戳以后的数据,为0就是所有数据
///   - sendResult:结果回调
-(void)veepooSDK_JH58GetPPGAndAccelerationRawDataWithMeasurementMode:(VPJH58MeasurementModeState)state andTimestamp:(NSTimeInterval)timestamp andResult:(void(^)(NSError *error,NSMutableArray<VPJH58PPGAccelerationModel*> *array))sendResult
```

### 参数解释

| 参数      | 参数类型       | 备注   |
| --------- | -------------- | ------ |
| timestamp | NSTimeInterval | 时间戳 |

VPJH58MeasurementModeState

| 参数                              | 参数类型   | 备注            |
| --------------------------------- | ---------- | --------------- |
| VPJH58MeasurementModeStateModeOne | NSUInteger | 获取模式1的数据 |
| VPJH58MeasurementModeStateModeTwo | NSUInteger | 获取模式2的数据 |

VPJH58PPGAccelerationModel

| 参数              | 参数类型                             | 备注           |
| ----------------- | ------------------------------------ | -------------- |
| timestamp         | NSTimeInterval                       | 数据产生的时间 |
| ppgValueArray     | NSMutableArray                       | PPG数据        |
| accelerationArray | NSMutableArray<VPAccelerationModel*> | 加速度数据     |

VPAccelerationModel

| 参数 | 参数类型 | 备注    |
| ---- | -------- | ------- |
| x    | int16_t  | 加速度x |
| y    | int16_t  | 加速度y |
| z    | int16_t  | 加速度z |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58GetPPGAndAccelerationRawData(withMeasurementMode: mode, andTimestamp: self.checkTimeInterval) {[weak self] error,array in
            guard let array = array,let weakSelf = self else {return}
            
        }
```

# APP向设备请求实时传输

### 前提

JH58定制功能，这个功能暂时设备确定是否开启。

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPPPGAccelerationViewController`的实现

### 接口

```objective-c
//APP向设备请求实时传输
/// - Parameters:
///   - open :YES 请求开启 NO:请求关闭
///   - sendResult:结果回调
-(void)veepooSDK_JH58ReqRealTimeTransmission:(BOOL)open andResult:(void(^)(BOOL success))sendResult
```

### 参数解释

| 参数 | 参数类型 | 备注                      |
| ---- | -------- | ------------------------- |
| open | BOOL     | YES: 请求开启 NO:请求关闭 |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58ReqRealTimeTransmission(btn.tag == 1000 ? true : false) {[weak self] success in
            guard let weakSelf = self else {return}
            let str = success ? "成功" : "失败"
        }
```

# APP监听设备实时传输请求

### 前提

JH58定制功能，设备在模式2时会发送实时传输请求

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPPPGAccelerationViewController`的实现

### 接口

```objective-c
//监听设备请求实时传输
/// - Parameters:
///   - sendResult:结果回调 YES:请求开启 NO:请求关闭
-(void)veepooSDK_JH58MonitorDeviceReqRealTimeTransmission:(void(^)(BOOL open))sendResult
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58MonitorDeviceReqRealTimeTransmission {[weak self] open in
            guard let weakSelf = self else {return}
            
        }
```

# APP响应设备实时传输请求

### 前提

JH58定制功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPPPGAccelerationViewController`的实现

### 接口

```objective-c
//响应设备实时传输请求
/// - Parameters:
///   - agree :YES:同意开启,NO:拒绝开启
///   - sendResult:结果回调
-(void)veepooSDK_JH58ResDeviceRealTimeTransmission:(BOOL)agree
```

### 参数解释

| 参数  | 参数类型 | 备注                     |
| ----- | -------- | ------------------------ |
| agree | BOOL     | YES:同意开启,NO:拒绝开启 |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58ResDeviceRealTimeTransmission(true)
```

# APP监听设备测试模式开关变化状态上报

### 前提

JH58定制功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPPPGAccelerationViewController`的实现

### 接口

```objective-c
/// - Parameters:
///   - state: 测试模式 VPJH58MeasurementModeStateOff:全关 VPJH58MeasurementModeStateModeOne:模式1开
-(void)veepooSDK_JH58MonitorMeasurementMode:(void(^_Nonnull)(VPJH58MeasurementModeState state))sendResult
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58MonitorMeasurementMode {[weak self] state in
            guard let weakSelf = self else {return}
            
        }
```

# APP监听设备实时传输PPG数据

### 前提

JH58定制功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPPPGAccelerationViewController`的实现

### 接口

```objective-c
/// - Parameters:
///   - sendResult:结果回调
-(void)veepooSDK_JH58MonitorRealTimeTransmissionPPGData:(void(^)(NSMutableArray *array))sendResult;
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58MonitorRealTimeTransmissionPPGData {[weak self] array in
            guard let weakSelf = self else {return}
           
        }
```

# APP监听设备实时传输加速度数据

### 前提

JH58定制功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPPPGAccelerationViewController`的实现

### 接口

```objective-c
/// - Parameters:
///   - sendResult:结果回调
-(void)veepooSDK_JH58MonitorRealTimeTransmissionAccelerationData:(void(^)(NSMutableArray <VPAccelerationModel*> *array))sendResult;
```

### 参数解释

VPAccelerationModel

| 参数 | 参数类型 | 备注    |
| ---- | -------- | ------- |
| x    | int16_t  | 加速度x |
| y    | int16_t  | 加速度y |
| z    | int16_t  | 加速度z |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58MonitorRealTimeTransmissionAccelerationData { [weak self] array in
            guard let weakSelf = self else {return}
    
        }
```

# 主动测量

### 前提

JH58定制功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPPPGAccelerationViewController`的实现

### 接口

```objective-c
// 主动开启测量
/// - Parameters:
///   - sendResult:结果回调
- (void)veepooSDK_JH58ActiveTestPPGAndAcceleration:(VPJH58ActiveMeasurementState)state andResult:(void(^_Nullable)(VPJH58ActiveMeasurementResultState state))sendResult;
```

```objective-c
// 开启测量后数据上报
/// - Parameters:
///   - sendResult:结果回调
- (void)veepooSDK_JH58ActiveTestPPGAndAccelerationReport:(void(^_Nullable)( NSMutableArray<VPJH58PPGAccelerationModel*> * _Nullable array))sendResult
```

### 参数解释

VPJH58ActiveMeasurementState

| 参数                                 | 参数类型   | 备注                                                      |
| ------------------------------------ | ---------- | --------------------------------------------------------- |
| VPJH58ActiveMeasurementStateRealTime | NSUInteger | 开启测量，实时传输                                        |
| VPJH58ActiveMeasurementStateResume   | NSUInteger | 开启测量，断点传输（重连后补传断联前5分钟数据，再切实时） |
| VPJH58ActiveMeasurementStateOff      | NSUInteger | 关闭测量                                                  |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58ActiveTestPPGAndAcceleration(state) { [weak self] resultState in
            guard let weakSelf = self else {return}
            weakSelf.hud?.show(true)
            switch resultState {
            case .success:
                weakSelf.hud?.labelText = "操作成功"
            case .busy:
                weakSelf.hud?.labelText = "设备正忙"
            case .lowBattery:
                weakSelf.hud?.labelText = "设备低电"
            @unknown default:
                weakSelf.hud?.labelText = "未知状态"
            }
            weakSelf.hud?.hide(true, afterDelay: 1.0)
        }
```

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH58ActiveTestPPGAndAccelerationReport { [weak self] array in
            guard let array = array, let weakSelf = self else {return}
            
        }
```



# 微体检的开启/关闭（定制）

### 前提

支持该功能，通过VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.healthGlanceType判断，为1表示支持微体检

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPMicroTestViewController`的实现

### 接口

```objective-c
//开启/关闭微体检
/// - Parameters:
///   - open:YES 开启 NO 关闭
///   - progressResult :进度回调
///   - failResult :失败回调
///   - successResult :结束成功回调
///   - heartRateBlock: 测量中心率数据回调
///   - ppgBlock: 测量中PPG数据回调
-(void)veepooSDKMicroTestOpenState:(BOOL)open andProgress:(void(^)(int progress))progressResult andFail:(void(^)(NSError *error))failResult andSuccess:(void(^)(BOOL endState,VPMicroTestModel *miniCheckModel))successResult andHeartRate:(void(^)(int heartRateStatus))heartRateBlock andPPG:(void(^)(NSMutableArray *ppgArray))ppgBlock;
```

### 参数解释

VPMicroTestModel

| 参数                   | 参数类型 | 备注         |
| ---------------------- | -------- | ------------ |
| heartRate              | int      | 心率         |
| bloodOxygen            | int      | 血氧         |
| pressure               | int      | 压力         |
| bloodSugar             | CGFloat  | 血糖         |
| bodyTemperature        | CGFloat  | 体温         |
| systolicBloodPressure  | int      | 血压(收缩压) |
| diastolicBloodPressure | int      | 血压(舒缩压) |
| hrv                    | int      | HRV          |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKMicroTestOpenState(btn.tag == 1000 ? true : false) { [weak self] progress in
            guard let self = self else {return}
           
        } andFail: { error in
            
        } andSuccess: { [weak self] endState, model in
            guard let self = self else {return}
            if let resultModel = model {
                
            }
        } andHeartRate: { [weak self] heart in
            guard let self = self else {return}
           
        } andPPG: { ppgArray in
            
        }
```

# 获取微体检的手动测量数据（定制）

### 前提

支持该功能，通过VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.healthGlanceType判断，为1表示支持微体检

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPMicroTestViewController`的实现

### 接口

```objective-c
//获取微体检手动测量数据
/// - Parameters:
///   - timestamp:秒级时间戳，只返回时间戳之后的数据
///   - sendBlock :结果回调
-(void)veepooSDKMicroTestManualMeasurement:(NSTimeInterval)timestamp andPPG:(void(^)(NSMutableArray<VPManualMeasurementMicroTestModel*> *microTestArray))sendBlock
```

### 参数解释

VPManualMeasurementMicroTestModel

| 参数                   | 参数类型 | 备注         |
| ---------------------- | -------- | ------------ |
| heartRate              | int      | 心率         |
| bloodOxygen            | int      | 血氧         |
| pressure               | int      | 压力         |
| bloodSugar             | CGFloat  | 血糖         |
| bodyTemperature        | CGFloat  | 体温         |
| skinTemperature        | CGFloat  | 表皮温度     |
| systolicBloodPressure  | int      | 血压(收缩压) |
| diastolicBloodPressure | int      | 血压(舒缩压) |
| hrv                    | int      | HRV          |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKMicroTestManualMeasurement(self.checkTimeInterval) {[weak self] array in
            guard let weakSelf = self else {return}
            
        }
```

# 获取常灭屏状态

### 前提

ZT163定制功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPAlwaysOffScreenViewController`的实现

### 接口

```objective-c
// 获取设备常灭屏功能状态
/// - Parameters:
///   - sendResult :结果回调
- (void)veepooSDK_ZT163GetDeviceAlwaysOffScreenState:(void(^)(VPZT163AlwaysOffScreenState state))sendResult
```

### 参数解释

VPZT163AlwaysOffScreenState

| 参数                             | 备注   |
| -------------------------------- | ------ |
| VPZT163AlwaysOffScreenStateNoSup | 不支持 |
| VPZT163AlwaysOffScreenStateOpen  | 开启   |
| VPZT163AlwaysOffScreenStateClose | 关闭   |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_ZT163GetDeviceAlwaysOffScreenState {[weak self] state in
                                                                                                     
}
```

# 设置常灭屏

### 前提

ZT163定制功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPAlwaysOffScreenViewController`的实现

### 接口

```objective-c
// 设置设备常灭屏
/// - Parameters:
///   - open:YES:开启常灭屏,NO:关闭常灭屏
///   - sendResult :结果回调 success：YES：成功，NO：失败
- (void)veepooSDK_ZT163SetDeviceAlwaysOffScreen:(BOOL)open andResult:(void(^)(BOOL success))sendResult
```

### 参数解释

| 参数 | 参数类型 | 备注             |
| ---- | -------- | ---------------- |
| open | BOOL     | YES:开启,NO:关闭 |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_ZT163SetDeviceAlwaysOffScreen(sw.isOn) { success in

}
```

# 梅脱功能

## 判断设备是否有梅脱功能

### 前提

* 设备已连接
* 梅脱不支持单项测量

### 类名

`VPPeripheralModel`

获取途径：[VPBleCentralManage sharedBleManager].peripheralModel

```objective-c
//梅脱，0和1为不支持
@property (nonatomic, assign) NSUInteger metType;
```

### 示例代码

```objective-c
  if ([VPBleCentralManage sharedBleManager].peripheralModel.metType > 1) {
    
  }
```

# 压力功能

## 判断设备是否有压力功能

### 前提

* 设备已连接

### 类名

`VPPeripheralModel`

获取途径：[VPBleCentralManage sharedBleManager].peripheralModel

```objective-c
//压力，0和1为不支持
@property (nonatomic, assign) NSUInteger stressType;
```

### 示例代码

```objective-c
  if ([VPBleCentralManage sharedBleManager].peripheralModel.stressType > 1) {
    
  }
```

# 压力测量

### 前提

设备支持压力功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPStressTestViewController`的实现

### 接口

```objective-c
/// 手动测量压力
/// - Parameters:
///   - start: 开启/关闭
///   - result: 回调函数
- (void)veepooSDK_stressTestStart:(BOOL)start
                           result:(void (^)(VPDeviceStressTestState state, NSInteger progress, NSInteger stress))result;
```

### 参数解释

| 参数                    | 参数类型  | 备注     |
| ----------------------- | --------- | -------- |
| VPDeviceStressTestState | 枚举      | 测量状态 |
| progress                | NSInteger | 进度     |
| stress                  | NSInteger | 结果     |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_stressTestStart(btn.isSelected) {[weak self] state, progress, stress in
            
 }
```

# 读取健康辅助功能支持的列表类型

### 前提

设备支持健康辅助功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPHealthFuncAssessmentViewController`的实现

### 接口

```swift
/// 判断是否支持健康辅助功能
VPBleCentralManage.sharedBleManager().peripheralModel.funcAssessmentType != []
```

```objective-c
/// 读取健康辅助功能支持的列表类型
/// - Parameter result: 健康辅助功能列表回调
- (void)veepooSDK_readFuncAssessment:(void (^)(NSArray<VPHealthFunctionModel *> *))result
```

### 参数解释

VPHealthFunctionModel

| 参数                 | 参数类型   | 备注      |
| -------------------- | ---------- | --------- |
| VPHealthFunctionType | NS_OPTIONS | 功能类型  |
| support              | BOOL       | 是否支持  |
| open                 | BOOL       | 开启/关闭 |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_readFuncAssessment {[weak self] models in
            
 }
```

# 设置健康辅助功能

### 前提

设备支持健康辅助功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPHealthFuncAssessmentViewController`的实现

### 接口

```objective-c
/// 设置健康辅助功能
/// - Parameters:
///   - type: 对应类型，从peripheralModel获取VPFuncAssessmentType
///   - open: 开启或关闭
///   - result: 结果，成功或失败
- (void)veepooSDK_setFuncAssessmentWithType:(VPFuncAssessmentType)type open:(BOOL)open result:(void(^)(BOOL))result
```

### 参数解释

| 参数                 | 参数类型   | 备注      |
| -------------------- | ---------- | --------- |
| VPFuncAssessmentType | NS_OPTIONS | 功能类型  |
| open                 | BOOL       | 开启/关闭 |

VPFuncAssessmentType

| 参数                             | 参数类型   | 备注     |
| -------------------------------- | ---------- | -------- |
| VPFuncAssessmentTypeBloodGlucose | NSUInteger | 血糖     |
| VPFuncAssessmentTypeBloodComp    | NSUInteger | 血液成分 |
| VPFuncAssessmentTypeBodyComp     | NSUInteger | 身体成分 |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_setFuncAssessment(with: type, open: sw.isOn) { state in
            
}
```

# 皮电功能

### 前提

设备支持皮电功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPGSRViewController`的实现

### 接口

判断是否支持皮电功能

```swift
VPBleCentralManage.sharedBleManager().peripheralModel.gsrType != 0
```

```objective-c
#pragma mark - 皮电测量
/// - Parameters:
///   - start:YES 开启 NO 关闭
///   - progress :进度回调
///   - testResult :结束成功回调
- (void)veepooSDKTestGSRStart:(BOOL)start
                     progress:(void(^)(NSProgress *progress))progress
                   testResult:(void(^)(VPDeviceGSRState state, VPGSRResultModel *model))testResult
```

### 参数解释

```objective-c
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
```

```objective-c
@interface VPGSRResultModel : NSObject
/// 情绪 [-10,10]
@property (nonatomic, assign) int emotin_level;

/// 皮肤含水量 [1,99]
@property (nonatomic, assign) int skin_moisture;

/// 抑郁症风险 [0,2] 0:低风险 1：中风险 2：高风险
@property (nonatomic, assign) int depression_risk;

/// 交感神经活跃度 [1,99]
@property (nonatomic, assign) int sns_activation;

/// 皮质醇浓度，[0,500]，单位ug/L
@property (nonatomic, assign) int cortisol_value;

@end
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKTestGSRStart(btn.isSelected) {[weak self] progress in
    guard let self = self, let pro = progress else { return }
    let value = Double(pro.completedUnitCount) / Double(pro.totalUnitCount)
    self.progressLabel.text = "进度:\(value*100)%"
} testResult: {[weak self] state, resultModel in
    guard let self = self else { return }
    if state == .complete {
        guard let res = resultModel else { return }
        self.resultLabel.text = "情绪:\(res.emotin_level) 皮肤含水量:\(res.skin_moisture) 抑郁症风险:\(res.depression_risk) 交感神经活跃度:\(res.sns_activation) 皮质醇浓度:\(res.cortisol_value)"
    }else if state == .over {

    }else {

    }
}
```

# 微体检功能（公版）

### 前提

设备支持微体检功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPHealthGlanceViewController`的实现

### 接口

判断是否支持微体检功能

```swift
VPBleCentralManage.sharedBleManager().peripheralModel.healthGlanceType > 1
```

```objective-c
#pragma mark - 微体检测量
/// - Parameters:
///   - open:YES 开启 NO 关闭
///   - progressResult :进度回调
///   - result :结束成功回调
-(void)veepooSDK_healthGlanceTestStart:(BOOL)start andProgress:(void(^)(NSInteger progress))progressResult andResult:(void(^)(VPDeviceHealthGlanceState state,VPHealthGlanceTestModel *healthGlanceModel))result;
```

### 参数解释

```objective-c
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
```

```objective-c
@interface VPHealthGlanceTestModel : NSObject
/// 心率
@property (nonatomic, assign) UInt8 heartRate;
/// 血氧
@property (nonatomic, assign) UInt8 bloodOxygen;
/// 压力
@property (nonatomic, assign) UInt8 stress;
/// 疲劳度
@property (nonatomic, assign) UInt8 fatigueLevel;
/// 血糖
@property (nonatomic, assign) double bloodSugar;
/// 血糖类型
@property (nonatomic, assign) UInt8 bloodSugarType;
/// 血糖等级
@property (nonatomic, assign) UInt8 bloodSugarLevel;
/// 体温
@property (nonatomic, assign) double bodyTemperature;
/// 原始体温
@property (nonatomic, assign) double orgTemperature;
/// 血压(收缩压)
@property (nonatomic, assign) UInt8 systolicBloodPressure;
/// 血压(舒缩压)
@property (nonatomic, assign) UInt8 diastolicBloodPressure;
/// HRV
@property (nonatomic, assign) UInt8 hrv;
/// 光电血压 高
@property (nonatomic, assign) UInt8 ppgBloodPressureHigh;
/// 光电血压 低
@property (nonatomic, assign) UInt8 ppgBloodPressureLow;
/// 气泵血压 高
@property (nonatomic, assign) UInt8 cuffBloodPressureHigh;
/// 气泵血压 低
@property (nonatomic, assign) UInt8 cuffBloodPressureLow;
/// 总胆固醇，两位小数点
@property (nonatomic, assign) double totalCholesterol;
/// 甘油三酯，两位小数点
@property (nonatomic, assign) double triglyceride;
/// 高密度脂蛋白，两位小数点
@property (nonatomic, assign) double highDensityLipoprotein;
/// 低密度脂蛋白，两位小数点
@property (nonatomic, assign) double lowDensityLipoprotein;
/// 尿酸值，一位小数点
@property (nonatomic, assign) double uricAcid;
/// 支持哪些功能
@property (nonatomic, assign) NSUInteger functionSupport;
/// 体重 kg
@property (nonatomic, assign) UInt8 weight;
/// 身高 cm
@property (nonatomic, assign) UInt8 height;
/// 年龄
@property (nonatomic, assign) UInt8 age;
/// 性别，0女，1男
@property (nonatomic, assign) UInt8 gender;
/// BMI
@property (nonatomic, assign) double bmi;
/// 体脂率 百分比
@property (nonatomic, assign) double bodyFatPercentage;
/// 脂肪量 单位kg
@property (nonatomic, assign) double fatMass;
/// 去脂体重 单位kg
@property (nonatomic, assign) double leanBodyMass;
/// 肌肉率 百分比
@property (nonatomic, assign) double muscleRate;
/// 肌肉量 单位kg
@property (nonatomic, assign) double muscleMass;
/// 皮下脂肪 百分比
@property (nonatomic, assign) double subcutaneousFat;
/// 体内水分 百分比
@property (nonatomic, assign) double bodyMoisture;
/// 含水量 单位kg
@property (nonatomic, assign) double waterContent;
/// 骨骼肌率 百分比
@property (nonatomic, assign) double skeletalMuscleRate;
/// 骨量 单位kg
@property (nonatomic, assign) double boneMass;
/// 蛋白质占比 百分比
@property (nonatomic, assign) double proportionOfProtein;
/// 蛋白质量 单位kg
@property (nonatomic, assign) double proteinAmount;
/// 基础代谢率 kcal
@property (nonatomic, assign) double basalMetabolicRate;
/// 情绪 [-10,10]
@property (nonatomic, assign) NSInteger emotionLevel;
/// 皮肤含水量 [1,99]
@property (nonatomic, assign) UInt8 skinMoisture;
/// 抑郁症风险 [0,2] 0:低风险 1:中风险 2:高风险
@property (nonatomic, assign) UInt8 depressionRisk;
/// 交感神经活跃度 [1,99]
@property (nonatomic, assign) UInt8 snsActivation;
/// 皮质醇浓度，有效范围 [0,500]ug/L
@property (nonatomic, assign) UInt16 cortisolValue;
@end
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_healthGlanceTestStart(btn.isSelected) {[weak self] progress in
    guard let self = self else { return }
    self.progressLabel.text = "进度:\(progress)%"
} andResult: {[weak self] state, resultModel in
    guard let self = self else { return }
    if state == .complete {
        guard let res = resultModel else { return }
        var result = "测量完成 "
        //支持心率,其他以此类推,判断微体检结果是否包含这项功能,支持输出对应结果,不支持不输出.
        if res.functionSupport & VPHealthGlanceType.heartValue.rawValue != 0 {
            let str = "心率:\(res.heartRate)"
            result += str
        }
        if res.functionSupport & VPHealthGlanceType.bloodOxy.rawValue != 0 {
            let str = "血氧:\(res.bloodOxygen)"
            result += str
        }
        //其他结果参考上述实现
        self.resultLabel.text = result + " *其他结果参考心率,血氧实现*"
    }else if state == .over {
        
    }else {
        
    }
}
```

# 4G功能

### 前提

设备支持4G功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VP4GViewController`的实现

### 接口

判断是否支持4G功能

```swift
VPBleCentralManage.sharedBleManager().peripheralModel.isSupport4GType != 0
```

```objective-c
/// 读取 4G 设备配置信息
- (void)veepooSDK_read4GDeviceConfigInfoSubscribe:(void (^)(BOOL isReadAckInfo, VP4GFunctionConfigurationInfoModel *deviceConfigInfo))result;
```

### 参数解释

VP4GFunctionConfigurationInfoModel

| 参数                   | 参数类型   | 备注                        |
| ---------------------- | ---------- | --------------------------- |
| deviceHost             | NSUInteger | 设备端域名信息（IP 地址）   |
| devicePort             | uint16_t   | 设备端口信息                |
| account                | NSString   | 设备端登录的账号名称        |
| password               | NSString   | 设备端登录的账号密码        |
| is4GSwitchEnable       | BOOL       | 4G 开关， 0为关，1为开      |
| isSyncDataSwitchEnable | BOOL       | 数据上传开关， 0为关，1为开 |
| intervalTime           | uint8_t    | 上报时间间隔                |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_read4GDeviceConfigInfoSubscribe {[weak self] state, config in
    guard let self = self, let config = config else { return }
    print("host:\(config.deviceHost),port:\(config.devicePort),账号:\(config.account),密码:\(config.password)")
    switch4g?.isOn = config.is4GSwitchEnable
    switchSync?.isOn = config.isSyncDataSwitchEnable
    intervalTimeLab?.text = "同步频率:\(config.intervalTime)分钟"
    hostTextFiled?.text = config.deviceHost
    portTextField?.text = "\(config.devicePort)"
    accountTextFiled?.text = config.account
    passwordTextField?.text = config.password
}
```

# 4G功能-  绑定设备

### 前提

设备支持4G功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VP4GViewController`的实现

### 接口

判断是否支持4G功能

```swift
VPBleCentralManage.sharedBleManager().peripheralModel.isSupport4GType != 0
```

```objective-c
/// 绑定设备
/// - Parameter account: App 账号
/// - Parameter password: App 随机生成的密码
/// - Parameter callback: 绑定结果
- (void)veepooSDK_bind4GDeviceAccount:(NSString *)account password:(NSString *)password callback:(void (^)(BOOL isSucc))result;
```

### 参数解释

| 参数     | 参数类型 | 备注               |
| -------- | -------- | ------------------ |
| account  | NSString | App 账号           |
| password | NSString | App 随机生成的密码 |

### 示例代码

```swift
guard let acc = accountTextFiled?.text, let pass = passwordTextField?.text else { return }
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_bind4GDeviceAccount(acc, password: pass) { success in
    if success {
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_sendVerifyInfoSucc()
    }
}
```



# 4G功能- 修改移动网络开关启用状态

### 前提

设备支持4G功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VP4GViewController`的实现

### 接口

判断是否支持4G功能

```swift
VPBleCentralManage.sharedBleManager().peripheralModel.isSupport4GType != 0
```

```objective-c
/// 修改移动网络开关启用状态
/// - Parameter state: 开启状态
/// - Parameter callback: 修改结果
- (void)veepooSDK_modify4GSwitchEnableState:(NSInteger)state callback:(void (^)(BOOL isSucc))result;
```

### 参数解释

| 参数  | 参数类型  | 备注        |
| ----- | --------- | ----------- |
| state | NSInteger | 0关闭 1开启 |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_modify4GSwitchEnableState(switch4g!.isOn ? 1 : 0) { success in
            
        }
```

# 4G功能- 修改移动数据同步开关启用状态

### 前提

设备支持4G功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VP4GViewController`的实现

### 接口

判断是否支持4G功能

```swift
VPBleCentralManage.sharedBleManager().peripheralModel.isSupport4GType != 0
```

```objective-c
/// 修改移动数据同步开关启用状态
/// - Parameter state: 开启状态
/// - Parameter callback: 修改结果
- (void)veepooSDK_modify4GSyncSwitchEnableState:(NSInteger)state callback:(void (^)(BOOL isSucc))result
```

### 参数解释

| 参数  | 参数类型  | 备注        |
| ----- | --------- | ----------- |
| state | NSInteger | 0关闭 1开启 |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_modify4GSyncSwitchEnableState(switchSync!.isOn ? 1 : 0) { success in
            
        }
```

# 4G功能- 修改设备数据上报间隔时间

### 前提

设备支持4G功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VP4GViewController`的实现

### 接口

判断是否支持4G功能

```swift
VPBleCentralManage.sharedBleManager().peripheralModel.isSupport4GType != 0
```

```objective-c
/// 修改设备数据上报间隔时间
/// - Parameter time: 时间间隔
/// - Parameter callback: 修改结果
- (void)veepooSDK_modifySyncTimeInterval:(NSInteger)time callback:(void (^)(BOOL isSucc))result
```

### 参数解释

| 参数 | 参数类型  | 备注                         |
| ---- | --------- | ---------------------------- |
| time | NSInteger | 单位分钟 例如5分钟，time = 5 |

### 示例代码

```swift
let times = [5,10,15]
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_modifySyncTimeInterval(times[seg.selectedSegmentIndex]) {[weak self] success in
            
            
 }
```

# 4G功能- 修改设备MQTT配置

### 前提

设备支持4G功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VP4GViewController`的实现

### 接口

判断是否支持4G功能

```swift
VPBleCentralManage.sharedBleManager().peripheralModel.isSupport4GType != 0
```

```objective-c
/// 修改设备MQTT配置
/// - Parameter host: IP
/// - Parameter port: 端口
/// - Parameter callback: 修改结果
- (void)veepooSDK_modifyMQTTConfig:(NSString *)host port:(NSInteger)port callback:(void (^)(BOOL isSucc))result
```

### 参数解释

| 参数 | 参数类型  | 备注   |
| ---- | --------- | ------ |
| host | NSString  | IP地址 |
| port | NSInteger | 端口   |

### 示例代码

```swift
guard let host = hostTextFiled?.text, let port = portTextField?.text, let p = Int(port) else { return }
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_modifyMQTTConfig(host, port: p) { success in
    
}
```

# 4G功能- 获取设备IMEI信息

### 前提

设备支持4G功能

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VP4GViewController`的实现

### 接口

判断是否支持4G功能

```swift
VPBleCentralManage.sharedBleManager().peripheralModel.isSupport4GType != 0
```

```objective-c
/// 读取设备IMEI信息
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_readIMEIInfo:(void (^_Nullable)(NSString *_Nullable))result
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_readIMEIInfo {[weak self] text in
    
}
```



# App开启设备运动

### 前提

戒指和无屏手环设备支持

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPDeviceSportViewController`的实现

### 接口

```objective-c
/// 运动模式控制接口
/// - Parameters:
///   - code: 操作符
///   - type: 运动模式类型
- (void)veepooSDK_deviceSportControlWithCode:(VPDeviceSportControlOpCode)code type:(VPDeviceRuningMode)type;
```

### 参数解释

VPDeviceSportControlOpCode

```
// 运动模式控制操作符
typedef NS_ENUM(NSUInteger, VPDeviceSportControlOpCode) {
    VPDeviceSportControlOpCodeStart = 0x01,
    VPDeviceSportControlOpCodePause = 0x02,
    VPDeviceSportControlOpCodeContinue = 0x03,
    VPDeviceSportControlOpCodeStop = 0x04,
};
```



### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_deviceSportControl(with: opCode!, type: .outdoorRun)
```

# 查询当前App开启设备运动的信息

### 前提

戒指和无屏手环设备支持

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPDeviceSportViewController`的实现

### 接口

```objective-c
/// 订阅当前设备运动状态的变更接口
/// - Parameter result: callback
- (void)veepooSDK_deviceSportRunninStateSubscribe:(void (^)(VPSportControlRunState))result
```

```objective-c
/// 订阅当前设备运动信息的变更接口
/// - Parameter result: callback
- (void)veepooSDK_deviceSportInfoSubscribe:(void (^)(VPDeviceSportControlModel *))result
```

```objective-c
/// 读取当前设备的运动状态
- (void)veepooSDK_readDeviceSportState
```

### 参数解释

VPSportControlRunState

```
typedef NS_ENUM(NSInteger, VPSportControlRunState) {
    VPSportControlRunStateNotStarted = 0x00,
    VPSportControlRunStateRunning = 0x01,
    VPSportControlRunStatePaused = 0x02
};
```

VPDeviceSportControlModel

```
@interface VPDeviceSportControlModel : NSObject

// 运动模式
@property (nonatomic, assign) VPSportControlProtocolSportMode sportMode;
// 操作码
@property (nonatomic, assign) NSInteger operationCode;
// 运动状态
@property (nonatomic, assign) VPSportControlRunState runState;
// 设备状态
@property (nonatomic, assign) VPSportControlDeviceState deviceState;
// 运动时间(秒)
@property (nonatomic, assign) uint32_t duration;
// 运动距离
@property (nonatomic, assign) uint32_t distance;
// 心率值
@property (nonatomic, assign) uint8_t heartRate;
// 卡路里
@property (nonatomic, assign) uint32_t calories;
// 配速
@property (nonatomic, assign) uint16_t pace;
// 速度
@property (nonatomic, assign) uint16_t speed;
```

### 示例代码

```swift
readTimer = Timer.scheduledTimer(withTimeInterval: 2, repeats: true, block: { timer in
    VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_readDeviceSportState()
})
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_deviceSportRunninStateSubscribe { state in
    print("veepooSDK_deviceSportRunninStateSubscribe:\(state)")
}

VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_deviceSportInfoSubscribe {[weak self] model in
    guard let self = self, let model = model else { return }
    var runState =  "未开始"
    if model.runState == .paused {
        runState =  "暂停"
    } else if model.runState == .running {
        runState =  "运动中"
    }
    let result = "运动状态:\(runState),时长:\(model.duration),距离:\(model.distance),心率:\(model.heartRate),卡路里:\(model.calories),配速:\(model.pace),速度:\(model.speed)"
    if textView!.text != "" {
        textView!.text = textView!.text + "\n" + result
    } else {
        textView!.text = result
    }

    textView!.scrollToBottom()
    print(result)
}
```

# 读取设备运动记录

### 前提

戒指和无屏手环设备支持

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPDeviceSportViewController`的实现

### 接口

```objective-c
/// 读取设备存储的运动模式数据CRC列表
/// - Parameter result: CRC数组回调，NSNumber 的类型是 uint16
- (void)readDeviceSportCRCArr:(void(^)(bool success, NSArray<NSNumber *> * _Nullable))result
```

```objective-c
/// 读取给定CRC列表的运动模式详情数据
/// - Parameters:
///   - crcArr: CRC列表，由读取接口获取，并在应用层过滤已经读取的CRC
///   - result: 读取结果回调
- (void)readDeviceSportWithCRC:(NSArray<NSNumber *> *)crcArr result:(void(^)(NSArray<VPDeviceSportModel *> * _Nullable, NSArray<VPDeviceSportWithGPSModel *> * _Nullable))result
```

### 参数解释

VPDeviceSportModel

```
@interface VPDeviceSportModel : NSObject

/// 协议类型
@property (nonatomic, assign) uint8_t dsProtocol;
/// 运动类型
@property (nonatomic, assign) uint16_t type;
/// 数据的CRC，去重使用
@property (nonatomic, assign) uint16_t crc;
/// 日期 由开始运动时间分割而得，yyyy-MM-dd
@property (nonatomic, strong) NSString *date;
/// 运动开始时间 "2023-03-24 14:38:42"
@property (nonatomic, strong) NSString *beginTime;
/// 运动结束时间
@property (nonatomic, strong) NSString *endTime;
/// 总的步数
@property (nonatomic, assign) uint32_t totalStep;
/// 总的运动量
@property (nonatomic, assign) uint32_t totalSport;
/// 总的路程单位m
@property (nonatomic, assign) uint32_t totalDis;
/// 总的卡路里 单位 kcal
@property (nonatomic, assign) uint32_t totalCal;
/// 总暂停时间
@property (nonatomic, assign) uint16_t pauseTotalTime;
/// 平均配速
@property (nonatomic, assign) uint32_t averPace;
/// 有氧运动时间 单位s
@property (nonatomic, assign) uint32_t aerobTime;
/// 运动总的时间 单位s
@property (nonatomic, assign) uint32_t totalTime;
/// 平均心率
@property (nonatomic, assign) uint8_t averHeart;
/// 暂停次数
@property (nonatomic, assign) uint8_t pauseCount;
/// 运动的总的条数
@property (nonatomic, assign) uint16_t recordCount;

@property (nonatomic, strong) NSArray<VPDeviceSportMinuteModel *> *oneMinuteData;

- (instancetype)initWithData:(NSData *)sourceData;

```

VPDeviceSportWithGPSModel

```
@interface VPDeviceSportWithGPSModel : NSObject

/// 协议类型
@property (nonatomic, assign) uint8_t dsProtocol;
/// 运动开始时间戳
@property (nonatomic, assign) uint32_t startTimestamp;
/// 运动结束时间戳
@property (nonatomic, assign) uint32_t stopTimestamp;
/// 运动总的时间 秒数
@property (nonatomic, assign) uint32_t duration;

@property (nonatomic, assign) uint32_t step;
@property (nonatomic, assign) uint32_t dis;
@property (nonatomic, assign) uint32_t cal;
@property (nonatomic, assign) uint32_t sport;

/// 心率
@property (nonatomic, assign) uint8_t maxHeart;
@property (nonatomic, assign) uint8_t aveHeart;
@property (nonatomic, assign) uint8_t minHeart;

/// 配速
@property (nonatomic, assign) uint16_t maxPace;
@property (nonatomic, assign) uint16_t avePace;
@property (nonatomic, assign) uint16_t minPace;

/// 速度
@property (nonatomic, assign) uint16_t maxSpeed;
@property (nonatomic, assign) uint16_t aveSpeed;
@property (nonatomic, assign) uint16_t minSpeed;

/// 步频
@property (nonatomic, assign) uint16_t maxCadence;
@property (nonatomic, assign) uint16_t aveCadence;
@property (nonatomic, assign) uint16_t minCadence;

/// 运动总的有氧时间
@property (nonatomic, assign) uint16_t aerobicCount;
/// 总记录条数，与分钟数量应相等
@property (nonatomic, assign) uint16_t recordCount;
/// 暂停次数
@property (nonatomic, assign) uint8_t pauseCount;
/// 暂停总时长
@property (nonatomic, assign) uint16_t pauseDuration;
@property (nonatomic, assign) uint16_t crc;
@property (nonatomic, assign) uint16_t sportType;
/// 显示类型
/// 0未知
/// 1有GPS+有步数;
/// 2有GPS+无步数，如骑行;
/// 3无GPS+有步数;
/// 4无GPS+无步数(一定无距离);
/// 5有GPS+有步数+有海拔
/// 6有GPS+无步数+有海拔，如骑行;
/// 7无GPS+有步数+有海拔
@property (nonatomic, assign) uint8_t showType;

/// 运动详细数据-每分钟数组
@property (nonatomic, strong) NSArray<VPDSOneMinuteModel *> *minutes;

```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.readDeviceSportCRCArr {[weak self] success, crcs in
    guard let self = self else { return }
    if crcs?.count != 0 {
        VPBleCentralManage.sharedBleManager().peripheralManage.readDeviceSport(withCRC: crcs) {[weak self] sportModels, sportGpsModels in
            guard let sportModels = sportModels, let sportGpsModels = sportGpsModels, let self = self else { return }
            print(sportModels)
            print(sportGpsModels)
        }
    } else {
        
    }
}
```

# AI功能-AI问答

### 前提

设备支持AI功能，AI问答的流程：设备开启AI问答，说出一个问题设备会录音，录音结束后，App会收到录音文件opusData，App需要把Opus 转成 PCM 语音文件，得到的语音文件通过第三方AI转成文字发送到设备，同时通过第三方AI得到问题的答案再发到设备。SDK只提供跟设备的交互，不提供第三方AI，请自行集成第三方AI。

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPAIViewController`的实现

### 接口

是否支持AI功能

```
(VPBleCentralManage.sharedBleManager().peripheralModel.aiChatType != 0 || VPBleCentralManage.sharedBleManager().peripheralModel.aiDialType != 0) ? true : false
```

```objective-c
/// 外部网络状态变更，赋值，保证AI流程在无网络情况下能正确结束和相应
/// - Parameter status: 网络状态
- (void)veepooSDK_aiFuncAINetworkStatus:(VPAINetworkStatus)status
```

### 参数解释

VPAINetworkStatus

```
typedef NS_ENUM(uint8_t, VPAINetworkStatus){
    VPAINetworkStatusNotReachable,              // 不可用
    VPAINetworkStatusReachableViaWiFi,
    VPAINetworkStatusReachableViaWWAN
};
```

### 示例代码

```swift
//设置当前网络情况      
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncAINetworkStatus(.reachableViaWiFi)
```



```objective-c
//监听设备AI功能使用情况
- (void)veepooSDK_aiFuncOpusDataSubscribe:(void (^)(VPCurrentAIFunctionType, NSData *opusData))result
```

### 参数解释

VPCurrentAIFunctionType

```
// 当前AI事件类型
typedef NS_ENUM(NSUInteger, VPCurrentAIFunctionType){
    VPCurrentAIFunctionTypeEndInteraction,          // 非AI功能进行中
    VPCurrentAIFunctionTypeDeviceAIChatUsing,       // 设备端正在使用AI问答功能
    VPCurrentAIFunctionTypeDeviceAIDialUsing,       // 设备端正在使用AI表盘功能
    VPCurrentAIFunctionTypeAppAIChatUsing,          // App端正在使用AI问答功能
    VPCurrentAIFunctionTypeAppAIDialUsing,          // App端正在使用AI表盘功能
};
```

| 参数     | 参数类型 | 备注                   |
| -------- | -------- | ---------------------- |
| opusData | NSData   | 设备返回的录音opus数据 |

### 示例代码

```swift
// 监听 opus 数据通道 语言问答数据流
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncOpusDataSubscribe {[weak self] type, opusData in
    if type == .deviceAIChatUsing {//AI问答
        self?.handleAnswer(questionData: opusData!)
    } else if type == .deviceAIDialUsing {//AI表盘
        self?.handleAnswerGenerateImage(questionData: opusData!)
    }
}
```



```objective-c
// 监听设备触发AI再次回答
/// - Parameters:
///  - askBlock: 结果文字
- (void)veepooSDK_aiFuncReceiveAnswerAgainSubscribe:(void (^)(NSString *ask))askBlock
```

### 参数解释

| 参数 | 参数类型 | 备注 |
| ---- | -------- | ---- |
| ask  | NSString | 问题 |

### 示例代码

```swift
// 监听收到再次回答
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncReceiveAnswerAgainSubscribe {[weak self] text in
    print("重新获取回答\(text!)")
    self?.handleReplyAnswerToDevice(result: "再次发送AI得出的结论")
}
```



```objective-c
// 发送语音转成文字的结果给设备
/// - Parameters:
///  - resultStr: 结果文字
- (void)veepooSDK_aiFuncSendSpeechConvertWithTextResult:(NSString *)resultStr
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncSendSpeechConvert(withTextResult: text)
```



```objective-c
// 发送AI回答的结果给设备
/// - Parameters:
///  - resultStr: 结果文字
- (void)veepooSDK_aiFuncSendChatAnswerWithTextResult:(NSString *)resultSt
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncSendChatAnswer(withTextResult: result)
```

# AI功能-AI表盘

### 前提

设备支持AI功能，AI表盘的流程：设备开启AI表盘，说出一句话设备会录音，录音结束后，App会收到录音文件opusData，App需要把Opus 转成 PCM 语音文件，得到的语音文件通过第三方AI转成文字发送到设备，设备上可以选择生成图片，App会收到生成图片的通知，通过第三方AI把文字生成图片后发送图片到设备，设备上可以选择是否设置成表盘，如果选择设置表盘，App会收到通知后会把图片设置成设备的图片表盘。SDK只提供跟设备的交互，不提供第三方AI，请自行集成第三方AI。

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPAIViewController`的实现

### 接口

是否支持AI功能

```
(VPBleCentralManage.sharedBleManager().peripheralModel.aiChatType != 0 || VPBleCentralManage.sharedBleManager().peripheralModel.aiDialType != 0) ? true : false
```

```objective-c
/// 外部网络状态变更，赋值，保证AI流程在无网络情况下能正确结束和相应
/// - Parameter status: 网络状态
- (void)veepooSDK_aiFuncAINetworkStatus:(VPAINetworkStatus)status
```

### 参数解释

VPAINetworkStatus

```
typedef NS_ENUM(uint8_t, VPAINetworkStatus){
    VPAINetworkStatusNotReachable,              // 不可用
    VPAINetworkStatusReachableViaWiFi,
    VPAINetworkStatusReachableViaWWAN
};
```

### 示例代码

```swift
//设置当前网络情况      
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncAINetworkStatus(.reachableViaWiFi)
```



```objective-c
//监听设备AI功能使用情况
- (void)veepooSDK_aiFuncOpusDataSubscribe:(void (^)(VPCurrentAIFunctionType, NSData *opusData))result
```

### 参数解释

VPCurrentAIFunctionType

```
// 当前AI事件类型
typedef NS_ENUM(NSUInteger, VPCurrentAIFunctionType){
    VPCurrentAIFunctionTypeEndInteraction,          // 非AI功能进行中
    VPCurrentAIFunctionTypeDeviceAIChatUsing,       // 设备端正在使用AI问答功能
    VPCurrentAIFunctionTypeDeviceAIDialUsing,       // 设备端正在使用AI表盘功能
    VPCurrentAIFunctionTypeAppAIChatUsing,          // App端正在使用AI问答功能
    VPCurrentAIFunctionTypeAppAIDialUsing,          // App端正在使用AI表盘功能
};
```

| 参数     | 参数类型 | 备注                   |
| -------- | -------- | ---------------------- |
| opusData | NSData   | 设备返回的录音opus数据 |

### 示例代码

```swift
// 监听 opus 数据通道 语言问答数据流
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncOpusDataSubscribe {[weak self] type, opusData in
    if type == .deviceAIChatUsing {//AI问答
        self?.handleAnswer(questionData: opusData!)
    } else if type == .deviceAIDialUsing {//AI表盘
        self?.handleAnswerGenerateImage(questionData: opusData!)
    }
}
```



```objective-c
/// AI表盘 监听收到了设备获取图片
/// - Parameters:
///  - result: lastAsk:结果文字,style:图片风格
- (void)veepooSDK_aiFuncCanGetImageActionSubscribe:(void (^)(NSString *lastAsk, NSInteger style))result
```

### 参数解释

| 参数    | 参数类型  | 备注         |
| ------- | --------- | ------------ |
| lastAsk | NSString  | 之前录的文字 |
| style   | NSInteger | 图片风格     |

### 示例代码

```swift
// AI表盘 收到了设备再次获取图片
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncCanGetImageActionSubscribe { string, style in
    print("收到了设备再次获取图片:\(string)\(style)")
    let img = UIImage(named: "test_390_450") // 这是测试图片,正常要是AI生成的图片需自行集成AI实现
    if let pngData = UIImagePNGRepresentation(img!) {
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncSendImageData(pngData)
    }
}
```



```objective-c
/// 监听设备触发发送AI表盘
///  - result: start:是否开始,success:是否成功 image:发送的图片
- (void)veepooSDK_aiFuncImageTransformResultSubscribe:(void (^)(BOOL start, BOOL success, UIImage *image))result
```

### 参数解释

| 参数    | 参数类型 | 备注           |
| ------- | -------- | -------------- |
| start   | BOOL     | 是否开始       |
| success | BOOL     | 是否成功       |
| image   | UIImage  | 传输完成的图片 |

### 示例代码

```swift
// AI表盘 收到了设备设置表盘
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncImageTransformResultSubscribe { [weak self] start, success, image in
    if start {
        print("开始传输")
    } else {
        if success {
            print("传输完成")
        }
    }
}

```



```objective-c
/// 发送AI表盘预览图
/// /// - Parameters:
///  - imageData: 图片转成NSData
- (void)veepooSDK_aiFuncSendImageData:(NSData *)imageData
```

### 示例代码

```swift
let img = UIImage(named: "test_390_450") // 这是测试图片,正常要是AI生成的图片需自行集成AI实现
if let pngData = UIImagePNGRepresentation(img!) {
    VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_aiFuncSendImageData(pngData)
}
```

# Nordic OTA

### 前提

设备支持使用Nordic固件升级。

### 类名

`VPHNordic54LDFUManager`，可参考Demo中`VPHNordic54LDFUVC`的实现

### 接口

是否支持Nordic固件升级

```
VPBleCentralManage.sharedBleManager().peripheralModel.isSupportNordic
```

1.第一种方式导入iOSMcuManagerLibrary.framework, SwiftCBOR.framework, ZIPFoundation.framework

2.第二种 pod 'iOSMcuManagerLibrary'

### 示例代码

```swift
// fileURL 固件的URL，固件下载自行实现
let nordic = VPHNordic54LDFUManager()
nordic.delegate = self //实现VPHNordic54LDFUManagerDelegate
nordic.setFileInfo(fileURL)
nordic.startOTA()
```



```objective-c
// 实现VPHNordic54LDFUManagerDelegate 通过delegate监听升级流程
  func nordicOtaDidStart() {
        print("nordicOtaDidStart")
        stateLabel.text = "Start"
    }
    
    func nordicOtaStateDidChange(from previousState: String, to newState: String) {
        print("nordicOtaStateDidChange\(previousState)")
        
    }
    
    func nordicOtaDidComplete() {
        print("nordicOtaDidComplete")
        stateLabel.text = "Complete"
    }
    
    func nordicOtaDidFail(inState state: String, error: NSError) {
        print("nordicOtaDidFail")
        stateLabel.text = "Fail"
    }
    
    func nordicOtaUploadProgress(bytesSent: Int, imageSize: Int, progress: Float) {
        print("nordicOtaUploadProgress\(progress)")
        stateLabel.text = "Progress:\(Int(progress*100))"
    }
```

# 控制设备是否弹框连接确认

### 前提

需要设备支持。

### 类名

VPBleCentralManage.sharedBleManager()

### 接口

默认是开启，如果不想使用可以在连接设备时设置成false

```
VPBleCentralManage.sharedBleManager().deviceShowConfirm = false
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().veepooSDKConnectDevice(p) { [weak self](connectState) in
    if connectState == .BleConfirmTimeout {
      //需要注意如果设备超时没有操作，请自行执行设备断连操作，否则设备还是蓝牙连接状态
      //    VPBleCentralManage.sharedBleManager().peripheralManage.disconnectPhone()
//          VPBleCentralManage.sharedBleManager().veepooSDKDisconnectDevice()
    }
}
```

# HRV测量

### 前提

需要设备支持。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPHRVTestVC的实现

### 接口

```
VPBleCentralManage.sharedBleManager().peripheralModel.isSupportHRVTest
```

```objective-c
/// HRV测量
/// Parameters:
///   - state: YES:开始 NO:关闭
///   - result: callBack
- (void)veepooSDK_HRVTest:(BOOL)state callBack:(void(^)(int con, VPTestHRVState ack, int value))result
```

### 参数解释

| 参数  | 参数类型       | 备注                                   |
| ----- | -------------- | -------------------------------------- |
| con   | int            | 0：不支持测量，1：开始测量 2：关闭测量 |
| ack   | VPTestHRVState | 0：正常测量，其他值都代表错误          |
| value | int            | HRV测量结果                            |

### 示例代码

```swift
// *HRV测量是持续测量,设备端不会主动关闭测量,所以需要App主动关闭测量*
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_HRVTest(state) {[weak self] con, ack, hrvValue in
    print(con,ack,hrvValue)
}
```

# 修改蓝牙名

### 前提

需要设备支持。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPChangeDeviceNameViewController的实现

### 接口

```objective-c
//设置设备的名称，注意⚠️修改成功之后，设备端已经改完了，但手机端的下一次扫描并不一定会马上变成修改完之后的名称，可能是手机系统蓝牙的缓存
 @param textString 设备的名称，会进行UTF8编码，转换之后的字节数量有限制，杰理平台最多18个字节，其它平台则为8字节
 @param resultBlock 结果回调，state 为0表示成功、1表示失败、2表示textString长度溢出、3表示textString长度不足
 */
- (void)veepooSDKSettingDeviceNameWithString:(NSString *)textString resultBlock:(void(^)(NSUInteger state))resultBlock;
```

### 参数解释

| 参数  | 参数类型   | 备注                                                         |
| ----- | ---------- | ------------------------------------------------------------ |
| state | NSUInteger | state 为0表示成功、1表示失败、2表示textString长度溢出、3表示textString长度不足 |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSettingDeviceName(with: textField.text) { state in
  print(state)
}
```

# JE136P定制功能中医数据下发

### 前提

设备定制功能

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPJE136PTCMVC的实现

### 接口

```objective-c
/// JE136P定制中医数据下发
/// Parameters:
///     - model: 下发的数据模型
///     - result: callback
- (void)veepooSDK_JE136PSendTCMCustomData:(VPJE136PTCMModel *)model callBack:(void(^)(uint32_t time))result
```

### 参数解释

VPJE136PTCMModel

| 参数           | 参数类型 | 备注                                                     |
| -------------- | -------- | -------------------------------------------------------- |
| timestamp      | uint32_t | 时间戳                                                   |
| bloodStasis    | uint16_t | 血瘀                                                     |
| dampHeat       | uint16_t | 湿热                                                     |
| specialAllergy | uint16_t | 特禀                                                     |
| yangDeficiency | uint16_t | 阳虚                                                     |
| yinDeficiency  | uint16_t | 阴虚                                                     |
| phlegmDampness | uint16_t | 痰湿                                                     |
| balanced       | uint16_t | 平和                                                     |
| qiStagnation   | uint16_t | 气郁                                                     |
| qiDeficiency   | uint16_t | 气虚                                                     |
| largeIntestine | uint16_t | 大肠                                                     |
| gallbladder    | uint16_t | 胆                                                       |
| liver          | uint16_t | 肝                                                       |
| spleen         | uint16_t | 脾                                                       |
| lung           | uint16_t | 肺                                                       |
| smallIntestine | uint16_t | 小肠                                                     |
| sanjiaoBladder | uint16_t | 三焦膀胱                                                 |
| kidney         | uint16_t | 肾                                                       |
| stomach        | uint16_t | 胃                                                       |
| heart          | uint16_t | 心脏                                                     |
| option         | uint32_t | JE136PTCMOption，可以控制下发哪些数据到设备,具体参考demo |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JE136PSendTCMCustomData(model) {[weak self] time in
            guard let self = self else { return }
            AppDelegate.showHUD(message: sendTime == time ? "成功" : "失败", hudModel: MBProgressHUDModeText, showView: self.view)
        }
```

# QX17匹克球定制功能

### 前提

设备定制功能

### 类名

VPPeripheralBaseManage`，可参考 Demo 中`VPQX17ViewController 的实现

### 接口

```objective-c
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

```

### 参数解释

VPQX17IMUModel

| 参数          | 参数类型          | 备注                       |
| ------------- | ----------------- | -------------------------- |
| timestamp     | uint32_t          | 此次采样的时间戳，单位毫秒 |
| accelerometer | AccelerometerData | 加速度计数据               |
| ax            | int16_t           | 加速度计 x 轴              |
| ay            | int16_t           | 加速度计 y 轴              |
| az            | int16_t           | 加速度计 z 轴              |
| gyroscope     | GyroscopeData     | 陀螺仪数据                 |
| gx            | int16_t           | 陀螺仪 x 轴                |
| gy            | int16_t           | 陀螺仪 y 轴                |
| gz            | int16_t           | 陀螺仪 z 轴                |
| magnetometer  | MagnetometerData  | 磁力计数据                 |
| mx            | int16_t           | 磁力计 x 轴                |
| my            | int16_t           | 磁力计 y 轴                |
| mz            | int16_t           | 磁力计 z 轴                |

VPQX17GPSModel

| 参数      | 参数类型 | 备注                       |
| --------- | -------- | -------------------------- |
| timestamp | uint32_t | 此次采样的时间戳，单位毫秒 |
| longitude | float    | 经度                       |
| latitude  | float    | 纬度                       |
| accuracy  | float    | 定位精度，单位：米         |

VPQX17HeartRateModel

| 参数      | 参数类型 | 备注                       |
| --------- | -------- | -------------------------- |
| timestamp | uint32_t | 此次采样的时间戳，单位毫秒 |
| heartRate | uint8_t  | 心率值                     |



VPQX17DataAcqState

```
// QX17 数据采集开启状态
typedef NS_ENUM(uint8_t, VPQX17DataAcqState) {
    VPQX17DataAcqStateOpening = 0x36,    // 开启
    VPQX17DataAcqStateClosed = 0x37,     // 关闭
};
```

VPQX17DataAcqSetResult

```
// QX17 数据采集开启、继续采集、关闭结果
typedef NS_ENUM(uint8_t, VPQX17DataAcqSetResult) {
    VPQX17DataAcqSetResultBleConnectFail = 0x00, // 失败，检测蓝牙连接异常
    VPQX17DataAcqSetSetResultFail = 0x01,        // 失败
    VPQX17DataAcqSetSetResultSucc = 0x02,        // 成功
};
```

VPQX17VibrationMode

```
// QX17 振动模式
typedef NS_ENUM(uint8_t, VPQX17VibrationMode) {
    VPQX17VibrationModeStart = 0x00,         // 开始
    VPQX17VibrationModeEnd = 0x01,           // 结束
    VPQX17VibrationModeNotify = 0x02,        // 通知
    VPQX17VibrationModeReminder = 0x03,      // 提醒
    VPQX17VibrationModeEnsure = 0x04,        // 确认
    VPQX17VibrationModeBeat = 0x05,          // 节拍
    VPQX17VibrationModeConnected = 0x06,     // 已连接
    VPQX17VibrationModeError = 0x07,         // 错误
};
```

VPQX17VibrationModeSetResultCode

```
// QX17 振动模式设置结果
typedef NS_ENUM(uint8_t, VPQX17VibrationModeSetResultCode) {
    VPQX17VibrationModeSetResultCodeBleConnectFail = 0x00, // 失败，检测蓝牙连接异常
    VPQX17VibrationModeSetResultCodeDurationErr = 0x01,    // 失败，密码长度异常
    VPQX17VibrationModeSetResultCodeSucc = 0x02,           // 成功
};
```

### 

### 示例代码

```swift
// 监听设备数据采集开启状态通知
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QX17DataAcquitionStateSubscribe { [weak self] dataAcquitionState in
            // 可在回调中记录，当前设备端数据采集开启状态
            guard let self = self else { return }
            self.dataAcqState = dataAcquitionState
        }

// 开启数据采集
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QX17StartDataAcquisition { [weak self] result in
            // 可在回调中校验设备端采集是否开启成功，若成功可分别添加 IMU、GPS、心率等实时数据回传的监听
            guard let self = self else { return }
            let isSucc = result == .setResultSucc
            if isSucc {
                self.registDataAcquisitionCallback()
            }
        }

// 关闭数据采集
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QX17StopDataAcquisition { result in
            // 可在回调中，做一些后续任务
            let isSucc = result == .setResultSucc
        }

// 继续数据采集，检查设备目前已在采集数据中时，调用该接口，让设备回传最近 5 分钟离线数据
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QX17ContinueDataAcquisition { [weak self] result in
            // 可在回调中校验设备端继续回传是否成功，若成功可分别重新添加 IMU、GPS、心率等实时数据回传的监听              
            guard let self = self else { return }
            let isSucc = result == .setResultSucc
            if isSucc {
                self.registDataAcquisitionCallback()
            }
        }

// 监听 IMU 实时数据通知
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QX17IMUResultSubscribe { [weak self] imuDatas in
            guard let self = self else { return }
            guard let imuResults = imuDatas else {
                return
            }
            // 可在回调中，做一些数据收集任务
        }

// 监听 GPS 实时数据通知
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QX17GPSResultSubscribe { [weak self] gpsDatas in
            guard let self = self else { return }
            guard let gpsResults = gpsDatas else {
                return
            }
            // 可在回调中，做一些数据收集任务
        }

// 监听心率实时数据通知
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QX17HeartRateResultSubscribe { [weak self] heartRateDatas in
            guard let self = self else { return }
            guard let hRateResults = heartRateDatas else {
                return
            }
            // 可在回调中，做一些数据收集任务
        }


// 修改振动马达模式
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QX17SetVibrationMode(mode, duration: duration) { [weak self] resultCode in
            guard let self = self else { return }
            // 根据返回结果码，完成后续任务执行
        }
```

# 中科固件 OTA

### 前提

设备支持使用中科固件升级。

### 类名

`VPHZKDFUManager`，可参考Demo中`VPHZKDFUVC`的实现

### 接口

是否支持中科固件升级

```
VPBleCentralManage.sharedBleManager().peripheralModel.isSupportZKOTA
```

### 示例代码

```swift
// fileURL 固件的URL，固件下载自行实现
let fileURL = URL(fileURLWithPath: filePath!)
zkDfuManager.zkDeinitialize()
zkDfuManager.setFileInfo(fileURL)
zkDfuManager.enterDfu()
```



```objective-c
// 实现VPHZKDFUManagerDelegate 通过delegate监听升级流程
  func zkOtaStatusReady() {
        print("zkOtaStatusReady")
    }
    
    func zkOtaStatusStart() {
        print("zkOtaStatusStart")
    }
    
    func zkOtaStatusUpdating(progress: UInt) {
        print("zkOtaStatusUpdating\(progress)")
    }
    
    func zkOtaStatuSuccess() {
        print("zkOtaStatuSuccess")
    }
    
    func zkOtaStatusFail(errorCode: Int) {
        print("zkOtaStatusFail\(errorCode)")
    }
```

# QH15定制健康数据

### 前提

设备定制功能

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPQH15CustomVC的实现

### 接口

```objective-c
/// QH15定制健康数据下发
/// - Parameters:
///   - model : 健康数据
///   - callback : 结果回调
- (void)veepooSDK_QH15SetHealthData:(VPQH15HealthDataModel *_Nullable)model callback:(void(^_Nullable)(BOOL success))result
```

### 参数解释

VPQH15HealthDataModel

## 年龄相关参数

| 参数          | 参数类型 | 备注           |
| :------------ | :------- | :------------- |
| biosAge       | UInt8    | 生物年龄       |
| heartAge      | UInt8    | 心脏年龄       |
| fitnessAge    | UInt8    | 健康年龄       |
| hasBiosAge    | BOOL     | 是否有生物年龄 |
| hasHeartAge   | BOOL     | 是否有心脏年龄 |
| hasFitnessAge | BOOL     | 是否有健康年龄 |

## 年龄状态 

| 参数                | 参数类型      | 备注               |
| :------------------ | :------------ | :----------------- |
| biosAgeStatus       | AgeStatusType | 生物年龄状态       |
| heartAgeStatus      | AgeStatusType | 心脏年龄状态       |
| fitnessAgeStatus    | AgeStatusType | 健康年龄状态       |
| hasBiosAgeStatus    | BOOL          | 是否有生物年龄状态 |
| hasHeartAgeStatus   | BOOL          | 是否有心脏年龄状态 |
| hasFitnessAgeStatus | BOOL          | 是否有健康年龄状态 |

## 年龄变化值

| 参数                | 参数类型 | 备注                 |
| :------------------ | :------- | :------------------- |
| biosAgeChange       | UInt8    | 生物年龄变化值       |
| heartAgeChange      | UInt8    | 心脏年龄变化值       |
| fitnessAgeChange    | UInt8    | 健康年龄变化值       |
| hasBiosAgeChange    | BOOL     | 是否有生物年龄变化值 |
| hasHeartAgeChange   | BOOL     | 是否有心脏年龄变化值 |
| hasFitnessAgeChange | BOOL     | 是否有健康年龄变化值 |

## 90天趋势数据

| 参数                | 参数类型            | 备注                   |
| :------------------ | :------------------ | :--------------------- |
| biosAge90Days       | NSArray<NSNumber *> | 生物年龄90天趋势       |
| heartAge90Days      | NSArray<NSNumber *> | 心脏年龄90天趋势       |
| fitnessAge90Days    | NSArray<NSNumber *> | 健康年龄90天趋势       |
| hasBiosAge90Days    | BOOL                | 是否有生物年龄90天趋势 |
| hasHeartAge90Days   | BOOL                | 是否有心脏年龄90天趋势 |
| hasFitnessAge90Days | BOOL                | 是否有健康年龄90天趋势 |

## 上月/去年单点数据

| 参数                   | 参数类型 | 备注               |
| :--------------------- | :------- | :----------------- |
| biosAgeLastMonth       | UInt8    | 上月生物年龄       |
| heartAgeLastMonth      | UInt8    | 上月心脏年龄       |
| fitnessAgeLastMonth    | UInt8    | 上月健康年龄       |
| biosAgeLastYear        | UInt8    | 去年生物年龄       |
| heartAgeLastYear       | UInt8    | 去年心脏年龄       |
| fitnessAgeLastYear     | UInt8    | 去年健康年龄       |
| hasBiosAgeLastMonth    | BOOL     | 是否有上月生物年龄 |
| hasHeartAgeLastMonth   | BOOL     | 是否有上月心脏年龄 |
| hasFitnessAgeLastMonth | BOOL     | 是否有上月健康年龄 |
| hasBiosAgeLastYear     | BOOL     | 是否有去年生物年龄 |
| hasHeartAgeLastYear    | BOOL     | 是否有去年心脏年龄 |
| hasFitnessAgeLastYear  | BOOL     | 是否有去年健康年龄 |

## 上月/去年状态 

| 参数                         | 参数类型      | 备注                   |
| :--------------------------- | :------------ | :--------------------- |
| biosAgeLastMonthStatus       | AgeStatusType | 上月生物年龄状态       |
| heartAgeLastMonthStatus      | AgeStatusType | 上月心脏年龄状态       |
| fitnessAgeLastMonthStatus    | AgeStatusType | 上月健康年龄状态       |
| biosAgeLastYearStatus        | AgeStatusType | 去年生物年龄状态       |
| heartAgeLastYearStatus       | AgeStatusType | 去年心脏年龄状态       |
| fitnessAgeLastYearStatus     | AgeStatusType | 去年健康年龄状态       |
| hasBiosAgeLastMonthStatus    | BOOL          | 是否有上月生物年龄状态 |
| hasHeartAgeLastMonthStatus   | BOOL          | 是否有上月心脏年龄状态 |
| hasFitnessAgeLastMonthStatus | BOOL          | 是否有上月健康年龄状态 |
| hasBiosAgeLastYearStatus     | BOOL          | 是否有去年生物年龄状态 |
| hasHeartAgeLastYearStatus    | BOOL          | 是否有去年心脏年龄状态 |
| hasFitnessAgeLastYearStatus  | BOOL          | 是否有去年健康年龄状态 |

## 上月/去年变化值 

| 参数                         | 参数类型 | 备注                   |
| :--------------------------- | :------- | :--------------------- |
| biosAgeLastMonthChange       | UInt8    | 上月生物年龄变化值     |
| heartAgeLastMonthChange      | UInt8    | 上月心脏年龄变化值     |
| fitnessAgeLastMonthChange    | UInt8    | 上月健康年龄变化值     |
| biosAgeLastYearChange        | UInt8    | 去年生物年龄变化值     |
| heartAgeLastYearChange       | UInt8    | 去年心脏年龄变化值     |
| fitnessAgeLastYearChange     | UInt8    | 去年健康年龄变化值     |
| hasBiosAgeLastMonthChange    | BOOL     | 是否有上月生物年龄变化 |
| hasHeartAgeLastMonthChange   | BOOL     | 是否有上月心脏年龄变化 |
| hasFitnessAgeLastMonthChange | BOOL     | 是否有上月健康年龄变化 |
| hasBiosAgeLastYearChange     | BOOL     | 是否有去年生物年龄变化 |
| hasHeartAgeLastYearChange    | BOOL     | 是否有去年心脏年龄变化 |
| hasFitnessAgeLastYearChange  | BOOL     | 是否有去年健康年龄变化 |

## 三大慢病风险 

| 参数                  | 参数类型 | 备注                 |
| :-------------------- | :------- | :------------------- |
| cardiovascularRisk    | UInt8    | 心血管疾病风险       |
| dementiaRisk          | UInt8    | 痴呆症风险           |
| diabetesRisk          | UInt8    | 糖尿病风险           |
| hasCardiovascularRisk | BOOL     | 是否有心血管疾病风险 |
| hasDementiaRisk       | BOOL     | 是否有痴呆症风险     |
| hasDiabetesRisk       | BOOL     | 是否有糖尿病风险     |

## 三大慢病风险状态 

| 参数                        | 参数类型      | 备注                 |
| :-------------------------- | :------------ | :------------------- |
| cardiovascularRiskStatus    | AgeStatusType | 心血管疾病风险状态   |
| dementiaRiskStatus          | AgeStatusType | 痴呆症风险状态       |
| diabetesRiskStatus          | AgeStatusType | 糖尿病风险状态       |
| hasCardiovascularRiskStatus | BOOL          | 是否有心血管风险状态 |
| hasDementiaRiskStatus       | BOOL          | 是否有痴呆症风险状态 |
| hasDiabetesRiskStatus       | BOOL          | 是否有糖尿病风险状态 |

## 三大慢病风险变化值 

| 参数                        | 参数类型 | 备注                 |
| :-------------------------- | :------- | :------------------- |
| cardiovascularRiskChange    | UInt8    | 心血管疾病风险变化值 |
| dementiaRiskChange          | UInt8    | 痴呆症风险变化值     |
| diabetesRiskChange          | UInt8    | 糖尿病风险变化值     |
| hasCardiovascularRiskChange | BOOL     | 是否有心血管风险变化 |
| hasDementiaRiskChange       | BOOL     | 是否有痴呆症风险变化 |
| hasDiabetesRiskChange       | BOOL     | 是否有糖尿病风险变化 |

## 心血管细化风险 

| 参数                | 参数类型 | 备注                 |
| :------------------ | :------- | :------------------- |
| heartAttackRisk     | UInt8    | 心脏病发作风险       |
| strokeRisk          | UInt8    | 中风风险             |
| heartFailureRisk    | UInt8    | 心力衰竭风险         |
| hasHeartAttackRisk  | BOOL     | 是否有心脏病发作风险 |
| hasStrokeRisk       | BOOL     | 是否有中风风险       |
| hasHeartFailureRisk | BOOL     | 是否有心力衰竭风险   |

## 心血管细化风险状态 

| 参数                      | 参数类型      | 备注                   |
| :------------------------ | :------------ | :--------------------- |
| heartAttackRiskStatus     | AgeStatusType | 心脏病发作风险状态     |
| strokeRiskStatus          | AgeStatusType | 中风风险状态           |
| heartFailureRiskStatus    | AgeStatusType | 心力衰竭风险状态       |
| hasHeartAttackRiskStatus  | BOOL          | 是否有心脏病风险状态   |
| hasStrokeRiskStatus       | BOOL          | 是否有中风风险状态     |
| hasHeartFailureRiskStatus | BOOL          | 是否有心力衰竭风险状态 |

## 心血管细化风险变化值 

| 参数                      | 参数类型 | 备注                   |
| :------------------------ | :------- | :--------------------- |
| heartAttackRiskChange     | UInt8    | 心脏病发作风险变化值   |
| strokeRiskChange          | UInt8    | 中风风险变化值         |
| heartFailureRiskChange    | UInt8    | 心力衰竭风险变化值     |
| hasHeartAttackRiskChange  | BOOL     | 是否有心脏病风险变化   |
| hasStrokeRiskChange       | BOOL     | 是否有中风风险变化     |
| hasHeartFailureRiskChange | BOOL     | 是否有心力衰竭风险变化 |

## 生活质量风险 

| 参数                     | 参数类型 | 备注                 |
| :----------------------- | :------- | :------------------- |
| memoryDeclineRisk        | UInt8    | 记忆力衰退风险       |
| fallInjuryRisk           | UInt8    | 跌倒受伤风险         |
| independentLivingRisk    | UInt8    | 独立生活能力风险     |
| hasMemoryDeclineRisk     | BOOL     | 是否有记忆力衰退风险 |
| hasFallInjuryRisk        | BOOL     | 是否有跌倒受伤风险   |
| hasIndependentLivingRisk | BOOL     | 是否有独立生活风险   |

## 生活质量风险状态 

| 参数                           | 参数类型      | 备注                   |
| :----------------------------- | :------------ | :--------------------- |
| memoryDeclineRiskStatus        | AgeStatusType | 记忆力衰退风险状态     |
| fallInjuryRiskStatus           | AgeStatusType | 跌倒受伤风险状态       |
| independentLivingRiskStatus    | AgeStatusType | 独立生活能力风险状态   |
| hasMemoryDeclineRiskStatus     | BOOL          | 是否有记忆力风险状态   |
| hasFallInjuryRiskStatus        | BOOL          | 是否有跌倒风险状态     |
| hasIndependentLivingRiskStatus | BOOL          | 是否有独立生活风险状态 |

## 生活质量风险变化值 (TAG 0x48-0x4A)

| 参数                           | 参数类型 | 备注                   |
| :----------------------------- | :------- | :--------------------- |
| memoryDeclineRiskChange        | UInt8    | 记忆力衰退风险变化值   |
| fallInjuryRiskChange           | UInt8    | 跌倒受伤风险变化值     |
| independentLivingRiskChange    | UInt8    | 独立生活能力风险变化值 |
| hasMemoryDeclineRiskChange     | BOOL     | 是否有记忆力风险变化   |
| hasFallInjuryRiskChange        | BOOL     | 是否有跌倒风险变化     |
| hasIndependentLivingRiskChange | BOOL     | 是否有独立生活风险变化 |

## 糖尿病并发症风险 

| 参数                 | 参数类型 | 备注               |
| :------------------- | :------- | :----------------- |
| kidneyDiseaseRisk    | UInt8    | 肾脏疾病风险       |
| nerveDamageRisk      | UInt8    | 神经损伤风险       |
| visionLossRisk       | UInt8    | 视力丧失风险       |
| hasKidneyDiseaseRisk | BOOL     | 是否有肾脏疾病风险 |
| hasNerveDamageRisk   | BOOL     | 是否有神经损伤风险 |
| hasVisionLossRisk    | BOOL     | 是否有视力丧失风险 |

## 糖尿病并发症风险状态 

| 参数                       | 参数类型      | 备注                   |
| :------------------------- | :------------ | :--------------------- |
| kidneyDiseaseRiskStatus    | AgeStatusType | 肾脏疾病风险状态       |
| nerveDamageRiskStatus      | AgeStatusType | 神经损伤风险状态       |
| visionLossRiskStatus       | AgeStatusType | 视力丧失风险状态       |
| hasKidneyDiseaseRiskStatus | BOOL          | 是否有肾脏风险状态     |
| hasNerveDamageRiskStatus   | BOOL          | 是否有神经损伤风险状态 |
| hasVisionLossRiskStatus    | BOOL          | 是否有视力丧失风险状态 |

## 糖尿病并发症风险变化值

| 参数                       | 参数类型 | 备注                   |
| :------------------------- | :------- | :--------------------- |
| kidneyDiseaseRiskChange    | UInt8    | 肾脏疾病风险变化值     |
| nerveDamageRiskChange      | UInt8    | 神经损伤风险变化值     |
| visionLossRiskChange       | UInt8    | 视力丧失风险变化值     |
| hasKidneyDiseaseRiskChange | BOOL     | 是否有肾脏风险变化     |
| hasNerveDamageRiskChange   | BOOL     | 是否有神经损伤风险变化 |
| hasVisionLossRiskChange    | BOOL     | 是否有视力丧失风险变化 |

## 健康指数 

| 参数               | 参数类型 | 备注           |
| :----------------- | :------- | :------------- |
| nutritionStatus    | UInt8    | 营养状况       |
| goalStatus         | UInt8    | 目标完成状况   |
| hasNutritionStatus | BOOL     | 是否有营养状况 |
| hasGoalStatus      | BOOL     | 是否有目标状况 |

## 时间戳 

| 参数         | 参数类型 | 备注         |
| :----------- | :------- | :----------- |
| timestamp    | UInt32   | 时间戳       |
| hasTimestamp | BOOL     | 是否有时间戳 |

### 示例代码

```swift
healthData.timestamp = UInt32(Date().timeIntervalSince1970)
healthData.hasTimestamp = true
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QH15SetHealthData(healthData) { success in
   print(success ? "发送成功" : "发送失败")
}
```

### 接口

```objective-c
/// QH15定制读取上次设置健康数据时间戳
/// - Parameters:
///   - callback : 结果回调
- (void)veepooSDK_QH15GetHealthDataTimestamp:(void(^_Nullable)(uint32_t timestamp))result;
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QH15GetHealthDataTimestamp { time in
            print("时间戳\(time)")
        }
```

### 接口

```objective-c
/// QH15定制读取当前的计步数据
/// - Parameters:
///   - callback : 结果回调
- (void)veepooSDK_QH15ReadStepData:(void(^_Nullable)(VPQH15StepDataModel * _Nullable model))result
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QH15ReadStepData { step in
            guard let stepM = step else { return }
            print(stepM.readId, stepM.step, stepM.timestamp)
        }
```

### 接口

```objective-c
/// QH15定制设置当前健康目标达标事件到设备
/// - Parameters:
///   - callback : 结果回调
- (void)veepooSDK_QH15SetComplianceEvent:(AchievementType)type callback:(void(^_Nullable)(BOOL success))result
```

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QH15SetComplianceEvent(achievementType) { success in
                print(success ? "发送成功" : "发送失败")
            }
```

# 事件提醒

### 前提

需要设备支持。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPReminderEventVC的实现

### 接口

```
VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.isSupportReminderEvent
```

```objective-c
/// 读取历史提醒事件
/// - Parameters:
///   - type: 事件类型
///   - time: 时间戳 (设备上报大于等于该时间戳的事件)
///   - callBack : 结果回调
- (void)veepooSDK_readHistoricalDataReminderEvents:(VPReminderEventType)type andTime:(uint32_t)time callBack:(void (^_Nullable)(NSArray<VPReminderEventModel *> * _Nullable array))result
```

```objective-c
/// 监听提醒事件主动上报
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_listenReminderEventReport:(void (^_Nullable)(NSArray<VPReminderEventModel *> * _Nullable array))result
```

### 参数解释

VPReminderEventModel

| 参数      | 参数类型            | 备注                                                         |
| --------- | ------------------- | ------------------------------------------------------------ |
| type      | VPReminderEventType | VPReminderEventTypeFall：跌倒 VPReminderEventTypeSedentary：久坐 |
| timestamp | int64_t             | 时间戳                                                       |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_readHistoricalDataReminderEvents(.all, andTime: UInt32(self.checkTimeInterval)) {[weak self] array in
    guard let self = self, let array = array else { return }
    self.textView.text += "主动读取:\n"
    for model in array {
        self.textView.text += "时间戳\(model.timestamp),事件类型:\(model.type == .fall ? "跌倒" : "久坐")\n"
    }
}
```

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_listenReminderEventReport {[weak self] array in
    guard let self = self, let array = array else { return }
    self.textView.text += "主动上报:\n"
    for model in array {
        self.textView.text += "时间戳\(model.timestamp),事件类型:\(model.type == .fall ? "跌倒" : "久坐")\n"
    }
}
```

# 获取运动状态数据

### 前提

需要设备支持。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPMotionStateVC的实现

### 接口

```
VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.isSupportMotionState
```

```objective-c
+ (NSDictionary *)veepooSDKGetOriginalDataWithDate:(NSString *)queryDate andTableID:(NSString *)tableID
```

### 参数解释

| 参数      | 参数类型 | 备注     |
| --------- | -------- | -------- |
| queryDate | NSString | 查询日期 |
| tableID   | NSString | 设备MAC  |

### 返回数据

```objc
{
 "10:40" = {
 ....
   motionState:[] //1：走路，2：跑步，3：静息，其他：未知 5分钟数据，每个数据代表1分钟运动状态
 };
 }
```



### 示例代码

```swift
let onedayData = VPDataBaseOperation.veepooSDKGetOriginalData(withDate: self.dateL.text, andTableID: VPBleCentralManage.sharedBleManager().peripheralModel.deviceAddress)
        if onedayData == nil {
            dataDict = [String : [String: String]]()
        }else {
            dataDict = onedayData as! [String : [String : Any]]
        }
```

# 梅脱测量

### 前提

需要设备支持。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPMetVC的实现

### 接口

```
VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.isSupportMetTest
```

```objective-c
/// 梅脱测量
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_metTest:(BOOL)state callBack:(void(^_Nullable)(int con, VPTestMetState ack, int progress,int hrvValue))result;
```

### 参数解释

| 参数     | 参数类型       | 备注            |
| -------- | -------------- | --------------- |
| con      | int            | 1：开启 2：关闭 |
| ack      | VPTestMetState | 测量状态        |
| progress | int            | 进度            |
| hrvValue | int            | HRV结果值       |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_metTest(state) {[weak self] con, ack, progress, value in
    print(con,ack, progress,value)
    guard let self = self else { return }
    if ack == .testing {
        if con == 1 {
            self.progressLab.text = "进度:\(progress)%"
            if progress == 100 {
                self.valueLab.text = "结果:\(Double(value)/10.0)"
                self.testBtn.isSelected = !self.testBtn.isSelected
            }
        }
    } else {

    }
}
```

# 情绪测量

### 前提

需要设备支持。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPEmotionVC的实现

### 接口

```
VPBleCentralManage.sharedBleManager().peripheralManage.peripheralModel.isSupportEmotionTest
```

```objective-c
/// 情绪测量
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_emotionTest:(BOOL)state callBack:(void(^_Nullable)(int con, VPTestEmotionState ack, int progress,NSInteger value))result;
```

### 参数解释

| 参数     | 参数类型           | 备注            |
| -------- | ------------------ | --------------- |
| con      | int                | 1：开启 2：关闭 |
| ack      | VPTestEmotionState | 测量状态        |
| progress | int                | 进度            |
| value    | int                | 结果值          |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_emotionTest(state) {[weak self] con, ack, progress, value in
    print(con,ack, progress,value)
    guard let self = self else { return }
    if ack == .testing {
        if con == 1 {
            self.progressLab.text = "进度:\(progress)%"
            if progress == 100 {
                self.valueLab.text = "结果:\(value)"
                self.testBtn.isSelected = !self.testBtn.isSelected
            }
        }
    } else {

    }
}
```

# 健康灯

### 前提

需要设备支持。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPHealthLightVC的实现

### 接口

```
VPBleCentralManage.sharedBleManager().peripheralModel.healthLightType != 0
```

```objective-c
/// 读取健康灯状态
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDKReadHealthLightStatus:(void(^_Nullable)(VPHealthLightStatusType type))result
```

```objective-c
/// 设置健康灯状态
/// - Parameters:
///   - type : 状态
///   - result : 结果回调
- (void)veepooSDKSetHealthLightStatus:(VPHealthLightStatusType)type callBack:(void(^_Nullable)(BOOL result, VPHealthLightStatusType type))result
```

```objective-c
/// 监听健康灯状态变化
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDKListenHealthLightStatus:(void(^_Nullable)(VPHealthLightStatusType type))result
```

### 参数解释

VPHealthLightStatusType

| 参数                                      | 参数类型                | 备注   |
| ----------------------------------------- | ----------------------- | ------ |
| VPHealthLightStatusTypeOff                | VPHealthLightStatusType | 关闭   |
| VPHealthLightStatusTypeSlowFlash          | VPHealthLightStatusType | 慢闪   |
| VPHealthLightStatusTypeContinuousFlashing | VPHealthLightStatusType | 连续闪 |
| VPHealthLightStatusTypeStayOn             | VPHealthLightStatusType | 常亮   |

### 示例代码

```swift
/// 设置
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKSetHealthLightStatus(self.statusType) {[weak self] state, type in
            guard let self = self else { return }
            if state {
                self.statusType = type
                self.stateLab.text = self.getHealthLightState()
            }
        }
```

```swift
/// 读取
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKReadHealthLightStatus {[weak self] type in
            guard let self = self else { return }
            self.statusType = type
            self.stateLab.text = self.getHealthLightState()
        }
```

```swift
/// 监听
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDKListenHealthLightStatus {[weak self] type in
            guard let self = self else { return }
            self.statusType = type
            self.stateLab.text = self.getHealthLightState()
        }
```

# 星历读取

### 前提

需要设备支持。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPAGPSViewController的实现

### 接口

```
VPBleCentralManage.sharedBleManager().peripheralModel.agpsFunction != 0
```

```objective-c
/// 读取设备星历信息
/// @param result 回调
-(void)veepooSDK_readDeviceAGPSDataResult:(void (^)(VPAGPSDataModel *model))result
```

### 参数解释

VPAGPSDataModel

| 参数     | 参数类型  | 备注                             |
| -------- | --------- | -------------------------------- |
| address  | NSInteger | 数据接收地址                     |
| length   | NSInteger | 可写入数据长度                   |
| crc      | uint16_t  | crc                              |
| validDay | int       | 星历文件有效总时长，单位天       |
| validMin | int       | 星历剩余有效时长，小端，单位分钟 |

### 示例代码

```swift
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_readDeviceAGPSDataResult {[weak self] model in
            guard let weakSelf = self, let m = model else { return }
            let validDay = String(format: "%.1f", Double(m.validMin) / 1440.0)
            weakSelf.stateLab.text = "星历有效总时长\(m.validDay)天,星历剩余时长\(validDay)天"
        }
```

# 星历下载和传输

### 前提

需要设备支持。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPAGPSViewController的实现

### 接口

```
VPBleCentralManage.sharedBleManager().peripheralModel.agpsFunction != 0
```

```objective-c
/// 获取星历传输的星历文件 -- 网络请求 需要网络权限
- (void)veepooSDK_getAGPSFileUrl:(void(^_Nullable)(NSURL *fileUrl, NSURLResponse * _Nullable response ,NSError * _Nullable error))result 
```

```objective-c
/// 星历数据传输V1 先通过 peripheralModel.agpsFunction 判定是否支持AGPS功能 -- 建议使用 - 带传输完成回调,传输完成后读取星历数据
/// @param fileUrl 星历文件（rtcm 格式）
/// @param timestamp 星历文件生成时间戳（网站获取）
/// @param result 结果，使用UI传输的方式所以 error有用
/// @param transformProgress 数据传输进度
/// @param transformCompleted 数据传输完成
- (void)veepooSDK_AGPSTransformV1WithFileUrl:(NSURL *_Nullable)fileUrl
                                 timestamp:(long)timestamp
                                      result:(void (^_Nullable)(NSError * _Nullable error))result
                           transformProgress:(void (^_Nullable)(double progress))transformProgress transformCompleted:(void (^_Nullable)(void))transformCompleted
```

### 参数解释

| 参数               | 参数类型 | 备注                   |
| ------------------ | -------- | ---------------------- |
| fileUrl            | NSURL    | 星历文件，通过下载获取 |
| timestamp          | long     | 星历文件生成时间戳     |
| transformProgress  | Block    | 数据传输进度           |
| transformCompleted | Block    | 数据传输完成           |

### 示例代码

```swift
let timestamp = Int(Date().timeIntervalSince1970) /// veepooSDK_getAGPSFileUrl 是网络请求 需要网络权限
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_getAGPSFileUrl { url, respone, error  in
            if error == nil && url != nil {
                VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_AGPSTransformV1(withFileUrl: url, timestamp: timestamp) { error in
                    
                } transformProgress: { [weak self] progress in
                    guard let weakSelf = self else { return }
                    weakSelf.progressLab.text = "传输进度:\(Int(progress * 100))%"
                } transformCompleted: { [weak self] in
                    guard let weakSelf = self else { return }
                    weakSelf.readAGPSAction()// 传输完成后重新读取星历信息
                }
            }
        }
```

# SN码设置

### 前提

需要设备支持（JH76定制功能）。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPSNCodeVC的实现

### 接口

```objective-c
/// 读取SN码
/// - Parameters:
///   - result : 结果回调
- (void)veepooSDK_JH76ReadSNCode:(void(^_Nullable)(BOOL isSet, NSString * _Nullable string))result;
```

```objective-c
/// 设置SN码（只能为数字，固定 10 位）
/// - Parameters:
///   - code: SN码（只能为数字，固定 10 位）
///   - result : 结果回调，返回 VPJH76SNCodeErrorCode（0 成功，非 0 失败）
- (void)veepooSDK_JH76SetSNCode:(NSString *_Nullable)code callBack:(void(^_Nullable)(VPJH76SNCodeErrorCode errorCode))result;
```

```objective-c
/// 修改SN码（只能为数字，固定 10 位）
/// - Parameters:
///   - code: SN码（只能为数字，固定 10 位）
///   - result : 结果回调，返回 VPJH76SNCodeErrorCode（0 成功，非 0 失败）
- (void)veepooSDK_JH76ModifySNCode:(NSString *_Nullable)code callBack:(void(^_Nullable)(VPJH76SNCodeErrorCode errorCode))result;
```

```objective-c
/// 删除SN码
/// - Parameters:
///   - result : 结果回调，返回 VPJH76SNCodeErrorCode（0 成功，非 0 失败）
- (void)veepooSDK_JH76DeleteSNCode:(void(^_Nullable)(VPJH76SNCodeErrorCode errorCode))result;
```

### 参数解释

VPJH76SNCodeErrorCode（设置/修改/删除的结果错误码）

| 参数                           | 参数类型                | 备注                                                 |
| ------------------------------ | ----------------------- | ---------------------------------------------------- |
| VPJH76SNCodeErrorCodeSuccess       | VPJH76SNCodeErrorCode | 成功（0）                                       |
| VPJH76SNCodeErrorCodeDeviceFailed  | VPJH76SNCodeErrorCode | 设备返回失败（1000）                            |
| VPJH76SNCodeErrorCodeInvalidFormat | VPJH76SNCodeErrorCode | 格式错误：SN码只能为数字（1001）                |
| VPJH76SNCodeErrorCodeInvalidLength | VPJH76SNCodeErrorCode | 长度错误：SN码固定 10 位（1002）                |
| VPJH76SNCodeErrorCodeAllZero       | VPJH76SNCodeErrorCode | SN码不能全为 0（1003） |

读取回调 `veepooSDK_JH76ReadSNCode` 参数：

| 参数    | 参数类型 | 备注                             |
| ------- | -------- | -------------------------------- |
| isSet   | BOOL     | 是否已设置SN码                   |
| string  | NSString | 已设置的SN码内容（未设置时为空） |

### 示例代码

```swift
/// 读取
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH76ReadSNCode {[weak self] isSet, string in
    guard let weakSelf = self else { return }
    weakSelf.resultLabel.text = isSet ? "查询结果：\(string ?? "")" : "未设置SN码"
}
```

```swift
/// 设置
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH76SetSNCode(self.snTextField.text) {[weak self] errorCode in
    guard let weakSelf = self else { return }
    weakSelf.resultLabel.text = (errorCode == .success) ? "设置成功" : "设置失败：\(VPJH76SNCodeErrorDescription(errorCode))"
}
```

```swift
/// 修改
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH76ModifySNCode(self.snTextField.text) {[weak self] errorCode in
    guard let weakSelf = self else { return }
    weakSelf.resultLabel.text = (errorCode == .success) ? "修改成功" : "修改失败：\(VPJH76SNCodeErrorDescription(errorCode))"
}
```

```swift
/// 删除
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH76DeleteSNCode {[weak self] errorCode in
    guard let weakSelf = self else { return }
    weakSelf.resultLabel.text = (errorCode == .success) ? "删除成功" : "删除失败：\(VPJH76SNCodeErrorDescription(errorCode))"
}
```

# YM23PRO定制佩戴状态上报与测试状态功能

### 前提

需要设备支持（YM23PRO 定制功能）。

### 类名

VPPeripheralBaseManage`，可参考Demo中`VPYM23ProVC的实现

### 接口

```objective-c
/// 佩戴状态主动上报（开启佩戴上报后持续回调：佩戴变更 / 每秒定时上报）。
/// - reportType: 1=佩戴状态变更上报 2=每秒定时上报
/// - isWear: 是否佩戴（YES=佩戴通过）
/// - heartRate: 心率 bpm（无效为 0）
@property (nonatomic, copy, nullable) void(^ym23ProWearReportResult)(NSInteger reportType, BOOL isWear, NSInteger heartRate);
```

```objective-c
/// 设置佩戴状态上报开关
/// - Parameters:
///   - open: YES 开启 / NO 关闭
///   - result: 开关应答回调（仅返回 ack：0不支持 1成功 2失败）
- (void)veepooSDK_YM23ProSetWearStatus:(BOOL)open callBack:(void(^_Nullable)(NSInteger ack))result;
```

```objective-c
/// 下发测试状态
/// - Parameters:
///   - status: YM23PRO 测试状态（见 VPM23ProTestStatus 枚举）
///   - result: 应答回调 (ack: 0不支持 1成功 2失败; currentStatus: 设备实际状态)
- (void)veepooSDK_YM23ProSendTest:(VPM23ProTestStatus)status callBack:(void(^_Nullable)(NSInteger ack, NSInteger currentStatus))result;
```

### 参数解释

VPM23ProTestStatus（测试状态）

| 参数                              | 参数类型             | 备注         |
| --------------------------------- | -------------------- | ------------ |
| VPM23ProTestStatusIdle            | VPM23ProTestStatus   | 空闲/退出（0） |
| VPM23ProTestStatusDetecting       | VPM23ProTestStatus   | 检测中（1）  |
| VPM23ProTestStatusRepairing       | VPM23ProTestStatus   | 修复中（2）  |
| VPM23ProTestStatusDetectComplete  | VPM23ProTestStatus   | 检测完成（3） |
| VPM23ProTestStatusRepairComplete  | VPM23ProTestStatus   | 修复完成（4） |
| VPM23ProTestStatusDetectPaused    | VPM23ProTestStatus   | 检测暂停（5） |
| VPM23ProTestStatusRepairPaused    | VPM23ProTestStatus   | 修复暂停（6） |

ack 应答码（设置开关 / 下发测试状态共用）

| 参数 | 参数类型  | 备注           |
| ---- | --------- | -------------- |
| 0    | NSInteger | 不支持该协议   |
| 1    | NSInteger | 成功           |
| 2    | NSInteger | 失败           |

佩戴状态主动上报回调参数

| 参数       | 参数类型  | 备注                                     |
| ---------- | --------- | ---------------------------------------- |
| reportType | NSInteger | 1=佩戴状态变更上报 2=每秒定时上报        |
| isWear     | BOOL      | 是否佩戴（YES=佩戴 / NO=未佩戴）         |
| heartRate  | NSInteger | 心率 bpm（无效为 0）                     |

### 示例代码

```swift
/// 设置佩戴状态主动上报监听（持续回调，退出时置 nil 取消）
VPBleCentralManage.sharedBleManager().peripheralManage?.ym23ProWearReportResult = { [weak self] reportType, isWear, heartRate in
    guard let weakSelf = self else { return }
    let typeDesc = (reportType == 1) ? "佩戴变更" : "每秒上报"
    weakSelf.wearReportLabel.text = "实时上报[\(typeDesc)]：佩戴=\(isWear ? "已佩戴" : "未佩戴")，心率=\(heartRate)bpm"
}
```

```swift
/// 开启/关闭佩戴状态上报开关
VPBleCentralManage.sharedBleManager().peripheralManage?.veepooSDK_YM23ProSetWearStatus(true) { [weak self] ack in
    // ack: 0不支持 1成功 2失败
    guard let weakSelf = self else { return }
    weakSelf.wearResultLabel.text = "开关结果：" + (ack == 1 ? "成功" : (ack == 0 ? "不支持该协议" : "失败"))
}
```

```swift
/// 下发测试状态
VPBleCentralManage.sharedBleManager().peripheralManage?.veepooSDK_YM23ProSendTest(.detecting) { [weak self] ack, currentStatus in
    // ack: 0不支持 1成功 2失败；currentStatus 为设备实际状态（见 VPM23ProTestStatus）
    guard let weakSelf = self else { return }
    weakSelf.testResultLabel.text = "应答结果：ack=\(ack)，设备状态=\(currentStatus)"
}
```

# QH15 亲情守护功能

### 前提

需要设备支持：peripheralModel.securityProtection != 0。

### 类名

VPPeripheralBaseManage，可参考 Demo 中 VPQH15SecurityProtectionViewController 的实现

### 接口

```objective-c
/// 设置安全守护状态
/// - Parameters:
///   - isOpen: YES:开启 NO:关闭
///   - result: callback
- (void)veepooSDK_QH15SetProtectionOpen:(BOOL)isOpen callBack:(void(^_Nullable)(VPQH15SetProtectionFuncAckState ackState))result;
```

```objective-c
/// 监听安全守护状态通知
/// - Parameters:
///   - result: callback
- (void)veepooSDK_QH15ProtectionResultSubscribe:(void(^_Nullable)(BOOL isOpen, uint32_t time))result;
```

```objective-c
/// 监听GNSS实时位置数据通知（含设备请求实时位置与设备推送实时位置，通过 type 区分）
/// - Parameters:
///   - result: callback
- (void)veepooSDK_QH15SecurityProtectionLocationResultSubscribe:(void(^_Nullable)(VPQH15SPType type, VPQH15SecurityProtectionModel * _Nullable locationModel))result;
```

```objective-c
/// 辅助信息配置，用以提升设备定位速度与精准度
/// - Parameter model: 位置模型
- (void)veepooSDK_QH15SendSecurityProtectionLocation:(VPQH15SecurityProtectionModel * _Nullable)model;
```

### 参数解释

VPQH15SetProtectionFuncAckState

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| VPQH15SetProtectionFuncAckStateSuccess | VPQH15SetProtectionFuncAckState | 成功 |
| VPQH15SetProtectionFuncAckStateLowBattery | VPQH15SetProtectionFuncAckState | 手表电量过低无法开启 |
| VPQH15SetProtectionFuncAckStateLocationMalfunction | VPQH15SetProtectionFuncAckState | 定位模块异常 |

VPQH15SPType

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| VPQH15SPTypeReq | VPQH15SPType | 请求获取实时位置 |
| VPQH15SPTypePush | VPQH15SPType | 推送实时位置数据 |

VPQH15SecurityProtectionModel

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| rssi | int | 蓝牙RSSI |
| location | CLLocationCoordinate2D | 经纬度(保留小数点后5位) |
| gnssState | VPQH15SecurityProtectionState | GNSS状态 |
| alt | int | 海拔 |

VPQH15SecurityProtectionState

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| VPQH15SecurityProtectionStateNone | VPQH15SecurityProtectionState | 无指令 |
| VPQH15SecurityProtectionStateEffectiveLocation | VPQH15SecurityProtectionState | 有效定位 |
| VPQH15SecurityProtectionStateInvalidLocation | VPQH15SecurityProtectionState | 无效定位 |
| VPQH15SecurityProtectionStatePoorSignal | VPQH15SecurityProtectionState | 信号差 |
| VPQH15SecurityProtectionStateNoPermission | VPQH15SecurityProtectionState | 无权限 |

### 示例代码

```swift
/// 设置安全守护开关
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QH15SetProtectionOpen(sw.isOn) { ack in
    if ack == .success {
        print("成功")
    }
}
```

```swift
/// 监听安全守护状态通知（建议在设备蓝牙连接成功时调用）
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QH15ProtectionResultSubscribe {[weak self] open, time in
    guard let weakSelf = self else { return }
    weakSelf.stateSwitch?.isOn = open
}
```

```swift
/// 监听 GNSS 实时位置数据通知
/// type == .req 需取到系统定位后通过下发接口回推；
/// type == .push 表示设备推送实时位置，直接展示即可
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QH15SecurityProtectionLocationResultSubscribe {[weak self] (type, model) in
    guard let weakSelf = self, let model = model else { return }
    if type == .req {
        weakSelf.reqRssiRaw = Int(model.rssi)
        let status = CLLocationManager.authorizationStatus()
        if status == .authorizedAlways || status == .authorizedWhenInUse {
            weakSelf.locationManager?.requestLocation()
        } else {
            let sendModel = VPQH15SecurityProtectionModel()
            sendModel.rssi = Int32(weakSelf.reqRssiRaw)
            sendModel.gnssState = .noPermission
            VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QH15SendSecurityProtectionLocation(sendModel)
        }
    } else {
        weakSelf.locationLabel?.text = "位置信息: latitude(\(model.location.latitude)) longitude(\(model.location.longitude))"
    }
}
```

```swift
/// 取到系统定位后下发实时位置给设备（用于快速定位）
func locationManager(_ manager: CLLocationManager, didUpdateLocations locations: [CLLocation]) {
    guard let loc = locations.last else { return }
    var stateRaw: UInt8 = 0x01
    if loc.horizontalAccuracy < 0 {
        stateRaw = 0x02
    } else if loc.horizontalAccuracy > 30 {
        stateRaw = 0x03
    }
    let model = VPQH15SecurityProtectionModel()
    model.rssi = Int32(reqRssiRaw)
    model.gnssState = VPQH15SecurityProtectionState(rawValue: stateRaw)!
    model.location = CLLocationCoordinate2D(latitude: round(loc.coordinate.latitude * 100000) / 100000.0,
                                            longitude: round(loc.coordinate.longitude * 100000) / 100000.0)
    model.alt = Int32(Int(loc.altitude))
    VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_QH15SendSecurityProtectionLocation(model)
}
```

# JH151 ECG单导测量时长

### 前提

JH151定制功能，设备支持ECG单导测量（`VPBleCentralManage.sharedBleManager().peripheralModel.ecgType != 0`）。

### 类名

`VPPeripheralBaseManage`，可参考Demo中`VPJH151ECGSingleLeadDurationVC`的实现

### 接口

```objective-c
/// JH151-设置ECG单导测量时长
/// - Parameters:
///   - duration : 单导测量时长，单位秒（2字节，范围 0~65535，如 30/60/180）
///   - result : 结果回调，success 为设置是否成功，duration 为设备回显的当前值
- (void)veepooSDK_JH151SetECGSingleLeadTestDuration:(NSUInteger)duration callBack:(void(^_Nullable)(BOOL success, NSUInteger duration))result;
```

```objective-c
/// JH151-读取ECG单导测量时长
/// - Parameters:
///   - result : 结果回调，success 为读取是否成功，duration 为当前单导测量时长（秒）
- (void)veepooSDK_JH151ReadECGSingleLeadTestDuration:(void(^_Nullable)(BOOL success, NSUInteger duration))result;
```

### 参数解释

duration

| 参数     | 参数类型   | 备注                                                        |
| -------- | ---------- | ----------------------------------------------------------- |
| duration | NSUInteger | 单导测量时长，单位秒，2字节，范围 0~65535，常见值 30/60/180 |

回调

| 参数     | 参数类型   | 备注                                   |
| -------- | ---------- | -------------------------------------- |
| success  | BOOL       | 设置/读取是否成功                      |
| duration | NSUInteger | 设备回显的当前单导测量时长，单位秒     |

### 示例代码

```swift
/// 设置
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH151SetECGSingleLeadTestDuration(180) { [weak self] success, duration in
    guard let self = self else { return }
    if success {
        // 设置成功，duration 为设备回显的当前时长（秒）
        print("设置成功，当前时长：\(duration)秒")
    } else {
        // 设置失败
        print("设置失败")
    }
}
```

```swift
/// 读取
VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_JH151ReadECGSingleLeadTestDuration { [weak self] success, duration in
    guard let self = self else { return }
    if success {
        // duration 为当前单导测量时长（秒）
        print("当前时长：\(duration)秒")
    } else {
        // 读取失败
        print("读取失败")
    }
}
```
# 佩戴方式

### 前提

需要设备支持设置佩戴方式，通过 peripheralModel.isSupportWearSet 判断设备是否支持。

### 类名

VPPeripheralBaseManage，可参考 Demo 中 VPWearVC 的实现

### 接口

```objective-c
/// 读取佩戴方式
/// - Parameter result: 回调返回当前佩戴手 type（0 不支持，1 左手，2 右手）
- (void)veepooSDK_readWearConfig:(void(^_Nullable)(NSInteger type))result;
```

```objective-c
/// 设置佩戴方式
/// - Parameters:
///   - type: 佩戴手 1 左手，2 右手
///   - result: 回调返回是否设置成功
- (void)veepooSDK_setWearConfig:(int)type callBack:(void(^_Nullable)(BOOL success))result;
```

### 参数解释

veepooSDK_readWearConfig 回调参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| type | NSInteger | 佩戴手：0 不支持，1 左手，2 右手 |

veepooSDK_setWearConfig 参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| type | int | 佩戴手：1 左手，2 右手 |
| success（回调） | BOOL | 是否设置成功 |

### 示例代码

```swift
// 判断是否支持设置佩戴方式
let isSupport = VPBleCentralManage.sharedBleManager().peripheralModel.isSupportWearSet

let peripheralManage = VPBleCentralManage.sharedBleManager().peripheralManage

// 1. 读取佩戴方式（type: 1 左手，2 右手；UI 段控件索引从 0 开始，故减 1）
peripheralManage?.veepooSDK_readWearConfig { type in
    if type != 0 {
        self.segControl?.selectedSegmentIndex = type - 1
    }
}

// 2. 设置佩戴方式（段控件选中索引 + 1 即 type：1 左手，2 右手）
@objc func setWearState() {
    let index = (self.segControl?.selectedSegmentIndex ?? 0) + 1
    peripheralManage?.veepooSDK_setWearConfig(Int32(index)) { success in
        // success: 是否设置成功
    }
}
```
# 马达震动

### 前提

需要设备支持马达震动强度设置，通过 peripheralModel.motorVibrationType != 0 判断（非 0 支持，0 不支持）。

### 类名

VPPeripheralBaseManage，可参考 Demo 中 VPMotorVibrationVC 的实现

### 接口

```objective-c
/// 读取马达震动强度
/// - Parameter result: 回调返回当前马达震动强度 type（1 弱，2 中，3 强）
- (void)veepooSDK_readMotorVibrationType:(void(^_Nullable)(NSInteger type))result;
```

```objective-c
/// 设置马达震动强度
/// - Parameters:
///   - type: 震动强度 1 弱，2 中，3 强
///   - result: 回调返回是否设置成功
- (void)veepooSDK_setMotorVibrationType:(NSInteger)type callBack:(void(^_Nullable)(BOOL success))result;
```

### 参数解释

veepooSDK_readMotorVibrationType 回调参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| type | NSInteger | 马达震动强度：1 弱，2 中，3 强 |

veepooSDK_setMotorVibrationType 参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| type | NSInteger | 马达震动强度：1 弱，2 中，3 强 |
| success（回调） | BOOL | 是否设置成功 |

### 示例代码

```swift
// 判断是否支持马达震动强度设置（motorVibrationType 非 0 支持）
let isSupport = VPBleCentralManage.sharedBleManager().peripheralModel.motorVibrationType != 0

let peripheralManage = VPBleCentralManage.sharedBleManager().peripheralManage

// 1. 读取马达震动强度（type: 1 弱，2 中，3 强；UI 段控件索引从 0 开始，故减 1）
peripheralManage?.veepooSDK_readMotorVibrationType { type in
    if type != 0 {
        self.segControl?.selectedSegmentIndex = type - 1
    }
}

// 2. 设置马达震动强度（段控件选中索引 + 1 即 type：1 弱，2 中，3 强）
@objc func setMotorVibrationState() {
    let index = (self.segControl?.selectedSegmentIndex ?? 0) + 1
    peripheralManage?.veepooSDK_setMotorVibrationType(index) { success in
        // success: 是否设置成功
    }
}
```

# 游戏控制（ZT79定制）

### 前提

需要设备支持（ZT79 定制功能），通过 peripheralModel.gameType != 0 判断（非 0 支持，0 不支持）。

注意：本功能接口不做数据持久化，总开关状态与全量时段列表由宿主 App 自行维护，并在每次下发时传入（用于与设备端数据一致性校验）；推荐时序为先更新宿主侧状态 → 下发 → 失败回滚。

### 类名

VPPeripheralBaseManage，可参考 Demo 中 VPGameControlVC 的实现

### 接口

```objective-c
/// 读取游戏控制信息（总开关+时段列表）
/// - Parameters:
///   - mainSwitch: 宿主侧已知的总开关状态（0 关，1 开），从未同步过传 nil
///   - clockArr: 宿主侧当前持有的时段列表（用于与设备端数据一致性校验，首次传空数组）
///   - result: 回调返回读取状态 readState（见 VPGameClockReadState）、设备侧总开关 mainSwitch、时段列表 clockArr
- (void)veepooSDK_ZT79ReadGameClock:(NSNumber * _Nullable)mainSwitch
                       clockArr:(NSArray<VPGameClockModel *> * _Nonnull)clockArr
                         result:(void(^_Nullable)(VPGameClockReadState readState, NSInteger mainSwitch, NSArray<VPGameClockModel *> * _Nonnull clockArr))result;
```

```objective-c
/// 设置游戏控制总开关
/// - Parameters:
///   - state: 目标总开关状态（YES 开 / NO 关）
///   - temporary: 临时游戏时段，可为 nil（传入时 crcClockArr 需包含它）
///   - crcClockArr: 操作生效后的全量时段列表，用于与设备端数据一致性校验
///   - result: 回调返回是否设置成功
- (void)veepooSDK_ZT79SetGameClockMainSwitch:(BOOL)state
                              temporary:(VPGameClockModel * _Nullable)temporary
                            crcClockArr:(NSArray<VPGameClockModel *> * _Nonnull)crcClockArr
                               callBack:(void(^_Nullable)(BOOL success))result;
```

```objective-c
/// 设置、添加、修改游戏控制时段（支持批量）
/// - Parameters:
///   - setArr: 本次设置的时段条目（可单条可批量）
///   - mainSwitch: 宿主侧已知的总开关状态（0 关，1 开），从未同步过传 nil
///   - crcClockArr: 操作生效后的全量时段列表（需含 setArr 内容），用于与设备端数据一致性校验
///   - result: 回调返回是否设置成功
- (void)veepooSDK_ZT79SetGameClocks:(NSArray<VPGameClockModel *> * _Nonnull)setArr
                     mainSwitch:(NSNumber * _Nullable)mainSwitch
                    crcClockArr:(NSArray<VPGameClockModel *> * _Nonnull)crcClockArr
                       callBack:(void(^_Nullable)(BOOL success))result;
```

```objective-c
/// 删除游戏控制时段（支持批量按 id 删除）
/// - Parameters:
///   - idArr: 待删除的 clockID 数组（1~10）
///   - mainSwitch: 宿主侧已知的总开关状态（0 关，1 开），从未同步过传 nil
///   - crcClockArr: 删除后剩余的时段列表，用于与设备端数据一致性校验
///   - result: 回调返回是否删除成功
- (void)veepooSDK_ZT79DeleteGameClocksWithIDs:(NSArray<NSNumber *> * _Nonnull)idArr
                               mainSwitch:(NSNumber * _Nullable)mainSwitch
                              crcClockArr:(NSArray<VPGameClockModel *> * _Nonnull)crcClockArr
                                 callBack:(void(^_Nullable)(BOOL success))result;
```

```objective-c
/// 游戏控制单条时段数据
@interface VPGameClockModel : NSObject<NSCopying>

/// 时段 id：1~10（从 1 开始，最多 10 个）
@property (nonatomic, assign) uint8_t clockID;

/// 时段类型（见 VPGameClockType 枚举：1 星期重复，2 单次不重复，3 临时）
@property (nonatomic, assign) VPGameClockType clockType;

/// 年月日，仅在单次/临时数据有效。年使用单字节表示，实际年份 - 2000，星期重复时全 0
@property (nonatomic, assign) uint8_t clockYear;
@property (nonatomic, assign) uint8_t clockMonth;
@property (nonatomic, assign) uint8_t clockDay;

/// 重复星期（见 VPGameClockWeekday：bit0~bit6 对应周一~周日，VPGameClockWeekdayEveryDay 为每天）；单次/临时时为 VPGameClockWeekdayNone
@property (nonatomic, assign) VPGameClockWeekday clockRepeat;

/// 开始时、分、秒
@property (nonatomic, assign) uint8_t clockHour;
@property (nonatomic, assign) uint8_t clockMinute;
@property (nonatomic, assign) uint8_t clockSecond;

/// 持续时长，单位分钟（不小于 5）
@property (nonatomic, assign) uint16_t clockDuration;

/// 开关状态，0 关，1 开
@property (nonatomic, assign) uint8_t clockState;

/// 单次时段的剩余时间（秒），过期后返回 0
- (NSInteger)getGameModelRemainTimeValue;

@end
```

### 参数解释

veepooSDK_ZT79ReadGameClock 参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| mainSwitch | NSNumber（可空） | 宿主侧已知的总开关：0 关，1 开；从未同步过传 nil |
| clockArr | `NSArray<VPGameClockModel *>` | 宿主侧当前持有的时段列表，用于一致性校验；首次传空数组 |
| readState（回调） | VPGameClockReadState | 读取应答状态，见下方枚举表 |
| mainSwitch（回调） | NSInteger | 设备侧总开关：0 关，1 开 |
| clockArr（回调） | `NSArray<VPGameClockModel *>` | FullData 时为设备侧数据；Synced 时原样返回入参；Empty 时为空数组 |

veepooSDK_ZT79SetGameClockMainSwitch 参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| state | BOOL | 目标总开关状态：YES 开 / NO 关 |
| temporary | VPGameClockModel（可空） | 临时游戏时段，可为 nil；传入时 crcClockArr 需包含它 |
| crcClockArr | `NSArray<VPGameClockModel *>` | 操作生效后的全量时段列表，用于一致性校验 |
| success（回调） | BOOL | 是否设置成功 |

veepooSDK_ZT79SetGameClocks 参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| setArr | `NSArray<VPGameClockModel *>` | 本次设置的时段条目，可单条可批量 |
| mainSwitch | NSNumber（可空） | 宿主侧已知的总开关：0 关，1 开；从未同步过传 nil |
| crcClockArr | `NSArray<VPGameClockModel *>` | 操作生效后的全量时段列表（需含 setArr 内容），用于一致性校验 |
| success（回调） | BOOL | 是否设置成功 |

veepooSDK_ZT79DeleteGameClocksWithIDs 参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| idArr | `NSArray<NSNumber *>` | 待删除的 clockID 数组（1~10） |
| mainSwitch | NSNumber（可空） | 宿主侧已知的总开关：0 关，1 开；从未同步过传 nil |
| crcClockArr | `NSArray<VPGameClockModel *>` | 删除后剩余的时段列表，用于一致性校验 |
| success（回调） | BOOL | 是否删除成功 |

VPGameClockModel 字段说明

| 字段 | 类型 | 备注 |
| --- | --- | --- |
| clockID | uint8_t | 时段 id：1~10（从 1 开始，最多 10 个） |
| clockType | VPGameClockType | 时段类型，见 VPGameClockType 枚举表 |
| clockYear / clockMonth / clockDay | uint8_t | 年月日，仅单次/临时有效；年 = 实际年份 - 2000，星期重复时全 0 |
| clockRepeat | VPGameClockWeekday | 重复星期，见 VPGameClockWeekday 枚举表；单次/临时为 VPGameClockWeekdayNone |
| clockHour / clockMinute / clockSecond | uint8_t | 开始时、分、秒 |
| clockDuration | uint16_t | 持续时长，单位分钟，不小于 5 |
| clockState | uint8_t | 0 关，1 开 |

VPGameClockType（时段类型）

| 枚举值 | 参数类型 | 备注 |
| --- | --- | --- |
| VPGameClockTypeWeeklyRepeat | VPGameClockType | 星期重复（1） |
| VPGameClockTypeSingle | VPGameClockType | 单次不重复（2） |
| VPGameClockTypeTemporary | VPGameClockType | 临时（3） |

VPGameClockWeekday（重复星期）

| 枚举值 | 参数类型 | 备注 |
| --- | --- | --- |
| VPGameClockWeekdayNone | VPGameClockWeekday | 无，单次/临时时使用（0） |
| VPGameClockWeekdayMonday | VPGameClockWeekday | 周一（bit0） |
| VPGameClockWeekdayTuesday | VPGameClockWeekday | 周二（bit1） |
| VPGameClockWeekdayWednesday | VPGameClockWeekday | 周三（bit2） |
| VPGameClockWeekdayThursday | VPGameClockWeekday | 周四（bit3） |
| VPGameClockWeekdayFriday | VPGameClockWeekday | 周五（bit4） |
| VPGameClockWeekdaySaturday | VPGameClockWeekday | 周六（bit5） |
| VPGameClockWeekdaySunday | VPGameClockWeekday | 周日（bit6） |
| VPGameClockWeekdayEveryDay | VPGameClockWeekday | 每天（0x7F） |

VPGameClockReadState（读取应答状态）

| 枚举值 | 参数类型 | 备注 |
| --- | --- | --- |
| VPGameClockReadStateFullData | VPGameClockReadState | 设备回传了全量数据，clockArr 为设备侧数据（0） |
| VPGameClockReadStateSynced | VPGameClockReadState | 设备数据与宿主传入数据一致，未重传，宿主沿用自己持有的数据（1） |
| VPGameClockReadStateEmpty | VPGameClockReadState | 设备无时段数据，仅回传总开关（2） |

### 示例代码

```swift
// 判断是否支持游戏控制（gameType 非 0 支持）
let isSupport = VPBleCentralManage.sharedBleManager().peripheralModel.gameType != 0

let peripheralManage = VPBleCentralManage.sharedBleManager().peripheralManage

// 宿主侧状态（SDK 不做持久化，由宿主维护）：总开关 nil 表示从未同步过
var mainSwitchState: Int?
var clockList: [VPGameClockModel] = []
```

```swift
/// 读取游戏控制信息（传入宿主当前持有的状态用于一致性校验）
peripheralManage?.veepooSDK_ZT79ReadGameClock(mainSwitchState.map { NSNumber(value: $0) }, clockArr: clockList) { [weak self] readState, mainSwitch, clockArr in
    guard let weakSelf = self else { return }
    switch readState {
    case .fullData:
        // 设备回传全量数据
        weakSelf.mainSwitchState = mainSwitch
        weakSelf.clockList = clockArr
    case .synced:
        // 设备数据与宿主一致，沿用宿主持有的数据
        break
    case .empty:
        // 设备无时段数据，仅回传总开关
        weakSelf.mainSwitchState = mainSwitch
        weakSelf.clockList = []
    @unknown default:
        break
    }
}
```

```swift
/// 设置总开关（先更新宿主侧状态再下发，失败回滚）
let newState = true
let oldState = mainSwitchState
mainSwitchState = newState ? 1 : 0
peripheralManage?.veepooSDK_ZT79SetGameClockMainSwitch(newState, temporary: nil, crcClockArr: clockList) { [weak self] success in
    guard let weakSelf = self else { return }
    if !success {
        // 失败回滚
        weakSelf.mainSwitchState = oldState
    }
}
```

```swift
/// 添加一条时段（周重复，每天 12:00:00 起，30 分钟，开启；先改本地再下发，失败回滚）
let model = VPGameClockModel()
model.clockID = 1            // 取现有 id 之外的最小空缺 id（1~10）
model.clockType = .weeklyRepeat
model.clockRepeat = .everyDay
model.clockHour = 12
model.clockMinute = 0
model.clockSecond = 0
model.clockDuration = 30
model.clockState = 1

clockList.append(model)
peripheralManage?.veepooSDK_ZT79SetGameClocks([model], mainSwitch: mainSwitchState.map { NSNumber(value: $0) }, crcClockArr: clockList) { [weak self] success in
    guard let weakSelf = self else { return }
    if !success {
        // 失败回滚
        weakSelf.clockList.removeAll { $0.clockID == model.clockID }
    }
}
```

```swift
/// 删除全部时段（先改本地再下发，失败恢复）
let ids = clockList.map { NSNumber(value: $0.clockID) }
let previousList = clockList
clockList = []
peripheralManage?.veepooSDK_ZT79DeleteGameClocks(withIDs: ids, mainSwitch: mainSwitchState.map { NSNumber(value: $0) }, crcClockArr: clockList) { [weak self] success in
    guard let weakSelf = self else { return }
    if !success {
        // 失败恢复
        weakSelf.clockList = previousList
    }
}
```

# 自定义协议数据

### 前提

客户定制功能专用：用于宿主 App 与嵌入式约定的私有协议数据透传，常规应用无需使用。
数据格式（每个包）：0x04(固定包头) + 协议编号(1字节) + 自定义内容，协议编号与内容格式由客户与嵌入式约定。
设备上报的自定义协议数据按来源通道回调：标准数据通道走 veepooCustomDataReceiveBlock，ADC 通道走 veepooCustomDataADCReceiveBlock，数据均原样返回（含包头 0x04 + 协议编号）。

注意：SDK 只校验包头与长度，不做内容解析；发送接口入参为分包列表，逐包校验（每包长度 ≥ 2、以 0x04 开头、单包 ≤ 设备MTU，保底20字节，含包头），任一包校验失败则整批拦截不发送；多包由 SDK 内部按 0.02s 间隔逐包下发，分包（协议的总包数/包号字段）仍需 App 按约定协议自行组包；设备未连接或处于 DFU/资源传输模式时数据不会发送；SDK 无超时重试机制，建议 App 自行添加超时兜底（如 10 秒未收到应答按失败处理）。

### 类名

VPPeripheralBaseManage

### 接口

```objective-c
/// 接收设备在标准数据通道上报的自定义协议数据，原样返回（含包头 0x04 + 协议编号），App根据协议编号和与嵌入式约定的协议格式解析
@property (nonatomic, copy) void(^ _Nullable veepooCustomDataReceiveBlock)(NSData * _Nullable customData);
```

```objective-c
/// 接收设备在ADC通道上报的自定义协议数据，原样返回（含包头 0x04 + 协议编号），需先经 veepooSDKSetCustomDataADCNotify: 开启通道通知
@property (nonatomic, copy) void(^ _Nullable veepooCustomDataADCReceiveBlock)(NSData * _Nullable customData);
```

```objective-c
/// 发送自定义协议数据（分包列表），仅用于客户定制功能
/// 多包由SDK内部按 0.02s 间隔逐包下发，任一包校验失败则整批拦截不发送
/// - Parameter dataArr: 要发送的完整分包列表（每包含包头），逐包校验，全部校验通过并逐包写入后回调 Success
/// - Parameter result: 发送结果回调
- (void)veepooSDKSendCustomData:(NSArray<NSData *> *_Nullable)dataArr result:(void(^_Nullable)(VPCustomDataSendResult result))result;
```

```objective-c
/// 开启/关闭自定义协议的ADC数据通道通知
/// 自定义功能需要ADC数据（如原始波形）时使用：开启后固件可在ADC通道上以相同格式（0x04 + 协议编号 + 自定义内容）上报，SDK路由到 veepooCustomDataADCReceiveBlock（与标准数据通道的 veepooCustomDataReceiveBlock 相互独立）
/// 用法同 veepooSDKTestGSensorADCStart:testResult:：发送开始指令前开启，结束后关闭
/// - Parameter enable: YES开启 NO关闭
- (void)veepooSDKSetCustomDataADCNotify:(BOOL)enable;
```

### 参数解释

veepooSDKSendCustomData 参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| dataArr | NSArray<NSData *> | 要发送的完整分包列表（每包含包头）；逐包校验：长度 ≥ 2、以 0x04 开头、单包 ≤ 设备MTU（保底20字节，含包头），任一包校验失败整批不发送 |
| result（回调） | VPCustomDataSendResult | 发送结果，枚举见下方 VPCustomDataSendResult 说明 |

veepooCustomDataReceiveBlock 回调参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| customData（回调） | NSData | 设备在标准数据通道上报的自定义协议数据，原样返回（含包头 0x04 + 协议编号） |

veepooCustomDataADCReceiveBlock 回调参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| customData（回调） | NSData | 设备在ADC通道上报的自定义协议数据，原样返回（含包头 0x04 + 协议编号），需先经 veepooSDKSetCustomDataADCNotify: 开启通道通知 |

veepooSDKSetCustomDataADCNotify 参数

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| enable | BOOL | YES开启 NO关闭 |

VPCustomDataSendResult（发送结果）

| 枚举值 | 参数类型 | 备注 |
| --- | --- | --- |
| VPCustomDataSendResultSuccess | VPCustomDataSendResult | 已发送（整批分包全部写入）（0） |
| VPCustomDataSendResultInvalidData | VPCustomDataSendResult | 数据无效：列表为空，或存在包不以 0x04 + 协议编号 开头/长度不足，整批未发送（1） |
| VPCustomDataSendResultTooLong | VPCustomDataSendResult | 数据超长：存在包超过单包最大长度（含包头，按设备MTU），整批未发送（2） |
| VPCustomDataSendResultNotConnected | VPCustomDataSendResult | 设备未连接，未发送（3） |
| VPCustomDataSendResultInDFUMode | VPCustomDataSendResult | 设备处于DFU/资源传输模式，未发送（4） |

### 示例代码

```swift
let peripheralManage = VPBleCentralManage.sharedBleManager().peripheralManage

// 1. 设置标准数据通道的接收回调（数据原样返回，含包头 0x04 + 协议编号）
peripheralManage?.veepooCustomDataReceiveBlock = { customData in
    guard let data = customData, data.count >= 2 else { return }
    let protocolNumber = [UInt8](data)[1]
    // 按协议编号过滤，再按 App 与嵌入式约定的协议格式解析内容
}

// 2. 组包（0x04 固定包头 + 协议编号 + 自定义内容，以协议编号 0x01 为例）
let protocolNumber: UInt8 = 0x01
var packet1 = Data([0x04, protocolNumber])
packet1.append(contentsOf: [0x01, 0x02]) // 自定义内容
var packet2 = Data([0x04, protocolNumber])
packet2.append(contentsOf: [0x03, 0x04]) // 自定义内容

// 3. 发送（分包列表入参；协议自身的总包数/包号字段按约定协议组进每个包，SDK按 0.02s 间隔逐包下发）
peripheralManage?.veepooSDKSendCustomData([packet1, packet2]) { result in
    if result != .success {
        // 整批未发送，按错误码排查（见 VPCustomDataSendResult 说明）
    }
}

// 4. 需要ADC通道数据（如原始波形）时：发送开始指令前开启通知，结束后关闭（数据走 veepooCustomDataADCReceiveBlock）
peripheralManage?.veepooSDKSetCustomDataADCNotify(true)
// peripheralManage?.veepooSDKSetCustomDataADCNotify(false)

// 5. SDK 无超时重试机制，建议自行添加超时兜底（如 10 秒未收到应答按失败处理）
```
# 恢复出厂、复位与关机

### 类名

VPPeripheralBaseManage

### 接口

```objective-c
//恢复出厂 清除数据，清除数据后手环会自动关机，不能监听是否清除成功，关机后会与App断开连接
- (void)veepooSDKClearDeviceData;
```

```objective-c
//复位，设备会重新冷启动一遍，数据不会丢失。会与App断开连接
- (void)veepooSDKResetDeviceData;
```

```objective-c
// 关机
- (void)veepooSDKPowerOffDevice;
```

# V3 数据读取（VPPeripheralV3Manage）

### 前提

需要 V3 协议设备支持。SDK 连接设备后默认使用 `VPPeripheralManage`，不会自动切换到 V3 管理器；使用 V3 数据读取接口前，必须先按下节说明切换管理器并迁移设备上下文。

### 类名

`VPPeripheralV3Manage`（`VPPeripheralBaseManage` 子类，通过 `shareVPPeripheralManager` 获取单例），可参考 Demo 中 `VPV3DataReadController` 的实现

### 管理器切换与还原

进入 V3 数据读取页时切换到 V3 管理器（`previousManage` 为页面持有的原管理器引用）：

```swift
guard let central = VPBleCentralManage.sharedBleManager() else { return }
let v3 = VPPeripheralV3Manage.shareVPPeripheralManager()
if central.peripheralManage !== v3 {
    previousManage = central.peripheralManage
    central.peripheralManage = v3
}
// V3 共享实例不带连接状态，必须迁移 peripheralModel 并把 CBPeripheral.delegate 指向 V3 管理器，
// 否则 readTempData 会立即回调失败、其余读取链写入空外设而永无回调
v3.peripheralModel = central.peripheralModel
central.peripheralModel?.peripheral.delegate = v3
```

退出 V3 数据读取页时还原默认管理器并归还设备：

```swift
guard let central = VPBleCentralManage.sharedBleManager() else { return }
guard let restore = previousManage ?? VPPeripheralManage.shareVPPeripheralManager() else { return }
central.peripheralManage = restore
restore.peripheralModel = central.peripheralModel
central.peripheralModel?.peripheral.delegate = restore
```

## 读取流程与通用状态说明

N 值根据设备的存储空间决定（`peripheralModel.saveDays`），一般为 3。

日常数据全量读取流程：

`[N天睡眠]` -> `[N天日常数据]` -> `[单独的N天体温数据]` -> `[运动数据]` -> `[设备离线ECG]` -> `[设备离线身体成分]`

日常数据增量读取流程：

`[当天睡眠]` -> `[当天日常数据]` -> `[当天体温数据]` -> `[运动CRC]` -> `[运动数据]`

建议宿主在本地数据库中记录当前用户的数据同步情况，按设备支持存储的天数 N 逐天检查是否已同步；非当天的数据以 position 是否读满 288 判断是否完整。

睡眠、日常、体温等读取回调共用的状态枚举：

VPDeviceDataSyncState

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| VPDeviceDataSyncStateIdle | VPDeviceDataSyncState | 空闲 |
| VPDeviceDataSyncStateReading | VPDeviceDataSyncState | 读取中 |
| VPDeviceDataSyncStateSuccess | VPDeviceDataSyncState | 成功 |
| VPDeviceDataSyncStateFailure | VPDeviceDataSyncState | 失败 |
| VPDeviceDataSyncStateTimeout | VPDeviceDataSyncState | 超时 |

## 读取实时运动数据

### 类名

`VPPeripheralV3Manage`

### 接口

```objective-c
/// 读取实时运动数据
/// - Parameters:
///   - day: 日期 0 表示今天、1表示昨天
///   - result: 结果回调
- (void)readSportData:(uint8_t)day result:(VPSportBlock)result;
```

### 参数解释

VPSportBlock：`(uint8_t day, VPDailySportModel * _Nullable)`，day 为请求的日期，模型为当天运动汇总数据

VPDailySportModel

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| step | uint32_t | 步数 |
| dis | double | 距离，单位km |
| cal | double | 卡路里，单位kcal |

### 示例代码

```swift
/// 读取今天的实时运动数据
VPPeripheralV3Manage.shareVPPeripheralManager().readSportData(0) { day, sport in
    if let sport = sport {
        print("day:\(day) 步数:\(sport.step) 距离:\(sport.dis)km 卡路里:\(sport.cal)kcal")
    }
}
```

## 读取睡眠数据

### 类名

`VPPeripheralV3Manage`

### 接口

```objective-c
/// 读取睡眠数据
/// - Parameters:
///   - day: 日期 0 表示今天、1表示昨天
///   - result: 结果回调
- (void)readSleepData:(uint8_t)day result:(VPSleepsResultBlock)result;
```

### 参数解释

VPSleepsResultBlock：`(VPDeviceDataSyncState, NSArray<VPAccurateSleepModel *> * _Nullable)`，状态见上方通用状态说明；`VPAccurateSleepModel` 字段参见「获取某一天的精准睡眠数据」章节

### 示例代码

```swift
/// 读取今天的睡眠数据
VPPeripheralV3Manage.shareVPPeripheralManager().readSleepData(0) { state, sleeps in
    if state == .success, let sleeps = sleeps {
        print("睡眠数据 \(sleeps.count) 条")
    }
}
```

## 读取日常数据

### 类名

`VPPeripheralV3Manage`

### 接口

```objective-c
/// 读取日常数据 - 5分钟一块
/// - Parameters:
///   - day: 日期 0 表示今天、1表示昨天
///   - position: 读取的位置，从1开始，一天最大288
///   - progress: 每天的单独进度 0%~100%，总进度可以根据最大的可读取天数按比例划分
///   - result: 结果回调
- (void)readDailyData:(uint8_t)day
             position:(uint16_t)position
             progress:(VPProgressBlock)progress
               result:(VPDailysResultBlock)result;
```

### 参数解释

VPProgressBlock：`(uint8_t day, double progress)`，day 为正在读取的日期，progress 为该天的单独进度（0%~100%）

VPDailysResultBlock：`(VPDeviceDataSyncState, VPDailyDataModel * _Nullable)`，状态见上方通用状态说明

VPDailyDataModel

```
@interface VPDailyDataModel : NSObject

/// 设备mac地址
@property (nonatomic, copy) NSString *mac;
/// 数据日期 yyyy-MM-dd
@property (nonatomic, copy) NSString *date;
/// 本次读取结束时的位置，5分钟一块，一天最大288（读到288表示当天数据已完整，可作为下次增量读取的起点）
@property (nonatomic, assign) uint16_t position;
/// 当天运动汇总数据
@property (nonatomic, strong) VPDailySportModel *sport;
/// 5分钟粒度数据数组
@property (nonatomic, strong) NSArray<VPDailyFiveModel *> *fiveArray;

@end
```

VPDailyFiveModel（五分钟粒度数据，各数组为该5分钟内的采样数据）

```
@interface VPDailyFiveModel : NSObject

/// 数据时间点，当天0点起的分钟数（5分钟对齐），0xFFFF为无效
@property (nonatomic, assign) uint16_t time;
/// 步数
@property (nonatomic, assign) uint16_t step;
/// 运动量
@property (nonatomic, assign) uint16_t sport;
/// 距离，单位km
@property (nonatomic, assign) double dis;
/// 卡路里，单位kcal
@property (nonatomic, assign) double cal;
/// 姿态状态
@property (nonatomic, assign) uint8_t posture;
/// 佩戴状态
@property (nonatomic, assign) uint8_t wear;
/// 睡眠参数数组
@property (nonatomic, strong) NSArray<NSNumber *> *sleepStates;
/// PPG光信号数据
@property (nonatomic, strong) NSArray<NSNumber *> *ppgs;
/// ECG心电信号数据
@property (nonatomic, strong) NSArray<NSNumber *> *ecgs;
/// 呼吸率数据（需血氧完整权限，无权限时为nil）
@property (nonatomic, strong) NSArray<NSNumber *> *resRates;
/// HRV测试类型
@property (nonatomic, assign) uint8_t hrvTestType;
/// HRV数据（RR间期数组）
@property (nonatomic, strong) NSArray<NSNumber *> *hrvs;
/// 舒张压（低压）
@property (nonatomic, assign) uint8_t l_bp;
/// 收缩压（高压）
@property (nonatomic, assign) uint8_t h_bp;
/// 血氧数据
@property (nonatomic, strong) NSArray<NSNumber *> *oxygens;
/// 呼吸暂停次数（需血氧完整权限，无权限时为nil）
@property (nonatomic, strong) NSArray<NSNumber *> *apneaTimes;
/// 呼吸暂停结果（需血氧完整权限，无权限时为nil）
@property (nonatomic, strong) NSArray<NSNumber *> *apneaResults;
/// 缺氧时间（需血氧完整权限，无权限时为nil）
@property (nonatomic, strong) NSArray<NSNumber *> *anoxicTimes;
/// 心脏负荷（需血氧完整权限，无权限时为nil）
@property (nonatomic, strong) NSArray<NSNumber *> *cardiacLoads;
/// 血氧矫正值（需血氧完整权限，无权限时为nil）
@property (nonatomic, strong) NSArray<NSNumber *> *oxygenCorrections;
/// 睡眠活动量（需血氧完整权限，无权限时为nil）
@property (nonatomic, strong) NSArray<NSNumber *> *sleepActivitys;
/// 睡眠附加状态
@property (nonatomic, strong) NSArray<NSNumber *> *sleepAddStates;
/// 睡眠复位状态码
@property (nonatomic, strong) NSArray<NSNumber *> *resets;
/// 梅脱
@property (nonatomic, assign) uint8_t met;
/// 压力
@property (nonatomic, assign) uint8_t stress;
/// 血糖值，精确到小数点后两位
@property (nonatomic, assign) double bloodGlucose;
/// 血糖风险等级，0没有 1低 2中 3高
@property (nonatomic, assign) uint8_t bloodGlucoseLevel;
/// 总胆固醇
@property (nonatomic, assign) double totalCholesterol;
/// 甘油三酯
@property (nonatomic, assign) double triglyceride;
/// 高密度脂蛋白
@property (nonatomic, assign) double highDensityLipoprotein;
/// 低密度脂蛋白
@property (nonatomic, assign) double lowDensityLipoprotein;
/// 尿酸值
@property (nonatomic, assign) double uricAcid;
/// 原始温度（体表温度），单位℃
@property (nonatomic, assign) double origTemp;
/// 体温，单位℃
@property (nonatomic, assign) double bodyTemp;

@end
```

> **权限说明**：`VPDailyFiveModel` 中除 `oxygens`（血氧值）正常返回外，血氧相关扩展字段（`apneaTimes`、`apneaResults`、`anoxicTimes`、`cardiacLoads`、`oxygenCorrections`、`resRates`、`sleepActivitys`）受血氧完整权限控制，未授权时返回 `nil`。

### 示例代码

```swift
/// 读取今天的日常数据，position 从1开始，一天最大288
VPPeripheralV3Manage.shareVPPeripheralManager().readDailyData(0, position: 1, progress: { day, progress in
    // 该天的单独进度 0%~100%（总进度可按最大可读取天数自行划分）
}) { state, daily in
    if state == .success, let daily = daily {
        print("日常数据 date:\(daily.date ?? "") position:\(daily.position) 块数:\(daily.fiveArray?.count ?? 0)")
        // 记录 daily.position，下次增量读取从该位置继续
    }
}
```

## 读取体温数据

### 前提

设备体温类型 `peripheralModel.temperatureType` 为 2 或 4 时，体温数据需要通过本接口单独读取（体温功能的整体说明参见「体温功能」章节）。不支持该接口的设备会回调读取失败。

### 类名

`VPPeripheralV3Manage`

### 接口

```objective-c
/// 单独读取体温数据接口，不支持该接口的设备，会抛出读取失败
/// - Parameters:
///   - day: 日期 0 表示今天、1表示昨天
///   - position: 读取的位置，从1开始，一天最大288
///   - result: 结果回调
- (void)readTempData:(uint8_t)day position:(uint16_t)position result:(VPTempsResultBlock)result;
```

### 参数解释

VPTempsResultBlock：`(VPDeviceDataSyncState, VPDailyTempModel * _Nullable)`，状态见上方通用状态说明

VPDailyTempModel

```
@interface VPTempFiveModel : NSObject

/// 数据时间点，当天0点起的分钟数（5分钟对齐）
@property (nonatomic, assign) uint16_t time;
/// 原始温度（体表温度），单位℃
@property (nonatomic, assign) double origTemp;
/// 体温，单位℃
@property (nonatomic, assign) double bodyTemp;

@end

@interface VPDailyTempModel : NSObject

/// 数据日期 yyyy-MM-dd
@property (nonatomic, copy) NSString *date;
/// 5分钟粒度体温数据数组
@property (nonatomic, strong) NSArray<VPTempFiveModel *> *tempArray;

@end
```

### 示例代码

```swift
/// temperatureType 为 2 或 4 的设备需单独读取体温
if [2, 4].contains(VPBleCentralManage.sharedBleManager().peripheralModel?.temperatureType ?? 0) {
    VPPeripheralV3Manage.shareVPPeripheralManager().readTempData(0, position: 1) { state, temp in
        if state == .success, let temp = temp {
            print("体温数据 \(temp.tempArray?.count ?? 0) 块")
        }
    }
}
```

## 读取设备存储的ECG数据

### 前提

设备端支持ECG测量并已存储数据。采用 CRC 去重模式：先读取 CRC 列表，应用层过滤已读取的 CRC 后，再按 CRC 列表读取详情数据。

### 类名

`VPPeripheralV3Manage`

### 接口

```objective-c
/// 读取设备端存储的ECG数据CRC列表
/// - Parameter result: CRC数组回调，NSNumber 的类型是 uint16
- (void)readDeviceStoreECGCRCArr:(VPCRCArrayResultBlock)result;
```

```objective-c
/// 读取给定CRC列表的手环端存储的ECG详情数据
/// - Parameters:
///   - crcArr: CRC列表，由读取接口获取，并在应用层过滤已经读取的CRC
///   - result: 读取结果回调
- (void)readDeviceStoreECGWithCRCArr:(NSArray<NSNumber *> *)crcArr result:(VPDeviceStoreECGArrayResultBlock)result;
```

### 参数解释

VPCRCArrayResultBlock：`(bool success, NSArray<NSNumber *> * _Nullable)`，数组元素为 uint16 的 CRC 值

VPDeviceStoreECGArrayResultBlock：`(NSArray<VPDeviceECGModel *> * _Nullable)`

VPDeviceECGModel

```
@interface VPDeviceECGModel : NSObject

/// 测试数据的日期 yyyy-MM-dd
@property (nonatomic, strong) NSString *date;
/// 具体测量时间
@property (nonatomic, strong) NSString *testTime;
/// 设备的mac
@property (nonatomic, strong) NSString *mac;
/// 数据的crc 用作设备存储的数据是否相同
@property (nonatomic, assign) uint16_t crc;
/// 设备号
@property (nonatomic, assign) uint16_t deviceNumber;
/// 设备名
@property (nonatomic, strong) NSString *name;
/// 版本号，00.00.00.00
@property (nonatomic, strong) NSString *version;
/// 数据来源 2 ECG手环手动测量, 3 ECG手环自动测量 4 App端手动测试
@property (nonatomic, assign) uint8_t src;
/// ecg设备的类型 A7标志位 2为G系列 1为E系列
@property (nonatomic, assign) uint8_t type;
/// 持续的秒数
@property (nonatomic, assign) uint8_t duration;
/// 诊断结果1（付费客户可用，无权限时为0）
@property (nonatomic, assign) uint8_t result1;
/// 诊断结果2
@property (nonatomic, assign) uint8_t result2;
/// 诊断结果3
@property (nonatomic, assign) uint8_t result3;
/// 诊断结果4
@property (nonatomic, assign) uint8_t result4;
/// 诊断结果5
@property (nonatomic, assign) uint8_t result5;
/// 诊断结果6
@property (nonatomic, assign) uint8_t result6;
/// 诊断结果7
@property (nonatomic, assign) uint8_t result7;
/// 诊断结果8
@property (nonatomic, assign) uint8_t result8;
/// 平均心率
@property (nonatomic, assign) uint8_t aveHeart;
/// 平均HRV
@property (nonatomic, assign) uint8_t aveHrv;
/// 平均呼吸率
@property (nonatomic, assign) uint8_t aveResRate;
/// 平均QT
@property (nonatomic, assign) uint16_t aveQT;
/// 频率值
@property (nonatomic, assign) uint16_t frequency;
/// 设备上传给App的真实数据频率
@property (nonatomic, assign) uint16_t uploadFrequency;
/// 导联信号,一个值
@property (nonatomic, assign) uint8_t lead;
/// rr间期数组 只有APP测量有
@property (nonatomic, strong) NSArray<NSNumber *> *rrs;
/// 每秒钟的心率数组
@property (nonatomic, strong) NSArray<NSNumber *> *hearts;
/// 每秒钟的hrv数组
@property (nonatomic, strong) NSArray<NSNumber *> *hrvs;
/// 每秒qt值
@property (nonatomic, strong) NSArray<NSNumber *> *qts;
/// 每秒钟的呼吸率数组
@property (nonatomic, strong) NSArray<NSNumber *> *resRates;
/// 每秒钟的血氧数组
@property (nonatomic, strong) NSArray<NSNumber *> *bloodOxys;
/// 过滤信号数据的秒数，前面N秒都是直线
@property (nonatomic, assign) uint8_t filterCount;
/// 波形电压数据数组，长度根据实际测量决定，计算公式: 频率*测量秒数*3
@property (nonatomic, strong) NSArray<NSNumber *> *signals;

// ===============以下是ECG多诊断的新增字段（付费客户可用，无权限时为0/nil；pwvs 与 aveBloodOxy 除外）================

/// PWV数组，APP手动测量每秒的PWV值
@property (nonatomic, strong) NSArray<NSNumber *> *pwvs;
/// 疾病风险 [1,99] 心律失常
@property (nonatomic, assign) uint8_t diseaseRisk;
/// 压力指数 [1,99]
@property (nonatomic, assign) uint8_t pressureIndex;
/// 疲劳指数 [1,99]
@property (nonatomic, assign) uint8_t fatigueIndex;
/// 心肌炎风险 [1,99]
@property (nonatomic, assign) uint8_t myocarditisRisk;
/// 冠心病风险 [1,99]
@property (nonatomic, assign) uint8_t chdRisk;
/// 血管硬化风险 [1,99]
@property (nonatomic, assign) uint8_t angiosclerosisRisk;
/// 32种疾病风险等级
@property (nonatomic, strong) NSArray<NSNumber *> *riskParamArr;
/// QRS时长 ，单位ms
@property (nonatomic, assign) uint16_t qrsTime;
/// QRS振幅 ，单位mv 【float 软件乘100取整】
@property (nonatomic, assign) double qrsAmp;
/// pwv的实时均值，测量范围[6,20]m/s,动脉粥样硬化指标，异常范围 > 15m/s 【float 软件乘100取整】
@property (nonatomic, assign) double avePWV;
/// 平均st段振幅 ，单位mv，[-0.05,0.1]mv为正常范围 【float 软件乘100取整】
@property (nonatomic, assign) double stMeanAmp;
/// SDNN 窦性心搏间标准差,正常值为(141±39)ms
@property (nonatomic, assign) uint32_t diseaseSdnn;
/// RMSSD 相邻正常心动周期差值的均方根，正常值范围为（27±12）ms
@property (nonatomic, assign) uint32_t diseaseRmssd;
/// 血氧值 只有ecgType为0x0F时有效
@property (nonatomic, assign) uint32_t aveBloodOxy;

@end
```

> **权限说明**：`result1`～`result8` 及多诊断字段（`diseaseRisk`、`pressureIndex`、`fatigueIndex`、`myocarditisRisk`、`chdRisk`、`angiosclerosisRisk`、`riskParamArr`、`qrsTime`、`qrsAmp`、`avePWV`、`stMeanAmp`、`diseaseSdnn`、`diseaseRmssd`）需要 ECG 诊断权限（付费客户可用），未授权时数值为 `0`、`riskParamArr` 为 `nil`；`lead`、`aveHeart`、`aveHrv`、`aveResRate`、`aveQT`、`aveBloodOxy`、`pwvs` 及波形/每秒数组正常返回。该限制对设备离线读取和 ECG 实时测量均生效。

### 示例代码

```swift
let v3 = VPPeripheralV3Manage.shareVPPeripheralManager()

// 1. 读取设备端存储的ECG数据CRC列表
v3.readDeviceStoreECGCRCArr { success, crcArr in
    guard success, let crcArr = crcArr, !crcArr.isEmpty else { return }
    // 2. 应用层按已保存的CRC过滤增量后，读取详情数据
    v3.readDeviceStoreECG(withCRCArr: crcArr) { ecgArr in
        print("离线ECG \(ecgArr?.count ?? 0) 条")
    }
}
```

## 读取设备存储的身体成分数据

### 前提

设备端支持身体成分测量并已存储数据。采用 CRC 去重模式：先读取 CRC 列表，应用层过滤已读取的 CRC 后，再按 CRC 列表读取详情数据。

### 类名

`VPPeripheralV3Manage`

### 接口

```objective-c
/// 读取设备端存储的身体成分数据CRC列表
/// - Parameter result: CRC数组回调，NSNumber 的类型是 uint16
- (void)readDeviceStoreBodyComCRCArr:(VPCRCArrayResultBlock)result;
```

```objective-c
/// 读取给定CRC列表的手环端存储身体成分详情数据
/// - Parameters:
///   - crcArr: CRC列表，由读取接口获取，并在应用层过滤已经读取的CRC
///   - result: 读取结果回调
- (void)readDeviceStoreBodyComWithCRCArr:(NSArray<NSNumber *> *)crcArr result:(VPDeviceStoreBodyComArrayResultBlock)result;
```

### 参数解释

VPCRCArrayResultBlock：`(bool success, NSArray<NSNumber *> * _Nullable)`，数组元素为 uint16 的 CRC 值

VPDeviceStoreBodyComArrayResultBlock：`(NSArray<VPBodyComModel *> * _Nullable)`

VPBodyComModel

```
@interface VPBodyComModel : NSObject

/// 测量日期 yyyy-MM-dd
@property (nonatomic, strong) NSString *date;
/// 测量时间(结束时间) HH:mm:ss
@property (nonatomic, strong) NSString *testTime;
/// 设备mac
@property (nonatomic, strong) NSString *mac;
/// 0是APP测量，1是设备端测量存储
@property (nonatomic, assign) uint8_t src;
/// 设备存储crc去重，设备端测量使用
@property (nonatomic, assign) uint16_t crc;
/// 身体成分的A7标志位
@property (nonatomic, assign) uint8_t type;
/// 体重 kg
@property (nonatomic, assign) uint8_t weight;
/// 身高 cm
@property (nonatomic, assign) uint8_t height;
/// 性别，0女，1男
@property (nonatomic, assign) uint8_t gender;
/// BMI
@property (nonatomic, assign) double bmi;
/// 体脂率 百分比
@property (nonatomic, assign) double bodyFatPercentage;
/// 脂肪量 单位kg
@property (nonatomic, assign) double fatMass;
/// 去脂体重 单位kg
@property (nonatomic, assign) double leanBodyMass;
/// 肌肉率 百分比
@property (nonatomic, assign) double muscleRate;
/// 肌肉量 单位kg
@property (nonatomic, assign) double muscleMass;
/// 皮下脂肪 百分比
@property (nonatomic, assign) double subcutaneousFat;
/// 体内水分 百分比
@property (nonatomic, assign) double bodyMoisture;
/// 含水量 单位kg
@property (nonatomic, assign) double waterContent;
/// 骨骼肌率 百分比
@property (nonatomic, assign) double skeletalMuscleRate;
/// 骨量 单位kg
@property (nonatomic, assign) double boneMass;
/// 蛋白质占比 百分比
@property (nonatomic, assign) double proportionOfProtein;
/// 蛋白质量 单位kg
@property (nonatomic, assign) double proteinAmount;
/// 基础代谢率 kcal
@property (nonatomic, assign) double basalMetabolicRate;

@end
```

### 示例代码

```swift
let v3 = VPPeripheralV3Manage.shareVPPeripheralManager()

// 1. 读取设备端存储的身体成分数据CRC列表
v3.readDeviceStoreBodyComCRCArr { success, crcArr in
    guard success, let crcArr = crcArr, !crcArr.isEmpty else { return }
    // 2. 应用层按已保存的CRC过滤增量后，读取详情数据
    v3.readDeviceStoreBodyCom(withCRCArr: crcArr) { dataArr in
        print("离线身体成分 \(dataArr?.count ?? 0) 条")
    }
}
```

## 读取手动测量存储数据（V3）

### 前提

通过 `VPBleCentralManage.sharedBleManager().peripheralManage.supportManualTestType` 判断设备支持的手动测量类型。与「手动测量存储数据」章节的两参接口相比，V3 版本新增 `optionType` 参数用于指定可选附加数据。

### 类名

`VPPeripheralV3Manage`

### 接口

```objective-c
/// 读取设备手动测量存储的数据
/// - Parameters:
///   - timestamp: 时间戳，只返回时间戳之后的数据
///   - dataType: 需要返回的数据类型
///   - optionType: 需要返回可选数据的类型
///   - result: 结果回调
- (void)readManualTestDataWithTimestamp:(uint32_t)timestamp
                               dataType:(VPManualTestDataType)dataType
                             optionType:(VPManualTestDataType)optionType
                                 result:(VPManualTestResultBlock)result;
```

### 参数解释

`VPManualTestDataType` 与返回模型 `VPManualTestDataModel` 参见「手动测量存储数据」章节；`optionType` 传 `VPManualTestDataNone` 表示不读取可选数据。

### 示例代码

```swift
let v3 = VPPeripheralV3Manage.shareVPPeripheralManager()

// 只读取最近7天的手动测量数据；dataType 指定需要的数据类型，optionType 指定可选附加数据
let timestamp = UInt32(Date().timeIntervalSince1970) - 7 * 24 * 3600
v3.readManualTestData(withTimestamp: timestamp,
                      dataType: [.bloodPressure, .heartRate, .bloodOxygen],
                      optionType: []) { model in
    guard let model = model else { return }
    print("手动测量数据:\(model)")
}
```

## ECG实时测量

### 类名

`VPPeripheralV3Manage`

### 接口

```objective-c
/// ECG实时测量数据通道建立
/// - Parameter result: 通道回调函数
- (void)testECGWithResult:(VPDeviceECGTestResultBlock _Nullable)result;
```

```objective-c
/// ECG测量开启与关闭
/// - Parameter start: 开启或关闭
- (void)testECGWithStart:(BOOL)start;
```

```objective-c
/// ECG测量开启与关闭
/// - Parameter start: 开启或关闭
/// - Parameter filter: 是否算法滤波信号
- (void)testECGFilterWithStart:(BOOL)start andFilter:(BOOL)filter;
```

```objective-c
/// ECG测量开启与关闭 - 24h持续测量
/// - Parameter start: 开启或关闭
/// - Parameter filter: 是否算法滤波信号
- (void)testECG24hWithStart:(BOOL)start andFilter:(BOOL)filter;
```

```objective-c
/// 清除24hECG测量缓存数据 - 24h持续测量
/// - Parameter length: 清除的长度
- (void)resetReviceArrayLength:(double)length;
```

### 参数解释

VPDeviceECGTestResultBlock：`(VPTestECGState, NSUInteger, VPDeviceECGModel * _Nullable)`，依次为测量状态、测量进度、测量数据（测量完成后返回完整数据，模型及权限说明见「读取设备存储的ECG数据」）

VPTestECGState

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| VPTestECGStateStart（0） | VPTestECGState | 开始检测ECG，还没有测出结果 |
| VPTestECGStateTesting（1） | VPTestECGState | 正在检测ECG，已经测出心率值 |
| VPTestECGStateNotLead（2） | VPTestECGState | 导联脱落 |
| VPTestECGStateDeviceBusy（3） | VPTestECGState | 设备正忙不能测试了，测试已经结束 |
| VPTestECGStateOver（4） | VPTestECGState | 测试正常结束，人为结束 |
| VPTestECGStateFailure（5） | VPTestECGState | 测试失败 |
| VPTestECGStateComplete（6） | VPTestECGState | 测试已经完成 |
| VPTestECGStateNoFunction（7） | VPTestECGState | 设备没有此功能 |
| VPTestECGStateFrequency（8） | VPTestECGState | 返回了波形频率 |

### 示例代码

```swift
let v3 = VPPeripheralV3Manage.shareVPPeripheralManager()

// 1. 建立ECG实时测量数据通道（建议在设备连接成功后调用）
v3.testECG(withResult: { state, progress, model in
    // state: 测量状态（见 VPTestECGState），progress: 测量进度
    if state == .complete, let ecg = model {
        print("ECG测量完成 平均心率:\(ecg.aveHeart) 波形点数:\(ecg.signals?.count ?? 0)")
    }
})

// 2. 开启测量
v3.testECG(withStart: true)

// 3. 结束测量
v3.testECG(withStart: false)
```

## PTT实时测量

### 类名

`VPPeripheralV3Manage`

### 接口

```objective-c
/// PTT实时测量数据通道建立
/// - Parameters:
///   - result: 每秒结果回调函数
///   - signals: 每秒波形回调函数
- (void)testPTTWithResult:(VPDevicePTTTestResultBlock _Nullable)result
                  signals:(VPDevicePTTSignalsBlock)signals;
```

```objective-c
/// PTT测量开启与关闭
/// - Parameter start: 开启或关闭
- (void)testPTTWithStart:(BOOL)start;
```

```objective-c
/// App主动PTT测量开启与关闭
/// - Parameter start: 开启或关闭
- (void)appTestPTTWithStart:(BOOL)start;
```

### 参数解释

VPDevicePTTTestResultBlock：`(VPTestPTTState, VPDevicePTTModel * _Nullable)`，每秒回调一次

VPDevicePTTSignalsBlock：`(NSArray<NSNumber *> *)`，每秒波形数据

VPTestPTTState

| 参数 | 参数类型 | 备注 |
| --- | --- | --- |
| VPTestPTTStateStart（0） | VPTestPTTState | 开始检测PTT，还没有测出结果 |
| VPTestPTTStateFrequency（1） | VPTestPTTState | 返回了波形频率 |
| VPTestPTTStateTesting（2） | VPTestPTTState | 正在检测PTT，已经测出心率值 |
| VPTestPTTStateNotLead（3） | VPTestPTTState | 导联脱落 |
| VPTestPTTStateDeviceBusy（4） | VPTestPTTState | 设备正忙不能测试了，测试已经结束 |
| VPTestPTTStateOver（5） | VPTestPTTState | 测试正常结束，人为结束 |
| VPTestPTTStateComplete（6） | VPTestPTTState | 测试已经完成，有诊断 |
| VPTestPTTStateNoFunction（7） | VPTestPTTState | 设备没有此功能 |

VPDevicePTTModel

```
@interface VPDevicePTTModel : NSObject

/// 波形频率，出值之后保持不变
@property (nonatomic, assign) uint16_t uploadFrequency;
/// 每秒心率
@property (nonatomic, assign) uint8_t heart;
/// 每秒hrv
@property (nonatomic, assign) uint8_t hrv;
/// 每秒qt
@property (nonatomic, assign) uint16_t qt;
/// 诊断结果，测量出现有效数据，并且结束才有返回
@property (nonatomic, strong) NSData *resultData;

@end
```

### 示例代码

```swift
let v3 = VPPeripheralV3Manage.shareVPPeripheralManager()

// 1. 建立PTT实时测量数据通道（result 每秒回调一次，signals 为每秒波形数据）
v3.testPTT(withResult: { state, model in
    if state == .frequency, let ptt = model {
        print("波形频率:\(ptt.uploadFrequency)")
    } else if state == .testing, let ptt = model {
        print("心率:\(ptt.heart) HRV:\(ptt.hrv) QT:\(ptt.qt)")
    } else if state == .complete, let ptt = model {
        // 诊断结果在测量出现有效数据并且结束后返回
        print("诊断结果:\(ptt.resultData.count) 字节")
    }
}, signals: { waveArray in
    // 每秒波形数据
})

// 2. 开启PTT测量
v3.testPTT(withStart: true)

// 3. 结束PTT测量
v3.testPTT(withStart: false)
```

## 辅助接口

```objective-c
/// 取消所有特征监听
- (void)disableNotify;
```

```objective-c
/// 开启/关闭ADC特征的通知
- (void)enableADCCharacteristic:(BOOL)enable;
```

`disableNotify` 取消 V3 管理器上的所有特征监听，退出数据读取场景时可调用以释放通知；`enableADCCharacteristic` 开启/关闭 ADC 特征的通知，用于需要接收 ADC 通道数据（如原始波形）的场景。两者为底层辅助接口，一般场景无需主动调用。

## 与既有接口的关系

- `readDeviceSportCRCArr:` / `readDeviceSportWithCRC:result:`：V3 管理器重写了这两个接口（用法与「读取设备运动记录」章节一致，经 V3 通道实现），参见该章节，此处不再重复。
- 其余 `VPPeripheralBaseManage` 通用接口（电量读取、各类设置等）在 V3 管理器上同样可用：切换管理器后通过 `VPBleCentralManage.sharedBleManager().peripheralManage` 调用即可。
