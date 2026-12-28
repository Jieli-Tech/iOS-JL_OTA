//
//  JLDeviceConfigFuncModel.h
//  JL_BLEKit
//
//  Created by EzioChan on 2022/10/31.
//  Copyright © 2022 www.zh-jieli.com. All rights reserved.
//

#import <JL_BLEKit/ECOneToMorePtl.h>

NS_ASSUME_NONNULL_BEGIN

//MARK: - 必须功能

/// 必须功能
@interface JLDeviceBasicFuncModel : NSObject

/// 支持OTA
@property(nonatomic,assign)BOOL spOTA;

/// 支持资源更新
@property(nonatomic,assign)BOOL spSourceUpdate;

/// 支持表盘增加/删除/查询
@property(nonatomic,assign)BOOL spDialOperation;

/// 支持表盘切换
@property(nonatomic,assign)BOOL spDialSwitch;

/// 支持表盘预览
@property(nonatomic,assign)BOOL spDialPreview;


-(instancetype)init:(NSData *)data;

@end

//MARK: - 系统功能
/// 系统功能
@interface JLDeviceSystemFuncModel : NSObject

/// 支持屏幕设置
@property(nonatomic,assign)BOOL spScreenSetting;
/// 支持震动强度
@property(nonatomic,assign)BOOL spVibrationIntensity;
/// 支持勿扰模式
@property(nonatomic,assign)BOOL spDoNotDisturb;
/// 支持锻炼设置
@property(nonatomic,assign)BOOL spExerciseSettings;
/// 支持断开提醒
@property(nonatomic,assign)BOOL spDisconnectReminder;

-(instancetype)init:(NSData *)data;

@end

//MARK: - 功能选项
/// 功能选项
@interface JLDeviceExportFuncModel : NSObject
/// 支持常用联系人
@property(nonatomic,assign)BOOL spTopContacts;
/// 支持音乐文件浏览
@property(nonatomic,assign)BOOL spMusicFileBrows;
/// 音乐文件删除、传输
@property(nonatomic,assign)BOOL spMusicFileOp;
/// 支持闹钟设置
@property(nonatomic,assign)BOOL spAlarmSettings;
/// 支持信息同步
@property(nonatomic,assign)BOOL spSyncInfo;
/// 支持天气同步
@property(nonatomic,assign)BOOL spSyncWeather;
/// 支持找手机/设备
@property(nonatomic,assign)BOOL spFindPhoneOrDevice;
/// Ai 云功能
@property(nonatomic,assign)BOOL spAiCloud;
/// Ai 表盘
@property(nonatomic,assign)BOOL spAiDial;
/// 平台接口信息获取
@property(nonatomic,assign)BOOL spOpenInfo;
/// 支持4G模块
@property(nonatomic,assign)BOOL sp4GModel;

/// 支持表盘信息拓展
@property(nonatomic,assign)BOOL spDialInfoExtend;

///是否支持流媒体传输
@property(nonatomic,assign)BOOL spStreamTransfer;

/// 是否支持通话状态下操作复杂功能
@property(nonatomic,assign)BOOL spCallStatus;

-(instancetype)init:(NSData *)data;

@end

//MARK: - 运动健康

/// 手表综合功能支持
@interface JLHealthFuncComprehensive : NSObject

/// 支持健康监控
@property(nonatomic,assign)BOOL spHealthMonitor;
/// 支持个人信息
@property(nonatomic,assign)BOOL spPersonInfo;
/// 支持睡眠检测
@property(nonatomic,assign)BOOL spSleepMonitor;
/// 支持运动心率提醒
@property(nonatomic,assign)BOOL spSportHeartRateRemind;
/// 支持久坐提醒
@property(nonatomic,assign)BOOL spSedentaryRemind;
/// 支持压力自动检测
@property(nonatomic,assign)BOOL spStressDetection;
/// 支持跌倒检测
@property(nonatomic,assign)BOOL spFallDetection;
/// 支持传感器设置
@property(nonatomic,assign)BOOL spSensorSetup;

-(instancetype)init:(NSData *)data;

@end

/// 手表运动模式支持功能
@interface JLHealthFuncSportModel : NSObject
/// 支持运动记录
@property(nonatomic,assign)BOOL spRecord;
/// 支持运动统计
@property(nonatomic,assign)BOOL spStatistics;
/// 支持室外运动
@property(nonatomic,assign)BOOL spOutdoor;
/// 支持室内运动
@property(nonatomic,assign)BOOL spIndoor;

-(instancetype)init:(NSData *)data;
@end

/// 手表计步功能支持功能
@interface JLHealthFuncGSensorModel : NSObject
/// 是否存在该传感器
@property(nonatomic,assign)BOOL spExist;
/// 支持运动步数
@property(nonatomic,assign)BOOL spStep;

-(instancetype)init:(NSData *)data;

@end


/// 手表心率功能支持功能
@interface JLHealthFuncHeartRateModel : NSObject
/// 是否存在该传感器
@property(nonatomic,assign)BOOL spExist;
/// 支持连续测试
@property(nonatomic,assign)BOOL spSerialTest;

-(instancetype)init:(NSData *)data;

@end

/// 手表血氧功能支持功能
@interface JLHealthFuncBloodOxygenModel : NSObject
/// 是否存在该传感器
@property(nonatomic,assign)BOOL spExist;

-(instancetype)init:(NSData *)data;

@end


/// 手表海拔功能支持功能
@interface JLHealthFuncAltitudeModel : NSObject
/// 是否存在该传感器
@property(nonatomic,assign)BOOL spExist;

-(instancetype)init:(NSData *)data;

@end

/// 手表GPS功能支持功能
@interface JLHealthFuncGPSModel : NSObject
/// 是否存在该传感器
@property(nonatomic,assign)BOOL spExist;

-(instancetype)init:(NSData *)data;

@end



@interface JLDeviceHealthFuncModel : NSObject

/// 手表综合功能支持
@property(nonatomic,strong)JLHealthFuncComprehensive *spComprehensive;
/// 手表运动模式支持功能
@property(nonatomic,strong)JLHealthFuncSportModel *spSportModel;
/// 手表计步功能支持功能
@property(nonatomic,strong)JLHealthFuncGSensorModel *spGSensor;
/// 手表心率功能支持功能
@property(nonatomic,strong)JLHealthFuncHeartRateModel *spHeartRate;
/// 手表血氧功能支持功能
@property(nonatomic,strong)JLHealthFuncBloodOxygenModel *spBloodOxygen;
/// 手表海拔功能支持功能
@property(nonatomic,strong)JLHealthFuncAltitudeModel *spAltitude;
/// 手表GPS功能支持功能
@property(nonatomic,strong)JLHealthFuncGPSModel *spGPS;

-(instancetype)init:(NSData *)data;

@end

//MARK: - 统一功能对照表

/// Auracast 功能
@interface JLDeviceConfigAuracastFunc : NSObject
/// 原始配置值
@property (nonatomic, assign, readonly) uint8_t cfgValue;
/// 是否支持 Auracast
@property (nonatomic, assign, readonly) BOOL supported;
/// 是否支持私有 Auracast 接收端功能
@property (nonatomic, assign, readonly) BOOL supportPrivateReceiver;
/// 是否支持私有 Auracast 发射端功能
@property (nonatomic, assign, readonly) BOOL supportPrivateTransmitter;

-(instancetype)initWithData:(NSData *)data;
@end

/// TWS 功能
@interface JLDeviceConfigTwsFunc : NSObject
/// 原始配置值
@property (nonatomic, assign, readonly) uint8_t cfgValue;
/// 是否支持 TWS 设备功能(前置条件)
/// 包含设备名称、弹窗快连、按键设置、灯效设置、工作模式等功能
@property (nonatomic, assign, readonly) BOOL supported;
/// 是否支持修改设备名
/// 不能单独开启，需要 supported 为 YES 才生效
@property (nonatomic, assign, readonly) BOOL supportRename;
/// 是否支持恢复出厂设置
/// 不能单独开启，需要 supported 为 YES 才生效
@property (nonatomic, assign, readonly) BOOL supportFactoryReset;

-(instancetype)initWithData:(NSData *)data;
@end

/// 翻译功能
@interface JLDeviceConfigTranslationFunc : NSObject
/// 原始配置值
@property (nonatomic, assign, readonly) uint8_t cfgValue;
/// 是否支持翻译功能
@property (nonatomic, assign, readonly) BOOL supported;
/// 是否使用 A2DP 播报
@property (nonatomic, assign, readonly) BOOL useA2DP;
/// 是否支持通话翻译 OPUS 立体声
@property (nonatomic, assign, readonly) BOOL supportOpusStereo;
/// 音视频翻译是否下发报文音频
@property (nonatomic, assign, readonly) BOOL sendAudioWithText;
/// 是否支持面对面翻译左右耳模式
@property (nonatomic, assign, readonly) BOOL supportSimultaneous;

-(instancetype)initWithData:(NSData *)data;
@end

/// 芯片信息
@interface JLDeviceConfigChipInfo : NSObject
/// 芯片标识
@property (nonatomic, assign, readonly) uint32_t chipFlag;
/// 芯片名称
@property (nonatomic, copy, readonly, nullable) NSString *chipName;

-(instancetype)initWithData:(NSData *)data;
@end

/// 视频功能
@interface JLDeviceConfigVideoFunc : NSObject
/// 原始配置值
@property (nonatomic, assign, readonly) uint8_t cfgValue;
/// 是否支持视频功能(前置条件)
@property (nonatomic, assign, readonly) BOOL supported;
/// 是否支持拍照功能
@property (nonatomic, assign, readonly) BOOL supportPhoto;
/// 是否支持录像功能
@property (nonatomic, assign, readonly) BOOL supportRecord;
/// 是否支持流媒体功能
@property (nonatomic, assign, readonly) BOOL supportStreamMedia;

-(instancetype)initWithData:(NSData *)data;
@end

/// 音频功能
@interface JLDeviceConfigAudioFunc : NSObject
/// 配置区1 原始值
@property (nonatomic, assign, readonly) uint8_t cfgValue1;
/// 配置区2 原始值
@property (nonatomic, assign, readonly) uint8_t cfgValue2;

// --- 配置区1 ---
/// 是否支持音频功能(前置条件)
@property (nonatomic, assign, readonly) BOOL supported;
/// 是否支持音效调节(EQ)
@property (nonatomic, assign, readonly) BOOL supportEQ;
/// 是否支持实时录音功能
@property (nonatomic, assign, readonly) BOOL supportRecord;
/// 是否支持魔音(卡拉OK)功能
@property (nonatomic, assign, readonly) BOOL supportKaraoke;
/// 是否支持降噪(ANC)功能
@property (nonatomic, assign, readonly) BOOL supportANC;
/// 是否支持辅听功能
@property (nonatomic, assign, readonly) BOOL supportHearingAssist;
/// 是否支持自适应 ANC 功能
@property (nonatomic, assign, readonly) BOOL supportAutoANC;

// --- 配置区2 ---
/// 是否支持智能免摘功能
@property (nonatomic, assign, readonly) BOOL supportSmartPickFree;
/// 是否支持场景降噪功能
@property (nonatomic, assign, readonly) BOOL supportSceneNoiseReduction;
/// 是否支持风噪检测功能
@property (nonatomic, assign, readonly) BOOL supportWindNoiseDetection;
/// 是否支持人声增强模式功能
@property (nonatomic, assign, readonly) BOOL supportVocalBoost;
/// 是否支持多场景调音功能
@property (nonatomic, assign, readonly) BOOL supportMultiSceneTuning;
/// 是否支持录音文件功能
@property (nonatomic, assign, readonly) BOOL supportRecordFile;

-(instancetype)initWithData:(NSData *)data;
@end

/// 文件管理功能
@interface JLDeviceConfigFileManagerFunc : NSObject
/// 原始配置值
@property (nonatomic, assign, readonly) uint8_t cfgValue;
/// 是否支持文件管理功能(前置条件)
@property (nonatomic, assign, readonly) BOOL supported;
/// 是否支持文件浏览功能
@property (nonatomic, assign, readonly) BOOL supportFileBrowse;
/// 是否支持读取 LRC 歌词功能
@property (nonatomic, assign, readonly) BOOL supportReadLrc;
/// 是否支持大文件传输功能
@property (nonatomic, assign, readonly) BOOL supportLargeFileTransfer;
/// 是否支持小文件传输功能
@property (nonatomic, assign, readonly) BOOL supportSmallFileTransfer;
/// 是否支持资源更新功能
@property (nonatomic, assign, readonly) BOOL supportResourceUpdate;
/// 是否支持提示音替换功能
@property (nonatomic, assign, readonly) BOOL supportReplaceTipsVoice;

-(instancetype)initWithData:(NSData *)data;
@end

/// 大数据传输
@interface JLDeviceConfigBigDataFunc : NSObject
/// 原始配置值
@property (nonatomic, assign, readonly) uint8_t cfgValue;
/// 是否支持大数据传输功能
@property (nonatomic, assign, readonly) BOOL supported;
/// 是否支持读取设备描述信息
@property (nonatomic, assign, readonly) BOOL supportReadDeviceDesc;

-(instancetype)initWithData:(NSData *)data;
@end

/// AI 功能
@interface JLDeviceConfigAIFunc : NSObject
/// 原始配置值
@property (nonatomic, assign, readonly) uint8_t cfgValue;
/// 是否支持 AI 功能(前置条件)
@property (nonatomic, assign, readonly) BOOL supported;
/// 是否支持 AI 云服务功能
@property (nonatomic, assign, readonly) BOOL supportCloud;
/// 是否支持 AI 表盘功能
@property (nonatomic, assign, readonly) BOOL supportDial;
/// 是否支持 AI 对话功能
@property (nonatomic, assign, readonly) BOOL supportChat;

-(instancetype)initWithData:(NSData *)data;
@end

/// 灯光效果
@interface JLDeviceConfigLightFunc : NSObject
/// 原始配置值
@property (nonatomic, assign, readonly) uint8_t cfgValue;
/// 是否支持灯光效果功能(前置条件)
@property (nonatomic, assign, readonly) BOOL supported;
/// 是否支持情景模式
@property (nonatomic, assign, readonly) BOOL supportSceneMode;
/// 是否支持闪烁模式
@property (nonatomic, assign, readonly) BOOL supportFlashMode;
/// 是否支持彩色模式
@property (nonatomic, assign, readonly) BOOL supportColorMode;

-(instancetype)initWithData:(NSData *)data;
@end

/// 统一功能对照表解析结果。
/// 各功能域均为可选节点：设备未上报该功能时为 nil。
@interface JLDeviceConfigLtvModel : NSObject
/// Auracast 功能
@property (nonatomic, strong, readonly, nullable) JLDeviceConfigAuracastFunc *auracastFunc;
/// TWS 功能
@property (nonatomic, strong, readonly, nullable) JLDeviceConfigTwsFunc *twsFunc;
/// 翻译功能
@property (nonatomic, strong, readonly, nullable) JLDeviceConfigTranslationFunc *translationFunc;
/// 芯片信息
@property (nonatomic, strong, readonly, nullable) JLDeviceConfigChipInfo *chipInfo;
/// 视频功能
@property (nonatomic, strong, readonly, nullable) JLDeviceConfigVideoFunc *videoFunc;
/// 音频功能
@property (nonatomic, strong, readonly, nullable) JLDeviceConfigAudioFunc *audioFunc;
/// 文件管理功能
@property (nonatomic, strong, readonly, nullable) JLDeviceConfigFileManagerFunc *fileManagerFunc;
/// 大数据传输
@property (nonatomic, strong, readonly, nullable) JLDeviceConfigBigDataFunc *bigDataFunc;
/// AI 功能
@property (nonatomic, strong, readonly, nullable) JLDeviceConfigAIFunc *aiFunc;
/// 灯光效果
@property (nonatomic, strong, readonly, nullable) JLDeviceConfigLightFunc *lightFunc;
/// 报文中实际出现的功能类型列表（按顺序），用于调试与兼容排查
@property (nonatomic, copy, readonly) NSArray<NSNumber *> *parsedTypes;

-(instancetype)initWithData:(NSData *)data;

/// 读取指定功能类型的原始数据；未出现的类型返回 nil。
/// 用于兼容统一功能对照表之外的历史扩展类型。
-(NSData * _Nullable)rawValueForType:(uint8_t)type;
@end

//MARK: - 设备配置信息

/// 设备配置信息
@interface JLDeviceConfigBasic:NSObject
/// 产品标志类型
/// 0 - 手表
/// 1 - TWS耳机
/// 2 - SoundBox
/// 3 - Dongle 设备配置信息
/// 4 - 智能眼镜
@property(nonatomic,assign)int deviceType;
/// 版本
@property(nonatomic,assign)int version;

/// 数据
@property(nonatomic,copy)NSData *basicData;

/// 功能配置所属设备的UUID
@property(nonatomic,strong)NSString  * _Nullable mbleIdentifyStr;

/// 统一功能对照表（LTV 拓展区）解析结果。
/// 旧格式手表、未知版本或设备未携带拓展区时为 nil。
@property(nonatomic,strong,readonly)JLDeviceConfigLtvModel * _Nullable ltvModel;

/// 解析产品标识、版本号，并按产品形态自动解析统一功能对照表。
/// 子类无需重复解析 LTV，直接读取 `ltvModel` 做能力映射即可。
-(instancetype)init:(NSData *)data;

@end

//MARK: - 手表配置信息数据结构解析

/// 手表配置信息数据结构
@interface JLDeviceConfigModel:JLDeviceConfigBasic
/// - 必须功能
@property(nonatomic,strong)JLDeviceBasicFuncModel *basicFunc;
/// - 系统功能
@property(nonatomic,strong)JLDeviceSystemFuncModel *systemFunc;
/// - 功能选项
@property(nonatomic,strong)JLDeviceExportFuncModel * exportFunc;
/// - 运动健康
@property(nonatomic,strong)JLDeviceHealthFuncModel *healthFunc;

@end

NS_ASSUME_NONNULL_END
