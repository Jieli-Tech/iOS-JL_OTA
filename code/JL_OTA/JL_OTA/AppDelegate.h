//
//  AppDelegate.h
//  JL_OTA
//
//  Created by 凌煊峰 on 2021/10/9.
//

#import <UIKit/UIKit.h>
#import <JL_BLEKit/JL_BLEKit.h>


@interface AppDelegate : UIResponder <UIApplicationDelegate>

@property(nonatomic, strong) UIWindow *window;

/// 由 SceneDelegate 在窗口创建后调用，选择根控制器
- (void)setupRootViewController;

/// 统一处理外部打开的文件链接（.ufw 等）
- (BOOL)handleOpenURL:(NSURL *)url;

@end

