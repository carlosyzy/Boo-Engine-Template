# Boo-Engine 跨平台模板

把 Boo-Engine 引擎源码放到 `Common/engine/`，并把引擎的 `ai` 目录拷贝到 `Common/ai/`，然后使用 `Project/setting.json`、`Project/icon.png` 和 `Project/assets/` 配置项目。项目资源目录为 `BooTemplate`，桌面可执行目标为 `BEBooTemplate`。

| 平台 | 构建入口 | 编译与运行 |
| --- | --- | --- |
| macOS | `./macOS/build.sh` | 脚本编译、同步运行资源并启动 |
| Windows | `.\Windows\build.bat` | 脚本准备所选配置，再用 Visual Studio 编译运行 |
| Android | `./Android/build.sh` 或 `.\Android\build.bat` | 脚本准备源码链接、资源和图标，再用 Android Studio 编译运行 |
| HarmonyOS | `./HarmonyOS/build.sh` 或 `.\HarmonyOS\build.bat` | 脚本准备源码链接、资源和图标，再用 DevEco Studio 编译运行 |

各平台从 `Project/assets/ignore.json` 读取资源排除项。Windows 构建需要引擎提供 `Common/engine/libs/windows/vulkan/vulkan-1.dll`。

桌面版支持自定义复制项和打包。使用说明见 [macOS](macOS/README.md) 和 [Windows](Windows/README.md)。
