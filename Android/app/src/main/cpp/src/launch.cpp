#include "launch.h"
#include "boo.h"
#include "log.h"

Launch::Launch() {}
Launch::~Launch() {}

void Launch::init()
{
    Boo::event->on(Boo::EventEngine_Launch, [this]() {
        this->onLaunch();
    });
    // Boo::profiler->openDebug();
    Boo::profiler->closeDebug();
    Boo::game->setFrameRate(60);
}

void Launch::onLaunch()
{
    LOGI("Launch::onLaunch");

}
