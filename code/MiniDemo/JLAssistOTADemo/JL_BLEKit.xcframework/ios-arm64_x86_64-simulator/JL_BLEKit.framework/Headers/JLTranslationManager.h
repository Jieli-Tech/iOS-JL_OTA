//
//  JLTranslationManager.h
//  JL_BLEKit
//
//  Created by EzioChan on 2025/1/3.
//  Copyright © 2025 www.zh-jieli.com. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <JL_BLEKit/JLTranslateAudio.h>
#import <JL_BLEKit/JLModel_SPEEX.h>
#import <JL_BLEKit/JLTranslateSetMode.h>
#import <JL_BLEKit/JLTranslateSet.h>
#import <JL_BLEKit/JLTranslateQueueStats.h>

NS_ASSUME_NONNULL_BEGIN

@class JL_ManagerM;
@class JLTranslationManager;
@class JLTranslateDeviceInfo;
@class JLTranslateTimeoutPolicy;

/// 同声翻译回调
@protocol JLTranslationManagerSimultaneousDelegate <NSObject>

@optional
/// 同声翻译状态变更
- (void)translationManager:(JLTranslationManager *)manager simultaneousStateChanged:(NSInteger)state;

/// 从机设备已就绪
- (void)translationManager:(JLTranslationManager *)manager slaveDidReady:(JLTranslateDeviceInfo *)slave;

/// 从机设备断开
- (void)translationManager:(JLTranslationManager *)manager slaveDidDisconnect:(JLTranslateDeviceInfo *)slave error:(nullable NSError *)error;

/// 同声翻译发生错误
- (void)translationManager:(JLTranslationManager *)manager simultaneousDidFail:(NSError *)error;

/// 收到从机音频数据（同声翻译模式下）
/// @param manager 翻译管理器
/// @param audio 从机音频数据
- (void)translationManager:(JLTranslationManager *)manager didReceiveSlaveAudio:(JLTranslateAudio *)audio;

/// 从机录音状态变更（同声翻译模式）
/// @param manager 翻译管理器
/// @param status 录音状态（JL_SpeakTypeDo 开始 / JL_SpeakTypeDone 结束 / JL_SpeakTypeDoing 进行中）
- (void)translationManager:(JLTranslationManager *)manager didReceiveSlaveRecordStatus:(JL_SpeakType)status;

@end

/// 翻译回调
@protocol JLTranslationManagerDelegate <NSObject>

/// 初始化成功
/// @param uuid 设备UUID
-(void)onInitSuccess:(NSString *)uuid;

/// 模式改变
/// @param uuid 设备UUID
/// @param mode 翻译模式
-(void)onModeChange:(NSString *)uuid Mode:(JLTranslateSetMode *)mode;

/// 音频数据
/// @param uuid 设备UUID
/// @param data 音频数据
-(void)onReceiveAudioData:(NSString *)uuid AudioData:(JLTranslateAudio *)data;

/// 错误
/// @param uuid 设备UUID
/// @param err 错误
-(void)onError:(NSString *)uuid Error:(NSError *) err;

@optional

/// 通话状态
/// @param isCalling 是否在通话
/// @param uuid 设备UUID
-(void)isOnCalling:(BOOL)isCalling UUID:(NSString *)uuid;


/// 音频队列结束(或空闲/已结束/中间传输时短暂的播空了）
/// @param uuid 设备UUID
-(void)onSendAudioQueueOver:(NSString *)uuid;

/// 录音状态变更（主机 / 普通设备录音）
/// @param uuid 设备UUID
/// @param status 录音状态（JL_SpeakTypeDo 开始 / JL_SpeakTypeDone 结束 / JL_SpeakTypeDoing 进行中）
-(void)onReceiveRecordStatus:(NSString *)uuid Status:(JL_SpeakType)status;

@end

typedef void(^JLTranslationManagerGetBlock)(JLTranslateSetMode *_Nullable mode,NSError *_Nullable err);

typedef void(^JLTranslationManagerSetBlock)(JLTranslateSetResultType status,NSError *_Nullable err);

/// 翻译传输管理对象
/// Translation transmission management object
@interface JLTranslationManager : NSObject

/// 代理
@property (nonatomic, weak) id<JLTranslationManagerDelegate> delegate;

/// 同声翻译代理
@property (nonatomic, weak) id<JLTranslationManagerSimultaneousDelegate> simultaneousDelegate;

/// 命令最大超时时间
/// 默认是 10s
/// Command maximum timeout time
/// Default is 10s
@property (nonatomic, assign) NSTimeInterval cmdMaxTimeOut;



/// 设备蓝牙 UUID
/// Device Bluetooth UUID
@property (nonatomic, strong, readonly) NSString *uuid;

/// 当前的翻译模式
/// Current translation mode
@property (nonatomic, strong, readonly) JLTranslateSetMode *translateMode;

/// 录音策略，默认是手机端录音
/// Recording policy, the default is to record on the phone
@property (nonatomic, assign) JLTranslateRecordType recordtype;

/// 是否在通话中
/// Whether in a call
@property (nonatomic, assign) BOOL isCalling;

/// 单包音频数据(payload)最大长度，默认 200
/// 队列会按编码帧自动对齐后切包，实际单包长度向下取整到帧的整数倍
/// Max payload length of a single packet, the default is 200.
/// Packets are aligned down to the codec frame size automatically.
@property (nonatomic, assign) NSInteger maxMtu;

/// 严格模式：是否按 BLE 写窗口门控翻译音频下发
/// 默认 NO：忽略系统写窗口标志，下发节奏仅由设备缓存额度控制，
/// 窗口为 false 时只打印告警、不阻塞下发（推荐，兼容旧行为）。
/// YES：窗口为 false 时队列按 50ms 间距轮询等待，直到窗口恢复可写才继续下发；
/// 可避免窗口拥塞时盲目出队造成丢包，但若系统侧窗口长期不恢复，音频下发会一直等待。
/// Strict BLE write-window mode. Defaults to NO.
/// When YES, audio dequeue waits until the peripheral reports writable again.
@property (nonatomic, assign) BOOL strictBleWindow;

/// 同声翻译从机连接配对密钥（对应 JL_Assist.mAuthKey）
/// 若设备认证已关闭，可置为 nil
@property (nonatomic, copy, nullable) NSData *simultaneousPairKey;

/// 同声翻译超时策略，默认 defaultPolicy
/// 进入模式前设置生效
@property (nonatomic, strong) JLTranslateTimeoutPolicy *simultaneousTimeoutPolicy;

/// 同声翻译主机设备信息（TWS 配对中角色为 Master 的设备，可用于判断左右耳位置）
@property (nonatomic, strong, readonly, nullable) JLTranslateDeviceInfo *masterDevice;

/// 同声翻译从机设备信息（TWS 配对中角色为 Slave 的设备，可用于判断左右耳位置）
@property (nonatomic, strong, readonly, nullable) JLTranslateDeviceInfo *slaveDevice;

/// 同声翻译从机命令管理器（可用于向另一只耳机下发音量、EQ 等控制命令）
/// 仅在进入同声翻译模式且从机就绪后返回有效对象，其他状态返回 nil
/// Command manager of the slave device in simultaneous translation mode.
/// Returns nil unless simultaneous mode is entered and the slave is ready.
@property (nonatomic, strong, readonly, nullable) JL_ManagerM *slaveManager;

/// 从机是否正在自动回连
/// 收到 slaveDidDisconnect 后可据此区分「临时断开、SDK 正在回连」与「彻底断开」：
/// YES 表示 SDK 正在尝试回连，回连成功会再次回调 slaveDidReady；
/// NO 表示不会再有回连动作，随后会回调 simultaneousStateChanged 收敛到 Idle。
/// 自动重连在每个同声翻译会话内只执行一次，不会无限重试。
@property (nonatomic, readonly) BOOL isSlaveReconnecting;

/// 设备对象
/// Device object
@property (nonatomic, strong, readonly) JL_ManagerM *manager;

/// 初始化
/// init
/// - Parameters:
///   - delegate: 代理 JLTranslationManagerDelegate
///   - manager: 设备对象 DeviceManager
///   - result: 回调
- (instancetype)initWithDelegate:(id<JLTranslationManagerDelegate>)delegate Manager:(JL_ManagerM *)manager Result:(void(^)(BOOL success, NSError *_Nullable err))result;

/// 是否支持翻译功能
/// Does it support translation function
- (BOOL)trIsSupportTranslate;

/// 是否通过 a2dp 播放
/// Is it played through a2dp
- (BOOL)trIsPlayWithA2dp;


/// 是否正在工作
/// Is it working
- (BOOL)trIsWorking;

/// 获取当前翻译模式
/// Get the current translation mode
/// 回复的内容通过 JLTranslationManagerDelegate 代理回调
/// Reply content through JLTranslationManagerDelegate delegate
/// - Parameter block: 回调
- (void)trGetCurrentTranslationMode:(JLTranslationManagerGetBlock _Nullable)block;

/// 开始翻译模式
/// Start translation mode
/// - Parameter mode: 翻译模式 translation mode
/// - Parameter block: 回调
- (void)trStartTranslateMode:(JLTranslateSetMode *)mode Block:(JLTranslationManagerSetBlock _Nullable)block;

/// 退出翻译模式
/// Exit translation mode
/// - Parameter block: 回调
- (void)trExitMode:(JLTranslationManagerSetBlock _Nullable)block;

/// 写入翻译音频,翻译完/操作完后的音频需要携带原音频的音频类型 JLTranslateAudio 进行回复
/// Write in translation audio, translation complete/operation complete audio need to carry the original audio JLTranslateAudio reply
/// - Parameters:
///   - audio: JLTranslateAudio 原返回音频类型
///   - audioData: 处理完的音频数据
/// - Note: 同声翻译模式下，此方法默认将音频下发给主机；如需下发给从机，请使用 `trWriteAudioToSlave:TranslateData:`
- (void)trWriteAudio:(JLTranslateAudio *)audio TranslateData:(NSData *)audioData;

/// 同声翻译模式下，将翻译后的音频下发给从机
/// - Parameters:
///   - audio: 音频类型信息（audioType 等字段有效）
///   - audioData: 处理完的音频数据
- (void)trWriteAudioToSlave:(JLTranslateAudio *)audio TranslateData:(NSData *)audioData;


/// 写入翻译音频，翻译完/操作完后的音频需要携带原音频的音频类型 JLTranslateAudio 进行回复
/// 此方案是采取无交互式的下发方法，根据数据对应可能需要的播放时长来进行直接下发，可能存在风险
/// 当前默认的时长是 20ms 42 byte 的 jlv2 压缩数据，不支持修改
/// - Parameters:
///   - audio: JLTranslateAudio 原返回音频类型
///   - audioData: 处理完的音频数据
-(void)trWriteAudioV2:(JLTranslateAudio *)audio TranslateData:(NSData *)audioData;

/// 已准备好发送队列
-(void)trSendIsRelay;

/// 销毁
/// Destroy
/// 如果销毁，需要重新生成对象，此对象的回调将会失效
/// Destroy, if it is destroyed, the callback of this object will be invalidated
- (void)trDestory;

#pragma mark - 同声翻译模式

/// 是否支持同声翻译功能
- (BOOL)trIsSupportSimultaneousMode;

/// 进入同声翻译模式
/// 进入中/退出中/TWS 恢复中重复调用会立即失败；失败或超时都会回调 completion(NO) 并清理设备侧分离状态。
/// - Parameter completion: 完成回调
- (void)trEnterSimultaneousMode:(void (^ _Nullable)(BOOL success, NSError *_Nullable error))completion;

/// 退出同声翻译模式
/// 若 SDK 已空闲但设备仍上报同声模式，会补发 idle + 退出 TWS 分离以恢复设备。
/// completion 在设备 TWS 恢复完成（状态回到 Idle）或恢复超时兜底后才回调；
/// 在此之前设备仍处于分离/恢复阶段，请勿下发其他翻译模式命令。
/// - Parameter completion: 完成回调
- (void)trExitSimultaneousMode:(void (^ _Nullable)(void))completion;

/// 主机 BLE 链路已断开时的兜底处理
///
/// 同声翻译期间主机（MASTER）是 App 的主连接，一旦主机彻底断开，App 已无法向主机下发命令，
/// 但从机（SLAVE）可能仍保持独立的 BLE 连接。调用本方法后 SDK 会：
/// 1. 立即清理本地同声翻译组件并把状态收敛到 Idle（回调 simultaneousStateChanged:Idle）；
/// 2. 尽力向仍在线的从机补发「退出翻译模式」与「退出 TWS 分离」命令，随后断开从机 BLE；
/// 3. 若存在未完成的进入/退出回调，一并回调，避免上层悬挂。
///
/// SDK 已监听 `kJL_BLE_M_ENTITY_DISCONNECTED` 自动执行同样的清理；
/// 使用自定义 BLE 连接、收不到该通知时，需在主机断开时主动调用。重复调用安全。
- (void)trHandleMasterDisconnected;

/// 暂停同声翻译
- (void)trPauseSimultaneousMode:(void (^ _Nullable)(BOOL success, NSError *_Nullable error))completion;

/// 恢复同声翻译
- (void)trResumeSimultaneousMode:(void (^ _Nullable)(BOOL success, NSError *_Nullable error))completion;

@end

/// 缓存额度查询回调
/// - Parameters:
///   - success: 是否在超时前收到有效应答
///   - cacheSize: 设备剩余缓存额度；失败时为最近一次已知值（无记录则为 0）
typedef void (^JLTranslateCacheQueryCompletion)(BOOL success, uint32_t cacheSize);

/// 下发队列监控（只读）
/// 仅用于观测展示，不改变任何发送时序。
@interface JLTranslationManager (QueueStats)

/// 当前所有下发队列的只读快照
/// 包含主/从缓存队列与实时队列（按来源类型分组）。
/// 可安全地按 1Hz 轮询；内部仅短暂加锁，不做任何下发或状态变更。
- (NSArray<JLTranslateQueueStats *> *)trQueueStatsSnapshot;

/// 查询指定来源类型的设备剩余缓存额度
/// 仅用于监控展示，不参与发送流控。若该来源已有查询在途，会复用同一次请求；
/// 2 秒未收到有效应答按超时回调，错误计数只作观测使用。
- (void)trQueryCacheForSourceType:(JLTranslateAudioSourceType)sourceType
                       completion:(JLTranslateCacheQueryCompletion _Nullable)completion;

@end

NS_ASSUME_NONNULL_END
