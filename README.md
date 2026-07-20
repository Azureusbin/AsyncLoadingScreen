# Personal Dev 分支改动

本分支基于上游 [AsyncLoadingScreen v1.6.2](https://github.com/truong-bui/AsyncLoadingScreen) 版本，额外增加了以下功能：

## 1. 设置面板中文化

所有项目设置面板中的显示文字已全面翻译为中文，包括：
- 分类标题（如 "Movies Settings" → "影片设置"）
- 属性悬停提示（tooltip）
- 枚举下拉选项（如 "Classic" → "经典布局"）
- 结构体面板标题

内部 C++ 变量名保持不变，不影响代码逻辑。

## 2. 加载完成后延迟关闭

新增 **Post Load Delay**（加载完成后延迟关闭）选项，位于 **影片设置** 分类下。

- 单位：秒，默认值 `0`（不延迟）
- 设为大于 0 的值时，加载画面在关卡加载完成后会额外停留指定秒数再关闭
- 内部通过 `FTSTicker` 实现，无需 World 上下文

## 3. 背景图片顺序轮播

在上游的随机切换背景功能基础上，新增了**顺序轮播**模式：

- **轮播背景图片**（`bUseImgSeq`）：开启后按顺序循环切换背景图（而非随机）
- **随机背景图**（`bRandom`）：仅控制首张图片是否随机选取
- **图片切换间隔**（`Interval`）：仅在轮播模式开启时显示（`EditConditionHides`）
- 使用 `FSoftObjectPath` 软引用加载图片，配合 `bPreloadBackgroundImages` 预加载机制解决独立运行模式下纹理加载过晚的问题
- 新增 `SBackgroundWidget::UpdateStyle()` 方法支持动态重载图片

## 相关文件

| 文件 | 改动内容 |
|------|---------|
| `LoadingScreenSettings.h` | 中文化 + PostLoadDelay + 轮播属性 |
| `AsyncLoadingScreen.h/.cpp` | PostLoadDelay ticker + 背景图片预加载方法 |
| `SBackgroundWidget.h/.cpp` | 顺序轮播逻辑 + UpdateStyle 方法 |
