# KemiCAD Microsoft Store 上架方案与准备清单（方案二：GPL-3.0 纯净开源版）

适用项目：`D:\KiCad`（KemiCAD）  
适用版本：`1.0.3` 及后续桌面版（Windows x64）  
更新日期：2026-12-02

---

## 一、路线拍板：GPL-3.0 纯净开源 Win32 `.exe` 安装包（NSIS）

已确定采用 **方案二：GPL-3.0 纯净开源合规方案（无授权、零遥测）** 发布 **`1.0.3`** 并上架 Microsoft Store：

- **完全移除客户端授权模块**：源码、CMake、`kemicad-cli`、NSIS 安装/卸载脚本与测试目录中的旧客户端授权校验模块已全部清除；所有桌面编辑器与 CLI 能力（含 `autoroute` 自动布线入口）均无条件开启，无需联网激活、无设备指纹采集、无任何远程校验或遥测上报。
- **版本升级至 `1.0.3`**：因公开开源仓 `https://github.com/newlinksz/KemiCAD` 已存在历史 `v1.0.2` tag 与既有 1.0.2 Release，且此前带授权 `1.0.2` 已签成品已独立归档，本次纯净开源版版本号统一升级为 **`1.0.3`**（对应公开仓目标版本 `v1.0.3` 与商店/CDN 新版本化直链）。
- **纯净开源发布与离线安装**：延续商业 EV 代码签名证书签名的 Win32 `.exe` 离线安装包（NSIS）上架路径，构建默认关闭更新检查（`-DKICAD_UPDATE_CHECK=OFF`）与崩溃上报（`-DKICAD_USE_SENTRY=OFF`）。
- **个人开发者账号与公开支持渠道**：本轮采用**个人 Microsoft Store 开发者账号**提交（对应合规说明与支持通道已核对），公开支持邮箱为 `taiyun.mo@gmail.com`。

### 当前工程、图标与工具链现状

- **全套 KemiCAD 官方视觉图标就位**：主程序 `kemicad.exe`、`kemicad-cli.exe`、NSIS 安装/卸载图标（`icon_kicad.ico`）、**5 个独立子编辑器**（`eeschema.exe`、`pcbnew.exe`、`gerbview.exe`、`pcb_calculator.exe`、`pl_editor.exe`）以及 **6 个文件类型关联图标**（`fileicon_project.ico`、`fileicon_schematic.ico`、`fileicon_pcb.ico`、`fileicon_symbol.ico`、`fileicon_footprint.ico`、`fileicon_worksheet.ico`）已全部采用 KemiCAD 官方蓝白橙配色与多尺寸（`16..256 px`）矢量重建 `.ico`；既有 `store-assets-1.0.2/` 下 `300x300` 商店图标可直接复用。
- **开源许可与第三方声明齐全**：安装包与 `dist\` 根目录同时分发 `LICENSE.txt`（GNU GPL-3.0）与 `THIRD-PARTY-NOTICES.txt`（完整收录 `KEMI-EDA-Libraries` 的 CC-BY-SA 4.0 + 例外条款四要素披露、仓库内 `thirdparty/` 及随 `dist\bin` 分发的全部 vcpkg 开源组件与微软可再分发运行库声明）。
- **版本信息与签名打包规范**：所有自编译 `.exe`/`.dll` 及安装包 `VersionInfo` 统一为 `CompanyName = 深圳新智联软件有限公司`、`FileVersion = 1.0.3`、`ProductVersion = 1.0.3`，打包前待签业务/三方 PE 与卸载器/安装包通过离线硬件令牌 GlobalSign EV 商业代码签名并保留微软原签运行库 DLL 原始字节与签名；此前带授权 `1.0.2` 已签成品已归档至独立档案目录。
- 本机已就绪打包与校验工具：`makensis.exe`（NSIS `3.10`）、`signtool.exe`（Windows SDK `10.0.26100.0` x64）与 `verify-installer.ps1`。

### Win32 `.exe` 路线与 MSIX 对比

| 对比维度 | **方案二：商业 EV 签名 Win32 `.exe`（已选定）** | **MSIX 打包** |
| --- | --- | --- |
| **开源与隐私合规** | 纯净 GPL-3.0 开源版，无授权校验、无遥测、自带 `LICENSE.txt` 与 `THIRD-PARTY-NOTICES.txt` | 同样需附带开源声明 |
| **代码签名证书** | 经硬件 USB Key GlobalSign EV 商业代码签名证书对内部未签 PE、`uninstall.exe` 与外层 `setup.exe` 执行三段式全链签名（保留微软已签名运行库 DLL 原签名） | 微软商店自动签名 |
| **安装包托管** | 使用公司全球加速 CDN **`https://cdn.newlink-sz.com`** 托管不可变版本化离线 `setup.exe` 直链 | 微软 CDN 托管 |
| **安装与权限** | 原生管理员安装（`Program Files\KemiCAD`），无需容器虚拟化路径改造 | 须处理容器路径与 `runFullTrust` 声明 |
| **静默认证要求** | 支持 `/S` 静默安装与静默卸载、无阻断弹窗、准确写入 Add/Remove Programs 注册表 | 容器原生安装卸载 |

---

## 二、纯开源化与打包链路落地摘要

1. **移除旧客户端授权模块与无条件放开功能**：
   - 删除原客户端授权模块、独立授权自测目录及 `license` CLI 子命令源码，移除 `common/pgm_base.cpp`、`kicad/kicad_cli.cpp`、`kicad/cli/command_api_server.cpp`、`kicad/cli/api_handler_autoroute.cpp`、`kicad/cli/command_pcb_autoroute.cpp` 与 `pcbnew/autorouter/autoroute_tool.cpp` 中的授权拦截；自动布线（`autoroute`）等全量功能无条件可用。
2. **NSIS 纯净安装与卸载规范（`packaging/kemi/kemi-eda.nsi`）**：
   - 安装 `bin\`、`share\`、`etc\`、`LICENSE.txt` 与 `THIRD-PARTY-NOTICES.txt`；彻底移除 `$APPDATA\KemiCAD\license`、`icacls` 与 `kemicad-cli.exe license` 调用，并在卸载与回滚段同步清理 `THIRD-PARTY-NOTICES.txt`。
   - 参数化 `VERSION`（`1.0.3`）、`VI_VERSION`（`1.0.3.0`）、`DIST`、`OUTDIR`、`SRCDIR`，支持 `!uninstfinalize` 卸载器签名钩子，规范写入 ARP（`DisplayName = "KemiCAD"`、`DisplayVersion`、`Publisher`、`EstimatedSize`、`URLInfoAbout`、`QuietUninstallString`）及 `App Paths`。
3. **三段式 EV 代码签名与归档工作流（`D:\KiCad\build\build-package.ps1`）**：
   - 构建产出未签安装包与 `pre-sign-manifest.json` / `sign-bundle.tar.gz` 后，在硬件令牌签名站依次签名：`dist\bin\`（含 `plugins\3d\`）内全部 `NotSigned` PE（跳过微软原签 DLL） -> NSIS 内嵌 `uninstall.exe`（`!uninstfinalize`） -> 外层 `KemiCAD-1.0.3-x64-setup.exe`，全链执行 `signtool verify /pa /all /v /tw` 复验。

---

## 三、Microsoft Store Win32 合规与隐私披露要点

1. **商业签名与托管链接要求**：
   - 安装包、`uninstall.exe` 与内部未签 PE 必须全部由受 Microsoft Trusted Root Program 信任的商业 EV CA 签名；禁止自签或遗漏 `uninstall.exe` 签名。
   - 完整离线安装包托管于 **`https://cdn.newlink-sz.com`** 不可变版本化 HTTPS 直链（例如 `KemiCAD-1.0.3-x64-setup.exe`），确保海外直连、准确 `Content-Length` 与 `Accept-Ranges` 断点续传，提交审核后不原地覆盖同 URL 文件。
2. **外部依赖与更新合规（Policy 10.2.4 & 10.2.2）**：
   - `dist\bin` 随附 `WebView2Loader.dll` 与 `Microsoft.Web.WebView2.Core.dll`；若用户系统未预装 Microsoft Edge WebView2 Runtime 或需额外 3D 模型库，应在商店应用描述中注明。
   - 发布构建关闭内置更新检查（`-DKICAD_UPDATE_CHECK=OFF`）与遥测（`-DKICAD_USE_SENTRY=OFF`），版本升级统一通过 Partner Center 提交新版本化链接。
3. **零遥测与隐私政策声明**：
   - KemiCAD 1.0.3 纯净开源版**不收集、不存储、也不传输任何个人身份信息、硬件指纹、IP/MAC 地址或使用遥测数据**，仅在本地读写用户项目及软件配置目录。
   - 公网 HTTPS 隐私政策页如实声明“零数据采集 / 无远程授权或遥测通信”，并公布支持联系邮箱 `taiyun.mo@gmail.com`。
4. **GPL-3.0 开源合规与品牌区分**：
   - 使用 KemiCAD 全套自有图标与品牌描述，在商店说明与安装包内明确标注“基于 KiCad 开源项目（GPL-3.0-or-later）开发”，提供完整第三方开源声明 `THIRD-PARTY-NOTICES.txt` 与公开源码仓库地址 `https://github.com/newlinksz/KemiCAD`（`v1.0.3`）。

---

## 四、上架前检查与准备清单

| 序号 | 检查事项 | 当前状态与说明 |
| --- | --- | --- |
| **1** | **纯净开源重编与本地冒烟** | 彻底移除客户端授权模块，版本升级至 `1.0.3`，补齐 5 子编辑器 + 6 文件类型 KemiCAD 图标与 `THIRD-PARTY-NOTICES.txt`（含元件库 CC-BY-SA 4.0 四要素），增量编译并完成 `check-install.ps1`、`--version`（`KemiCAD 1.0.3`）、`autoroute --check` 与 `verify-installer.ps1 -Mode NonElevatedSmoke` 验收。 |
| **2** | **商业 EV 代码签名（硬件 USB Key）** | 已生成 `kemicad-1.0.3-pure-oss-pre-sign-manifest.json` 与 `kemicad-1.0.3-pure-oss-sign-bundle.tar.gz`，待送硬件令牌签名站对纯净开源版执行三段式 EV 重签与 `signtool verify /pa /all /v /tw` 复验。 |
| **3** | **公开仓同步与 `v1.0.3` 源码对齐** | 私有仓先行提交并验证；待重签验收完成后，由主协调者统一将脱敏纯净开源代码树快照同步至公开仓 `https://github.com/newlinksz/KemiCAD` 并发布 `v1.0.3`（GPL-3.0 对应源码）。 |
| **4** | **安装包 CDN 不可变直链** | 重签完成后将纯净开源版 `KemiCAD-1.0.3-x64-setup.exe` 上传至 `https://cdn.newlink-sz.com` 不可变直链并校验海外下载与 SHA-256。 |
| **5** | **个人 Microsoft Store 开发者账号与提审材料** | 使用个人 Microsoft Store 开发者账号在 Partner Center 提交应用 `KemiCAD`（版本 `1.0.3`）：配置公开支持邮箱 `taiyun.mo@gmail.com`、零数据采集 HTTPS 隐私政策链接、既有 `store-assets-1.0.2/` 300x300 商店图标、`>= 1366x768` 实机截图、中英文详情、IARC 分级，并在独立干净 Windows 10/11 虚拟机完成 `/S` 提权安装卸载复测。 |

---

## 五、Win32 `.exe` 提交流程速查与审核说明模板

### 1. 提交流程速查

1. 使用硬件令牌对 `kemicad-1.0.3-pure-oss-sign-bundle.tar.gz` 执行三段式 EV 代码签名并产出重签版 `KemiCAD-1.0.3-x64-setup.exe`。
2. 在独立干净 Windows 10/11 测试机执行提权实装验收：`KemiCAD-1.0.3-x64-setup.exe /S` 退出码 `0`、检查主程序与 5 个子编辑器图标及 `THIRD-PARTY-NOTICES.txt` / `LICENSE.txt`、核验版本 `1.0.3` 后执行 `"C:\Program Files\KemiCAD\uninstall.exe" /S` 干净卸载。
3. 上传重签安装包至 `https://cdn.newlink-sz.com` 不可变直链并验证海外边缘下载。
4. 同步公开仓 `https://github.com/newlinksz/KemiCAD` 代码快照（对应 `v1.0.3` GPL-3.0 源码）。
5. 在个人 Microsoft Store Partner Center 提交 Win32 安装包直链、`/S` 静默参数、隐私政策 URL 与支持邮箱 `taiyun.mo@gmail.com`，附带下方英文审核说明。

### 2. 认证说明 `Notes for certification`（参考英文模板）

> 1. KemiCAD 1.0.3 is an open-source derivative Win32 desktop EDA distribution based on the KiCad project (licensed under GNU GPL-3.0-or-later). Source repository: https://github.com/newlinksz/KemiCAD (tag v1.0.3)
> 2. Installer behavior: The EV-signed NSIS installer supports silent installation via `/S` (no interactive dialogs or user prompts) and silent uninstallation via the registered `QuietUninstallString` (`"...\uninstall.exe" /S`).
> 3. Offline & zero-telemetry operation: No user sign-in, license activation, or network connection is required. KemiCAD collects no telemetry or personal data. Launch KemiCAD from the Start menu and open or create a project to test schematic capture, PCB layout, 3D preview, and Gerber export.
> 4. Third-party notices and dependencies: Full GPL-3.0 license (`LICENSE.txt`) and third-party attributions (`THIRD-PARTY-NOTICES.txt`) are installed in the application root directory. WebView-based components use Microsoft Edge WebView2 Runtime if available on the system.
> 5. Support contact: taiyun.mo@gmail.com
