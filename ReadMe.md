# Ditto-RAB — Windows 11 Fluent UI 分支

本仓库基于 [sabrogden/Ditto](https://github.com/sabrogden/Ditto) 修改（当前分支：`feat/win11-ui`），主要针对原版界面进行 **Windows 11 Fluent 风格深度重做**，在保持原有剪贴板功能与旧主题兼容的前提下，提升视觉一致性、清晰度与现代交互体验。

### 主要改动内容

- **Windows 11 公共样式与原生窗框 (`src/Win11Style.h/.cpp`)**
  - 动态调用 `dwmapi.dll` 与 `uxtheme.dll`，启用 Win11 圆角窗口、深浅色标题栏、1px 主题边框与深色滚动条主题。
  - 优先采用 `Segoe UI Variable Display` / `Segoe UI Variable Text` 字体（缺失时自动回退 `Segoe UI`）。
  - 新增 GDI+ 抗锯齿圆角绘图工具与全矢量 Fluent 图标（关闭、折叠、最小化/最大化/还原、搜索、文件夹、更多、返回、设置等），适配深浅色主题与任意 DPI。
- **Fluent 主题系统与预设 (`src/Theme.h/.cpp`, `Debug/Themes/Win11Light.xml`, `Debug/Themes/Win11Dark.xml`)**
  - 新增 `Win11Light` 与 `Win11Dark` 两套预设主题，并在代码中内置默认回退配色。
  - 支持读取 Windows 10/11 系统强调色（`AccentColor`），跟随系统深色模式时默认启用 `Win11Dark`。
  - 扩展悬停背景、卡片边框、辅助文字色、分隔线、搜索框背景/边框、标题栏按钮悬停色与圆角半径等主题字段，并兼容原有 XML 主题文件。
- **无缝标题栏与按钮交互 (`src/DittoWindow.h/.cpp`, `src/WndEx.h/.cpp`)**
  - 统一标题栏底色，移除原版 2px 硬边与双色拼接，改为 1px 细腻分隔线 + DWM 原生圆角阴影。
  - 修复原版标题栏按钮悬停失效问题，补充 `WM_NCMOUSELEAVE` 清理与统一坐标命中计算。
  - 标题栏按钮升级为矢量图标 + 圆角悬停底色（关闭按钮悬停采用 Win11 红色 `#C42B1C` 白叉）。
- **卡片式剪贴板列表 (`src/QListCtrl.h/.cpp`)**
  - 列表项改为带间距与 1px 细边框的圆角卡片，使用行级双缓冲绘制并支持鼠标悬停高亮。
  - 选中项左侧增加 Win11 垂直圆角强调色指示条；失焦时切换为柔和中性色。
  - 1–0 快捷粘贴编号升级为圆角键帽徽章；已粘贴标记改为精致圆点；颜色代码色块与图片缩略图增加圆角/细边框。
  - 修复单行文本垂直居中与末尾省略显示（`DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS`）。
- **搜索框、工具栏与主窗口 (`src/SymbolEdit.h/.cpp`, `src/GdipButton.h/.cpp`, `src/QPasteWnd.cpp`, `src/GroupTree.cpp`)**
  - 搜索框重绘为 Win11 圆角输入框，内置左侧搜索图标、底部 2px 强调色焦点条、右侧矢量清除/历史按钮及悬停高亮，占位符改用常规 Fluent 字体并移除 500ms 延迟重绘。
  - 工具栏按钮（分组、返回、更多、预览设置）切换为主题感知的矢量图标模式，支持即时主题刷新。
  - 优化底栏与分组面包屑间距，增加 1px 分隔线；刷新主题时同步更新 DWM 窗框、深色滚动条与子控件颜色。
- **悬浮细长胶囊滚动条与预览浮窗 (`src/ModernScrollBar.h/.cpp`, `src/ToolTipEx.h/.cpp`)**
  - 滚动条升级为 3px 细胶囊滑块（悬停/拖动展开至 6px），支持动态上下边距对齐底栏。
  - 预览浮窗同步 Win11 圆角窗框、深色滚动条与主题配色，底部信息栏增加 1px 分隔线与矢量设置按钮，搜索高亮跟随主题强调色。
- **GitHub Actions 云端编译 (`.github/workflows/build-win11.yml`)**
  - 推送到 `feat/win11-ui` 或手动触发即可在 `windows-latest` 上编译 `Release x64`，并将 `Ditto.exe`、`ICU_Loader.dll`、`Addins\DittoUtil.dll` 与 `Themes\*.xml` 打包为产物 **`Ditto-Win11-x64`** 供直接下载。

> **使用提示**：可在 **选项 → 常规 / 快速粘贴 → 主题** 中选择 `Win11Light` 或 `Win11Dark`（默认跟随系统深浅色与强调色）；将标题栏位置设为 **顶部（Top）** 可获得最贴合 Windows 11 的观感。

---

# [Ditto - Clipboard Manager](https://github.com/sabrogden/Ditto/releases/download/3.25.113.0/DittoSetup_3_25_113_0.exe)

![GitHub Downloads (all assets, latest release)](https://img.shields.io/github/downloads/sabrogden/Ditto/latest/total) ![GitHub commits since latest release](https://img.shields.io/github/commits-since/sabrogden/Ditto/latest) ![GitHub contributors](https://img.shields.io/github/contributors/sabrogden/Ditto)



[Help/Wiki](https://github.com/sabrogden/Ditto/wiki)&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;[Forums](https://github.com/sabrogden/Ditto/issues)&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;[Donate](https://www.paypal.com/donate/?item_name=Donation+to+Ditto&cmd=_donations&business=sabrogden%40gmail.com&Z3JncnB0=)&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;[Beta](https://ditto-cp.sourceforge.io/beta/)&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;[Source](https://github.com/sabrogden/Ditto)&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;[History](https://github.com/sabrogden/Ditto/releases)

Ditto is an extension to the standard windows clipboard. It saves each item placed on the clipboard allowing you access to any of those items at a later time. Ditto allows you to save any type of information that can be put on the clipboard, text, images, html, custom formats.


1. [Installer](https://github.com/sabrogden/Ditto/releases/download/3.25.113.0/DittoSetup_3_25_113_0.exe)
2. [Portable](https://github.com/sabrogden/Ditto/releases/download/3.25.113.0/DittoPortable_3_25_113_0.zip)
3. [Chocolatey](https://chocolatey.org/packages/ditto/3.23.124.0) choco install ditto
4. [Chocolatey Portable](https://chocolatey.org/packages/ditto.portable/3.23.124.0) choco install ditto.portable
5. [Winget](https://winget.run/pkg/Ditto/Ditto) winget install -e --id Ditto.Ditto
6. [Windows Store App](https://www.microsoft.com/en-us/store/p/ditto-cp/9nblggh3zbjq)  


## Basic Usage

1. Run Ditto
2. Copy things to the clipboard, e.g. using Ctrl-C with text selected in a text editor.
3. Open Ditto by clicking its icon in the system tray or by pressing its Hot Key which defaults to Ctrl + ` – i.e. hold down Ctrl and press the back-quote (tilde ~) key.
4. Double click or press enter on the item to paste it to the previous window.

## Local First
- No login
- No cloud
- No telemetry

## Windows Code-Signing Policy
Free code signing on Windows binaries provided by SignPath.io, certificate by SignPath Foundation.
<br>
<br>

<img src="ditto.gif">

