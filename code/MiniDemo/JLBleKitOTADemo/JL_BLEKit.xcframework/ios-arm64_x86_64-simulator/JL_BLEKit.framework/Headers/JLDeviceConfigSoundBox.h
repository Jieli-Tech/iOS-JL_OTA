//
//  JLDeviceConfigSoundBox.h
//  JL_BLEKit
//
//  Created by EzioChan on 2025/11/21.
//  Copyright © 2025 www.zh-jieli.com. All rights reserved.
//

#import <JL_BLEKit/JL_BLEKit.h>

NS_ASSUME_NONNULL_BEGIN

/// 音箱配置信息（产品标识 0x02）
/// 有效数据从第一个字节起即为统一功能对照表数据组。
/// 完整能力可通过基类 `ltvModel` 获取。
@interface JLDeviceConfigSoundBox : JLDeviceConfigBasic
/// 是否支持Auracast
@property (nonatomic, assign, readonly) BOOL isSupportAuracast;
/// 是否支持接收Auracast
@property (nonatomic, assign, readonly) BOOL isSupportReceiveAuracast;
/// 是否支持发射端 Auracast
@property (nonatomic, assign, readonly) BOOL isSupportLancerAuracast;
/// 是否支持TWS
/// 说明设备支持TWS设备功能。
/// 包含设备名称，弹窗快连，按键设置，灯效设置、工作模式等功能；
@property (nonatomic, assign, readonly)BOOL isSupportTwsFunc;

/// 是否支持重命名
/// 设备是否支持修改设备名
@property (nonatomic, assign, readonly)BOOL isSupportRename;

/// 翻译能力原始配置值
@property (nonatomic, assign, readonly) uint8_t translationCfgValue;

/// 是否支持翻译
@property (nonatomic, assign, readonly) BOOL isSupportTranslate;

/// 翻译是否使用 A2DP 播报
@property (nonatomic, assign, readonly) BOOL isUseA2DP;

/// 是否支持通话翻译 OPUS 立体声
@property (nonatomic, assign, readonly) BOOL isSupportOpusStereo;

/// 音视频翻译是否由 APP 播报
/// 由统一功能对照表中音视频翻译的音频下发语义取反得到
@property (nonatomic, assign, readonly) BOOL isAudioVideoTranslatePlayedByApp;


/// 灯光效果原始配置值
@property (nonatomic, assign, readonly) uint8_t lightCfgValue;

/// 是否支持灯光效果（前置条件）
@property (nonatomic, assign, readonly) BOOL isSupportLight;

/// 是否支持情景模式灯效
/// 需要 isSupportLight 为 YES 才生效
@property (nonatomic, assign, readonly) BOOL isSupportLightSceneMode;

/// 是否支持闪烁灯效
/// 需要 isSupportLight 为 YES 才生效
@property (nonatomic, assign, readonly) BOOL isSupportLightFlashMode;

/// 是否支持彩色灯效
/// 需要 isSupportLight 为 YES 才生效
@property (nonatomic, assign, readonly) BOOL isSupportColorLightWorkModeReport;

@end

NS_ASSUME_NONNULL_END
