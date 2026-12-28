//
//  JLLogManager.h
//  JLLogHelper
//
//  Created by EzioChan on 2024/5/8.
//  Copyright © 2024 www.zh-jieli.com. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// 打印宏
#define kJLLog(level,fmt...) [JLLogManager logLevel:level funcName:__FUNCTION__ line:__LINE__ format:fmt]

typedef NS_ENUM(NSInteger, JLLOG_LEVEL) {
    JLLOG_COMPLETE  = 0,
    JLLOG_DEBUG     = 1,
    JLLOG_INFO      = 2,
    JLLOG_WARN      = 3,
    JLLOG_ERROR     = 4,
};

/// 日志文件保留数量上限（setMaxLogFileCount: 的可配置区间为 1 ~ 20）
FOUNDATION_EXPORT NSInteger const kJLLogFileCountLimit;

/// 日志打印
@interface JLLogManager : NSObject

/// 打印SDK版本
+(void)sdkVersion;

/// 打印运行环境基础信息
/// 内容：App 名称、Bundle ID、版本号与 Build、系统版本、机型标识、
/// CPU 架构与核数、内存总量/可用量、语言、是否模拟器。
/// 仅在日志开启且环境信息开关开启时输出，不受日志等级过滤。
/// 首次输出日志时会自动打印一次，之后不再自动重复。
+(void)logEnvironment;

/// 运行环境基础信息开关，默认开启。
/// 关闭后 logEnvironment / environmentDescription 均返回空，首次写日志也不再自动打印。
/// 接入方若因合规要求不希望在日志中出现设备信息，可关闭此开关。
/// @param enabled 是否采集并打印运行环境信息
+(void)setEnvironmentLogEnabled:(BOOL)enabled;

/// 运行环境基础信息文本（只生成内容，不打印）
/// 可用于上报、工单附件或自行写入其他位置。
/// 开关关闭时返回空字符串。
+(NSString *)environmentDescription;

///清理已存储的打印
+(void)clearLog;

/// 设置日志文件保留数量，取值范围 1 ~ 20，默认 20，超出范围自动收敛。
/// 每次 App 启动（进程内首次写日志时）都会新建一个带时间戳的日志文件，
/// 命名规则：JL_LOG-yyyy-MM-dd-HH-mm-ss-SSS.txt，默认存放在沙盒 Documents/JLLog 子目录（自动创建），
/// 旧版本留在 Documents 根目录的日志文件会自动迁移到该子目录。
/// 文件数量超过上限时，自动删除时间最旧的文件（最新顶替最旧）。
/// @param count 保留数量
+(void)setMaxLogFileCount:(NSInteger)count;

/// 设置单个日志文件大小上限（字节），默认 0 表示不限制，单次启动通常只产生一个日志文件。
/// 设为大于 0 时，默认目录或 redirectLogDirectory: 目录模式下单文件超过上限会自动切分到新的时间戳文件，
/// 并受 setMaxLogFileCount: 保留份数约束；redirectLogPath: 指定固定文件不受此限制。
/// 可在运行中调用，设为 0 可恢复不限制。
/// @param maxBytes 单文件最大字节数，<= 0 表示不限制
+(void)setMaxLogFileSize:(NSInteger)maxBytes;

/// 当前正在写入的日志文件路径。
/// 进程内首次调用时创建；仅在开启 setMaxLogFileSize: 且发生单文件切分时切换到最新文件；
/// 若调用过 redirectLogPath: 则返回该自定义路径。
+(NSString *)currentLogFilePath;

/// 已保存的日志文件路径列表，按时间倒序排列（最新在前）
+(NSArray<NSString *> *)logFilePaths;

/// 删除全部日志文件（含当前正在写入的文件，删除后再次写日志会重新创建）
+(void)clearAllLogFiles;

/// 删除指定日志文件
/// @param path 由 logFilePaths / currentLogFilePath 取得的路径
/// @return 是否删除成功；若删除的是当前正在写入的文件，下次写日志会自动重建
+(BOOL)removeLogFileAtPath:(NSString *)path;

/**
 *    打印文本
 */
+(void)openLogTextFile;

///重定向保存日志文件路径设置
/// 指定后日志写入该固定文件，不做时间戳命名与数量轮转；
/// 与 redirectLogDirectory: 互斥，后调用者生效
/// @param path 路径
+(void)redirectLogPath:(NSString *)path;

///重定向日志存放目录设置
/// 目录不存在会自动创建；目录内仍按 JL_LOG-yyyy-MM-dd-HH-mm-ss-SSS.txt 命名，
/// 并受 setMaxLogFileCount: 约束参与数量轮转；
/// 与 redirectLogPath: 互斥，后调用者生效
/// @param directory 目录路径
+(void)redirectLogDirectory:(NSString *)directory;

/// 收集日志回调接口
/// @param block 回调
+(void)collectLog:(void(^)(NSString *log))block;

/// 打印时间
/// @param isTimeStamp 是否打印 default is false
+(void)logWithTimestamp:(BOOL)isTimeStamp;

/// 把日志保存存储起来
/// @param isSave 是否保存 default is yes
+(void)saveLogAsFile:(BOOL)isSave;

///LOG使能与等级，默认开启且debug等级。
/// @param enable LOG使能
/// @param isMore 是否打印【函数名&行号】
/// @param level   LOG等级
+(void)setLog:(BOOL)enable IsMore:(BOOL)isMore Level:(JLLOG_LEVEL)level;

/// 打印函数
/// @param level     LOG等级
/// @param func       函数名
/// @param line       行号
/// @param format   内容
+(void)logLevel:(JLLOG_LEVEL)level funcName:(const char* _Nullable)func line:(const int)line format:(NSString * _Nonnull)format,...;

/// 打印
/// @param something 任意字符串内容
+(void)logSomething:(NSString *)something;

/// 打印对象
/// @param object 任意对象
+(void)logObject:(id)object;



/// 打印
/// @param level    LOG等级
/// @param content   内容
+(void)logLevel:(JLLOG_LEVEL)level content:(NSString *)content;

/// 保存日志信息到文件中
/// @param logContent 日志内容
+(void)saveLog:(NSString *)logContent;

@end

NS_ASSUME_NONNULL_END
