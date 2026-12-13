#include <iostream>
#include "boo.h"
#include "log.h"
#include "engine.h"
#include "core/platforms/macos/macos.h"
#include "src/launch.h"

int main()
{
    // 初始化引擎
    Engine *engine = new Engine("BooTemplate");
    // 初始化启动器
    Launch *launch = new Launch();
    // 初始化macOS平台
    MacOSConfig macosConfig{};
    macosConfig.title = "BooTemplate";
    macosConfig.icon = "icon.png";
    macosConfig.width = 315;
    macosConfig.height = 700;
    MacOS *macos = new MacOS(macosConfig);
    // 绑定平台
    engine->init(macos);
    macos->loop();
    return 0;
}