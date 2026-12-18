//
//  VPDailySportModel.h
//  VeepooBleSDK
//
//  Created by veepoo-cd on 2024/8/23.
//  Copyright © 2024 veepoo. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface VPDailySportModel : NSObject

@property (nonatomic, assign) uint32_t step;
@property (nonatomic, assign) double dis;
@property (nonatomic, assign) double cal;

- (instancetype)initWithData:(NSData *)sourceData;

- (instancetype)initWithStep:(uint32_t)step dis:(double)dis cal:(double)cal;

@end

NS_ASSUME_NONNULL_END
