//
//  VPDeviceECGModel.h
//  VeepooBleSDK
//
//  Created by veepoo-cd on 2024/9/2.
//  Copyright © 2024 veepoo. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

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

NS_ASSUME_NONNULL_END
