//
//  JLBleHandler.m
//  JL_OTA
//
//  Created by EzioChan on 2022/10/12.
//  Copyright © 2022 Zhuhia Jieli Technology. All rights reserved.
//

#import "JLBleHandler.h"
#import "ToolsHelper.h"
#import "SDKBleHelper.h"

NSString *kFLT_BLE_OTA_CALLBACK = @"kFLT_BLE_OTA_CALLBACK";     //BLE断开连接

NSString *JL_BLE_LINK_STATE_CHANGE = @"JL_BLE_LINK_STATE_CHANGE";   //链路状态变化

NSString *JL_BLE_DEVICE_INFO_START  = @"JL_BLE_DEVICE_INFO_START";  //设备初始化（cmdTargetFeature）开始
NSString *JL_BLE_DEVICE_INFO_RESULT = @"JL_BLE_DEVICE_INFO_RESULT"; //设备初始化结果

/// cmdTargetFeature 未回调时判定初始化失败的等待时间（秒）
static NSTimeInterval const kJLDeviceInfoTimeout = 5.0;

/*--- JL_BLEKit 未在公有头文件中导出以下常量，但符号已随框架导出，
      这里直接声明以监听设备认证结果（JL_ENTITY_KEY_CODE 为通知 userInfo 的键） ---*/
extern NSString *kJL_ENTITY_PAIR_FAIL;
extern NSString *kJL_ENTITY_ERROR;
extern NSString *kJL_ENTITY_KEY_CODE;

/// 与 JL_BLEKit 内部 kJL_OP_CODE_PAIR 一致：认证阶段超过连接超时时间
static NSInteger const kJLEntityErrorCodePair = 4009;

@interface JLBleHandler()<JLBleManagerOtaDelegate,JL_RunSDKOtaDelegate>{

    JL_BLEMultiple  *sdkManager;
    JLBleManager    *userManager;
    BOOL            bleInitFailed;
    NSTimer         *deviceInfoTimer;
}
@end

@implementation JLBleHandler

+(instancetype)share{
    static JLBleHandler *handler;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        handler = [[JLBleHandler alloc] init];
    });
    
    return handler;
}

- (instancetype)init
{
    self = [super init];
    if (self) {
        sdkManager = [JL_RunSDK sharedInstance].mBleMultiple;
        [JL_RunSDK sharedInstance].otaDelegate = self;
        sdkManager.BLE_FILTER_ENABLE = YES;
        
        userManager = [JLBleManager sharedInstance];
        [userManager addDelegate:self];

        /*--- 设备认证 / 初始化结果监听：链路连上但认证失败时供升级页提示 ---*/
        bleInitFailed = NO;
        NSNotificationCenter *center = [NSNotificationCenter defaultCenter];
        [center addObserver:self selector:@selector(noteBleLinkState:) name:kJL_BLE_M_ENTITY_CONNECTED object:nil];
        [center addObserver:self selector:@selector(noteBleLinkState:) name:kJL_ENTITY_PAIR_FAIL object:nil];
        [center addObserver:self selector:@selector(noteBleLinkState:) name:kJL_ENTITY_ERROR object:nil];
        [center addObserver:self selector:@selector(noteBleLinkState:) name:kFLT_BLE_PAIRED object:nil];
        [center addObserver:self selector:@selector(noteBleLinkState:) name:kFLT_BLE_PAIR_FAIL object:nil];
        [center addObserver:self selector:@selector(noteBleDisconnected:) name:kJL_BLE_M_ENTITY_DISCONNECTED object:nil];
        [center addObserver:self selector:@selector(noteBleDisconnected:) name:kFLT_BLE_DISCONNECTED object:nil];
        /*--- 设备初始化（cmdTargetFeature）结果监听 ---*/
        [center addObserver:self selector:@selector(noteDeviceInfoStart:) name:JL_BLE_DEVICE_INFO_START object:nil];
        [center addObserver:self selector:@selector(noteDeviceInfoResult:) name:JL_BLE_DEVICE_INFO_RESULT object:nil];
    }
    return self;
}

#pragma mark - 设备认证 / 初始化状态

-(void)noteBleLinkState:(NSNotification *)note{
    NSString *name = note.name;
    if ([name isEqualToString:kJL_BLE_M_ENTITY_CONNECTED] || [name isEqualToString:kFLT_BLE_PAIRED]) {
        /*--- 认证通过、连接就绪 ---*/
        [self clearInitFailed];
    } else if ([name isEqualToString:kJL_ENTITY_PAIR_FAIL] || [name isEqualToString:kFLT_BLE_PAIR_FAIL]) {
        /*--- 认证交互失败（含 JLHashHandler 超时返回失败） ---*/
        [self markInitFailedWithReason:@"设备认证失败"];
    } else if ([name isEqualToString:kJL_ENTITY_ERROR]) {
        /*--- 链路已连上，但认证阶段超过连接超时时间被主动断开 ---*/
        NSDictionary *dic = note.object;
        NSInteger code = [dic[kJL_ENTITY_KEY_CODE] integerValue];
        if (code == kJLEntityErrorCodePair) {
            [self markInitFailedWithReason:@"设备认证超时"];
        }
    }
}

-(void)noteBleDisconnected:(NSNotification *)note{
    /*--- 链路已断开，本次初始化不再做超时判定 ---*/
    [self stopDeviceInfoTimer];
}

#pragma mark - 设备初始化（cmdTargetFeature）

-(void)noteDeviceInfoStart:(NSNotification *)note{
    [self stopDeviceInfoTimer];
    deviceInfoTimer = [NSTimer scheduledTimerWithTimeInterval:kJLDeviceInfoTimeout
                                                       target:self
                                                     selector:@selector(deviceInfoTimeoutAction)
                                                     userInfo:nil
                                                      repeats:NO];
}

/// 设备初始化结果：cmdTargetFeature 有回调即视为初始化成功，失败或无回调（超时）视为初始化失败
-(void)noteDeviceInfoResult:(NSNotification *)note{
    [self stopDeviceInfoTimer];
    if ([note.object boolValue]) {
        [self clearInitFailed];
    } else {
        [self markInitFailedWithReason:@"设备信息获取失败"];
    }
}

-(void)deviceInfoTimeoutAction{
    deviceInfoTimer = nil;
    [self markInitFailedWithReason:@"cmdTargetFeature 无回调，初始化超时"];
}

-(void)stopDeviceInfoTimer{
    if (deviceInfoTimer) {
        [deviceInfoTimer invalidate];
        deviceInfoTimer = nil;
    }
}

-(void)markInitFailedWithReason:(NSString *)reason{
    if (bleInitFailed) return;
    bleInitFailed = YES;
    kJLLog(JLLOG_WARN, @"%@，升级页标记为初始化失败，请检查日志", reason);
    [[NSNotificationCenter defaultCenter] postNotificationName:JL_BLE_LINK_STATE_CHANGE object:nil];
}

-(void)clearInitFailed{
    if (!bleInitFailed) return;
    bleInitFailed = NO;
    [[NSNotificationCenter defaultCenter] postNotificationName:JL_BLE_LINK_STATE_CHANGE object:nil];
}

-(BOOL)handleBleInitFailed{
    return bleInitFailed;
}

-(void)handleResetBleInitFailed{
    [self stopDeviceInfoTimer];
    if (!bleInitFailed) return;
    bleInitFailed = NO;
    [[NSNotificationCenter defaultCenter] postNotificationName:JL_BLE_LINK_STATE_CHANGE object:nil];
}


- (void)setDelegate:(id<JLBleHandlDelegate>)delegate{
    _delegate = delegate;
    [JL_RunSDK sharedInstance].otaDelegate = self;
}

-(BOOL)isConnected{
    if([ToolsHelper isConnectBySDK]){
        JL_EntityM *entity = [JL_RunSDK sharedInstance].mBleEntityM;
        return entity.mIsAuth;
    }else{
        return [[JLBleManager sharedInstance] isConnected];
    }
}

-(BOOL)handleWeatherNeedUpdate{
    JL_OtaStatus upSt = JL_OtaStatusNormal;
    if([ToolsHelper isConnectBySDK]){
        JLModel_Device *model = [[[JL_RunSDK sharedInstance] mBleEntityM].mCmdManager outputDeviceModel];
        upSt = model.otaStatus;
    }else{
        
        upSt = userManager.otaManager.otaStatus;
    }
    if (upSt == JL_OtaStatusForce){
        return YES;
    }else{
        return NO;
    }
}

-(NSString *)handleDeviceNowUUID{
    if([ToolsHelper isConnectBySDK]){
        return [JL_RunSDK sharedInstance].mBleEntityM.mPeripheral.identifier.UUIDString;
    }else{
        return [JLBleManager sharedInstance].mBlePeripheral.identifier.UUIDString;
    }
}

-(BOOL)handleGetBleStatus{
    if([ToolsHelper isConnectBySDK]){
        if(sdkManager.bleManagerState == CBManagerStatePoweredOn)
            return YES;
        return NO;
    }else{
        if([JLBleManager sharedInstance].mBleManagerState == CBManagerStatePoweredOn)
            return YES;
        return NO;
    }
}

-(void)handleScanDevice{
    if([ToolsHelper isConnectBySDK]){
        [sdkManager scanStart];
        /*--- 系统已连接设备兼容：SDK 扫描开始后主动上抛一次系统已连设备（兼容不广播场景） ---*/
        [SDKBleHelper notifyConnectedPeripherals];
    }else{
        [userManager startScanBLE];
    }
}

-(void)handleStopScanDevice{
    if([ToolsHelper isConnectBySDK]){
        [sdkManager scanStop];
    }else{
        [userManager stopScanBLE];
    }
}

-(void)handleDisconnect{
//    if(![ToolsHelper isConnectBySDK]){
        JL_EntityM *entity = [[JL_RunSDK sharedInstance] mBleEntityM];
        [sdkManager disconnectEntity:entity Result:^(JL_EntityM_Status status) {
            
        }];
//    }else{
        [userManager disconnectBLE];
//    }
}

-(void)handleReconnectByMac{
    [self handleResetBleInitFailed];
    if([ToolsHelper isConnectBySDK]){
        kJLLog(JLLOG_DEBUG, @"---> OTA SDK 正在通过Mac Addr方式回连设备... %@", [JL_RunSDK sharedInstance].mBleEntityM.mBleAddr);
        [sdkManager scanStart];
    }else{
        
        kJLLog(JLLOG_DEBUG, @"---> OTA正在通过Mac Addr方式回连设备... %@", userManager.otaManager.bleAddr);
        [JLBleManager sharedInstance].lastBleMacAddress = userManager.otaManager.bleAddr;
        [[JLBleManager sharedInstance] startScanBLE];
    }
}

-(void)handleReconnectByUUID{
    [self handleResetBleInitFailed];
    if([ToolsHelper isConnectBySDK]){
        sdkManager.BLE_PAIR_ENABLE = [ToolsHelper isSupportPair];
        kJLLog(JLLOG_DEBUG, @"---> OTA SDK 正在回连设备... %@,%@", [JL_RunSDK sharedInstance].mBleEntityM.mItem, [JL_RunSDK sharedInstance].lastUUID);
        JL_EntityM *entity = [sdkManager makeEntityWithUUID:[JL_RunSDK sharedInstance].lastUUID];
        [sdkManager connectEntity:entity Result:^(JL_EntityM_Status status) {
        }];
    }else{
        kJLLog(JLLOG_DEBUG, @"---> OTA正在回连设备... %@,%@", [JLBleManager sharedInstance].mBlePeripheral.name,userManager.lastUUID);
        [userManager connectPeripheralWithUUID:userManager.lastUUID];
    }
}

-(void)handleConnectWithUUID:(NSString *)uuid{
    [self handleResetBleInitFailed];
    if([ToolsHelper isConnectBySDK]){
        [[JL_RunSDK sharedInstance] startLoopConnect:uuid];
    }else{
        [userManager connectPeripheralWithUUID:uuid];
    }
}



+(NSString *)deviceType{
    JL_DeviceType type = JL_DeviceTypeTradition;
    if([ToolsHelper isConnectBySDK]){
        type = [[JL_RunSDK sharedInstance] mBleEntityM].mType;
    }else{
        type = [[JLBleManager sharedInstance] currentEntity].mType;
    }
    switch (type) {
        case JL_DeviceTypeSoundBox:
            return @"sound box";
            break;
        case JL_DeviceTypeChargingBin:
            return @"charging box";
            break;
        case JL_DeviceTypeTWS:
            return @"TWS";
            break;
        case JL_DeviceTypeHeadset:
            return @"headset";
            break;
        case JL_DeviceTypeSoundCard:
            return @"sound card";
            break;
        case JL_DeviceTypeWatch:
            return @"watch";
        case JL_DeviceTypeTradition:
            return @"tradition";
            break;
    }
    return kJL_TXT("unKnow");
}



- (void)handleOtaFuncWithFilePath:(NSString *)otaFilePath{
    
    if([ToolsHelper isConnectBySDK]){
        [[JL_RunSDK sharedInstance] otaFuncWithFilePath:otaFilePath];
    }else{
        [[JLBleManager sharedInstance] otaFuncWithFilePath:otaFilePath];
    }
}



-(void)handleOtaCancelUpdate:(void(^)(JL_CMDStatus status))block{
    JL_EntityM * _Nullable entity;
    if([ToolsHelper isConnectBySDK]){
        entity = [[JL_RunSDK sharedInstance] mBleEntityM];
        if(entity){
            [entity.mCmdManager.mOTAManager cmdOTACancelResult:^(JL_CMDStatus status, uint8_t sn, NSData * _Nullable data) {
                block(status);
            }];
        }else{
            block(JL_CMDStatusFail);
        }
    }else{
       JLBleEntity * entity = [[JLBleManager sharedInstance] currentEntity];
        if(entity){

            [[JLBleManager sharedInstance] otaFuncCancel:^(uint8_t status) {
                block(status);
            }];
        }else{
            block(JL_CMDStatusFail);
        }
    }
   
}



- (void)otaProgressWithOtaResult:(JL_OTAResult)result withProgress:(float)progress {
    if([self.delegate respondsToSelector:@selector(otaProgressOtaResult:withProgress:)]){
        [self.delegate otaProgressOtaResult:result withProgress:progress];
    }
}




@end
