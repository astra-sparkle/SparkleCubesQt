# 显示预览（Display Preview）

`tests/display/` 是一个**持久化测试/预览脚本目录**，不修改 `src/`：

- `MockCoreClient.*`：实现 `CoreClient` 全部方法，返回虚构的软件包、更新、来源与插件数据，并模拟安装/卸载/更新操作。
- `preview_main.cpp`：复用真实的 `CoreBridge`、`ThemeManager`、列表模型和 QML 界面，仅将 `DbusCoreClient` 替换为 `MockCoreClient`。
- `run_preview.sh`：用系统 Qt6 与 g++ 编译到 `/tmp/sparkle-cubes-qt-preview-build` 并启动预览窗口；不会改动源码。

用法：

```bash
# 直接打开预览窗口（虚构数据）
tests/display/run_preview.sh

# 可选：指定页面/主题并保存截图
tests/display/run_preview.sh --page search --search firefox --screenshot /tmp/preview.png
tests/display/run_preview.sh --page settings --theme light --screenshot /tmp/preview-settings.png
```

预览环境中的版本显示为虚构值：前端 `0.1.0-preview`，Core `0.9.0-preview`。未完成的设置页仍显示原有占位内容。
