//
//  SettingTableViewCell.m
//  JL_OTA
//
//  Created by EzioChan on 2022/10/11.
//  Copyright © 2022 Zhuhia Jieli Technology. All rights reserved.
//

#import "SettingTableViewCell.h"
#import "JLBleHandler.h"
#import "ServiceUUIDInputVC.h"
#import "ToolsHelper.h"
#import "NavViewController.h"

@implementation SettingTableViewCell

- (void)awakeFromNib {
    [super awakeFromNib];
    // Initialization code
}
- (IBAction)switchChangeAction:(id)sender {
    BOOL bol = self.switchBtn.on;
    if ([self.saveKey isEqualToString:@"SupportPair"]) {
        /*--- 设备认证开关：改动前必须提示风险，设备端需同期支持 ---*/
        [self confirmSupportPairChange:bol];
        return;
    }
    if ([self.saveKey isEqualToString:@"GattOverEdr"]) {
        if (bol) {
            NSArray *uuids = [ToolsHelper getGattServuceUUIDs];
            ServiceUUIDInputVC *vc = [[ServiceUUIDInputVC alloc] initWithInitialUUIDs:uuids];
            vc.onSave = ^(NSArray<NSString *> *uuids) {
                [ToolsHelper setGattServuceUUIDs:uuids];
                self.switchBtn.on = YES;
                [ToolsHelper setGattOverEdr:YES];
            };
            vc.onCancel = ^{
                NSArray *uuids = [ToolsHelper getGattServuceUUIDs];
                if (uuids.count <= 0) {
                    self.switchBtn.on = NO;
                    UIAlertController *alert = [UIAlertController alertControllerWithTitle:kJL_TXT("gatt_uuid_error_title") message:kJL_TXT("gatt_uuid_error_message") preferredStyle:UIAlertControllerStyleAlert];
                    [alert addAction:[UIAlertAction actionWithTitle:kJL_TXT("ok_button") style:UIAlertActionStyleDefault handler:nil]];
                    [self.weakVc presentViewController:alert animated:YES completion:nil];
                    [ToolsHelper setGattOverEdr:NO];
                }
            };
            NavViewController *nav = [[NavViewController alloc] initWithRootViewController:vc];
            nav.modalPresentationStyle = UIModalPresentationFullScreen;
            [self.weakVc presentViewController:nav animated:YES completion:nil];

        }else{
            [ToolsHelper setGattOverEdr:bol];
        }
        [[NSNotificationCenter defaultCenter] postNotificationName:@"CHANGE_SWITCH_CELL" object:self.saveKey];
        return;
    }
    [[NSUserDefaults standardUserDefaults] setObject:[NSNumber numberWithBool:bol] forKey:self.saveKey];
    if([self.saveKey isEqualToString:@"ConnectBySDK"]){
        [[JLBleHandler share] handleDisconnect];
        [[NSNotificationCenter defaultCenter] postNotificationName:JL_BLE_CONNECTWAY_CHANGE object:nil];
    }
    [[NSNotificationCenter defaultCenter] postNotificationName:@"CHANGE_SWITCH_CELL" object:self.saveKey];
  
}

- (void)setSelected:(BOOL)selected animated:(BOOL)animated {
    [super setSelected:selected animated:animated];

    // Configure the view for the selected state
}

#pragma mark - 设备认证开关确认

/// 设备认证开关变更前弹窗告知风险：设备端固件必须同期支持对应认证方式，
/// 否则连接后认证/初始化失败，设备将无法升级。
- (void)confirmSupportPairChange:(BOOL)on {
    NSString *message = on ? kJL_TXT("device_pair_warning_on") : kJL_TXT("device_pair_warning_off");
    UIViewController *host = self.weakVc;
    if (host == nil) {
        /*--- 无宿主页面时保持原行为，避免开关失效 ---*/
        [[NSUserDefaults standardUserDefaults] setObject:[NSNumber numberWithBool:on] forKey:self.saveKey];
        [[NSNotificationCenter defaultCenter] postNotificationName:@"CHANGE_SWITCH_CELL" object:self.saveKey];
        return;
    }

    /*--- 先回滚开关，用户确认后再生效 ---*/
    BOOL original = !on;
    self.switchBtn.on = original;

    __weak typeof(self) weakSelf = self;
    UIAlertController *alert = [UIAlertController alertControllerWithTitle:kJL_TXT("device_pair")
                                                                   message:message
                                                            preferredStyle:UIAlertControllerStyleAlert];
    [alert addAction:[UIAlertAction actionWithTitle:kJL_TXT("cancel")
                                              style:UIAlertActionStyleCancel
                                            handler:^(UIAlertAction * _Nonnull action) {
        weakSelf.switchBtn.on = original;
    }]];
    [alert addAction:[UIAlertAction actionWithTitle:kJL_TXT("confirm")
                                              style:UIAlertActionStyleDefault
                                            handler:^(UIAlertAction * _Nonnull action) {
        weakSelf.switchBtn.on = on;
        [[NSUserDefaults standardUserDefaults] setObject:[NSNumber numberWithBool:on] forKey:weakSelf.saveKey];
        [[NSNotificationCenter defaultCenter] postNotificationName:@"CHANGE_SWITCH_CELL" object:weakSelf.saveKey];
    }]];
    [host presentViewController:alert animated:YES completion:nil];
}

@end
