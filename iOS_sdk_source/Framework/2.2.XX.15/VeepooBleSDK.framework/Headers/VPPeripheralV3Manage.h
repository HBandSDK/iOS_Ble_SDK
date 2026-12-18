//
//  VPPeripheralV3Manage.h
//  VeepooBleSDK
//
//  Created by veepoo-cd on 2024/8/20.
//  Copyright © 2024 veepoo. All rights reserved.
//

#import "VPPeripheralBaseManage.h"

NS_ASSUME_NONNULL_BEGIN

@class VPAccurateSleepModel, VPDailyDataModel, VPDailySportModel,
VPDailyTempModel, VPDeviceECGModel, VPBodyComModel, VPDeviceSportModel,
VPDeviceSportWithGPSModel, VPDevicePTTModel, VPManualTestDataModel;

typedef void(^VPSportBlock)(uint8_t day, VPDailySportModel *);
typedef void(^VPProgressBlock)(uint8_t day, double progress);
typedef void(^VPSleepsResultBlock)(VPDeviceDataSyncState, NSArray<VPAccurateSleepModel *> * _Nullable);
typedef void(^VPDailysResultBlock)(VPDeviceDataSyncState, VPDailyDataModel * _Nullable);
typedef void(^VPTempsResultBlock)(VPDeviceDataSyncState, VPDailyTempModel * _Nullable);
typedef void(^VPCRCArrayResultBlock)(bool success, NSArray<NSNumber *> * _Nullable);
typedef void(^VPDeviceSportArrayResultBlock)(NSArray<VPDeviceSportModel *> * _Nullable, NSArray<VPDeviceSportWithGPSModel *> * _Nullable);
typedef void(^VPDeviceStoreECGArrayResultBlock)(NSArray<VPDeviceECGModel *> * _Nullable);
typedef void(^VPDeviceStoreBodyComArrayResultBlock)(NSArray<VPBodyComModel *> * _Nullable);
typedef void(^VPDeviceECGTestResultBlock)(VPTestECGState, NSUInteger, VPDeviceECGModel * _Nullable);
typedef void(^VPDevicePTTTestResultBlock)(VPTestPTTState, VPDevicePTTModel *_Nullable);
typedef void(^VPDevicePTTSignalsBlock)(NSArray<NSNumber *> *);
typedef void(^VPManualTestResultBlock)(VPManualTestDataModel * _Nullable);

@interface VPPeripheralV3Manage : VPPeripheralBaseManage

+ (instancetype)shareVPPeripheralManager;

/// 读取实时运动数据
/// - Parameters:
///   - day: 日期 0 表示今天、1表示昨天
///   - result: 结果回调
- (void)readSportData:(uint8_t)day result:(VPSportBlock)result;

/// 读取睡眠数据
/// - Parameters:
///   - day: 日期 0 表示今天、1表示昨天
///   - result: 结果回调
- (void)readSleepData:(uint8_t)day result:(VPSleepsResultBlock)result;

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

/// 单独读取体温数据接口，不支持该接口的设备，会抛出读取失败
/// - Parameters:
///   - day: 日期 0 表示今天、1表示昨天
///   - position: 读取的位置，从1开始，一天最大288
///   - result: 结果回调
- (void)readTempData:(uint8_t)day position:(uint16_t)position result:(VPTempsResultBlock)result;

/// 读取设备存储的运动模式数据CRC列表
/// - Parameter result: CRC数组回调，NSNumber 的类型是 uint16
- (void)readDeviceSportCRCArr:(VPCRCArrayResultBlock)result;

/// 读取给定CRC列表的运动模式详情数据
/// - Parameters:
///   - crcArr: CRC列表，由读取接口获取，并在应用层过滤已经读取的CRC
///   - result: 读取结果回调
- (void)readDeviceSportWithCRC:(NSArray<NSNumber *> *)crcArr result:(VPDeviceSportArrayResultBlock)result;

/// 读取设备端存储的ECG数据CRC列表
/// - Parameter result: CRC数组回调，NSNumber 的类型是 uint16
- (void)readDeviceStoreECGCRCArr:(VPCRCArrayResultBlock)result;

/// 读取给定CRC列表的手环端存储的ECG详情数据
/// - Parameters:
///   - crcArr: CRC列表，由读取接口获取，并在应用层过滤已经读取的CRC
///   - result: 读取结果回调
- (void)readDeviceStoreECGWithCRCArr:(NSArray<NSNumber *> *)crcArr result:(VPDeviceStoreECGArrayResultBlock)result;

/// 读取设备端存储的身体成分数据CRC列表
/// - Parameter result: CRC数组回调，NSNumber 的类型是 uint16
- (void)readDeviceStoreBodyComCRCArr:(VPCRCArrayResultBlock)result;

/// 读取给定CRC列表的手环端存储身体成分详情数据
/// - Parameters:
///   - crcArr: CRC列表，由读取接口获取，并在应用层过滤已经读取的CRC
///   - result: 读取结果回调
- (void)readDeviceStoreBodyComWithCRCArr:(NSArray<NSNumber *> *)crcArr result:(VPDeviceStoreBodyComArrayResultBlock)result;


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

/// ECG实时测量数据通道建立
/// - Parameter result: 通道回调函数
- (void)testECGWithResult:(VPDeviceECGTestResultBlock _Nullable)result;

/// ECG测量开启与关闭
/// - Parameter start: 开启或关闭
- (void)testECGWithStart:(BOOL)start;

/// ECG测量开启与关闭
/// - Parameter start: 开启或关闭
/// - Parameter filter: 是否算法滤波信号
- (void)testECGFilterWithStart:(BOOL)start andFilter:(BOOL)filter;

/// ECG测量开启与关闭 - 24h持续测量
/// - Parameter start: 开启或关闭
/// - Parameter filter: 是否算法滤波信号
- (void)testECG24hWithStart:(BOOL)start andFilter:(BOOL)filter;

/// 清除24hECG测量缓存数据 - 24h持续测量
/// - Parameter length: 清除的长度
- (void)resetReviceArrayLength:(double)length;

/// PTT实时测量数据通道建立
/// - Parameters:
///   - result: 每秒结果回调函数
///   - signals: 每秒波形回调函数
- (void)testPTTWithResult:(VPDevicePTTTestResultBlock _Nullable)result
                  signals:(VPDevicePTTSignalsBlock)signals;

/// PTT测量开启与关闭
/// - Parameter start: 开启或关闭
- (void)testPTTWithStart:(BOOL)start;

/// App主动PTT测量开启与关闭
/// - Parameter start: 开启或关闭
- (void)appTestPTTWithStart:(BOOL)start;

/// 取消所有特征监听
- (void)disableNotify;

- (void)enableADCCharacteristic:(BOOL)enable;

@end

NS_ASSUME_NONNULL_END

/*
 日常数据全量读取流程: N值根据设备的存储空间决定，一般为3
 [N天睡眠] -> [N天日常数据] -> [单独的N天体温数据] -> [运动数据] -> [设备离线ECG] -> [设备离线身体成分]
 
 日常数据增量读取流程:
 [当天睡眠] -> [当天日常数据] -> [当天体温数据] -> [运动CRC] -> [运动数据]
 
 查询DB数据库中，当前用户的存储情况，根据设备支持存储的天数N
 分别检查DB中，这N天的数据是否已同步过，非当天的检查数据是否完整，完整的定义position==288?
 
 */
