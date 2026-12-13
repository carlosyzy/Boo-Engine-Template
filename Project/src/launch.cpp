#include "launch.h"
#include "boo.h"

Launch::Launch()
{
    Boo::event->on(Boo::EventEngine_Launch, [this]() { onLaunch(); });
}

Launch::~Launch() = default;

void Launch::onLaunch()
{
}
