//
//  JLTranslateQueueStats.h
//  JL_BLEKit
//
//  Created by EzioChan on 2026/12/11.
//  Copyright © 2026 www.zh-jieli.com. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <JL_BLEKit/JLTranslateAudio.h>

NS_ASSUME_NONNULL_BEGIN

/// 下发队列所在链路角色
typedef NS_ENUM(NSInteger, JLTranslateQueueLinkRole) {
    /// 主机 / 主链路
    JLTranslateQueueLinkRoleMaster = 0,
    /// 从机 / 从链路（同声翻译）
    JLTranslateQueueLinkRoleSlave,
    /// 实时队列（V2）
    JLTranslateQueueLinkRoleRealTime,
};

/// 下发队列类型
typedef NS_ENUM(NSInteger, JLTranslateQueueKind) {
    /// 缓存额度队列（V1，按设备剩余缓存发送）
    JLTranslateQueueKindCache = 0,
    /// 实时队列（V2，按播放时长节拍发送）
    JLTranslateQueueKindRealTime,
};

/// 下发队列只读快照
/// 仅用于观测与展示，不参与发送决策。
@interface JLTranslateQueueStats : NSObject

/// 队列类型
@property (nonatomic, assign, readonly) JLTranslateQueueKind kind;

/// 链路角色
@property (nonatomic, assign, readonly) JLTranslateQueueLinkRole linkRole;

/// 音频来源类型；V2 快照以此为分组键
@property (nonatomic, assign, readonly) JLTranslateAudioSourceType sourceType;

/// 队列内待发送字节数
@property (nonatomic, assign, readonly) uint32_t pendingBytes;

/// 待发送分包数；实时队列为 MTU 分包数，缓存队列固定为 0
@property (nonatomic, assign, readonly) uint32_t pendingPackets;

/// 设备剩余可发额度（字节）
/// 缓存队列返回其正在消费的实时额度；实时队列返回最近一次查询或设备推送的值，
/// 已扣减请求发出后已发送的字节。
@property (nonatomic, assign, readonly) uint32_t creditBytes;

/// 缓存查询请求已发出、应答未到
@property (nonatomic, assign, readonly) BOOL queryInFlight;

/// 最近一次查询请求时刻（CFAbsoluteTime，0 表示无记录）
@property (nonatomic, assign, readonly) NSTimeInterval lastQueryRequestAt;

/// 最近一次查询应答时刻（CFAbsoluteTime，0 表示无记录）
@property (nonatomic, assign, readonly) NSTimeInterval lastQueryResponseAt;

/// 最近一次设备主动推送额度时刻（CFAbsoluteTime，0 表示无记录）
@property (nonatomic, assign, readonly) NSTimeInterval lastCreditNotifyAt;

/// 查询超时累计次数（仅统计，不影响发送）
@property (nonatomic, assign, readonly) uint32_t queryTimeoutCount;

/// 是否正在等待 BLE 发送窗口
@property (nonatomic, assign, readonly) BOOL waitingForBleWindow;

/// 最近一次等待 BLE 发送窗口的时长（秒，0 表示无记录）
@property (nonatomic, assign, readonly) NSTimeInterval lastWindowWaitDuration;

/// 最近一包出队发送时刻（CFAbsoluteTime，0 表示无记录）
@property (nonatomic, assign, readonly) NSTimeInterval lastSendAt;

@end

NS_ASSUME_NONNULL_END
