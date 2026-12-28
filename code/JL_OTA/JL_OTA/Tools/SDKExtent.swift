//
//  SDKExtent.swift
//  JL_OTA
//
//  Created by EzioChan on 2022/12/12.
//  Copyright © 2022 Zhuhia Jieli Technology. All rights reserved.
//

import Foundation
import JL_BLEKit
import UIKit

// MARK: - iOS 27 适配：Swift 侧统一窗口入口
// 新增代码请使用 UIWindow.jl_current()，不要直接读取 UIApplication.shared.windows / keyWindow
extension UIWindow {
    @objc static func jl_current() -> UIWindow? {
        return JLWindowHelper.currentWindow()
    }
}

