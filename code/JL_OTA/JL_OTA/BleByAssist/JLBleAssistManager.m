//
//  JLBleAssistManager.m
//  JL_OTA
//
//  Created by 凌煊峰 on 2021/10/11.
//

#import "JLBleAssistManager.h"
#import "FittingView.h"

NSString *kFLT_BLE_FOUND        = @"FLT_BLE_FOUND";            //发现设备
NSString *kFLT_BLE_PAIRED       = @"FLT_BLE_PAIRED";           //BLE已配对
NSString *kFLT_BLE_CONNECTED    = @"FLT_BLE_CONNECTED";        //BLE已连接
NSString *kFLT_BLE_DISCONNECTED = @"FLT_BLE_DISCONNECTED";     //BLE断开连接

NSString *FLT_BLE_SERVICE = @"AE00"; //服务号
NSString *FLT_BLE_RCSP_W  = @"AE01"; //命令“写”通道
NSString *FLT_BLE_RCSP_R  = @"AE02"; //命令“读”通道


@interface JLBleAssistManager() <CBCentralManagerDelegate, CBPeripheralDelegate>

@property (strong, nonatomic) CBCentralManager *bleManager;

@property (strong, nonatomic) NSMutableArray<JLBleEntity *> *blePeripheralArr;
@property (strong, nonatomic) CBPeripheral *bleCurrentPeripheral;

@property (strong, nonatomic) NSString *selectedOtaFilePath;
@property (strong, nonatomic) NSString *connectByUUID;
@end

@implementation JLBleAssistManager

+ (instancetype)sharedInstance {
    static JLBleAssistManager *singleton = nil;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        singleton = [[self alloc] init];
    });
    return singleton;
}

- (instancetype)init {
    self = [super init];
    if (self) {
        _isFilter = YES;
        _isPaired = YES;
        
        _bleManager = [[CBCentralManager alloc] initWithDelegate:self queue:nil];
        
        /*--- JLSDK ADD ---*/
        _mAssist = [[JL_Assist alloc] init];
        _mAssist.mNeedPaired = _isPaired;             //是否需要握手配对
        /*--- 自定义配对码(16个字节配对码) ---*/
        //char pairkey[16] = {0x01,0x02,0x03,0x04,
        //                    0x01,0x02,0x03,0x04,
        //                    0x01,0x02,0x03,0x04,
        //                    0x01,0x02,0x03,0x04};
        //NSData *pairData = [NSData dataWithBytes:pairkey length:16];
        _mAssist.mPairKey    = nil;             //配对秘钥（或者自定义配对码pairData）
        _mAssist.mService    = FLT_BLE_SERVICE; //服务号
        _mAssist.mRcsp_W     = FLT_BLE_RCSP_W;  //特征「写」
        _mAssist.mRcsp_R     = FLT_BLE_RCSP_R;  //特征「读」
        _connectByUUID = nil;
    }
    return self;
}

- (void)setIsPaired:(BOOL)isPaired {
    self.mAssist.mNeedPaired = isPaired;
    _isPaired = isPaired;
}


#pragma mark - 扫描设备相关

#pragma mark 系统已连接设备兼容
/**
 *  将系统当前已连接（服务号 AE00）的设备合并进设备列表并置顶，
 *  逻辑同 JLBleManager.syncSystemConnectedPeripherals。
 */
- (void)syncSystemConnectedPeripherals {
    if (!_bleManager || _bleManager.state != CBManagerStatePoweredOn) return;

    NSArray<CBPeripheral *> *connectedList = [_bleManager retrieveConnectedPeripheralsWithServices:@[[CBUUID UUIDWithString:FLT_BLE_SERVICE]]];
    NSMutableSet<NSString *> *connectedUUIDs = [NSMutableSet set];
    for (CBPeripheral *pl in connectedList) {
        if (pl.identifier) [connectedUUIDs addObject:pl.identifier.UUIDString];
    }

    /*--- 清理：已不在系统连接中的“系统已连”旧条目（正在使用的 currentEntity 保留） ---*/
    NSMutableArray *toRemove = [NSMutableArray array];
    for (JLBleEntity *entity in _blePeripheralArr) {
        NSString *uuid = entity.mPeripheral.identifier.UUIDString;
        if (entity.isSystemConnected
            && entity != self.currentEntity
            && (uuid == nil || ![connectedUUIDs containsObject:uuid])) {
            [toRemove addObject:entity];
        }
    }
    [_blePeripheralArr removeObjectsInArray:toRemove];

    /*--- 置顶：倒序逐个插 0，保持系统返回顺序，且始终位于数组最前 ---*/
    for (CBPeripheral *pl in [connectedList reverseObjectEnumerator]) {
        JLBleEntity *existEntity = nil;
        for (JLBleEntity *entity in _blePeripheralArr) {
            if ([entity.mPeripheral.identifier.UUIDString isEqualToString:pl.identifier.UUIDString]) {
                existEntity = entity;
                break;
            }
        }
        if (existEntity) {
            [_blePeripheralArr removeObject:existEntity];
        }
        JLBleEntity *entity = existEntity;
        if (!entity) {
            entity = [JLBleEntity new];
            entity.mName = pl.name ?: @"Unknow";
            entity.mPeripheral = pl;
        }
        entity.isSystemConnected = YES;
        /*--- RSSI 置 0：真实广播 RSSI 均为负值，0 可保证上层按信号降序排序时固定排最前 ---*/
        entity.mRSSI = @(0);
        [_blePeripheralArr insertObject:entity atIndex:0];
    }
}

#pragma mark 开始扫描
- (void)startScanBLE {
    kJLLog(JLLOG_DEBUG, @"BLE ---> startScanBLE.");
    _blePeripheralArr = [NSMutableArray new];
    if (_bleManager) {
        if (_bleManager.state == CBManagerStatePoweredOn) {
            [_bleManager scanForPeripheralsWithServices:nil options:nil];
            /*--- 系统已连接设备兼容：合并后立即上抛一次，设备不广播也能出现在列表首位 ---*/
            [self syncSystemConnectedPeripherals];
            if (_blePeripheralArr.count > 0) {
                [[NSNotificationCenter defaultCenter] postNotificationName:kFLT_BLE_FOUND object:_blePeripheralArr];
            }
        } else {
            __weak typeof(self) weakSelf = self;
            dispatch_after(0.5, dispatch_get_main_queue(), ^{
                if (weakSelf.bleManager.state == CBManagerStatePoweredOn) {
                    [weakSelf.bleManager scanForPeripheralsWithServices:nil options:nil];
                    [weakSelf syncSystemConnectedPeripherals];
                    if (weakSelf.blePeripheralArr.count > 0) {
                        [[NSNotificationCenter defaultCenter] postNotificationName:kFLT_BLE_FOUND object:weakSelf.blePeripheralArr];
                    }
                }
            });
        }
    }
}

#pragma mark 停止扫描
- (void)stopScanBLE {
    if (_bleManager) [_bleManager stopScan];
}



#pragma mark - 蓝牙设备连接相关

#pragma mark 断开当前蓝牙设备连接
- (void)disconnectBLE {
    if (_bleCurrentPeripheral) {
        kJLLog(JLLOG_DEBUG, @"BLE --->To disconnectBLE.");
        [_bleManager cancelPeripheralConnection:_bleCurrentPeripheral];
        self.isConnected = false;
    }
}

#pragma mark 连接蓝牙设备

- (void)connectBLE:(CBPeripheral*)peripheral {
    if(_bleCurrentPeripheral){
        [_bleManager cancelPeripheralConnection:_bleCurrentPeripheral];
    }
    _bleCurrentPeripheral = peripheral;
    [_bleCurrentPeripheral setDelegate:self];
    [_bleManager connectPeripheral:_bleCurrentPeripheral options:@{CBConnectPeripheralOptionNotifyOnDisconnectionKey:@(YES)}];
    [_bleManager stopScan];

    kJLLog(JLLOG_DEBUG, @"BLE Connecting... Name ---> %@", peripheral.name);
}

- (void)connectPeripheralWithUUID:(NSString*)uuid {
    _connectByUUID = uuid;
    [self startScanBLE];
}

-(void)findHid:(NSString *)uuid{
    NSUUID *uuidNs = [[NSUUID alloc] initWithUUIDString:uuid];
    NSArray *array = [self.bleManager retrievePeripheralsWithIdentifiers:@[uuidNs]];
    
    for (CBPeripheral *cbp in array) {
        if([cbp.identifier.UUIDString isEqualToString:uuid]){
            kJLLog(JLLOG_DEBUG, @"reconnect:%@",cbp);
            [self connectBLE:cbp];
            break;
        }
    }
    
}

-(void)connectAction{
    
    if(self.connectByUUID == nil) return;
    
    NSArray *uuidArr = @[[[NSUUID alloc] initWithUUIDString:self.connectByUUID]];
    NSArray *phArr = [_bleManager retrievePeripheralsWithIdentifiers:uuidArr];//serviceUUID就是你首次连接配对的蓝牙

    if (phArr.count == 0) {
        return;
    }
    
    CBPeripheral* peripheral = phArr[0];
    
    if (phArr.firstObject && [phArr.firstObject state] != CBPeripheralStateConnected && [phArr.firstObject state] != CBPeripheralStateConnecting) {
        
        NSString *ble_name = peripheral.name;
        NSString *ble_uuid = peripheral.identifier.UUIDString;
        kJLLog(JLLOG_DEBUG, @"FLT Connecting(Last)... Name ---> %@ UUID:%@",ble_name,ble_uuid);
        
        _bleCurrentPeripheral = peripheral;
        [_bleCurrentPeripheral setDelegate:self];
        
        [_bleManager connectPeripheral:_bleCurrentPeripheral options:@{CBConnectPeripheralOptionNotifyOnDisconnectionKey:@(YES)}];
        _connectByUUID = nil;
    }
}

#pragma mark - CBCentralManagerDelegate

#pragma mark 蓝牙初始化 Callback
- (void)centralManagerDidUpdateState:(CBCentralManager *)central {
    
    _mBleManagerState = central.state;
    
    /*--- JLSDK ADD ---*/
    [self.mAssist assistUpdateState:central.state];
    
    if (_mBleManagerState != CBManagerStatePoweredOn) {
        self.mBlePeripheral = nil;
        self.blePeripheralArr = [NSMutableArray array];
    }
}

#pragma mark 发现设备
- (void)centralManager:(CBCentralManager *)central didDiscoverPeripheral:(CBPeripheral *)peripheral
     advertisementData:(NSDictionary<NSString *,id> *)advertisementData RSSI:(NSNumber *)RSSI {
    
    NSString *ble_name = advertisementData[@"kCBAdvDataLocalName"];
    NSData *ble_AD   = advertisementData[@"kCBAdvDataManufacturerData"];
    NSDictionary *info = [JL_BLEAction bluetoothKey_1:self.mAssist.mPairKey Filter:advertisementData];
    if (ble_name.length == 0) return;
    
    kJLLog(JLLOG_COMPLETE, @"发现 ----> NAME:%@ RSSI:%@ AD:%@", ble_name,RSSI,[ble_AD beHexStr]);
    
    NSString *key = [[FittingView getFitterKey] uppercaseString];
    if ([key isEqualToString:@""]) {
        [self addPeripheral:peripheral RSSI:RSSI Name:ble_name Info:info];
    }else{
        if ([[ble_name uppercaseString] rangeOfString:key].location == NSNotFound) {
            //
            kJLLog(JLLOG_DEBUG, @"过滤 ----> NAME:%@ RSSI:%@ AD:%@", ble_name,RSSI,[ble_AD beHexStr]);
        }else{
            [self addPeripheral:peripheral RSSI:RSSI Name:ble_name Info:info];
        }
    }

    /*--- 系统已连接设备兼容：上抛前同步，保证系统已连设备稳定在列表首位 ---*/
    [self syncSystemConnectedPeripherals];
    [[NSNotificationCenter defaultCenter] postNotificationName:kFLT_BLE_FOUND object:_blePeripheralArr];
    
    // ota升级过程，回连使用
    if ([JL_BLEAction otaBleMacAddress:self.lastBleMacAddress isEqualToCBAdvDataManufacturerData:ble_AD]) {
        [self connectBLE:peripheral];
    }
}

- (void)addPeripheral:(CBPeripheral*)peripheral RSSI:(NSNumber *)rssi Name:(NSString*)name Info:(NSDictionary*)info{
    int flag = 0;
    for (JLBleEntity *bleEntity in _blePeripheralArr) {
        CBPeripheral *info_pl = bleEntity.mPeripheral;
        NSString *info_uuid = info_pl.identifier.UUIDString;
        NSString *ble_uuid  = peripheral.identifier.UUIDString;
        if ([info_uuid isEqualToString:ble_uuid]) {
            bleEntity.mRSSI = rssi;
            flag = 1;
            break;
        }
    }
    if (flag == 0 && name.length > 0) {
        JLBleEntity *bleEntity = [JLBleEntity new];
        bleEntity.mName = name?:@"Unknow";
        bleEntity.mRSSI = rssi;
        bleEntity.mType = [info[@"TYPE"] intValue];
        bleEntity.edrMacAddress = info[@"EDR"];
        kJLLog(JLLOG_DEBUG, @"type:%d,name:%@",[info[@"TYPE"] intValue],name);
        bleEntity.mPeripheral = peripheral;
        [_blePeripheralArr addObject:bleEntity];
    }
    if(_connectByUUID && [peripheral.identifier.UUIDString isEqualToString:_connectByUUID]){
        [self stopScanBLE];
        [self connectAction];
    }
}

#pragma mark 设备连接回调
- (void)centralManager:(CBCentralManager *)central didConnectPeripheral:(CBPeripheral *)peripheral {
    kJLLog(JLLOG_DEBUG, @"BLE Connected ---> Device %@", peripheral.name);
    for (JLBleEntity *entity in self.blePeripheralArr) {
        if([entity.mPeripheral.identifier.UUIDString isEqualToString:peripheral.identifier.UUIDString]){
            self.currentEntity = entity;
            break;
        }
    }
    self.isConnected = YES;
    [[NSNotificationCenter defaultCenter] postNotificationName:kFLT_BLE_CONNECTED object:peripheral];
    // 连接成功后，查找服务
    [peripheral discoverServices:nil];
}

- (void)centralManager:(CBCentralManager *)central didFailToConnectPeripheral:(CBPeripheral *)peripheral error:(nullable NSError *)error {
    kJLLog(JLLOG_DEBUG, @"Err:BLE Connect FAIL ---> Device:%@ Error:%@",peripheral.name,[error description]);
}

#pragma mark 设备断开连接
- (void)centralManager:(CBCentralManager *)central didDisconnectPeripheral:(CBPeripheral *)peripheral error:(nullable NSError *)error {
    kJLLog(JLLOG_DEBUG, @"BLE Disconnect ---> Device %@ error:%d", peripheral.name, (int)error.code);
    self.mBlePeripheral = nil;
    
    /*--- JLSDK ADD ---*/
    [self.mAssist assistDisconnectPeripheral:peripheral];
    
    self.isConnected = NO;
    /*--- UI刷新，设备断开 ---*/
    [JL_Tools post:kFLT_BLE_DISCONNECTED Object:peripheral];
}

#pragma mark - CBPeripheralDelegate

#pragma mark 设备服务回调
- (void)peripheral:(CBPeripheral *)peripheral didDiscoverServices:(nullable NSError *)error {
    if (error) { kJLLog(JLLOG_DEBUG, @"Err: Discovered services fail."); return; }
    
    for (CBService *service in peripheral.services) {
        //如果我们知道要查询的特性的CBUUID，可以在参数一中传入CBUUID数组。
        //if ([service.UUID.UUIDString isEqual:FLT_BLE_SERVICE]) {
            kJLLog(JLLOG_DEBUG, @"BLE Service ---> %@", service.UUID.UUIDString);
            [peripheral discoverCharacteristics:nil forService:service];
            //break;
        //}
    }
}

#pragma mark 设备特征回调
- (void)peripheral:(CBPeripheral *)peripheral didDiscoverCharacteristicsForService:(CBService *)service error:(nullable NSError *)error {
    if (error) { kJLLog(JLLOG_DEBUG, @"Err: Discovered Characteristics fail."); return; }
    
    /*--- JLSDK ADD ---*/
    [self.mAssist assistDiscoverCharacteristicsForService:service Peripheral:peripheral];
}

#pragma mark 更新通知特征的状态
- (void)peripheral:(CBPeripheral *)peripheral didUpdateNotificationStateForCharacteristic:(nonnull CBCharacteristic *)characteristic error:(nullable NSError *)error {
    
    if (error) { kJLLog(JLLOG_DEBUG, @"Err: Update NotificationState For Characteristic fail."); return; }
    
    /*--- JLSDK ADD ---*/
    __weak typeof(self) weakSelf = self;
    [self.mAssist assistUpdateCharacteristic:characteristic Peripheral:peripheral Result:^(BOOL isPaired) {
        if (isPaired == YES) {
            weakSelf.lastUUID = peripheral.identifier.UUIDString;
            weakSelf.lastBleMacAddress = nil;
            weakSelf.mBlePeripheral = peripheral;
            /*--- UI配对成功 ---*/
            [JL_Tools post:kFLT_BLE_PAIRED Object:peripheral];
        } else {
            
            [weakSelf.bleManager cancelPeripheralConnection:peripheral];
        }
        weakSelf.isConnected = YES;
    }];
}

#pragma mark 设备返回的数据 GET
- (void)peripheral:(CBPeripheral *)peripheral didUpdateValueForCharacteristic:(CBCharacteristic *)characteristic error:(NSError *)error {
    if (error) { kJLLog(JLLOG_DEBUG, @"Err: receive data fail."); return; }

    /*--- JLSDK ADD ---*/
    [self.mAssist assistUpdateValueForCharacteristic:characteristic];
}


#pragma mark - 杰理蓝牙库OTA流程相关业务

/**
 *  获取已连接的蓝牙设备信息，这里如果上次设备升级没有成功，会要求执行otaFuncWithFilePath:强制升级
 */
- (void)getDeviceInfo:(GET_DEVICE_CALLBACK _Nonnull)callback {
    __weak typeof(self) weakSelf = self;
    kJLLog(JLLOG_DEBUG, @"getDeviceInfo:%d",__LINE__);
    /*--- 获取设备信息 ---*/
    [self.mAssist.mCmdManager cmdTargetFeatureResult:^(JL_CMDStatus status, uint8_t sn, NSData * _Nullable data) {
        kJLLog(JLLOG_DEBUG, @"getDeviceInfo:%d",__LINE__);
        if (status == JL_CMDStatusSuccess) {
            JLModel_Device *model = [weakSelf.mAssist.mCmdManager outputDeviceModel];
            JL_OtaStatus upSt = model.otaStatus;
            if (upSt == JL_OtaStatusForce) {
                kJLLog(JLLOG_DEBUG, @"---> 进入强制升级.");
                if (weakSelf.selectedOtaFilePath) {
                    [weakSelf otaFuncWithFilePath:weakSelf.selectedOtaFilePath];
                } else {
                    callback(true);
                }
                return;
            } else {
                if (model.otaHeadset == JL_OtaHeadsetYES) {
                    kJLLog(JLLOG_DEBUG, @"---> 进入强制升级: OTA另一只耳机.");
                    if (weakSelf.selectedOtaFilePath) {
                        [weakSelf otaFuncWithFilePath:weakSelf.selectedOtaFilePath];
                    } else {
                        callback(true);
                    }
                    return;
                }
            }
            kJLLog(JLLOG_DEBUG, @"---> 设备正常使用...");
            [JL_Tools mainTask:^{
                /*--- 获取公共信息 ---*/
                [weakSelf.mAssist.mCmdManager cmdGetSystemInfo:JL_FunctionCodeCOMMON Result:nil];
                callback(false);
            }];
        } else {
            kJLLog(JLLOG_DEBUG, @"---> ERROR：设备信息获取错误!");
        }
    }];
}

/**
 *  ota升级
 *  @param otaFilePath ota升级文件路径
 */
- (void)otaFuncWithFilePath:(NSString *)otaFilePath {
    kJLLog(JLLOG_DEBUG, @"current otaFilePath ---> %@", otaFilePath);
    self.selectedOtaFilePath = otaFilePath;
    NSData *otaData = [[NSData alloc] initWithContentsOfFile:otaFilePath];
    
    [JLBleAssistManager sharedInstance];
    JL_OTAManager *otaManager = self.mAssist.mCmdManager.mOTAManager;
    
    [otaManager cmdOTAData:otaData Result:^(JL_OTAResult result, float progress) {
        for (id<JLBleAssistManagerOtaDelegate> objc in self.delegates) {
            if([objc respondsToSelector:@selector(otaProgressWithOtaResult:withProgress:)]){
                [objc otaProgressWithOtaResult:result withProgress:progress];
            }
        }
        
    }];
}

@end





