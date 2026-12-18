//
//  VPDailyTempModel.h
//  VeepooBleSDK
//
//  Created by veepoo-cd on 2024/8/27.
//  Copyright © 2024 veepoo. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface VPTempFiveModel : NSObject

@property (nonatomic, assign) uint16_t time;
@property (nonatomic, assign) double origTemp;
@property (nonatomic, assign) double bodyTemp;

@end

@interface VPDailyTempModel : NSObject

@property (nonatomic, copy) NSString *date;
@property (nonatomic, strong) NSArray<VPTempFiveModel *> *tempArray;

- (instancetype)initWithData:(NSData *)sourceData day:(uint8_t)day;

@end

NS_ASSUME_NONNULL_END

