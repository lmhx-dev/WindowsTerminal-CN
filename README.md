# Windows Terminal 1.12 中文定制版

基于 [microsoft/terminal](https://github.com/microsoft/terminal) **v1.12.10732.0** 的定制构建，针对 **Windows 10 便携版（无 AppX 包身份）** 场景修复拖放失效，并完成完整中文化。

![版本](https://img.shields.io/badge/version-1.12.10732.0-blue)
![平台](https://img.shields.io/badge/platform-Windows%2010%2018362%2B%20%7C%2011-lightgrey)
![许可](https://img.shields.io/badge/license-MIT-green)

---

## 下载使用

**[⬇ 下载 WindowsTerminal.zip](https://github.com/lmhx-dev/WindowsTerminal-CN/releases/latest)**

1. 解压到任意目录（建议 `C:\WindowsTerminal`）
2. 双击 `WindowsTerminal.exe` 运行
3. 完成 —— 无需安装、无需注册表、无需 AppX

> 设置保存在 `%LOCALAPPDATA%\Microsoft\Windows Terminal\settings.json`。
> 重装系统前备份此文件，恢复后放回原位即可保留配置。

---

## 特性

### 1. 拖放修复

**问题**：原版 Windows Terminal 的拖放走 WinRT `DataView().GetStorageItemsAsync()`，
该 API 在**非打包（unpackaged）Win32 进程**中无法识别外部拖放数据
（`Contains(StorageItems)` 恒为 `false`），导致拖文件进终端时光标显示"禁止"。

对照：`cmd` / PowerShell 用传统 `WM_DROPFILES`，同一系统上完全正常
—— 说明不是权限或系统版本问题。

**修复**：改走原生 `WM_DROPFILES`（与 conhost 同一条路径），绕开 WinRT DataView。

```
IslandWindow (WM_DROPFILES)
  → AppHost::_FilesDropped
  → AppLogic::PasteDroppedFiles
  → TerminalPage::PasteDroppedFiles
  → TermControl::PasteText
  → ControlCore::PasteText → WritePastedText
```

**现在**：拖文件 / 文件夹进终端，路径自动填入（含空格自动加引号，多文件空格分隔）。

### 2. 完整中文化

**698 条 UI 文本，真实 UI 100% 汉化。**

| 来源 | 条数 |
|---|---|
| 官方 1.12 `resources.pri` 导出（`makepri dump`） | 267 |
| 自补（官方 SettingsEditor 几乎未翻译） | 408 |
| 未翻译（URL / .NET 设计器占位符，无需翻译） | 23 |

界面语言跟随系统区域设置，系统为中文即显示中文。

### 3. 关于对话框修正

| 项目 | 原显示 | 现显示 |
|---|---|---|
| 名称 | 终端（未打包） | **Windows 终端** |
| 版本 | 未知 | **1.12.10732.0** |

**版本号的坑**：`ApplicationVersion()` 编译在 `Microsoft.Terminal.Settings.Model.dll` 内，
通过 `wil::GetModuleInstanceHandle()` 读取**该 DLL 自身**的版本资源。
因此 `.rc` 必须加在这个 DLL 上 —— 加在 `WindowsTerminal.exe` 或 `TerminalApp.dll` 上都无效。

### 4. 正式版图标

`WindowsTerminal.rc` 原本按 `WT_BRANDING_*` 宏选择图标目录，品牌为空时走 `images-Dev`。
本构建去掉了条件编译，固定使用正式版图标（`res\terminal.ico`）。

### 5. 源码级优化

审查后修复 7 处：

| 文件 | 问题 | 类型 |
|---|---|---|
| `IslandWindow.cpp` | `WM_WINDOWPOSCHANGING` 缺 `break`，会落入托盘图标消息处理 | **真 Bug** |
| `IslandWindow.cpp` | `SetWindowRgn` 成功后 `unique_hrgn` 二次 `DeleteObject` | **GDI 双重释放** |
| `DxRenderer.cpp` | `_LoadPixelShaderFile` 用 `reserve` 当 `resize`，`ReadFile` 写入零长缓冲 | **未定义行为** |
| `DxRenderer.cpp` | `PrepareRenderInfo` 的 `_drawingContext` 未判空 | 健壮性 |
| `DxRenderer.cpp` | `_InvalidateRectangle` 只钳上界，负数会抛 `E_INVALIDARG` | 健壮性 |
| `CustomTextLayout.cpp` | `_ShapeGlyphRun` 每帧每字形运行拷贝整个 feature vector | 性能 |
| `TerminalPage.cpp` | `_compareSchemeNames` 每次比较分配两个 `std::wstring` | 性能 |

---

## 已知限制

- **Azure Cloud Shell 不可用** —— 其依赖 `cpprestsdk` 需要 boost 1.7x，与新版 vcpkg 提供的
  boost 1.92 不兼容（websocketpp 编译失败），故 `AzureConnection` 改为空实现，
  `IsAzureConnectionAvailable()` 恒返回 `false`。
- **包身份仍为 Dev** —— 清单保留 `Package-Dev.appxmanifest`（`A Lone Developer` 签名），
  因为 Release 清单需要微软签名。但显示名、图标、版本号均已改为正式版外观。

---

## 自行编译

### 环境要求

- **Visual Studio 2022 Community**（⚠️ Build Tools **不含** UWP 组件，无法构建）
  - 工作负载：`使用 C++ 的桌面开发` + `通用 Windows 平台开发`
  - 组件：`C++ (v143) 通用 Windows 平台工具`
- **Windows SDK 10.0.19041.0**
- **.NET SDK**（用于 `CascadiaPackage.wapproj` 生成 `resources.pri`）

### 构建步骤

```bat
git clone https://github.com/lmhx-dev/WindowsTerminal-CN.git
cd WindowsTerminal-CN
git submodule update --init --recursive

:: 按依赖顺序构建（顺序错了会报 MIDL2011 unresolved type）
set MSB="C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
set ARGS=-p:Configuration=Release -p:Platform=x64 -p:PgoTarget=false ^
         -p:SolutionDir="%CD%\" ^
         -p:WindowsTargetPlatformVersion=10.0.19041.0 ^
         -p:TargetPlatformVersion=10.0.19041.0

%MSB% src\cascadia\TerminalConnection\TerminalConnection.vcxproj %ARGS%
%MSB% src\cascadia\TerminalControl\dll\TerminalControl.vcxproj %ARGS%
%MSB% src\cascadia\TerminalSettingsModel\dll\Microsoft.Terminal.Settings.Model.vcxproj %ARGS%
%MSB% src\cascadia\TerminalSettingsEditor\Microsoft.Terminal.Settings.Editor.vcxproj %ARGS%
%MSB% src\cascadia\TerminalApp\TerminalAppLib.vcxproj %ARGS%
%MSB% src\cascadia\WindowsTerminal\WindowsTerminal.vcxproj %ARGS%

:: 生成 resources.pri（需 dotnet 在 PATH）
%MSB% src\cascadia\CascadiaPackage\CascadiaPackage.wapproj %ARGS% -p:BuildProjectReferences=true
```

产物在 `src\cascadia\CascadiaPackage\bin\x64\Release\`，**该目录即完整可运行包布局**。

> ⚠️ 只编 `WindowsTerminal.vcxproj` 得到的 exe 会立即崩溃（`0xC0000409`），
> 因为缺 `resources.pri`（XAML 资源索引）。必须编 `CascadiaPackage.wapproj`。

### 依赖说明

仓库内 `packages/` 下有两个手造的依赖桩（上游为微软内部 NuGet 包，公共源不可得）：

- `Microsoft.Internal.Windows.Terminal.ThemeHelpers.0.5.220218001/`
  —— 头文件 + targets 为手写；`.dll` / `.lib` 需从已安装的 Windows Terminal 中提取
  （`TerminalThemeHelpers.dll`，导出 `TerminalTrySetDarkTheme` /
  `TerminalTrySetTransparentBackground` / `TerminalIsSystemInDarkMode`）。
- `vcpkg-cpprestsdk.2.10.14/` —— 空 targets，仅用于满足项目文件的 Exists 检查。

测试项目（`Microsoft.Taef`）同样为私有包，构建时跳过，不影响主程序。

---

## 仓库结构

```
src/cascadia/                     Terminal 主源码
  WindowsTerminal/                主程序 + IslandWindow（拖放实现在此）
  TerminalApp/                    应用逻辑 + TerminalPage
  TerminalControl/                终端控件 + TermControl
  TerminalSettingsModel/          设置模型（版本号读取在此）
  */Resources/zh-CN/              中文资源（本仓库新增）
  */dll/*.rc                      版本资源（本仓库新增）

packages/                         手造依赖桩
```

---

## 相关文档

构建过程中的完整踩坑记录见 [`WindowsTerminal-定制构建报告.md`](WindowsTerminal-定制构建报告.md)。

---

## 许可

源代码遵循 [MIT License](LICENSE)，版权归 Microsoft Corporation 所有。
本仓库的修改部分同样以 MIT 许可发布。
