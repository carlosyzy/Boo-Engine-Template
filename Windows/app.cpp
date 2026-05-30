#include <iostream>
#include "boo.h"
#include "engine.h"
#include "platforms/windows/windows.h"
#include "src/launch.h"


int main()
{
    float mWidth = 414.0f;
    float mHeight = 730.0f;
    Windows *windows = new Windows(mWidth, mHeight);
    Boo::InitConfig config{};
    config.designWidth = 720;
    config.designHeight = 1280;
    config.fitMode = Boo::UIDesignFitMode::Width;
    Engine* engine = new Engine();
    engine->init(windows, config);
    Launch *launch = new Launch();
    launch->init();
    while (windows->isRunning())
	{
        windows->tick();
		engine->tick();
	}
    delete windows;
    windows = nullptr;
    delete engine;
    engine = nullptr;
    delete launch;
    launch = nullptr;
    return 0;
}
