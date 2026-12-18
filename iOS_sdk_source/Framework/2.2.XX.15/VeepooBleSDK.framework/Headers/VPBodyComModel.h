//
//  VPBodyComModel.h
//  VeepooBleSDK
//
//  Created by veepoo-cd on 2024/8/30.
//  Copyright © 2024 veepoo. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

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

NS_ASSUME_NONNULL_END
