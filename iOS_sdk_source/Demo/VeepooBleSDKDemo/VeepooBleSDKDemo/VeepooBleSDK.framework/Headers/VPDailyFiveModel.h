//
//  VPDailyFiveModel.h
//  VeepooBleSDK
//
//  Created by veepoo-cd on 2024/8/22.
//  Copyright © 2024 veepoo. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface VPDailyFiveModel : NSObject

@property (nonatomic, assign) uint16_t time;
@property (nonatomic, assign) uint16_t step;
@property (nonatomic, assign) uint16_t sport;
@property (nonatomic, assign) double dis;//km
@property (nonatomic, assign) double cal;//kcal
@property (nonatomic, assign) uint8_t posture;
@property (nonatomic, assign) uint8_t wear;
@property (nonatomic, strong) NSArray<NSNumber *> *sleepStates;
@property (nonatomic, strong) NSArray<NSNumber *> *ppgs;
@property (nonatomic, strong) NSArray<NSNumber *> *ecgs;
/// 呼吸率（需血氧完整权限，无权限时为nil）
@property (nonatomic, strong) NSArray<NSNumber *> *resRates;
@property (nonatomic, assign) uint8_t hrvTestType;
@property (nonatomic, strong) NSArray<NSNumber *> *hrvs;
@property (nonatomic, assign) uint8_t l_bp;
@property (nonatomic, assign) uint8_t h_bp;
@property (nonatomic, strong) NSArray<NSNumber *> *oxygens;
/// 以下血氧相关扩展字段需血氧完整权限，无权限时为nil
@property (nonatomic, strong) NSArray<NSNumber *> *apneaTimes;
@property (nonatomic, strong) NSArray<NSNumber *> *apneaResults;
@property (nonatomic, strong) NSArray<NSNumber *> *anoxicTimes;
@property (nonatomic, strong) NSArray<NSNumber *> *cardiacLoads;
@property (nonatomic, strong) NSArray<NSNumber *> *oxygenCorrections;
@property (nonatomic, strong) NSArray<NSNumber *> *sleepActivitys;
@property (nonatomic, strong) NSArray<NSNumber *> *sleepAddStates;
@property (nonatomic, strong) NSArray<NSNumber *> *resets;
@property (nonatomic, assign) uint8_t met;
@property (nonatomic, assign) uint8_t stress;

@property (nonatomic, assign) double bloodGlucose;
@property (nonatomic, assign) uint8_t bloodGlucoseLevel;

@property (nonatomic, assign) double totalCholesterol;
@property (nonatomic, assign) double triglyceride;
@property (nonatomic, assign) double highDensityLipoprotein;
@property (nonatomic, assign) double lowDensityLipoprotein;
@property (nonatomic, assign) double uricAcid;

@property (nonatomic, assign) double origTemp;
@property (nonatomic, assign) double bodyTemp;

- (instancetype)initWithHeader:(NSData *)infoData contentData:(NSData *)contentData;
- (BOOL)parseBlockData;

@end

NS_ASSUME_NONNULL_END
