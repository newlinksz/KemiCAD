# KemiCAD 仓库与源码同步说明

最后更新：2026-12-02

## 1. 公开与上游仓库对应关系

| 位置 | 地址 | 分支 | 说明 |
|---|---|---|---|
| 公开开源仓（GitHub） | `https://github.com/newlinksz/KemiCAD.git` | `main` | KemiCAD GPL-3.0-or-later 公开源码发布仓 |
| 上游开源仓（只读参考） | `https://gitlab.com/kicad/code/kicad.git` | `master` / tag | KiCad 上游代码基线（禁止直接推送） |

## 2. 分支与发布规范

- 主开发分支为 `main`，避免在公共远端长期遗留临时开发分支。
- 所有向公开仓发布的快照必须保证：
  - 不包含内部构建产物、临时文件、凭据、密钥或内网环境信息；
  - 完整保留 `LICENSE`（GPL-3.0-or-later）与 `packaging/kemi/THIRD-PARTY-NOTICES.txt`；
  - 提交记录与发布版本严格一致，满足 GPL-3.0 对应源码分发要求。
