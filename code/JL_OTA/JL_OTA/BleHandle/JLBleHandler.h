//
//  JLBleHandler.h
//  JL_OTA
//
//  Created by EzioChan on 2022/10/12.
//  Copyright © 2022 Zhuhia Jieli Technology. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "JLBleManager.h"
#import "JL_RunSDK.h"

NS_ASSUME_NONNULL_BEGIN
#define JL_BLE_CONNECTWAY_CHANGE @"JL_BLE_CONNECTWAY_CHANGE"

/// 蓝牙链路状态变化（连接成功 / 初始化失败标记变化），用于升级页刷新连接状态
extern NSString *JL_BLE_LINK_STATE_CHANGE;

/// 设备初始化（cmdTargetFeature 设备信息查询）开始 / 结果通知
/// 结果通知 object 为 @(BOOL)：YES=设备信息获取成功，NO=失败
extern NSString *JL_BLE_DEVICE_INFO_START;
extern NSString *JL_BLE_DEVICE_INFO_RESULT;

@protocol JLBleHandlDelegate <NSObject>

@required
/**
 *  ota升级过程状态回调
 */
- (void)otaProgressOtaResult:(JL_OTAResult)result withProgress:(float)progress;

@end

@interface JLBleHandler : NSObject

@property(nonatomic,weak)id<JLBleHandlDelegate> delegate;

+(instancetype)share;

-(BOOL)isConnected;

/// 蓝牙链路曾连上、但认证/初始化失败（认证失败或认证超时后断开）
/// 结果保持到下一次连接成功或显式复位
-(BOOL)handleBleInitFailed;

/// 复位初始化失败标记（发起新的连接前调用）
-(void)handleResetBleInitFailed;

-(BOOL)handleGetBleStatus;

-(BOOL)handleWeatherNeedUpdate;

-(NSString *)handleDeviceNowUUID;

-(void)handleScanDevice;

-(void)handleStopScanDevice;

-(void)handleDisconnect;

-(void)handleReconnectByMac;

-(void)handleReconnectByUUID;

-(void)handleConnectWithUUID:(NSString *)uuid;

- (void)handleOtaFuncWithFilePath:(NSString *)otaFilePath;

-(void)handleOtaCancelUpdate:(void(^)(JL_CMDStatus status))block;

+(NSString *)deviceType;

@end

NS_ASSUME_NONNULL_END
