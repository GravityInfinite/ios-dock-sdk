#
# 发布用 Pod 模板：版本号 1.0.0 由发布流程替换（参考 GravityPostback-iOS/temp）。
#
Pod::Spec.new do |spec|
  spec.name         = "GravityDockSDK"
  spec.version      = "1.0.0"
  spec.summary      = "GravityDock 多渠道 SDK 的 iOS 实现。"
  spec.description  = "提供账号、支付、广告、统计上报的统一门面，并通过配置反射加载渠道模块。"
  spec.homepage     = "https://github.com/GravityInfinite/GravityDock"
  spec.license      = { :type => "MIT", :file => "LICENSE" }
  spec.author       = { "GravityEngine" => "pony@gravity-engine.com" }
  spec.source       = { :git => "https://github.com/GravityInfinite/GravityDock-iOS-SDK.git", :tag => spec.version.to_s }

  spec.platform     = :ios, "12.0"
  spec.swift_version = "5.0"
  spec.vendored_frameworks = "GravityDockSDK.xcframework"
  spec.libraries    = "c++"
  spec.requires_arc = true
end
