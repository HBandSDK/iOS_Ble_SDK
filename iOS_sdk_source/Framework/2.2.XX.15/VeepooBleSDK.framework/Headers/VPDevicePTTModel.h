//
//  VPDevicePTTModel.h
//  VeepooBleSDK
//
//  Created by veepoo-cd on 2024/9/18.
//  Copyright © 2024 veepoo. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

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

NS_ASSUME_NONNULL_END
