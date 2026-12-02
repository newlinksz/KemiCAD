# CLI 能力契约

自动转换在查询产品版本后，必须查询 `kemicad-cli version --format about`。产品版本相同不代表运行能力相同。

当前转换所需的声明为：

```
KemiCAD-Capabilities: env=kemicad-1;save=kemi-only-1;import=eda-project-1
```

- `env=kemicad-1`：配置、用户资料和缓存分别读取 `KEMICAD_CONFIG_HOME`、`KEMICAD_DOCUMENTS_HOME`、`KEMICAD_CACHE_HOME`，不读取对应的旧 `KICAD_*` 变量。配置目录追加品牌配置版本；资料、缓存目录追加 `KemiCAD` 和品牌配置版本。未设置覆盖时使用独立的品牌目录。
- `save=kemi-only-1`：原生持久输出使用 `.kemi_*` 格式与保存策略。
- `import=eda-project-1`：顶层 `import` 命令将受支持的外部 EDA 原理图、PCB 组装为 KemiCAD 工程。此项不声明 `.kicad_pro` 整工程迁移能力。

同一输出中的 `KemiCAD-Paths: {...}` 使用 JSON 显示实际解析的配置、资料、缓存目录，便于核对运行环境。路径诊断不会修改调用者的环境。

自动化消费者应逐项核对所需能力。缺失、不匹配或命令失败应拒绝运行；不能只凭版本号放行。支持外部 EDA 导入的消费者使用 `eda-project-1`，需要其他工程迁移能力的消费者应建立独立检查，不能混用。
