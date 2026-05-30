#include <iostream>
#include "boo.h"
#include "log.h"
#include "engine.h"
#include "platforms/macos/macos.h"
#include "src/launch.h"

int main()
{
    float mWidth = 414.0f;
    float mHeight = 730.0f;
    MacOS *macos = new MacOS(mWidth, mHeight);
    Boo::InitConfig config{};
    config.designWidth = 720;
    config.designHeight = 1280;
    config.fitMode = Boo::UIDesignFitMode::Width;
    Engine *engine = new Engine();
    engine->init(macos, config);
    Launch *launch = new Launch();
    launch->init();
    while (macos->isRunning())
    {
        macos->tick();
        engine->tick();
    }
    delete macos;
    macos = nullptr;
    delete engine;
    engine = nullptr;
    delete launch;
    launch = nullptr;
    return 0;
}