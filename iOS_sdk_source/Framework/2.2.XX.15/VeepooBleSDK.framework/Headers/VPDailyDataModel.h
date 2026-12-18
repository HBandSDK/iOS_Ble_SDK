//
//  VPDailyDataModel.h
//  VeepooBleSDK
//
//  Created by veepoo-cd on 2024/8/21.
//  Copyright © 2024 veepoo. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class VPDailyFiveModel, VPDailySportModel;
@interface VPDailyDataModel : NSObject

@property (nonatomic, copy) NSString *mac;
@property (nonatomic, copy) NSString *date;
@property (nonatomic, assign) uint16_t position;
@property (nonatomic, strong) VPDailySportModel *sport;
@property (nonatomic, strong) NSArray<VPDailyFiveModel *> *fiveArray;

- (instancetype)initWithData:(NSData *)sourceData day:(uint8_t)day protocol:(uint8_t)protocol;

@end

NS_ASSUME_NONNULL_END
