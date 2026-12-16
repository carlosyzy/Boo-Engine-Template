# 公共依赖

将 Boo-Engine 引擎源码放在 Common/engine 下，确保 Common/engine/CMakeLists.txt 存在。各平台构建脚本会从这里链接引擎。引擎源码作为外部依赖单独维护。

每次接入项目时，除引擎源码外，还必须把 Boo-Engine 的 ai 目录一并拷贝到 Common/ai 下。ai 目录是引擎的 AI 参考文档，只放在 Common 下即可，不需要链接到各平台目录。
