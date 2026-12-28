//
//  JLWindowHelper.h
//  JL_OTA
//
//  iOS 27 适配：窗口、Scene、Safe Area 的统一访问入口。
//  新增代码禁止直接读取 keyWindow / delegate.window / UIScreen.main。
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface JLWindowHelper : NSObject

/// 当前前台活跃 Scene 对应的 keyWindow；无 Scene 时回退到 AppDelegate.window
+ (nullable UIWindow *)currentWindow;

/// 当前前台活跃的 UIWindowScene；无活跃 Scene 时取首个已连接的 Scene
+ (nullable UIWindowScene *)currentWindowScene;

/// 当前窗口 bounds；窗口尚未创建时回退到 Scene / 屏幕 bounds
+ (CGRect)windowBounds;

/// 当前窗口所在屏幕的 scale
+ (CGFloat)screenScale;

/// 当前窗口的 Safe Area Insets
+ (UIEdgeInsets)safeAreaInsets;

/// 状态栏 + 导航栏高度（替代旧的 kJL_HeightNavBar 直读 delegate.window）
+ (CGFloat)navBarHeight;

@end

NS_ASSUME_NONNULL_END
