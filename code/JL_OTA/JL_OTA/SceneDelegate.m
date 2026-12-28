//
//  SceneDelegate.m
//  JL_OTA
//
//  iOS 27 适配：使用 iOS 27 SDK 构建后，未采用 UIScene 生命周期的 App 会直接启动失败。
//  窗口创建与根控制器选择从 AppDelegate 迁移到此处，AppDelegate 只保留与 UI 无关的初始化。
//

#import "SceneDelegate.h"
#import "AppDelegate.h"
#import "OpenShowView.h"

@implementation SceneDelegate

- (void)scene:(UIScene *)scene willConnectToSession:(UISceneSession *)session options:(UISceneConnectionOptions *)connectionOptions {
    if (![scene isKindOfClass:[UIWindowScene class]]) {
        return;
    }

    // TODO(iOS27): 人工确认产品是否保持单 Scene；若需多窗口（iPad），需扩大改造范围
    UIWindowScene *windowScene = (UIWindowScene *)scene;
    UIWindow *window = [[UIWindow alloc] initWithWindowScene:windowScene];
    window.frame = windowScene.coordinateSpace.bounds;
    self.window = window;

    AppDelegate *appDelegate = (AppDelegate *)[UIApplication sharedApplication].delegate;
    // 过渡期兼容：同步给旧的 AppDelegate.window 指针，已有业务代码可继续工作；
    // 新增代码请统一通过 JLWindowHelper 获取窗口。
    appDelegate.window = window;

    [appDelegate setupRootViewController];
    [window makeKeyAndVisible];

    /*--- 开屏动画：必须在 window 可见之后，否则取不到窗口 ---*/
    [OpenShowView startOpenAnimation];
}

- (void)sceneDidDisconnect:(UIScene *)scene {
    // Scene 被系统回收，可在此释放该 Scene 绑定的资源
}

- (void)sceneDidBecomeActive:(UIScene *)scene {
    // TODO(iOS27): 如有回连、状态检测、活跃通知等逻辑，从 applicationDidBecomeActive 迁移至此
}

- (void)sceneWillResignActive:(UIScene *)scene {
}

- (void)sceneWillEnterForeground:(UIScene *)scene {
}

- (void)sceneDidEnterBackground:(UIScene *)scene {
    // TODO(iOS27): 如有音频会话等后台逻辑，从 applicationDidEnterBackground 迁移至此
}

- (void)scene:(UIScene *)scene openURLContexts:(NSSet<UIOpenURLContext *> *)URLContexts {
    UIOpenURLContext *context = URLContexts.anyObject;
    if (context.URL == nil) {
        return;
    }

    AppDelegate *appDelegate = (AppDelegate *)[UIApplication sharedApplication].delegate;
    [appDelegate handleOpenURL:context.URL];
}

@end
