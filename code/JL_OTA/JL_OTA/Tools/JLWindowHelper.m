//
//  JLWindowHelper.m
//  JL_OTA
//

#import "JLWindowHelper.h"

@implementation JLWindowHelper

+ (nullable UIWindowScene *)currentWindowScene {
    UIApplication *application = [UIApplication sharedApplication];

    UIWindowScene *activeScene = nil;
    UIWindowScene *inactiveScene = nil;
    UIWindowScene *anyScene = nil;

    for (UIScene *scene in application.connectedScenes) {
        if (![scene isKindOfClass:[UIWindowScene class]]) {
            continue;
        }
        UIWindowScene *windowScene = (UIWindowScene *)scene;
        if (windowScene.activationState == UISceneActivationStateForegroundActive) {
            activeScene = windowScene;
            break;
        }
        if (windowScene.activationState == UISceneActivationStateForegroundInactive && inactiveScene == nil) {
            inactiveScene = windowScene;
        }
        if (anyScene == nil) {
            anyScene = windowScene;
        }
    }

    return activeScene ?: inactiveScene ?: anyScene;
}

+ (nullable UIWindow *)currentWindow {
    UIWindowScene *windowScene = [self currentWindowScene];

    if (@available(iOS 15.0, *)) {
        UIWindow *keyWindow = windowScene.keyWindow;
        if (keyWindow) {
            return keyWindow;
        }
    }

    for (UIWindow *window in windowScene.windows) {
        if (!window.isHidden) {
            return window;
        }
    }

    // 最后才回退到 AppDelegate.window（过渡期兼容）
    id delegate = [UIApplication sharedApplication].delegate;
    if ([delegate respondsToSelector:@selector(window)]) {
        return [delegate performSelector:@selector(window)];
    }
    return nil;
}

+ (CGRect)windowBounds {
    UIWindow *window = [self currentWindow];
    if (window) {
        return window.bounds;
    }
    UIWindowScene *windowScene = [self currentWindowScene];
    if (windowScene) {
        return windowScene.coordinateSpace.bounds;
    }
    return [UIScreen mainScreen].bounds;
}

+ (CGFloat)screenScale {
    UIWindow *window = [self currentWindow];
    if (window.windowScene.screen) {
        return window.windowScene.screen.scale;
    }
    return [UIScreen mainScreen].scale;
}

+ (UIEdgeInsets)safeAreaInsets {
    UIWindow *window = [self currentWindow];
    if (window) {
        return window.safeAreaInsets;
    }
    return UIEdgeInsetsZero;
}

+ (CGFloat)navBarHeight {
    return [self safeAreaInsets].top + 44.0;
}

@end
