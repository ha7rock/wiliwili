# wiliwili · Apple tvOS 分支

[wiliwili](https://github.com/xfangfang/wiliwili) 的 **Apple TV（tvOS 14+）移植分支**。本 fork 的 `tvos` 分支在上游 v1.6.0 基础上进行独立开发，目标是让 wiliwili 成为 Apple TV 上完整可用的第三方 B 站客户端。

> 上游项目支持 PC 全平台、PSVita、PS4、Xbox 与 Nintendo Switch；tvOS 不在上游支持范围内（README 明确将 Apple 平台排除在移植讨论之外），故以独立分支形式维护。**日常使用请认准 `tvos` 分支**；`yoga` 分支保持与上游同步、不做修改。

## 当前状态

✅ **真机可日常使用**（Apple TV 4K + 蓝牙游戏手柄实测）：浏览 / 搜索 / 扫码登录 / 视频与弹幕播放 / 设置正常，App 图标与 Top Shelf 就位。

## 相对上游的改动（`tvos` 分支提交历史即完整变更记录）

| 提交 | 内容 |
|---|---|
| `tvos: enable compilable tvOS Xcode target` | 构建使能：CMake tvOS 分支、tvOS 专用 Info.plist、源码 `TVOS` 宏隔离（含修复上游 `ios_bundle` 调用参数错位） |
| `tvos: gamepad OSD input defaults` | 默认启用 TV 模式（自动全屏 + TV 版播放器 OSD） |
| `tvos: default 60fps render throttle` | 渲染循环限帧（tvOS 模拟器无 vsync 阻塞会空转 CPU 100%） |
| `tvos: config atomic write + crash-guard self-heal` | 配置原子写入 + 崩溃自愈（保登录态重置设置，杜绝崩溃后黑屏死循环） |
| `tvos: quitApp no-op` + submodule 指向 | 退出路径适配；borealis 子模块指向本账号 [borealis fork 的 tvos 分支](https://github.com/ha7rock/borealis/tree/tvos)（SDL 输入 hints + 顶层 B 键直接退出回主屏） |

全部 tvOS 逻辑以 `#if defined(TVOS)` 隔离，理论上不影响其他平台构建。

## 构建与安装

自动化构建流水线（GitHub Actions macOS runner，模拟器 / 真机双目标）与踩坑全记录在配套仓库：**[wiliwili-tvos-ci](https://github.com/ha7rock/wiliwili-tvos-ci)**。

本地构建要点：`git clone -b tvos --recursive` 本仓库；依赖 mpv/FFmpeg 使用 [MPVKit](https://github.com/mpvkit/MPVKit) 的 tvOS xcframework（22 个第三方静态库装配细节见 CI 仓库 docs）；真机安装需 Apple ID 开发者签名（免费账号可用，7 天重签），部署脚本见 CI 仓库 `scripts/deploy-tvos-device.sh`。

## Roadmap

- 手柄体验持续打磨（当前主要输入方式）
- Siri Remote 遥控器目前仅基础可用；原生遥控交互需重写表现层，暂列为远期独立课题
- 跟随上游版本 rebase

## 致谢与协议

感谢 [xfangfang](https://github.com/xfangfang) 与 wiliwili / [borealis](https://github.com/xfangfang/borealis) 全体贡献者——本分支的一切都建立在上游出色的跨平台架构之上；感谢 [MPVKit](https://github.com/mpvkit/MPVKit)、[blbl](https://github.com/cat3399/blbl)/BBLL（TV 交互设计参考）与 [bilibili-API-collect](https://github.com/SocialSisterYi/bilibili-API-collect) 社区。

协议与上游一致：**GPL-3.0**。本分支为 wiliwili 的衍生作品，完整对应源码即本仓库 `tvos` 分支。

原上游 README 见 [`yoga` 分支](https://github.com/ha7rock/wiliwili/blob/yoga/README.md)。
