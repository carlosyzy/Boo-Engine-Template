#include <native_window/external_window.h>
#include <thread>
#include "engine/engine.h"
#include "engine/boo.h"
#include "engine/log.h"
#include "engine/platforms/harmonyos/harmonyos.h"
#include "src/launch.h"
class BooEngineOHOS{
private:
    std::thread* _mThread;
    Engine* _mEngine;
    HarmonyOS *_mHarmonyOS;
    Launch *_mLaunch;
    bool _mInitialized;
    BooEngineOHOS(){
        
    }
    BooEngineOHOS(const BooEngineOHOS&) = delete;
    BooEngineOHOS& operator=(const BooEngineOHOS&) = delete;
    ~BooEngineOHOS(){
        
    }
    bool _engineInit(){
        try{
            this->_mEngine = new Engine();
            this->_mHarmonyOS=new HarmonyOS();
            Boo::InitConfig initConfig;
            initConfig.designWidth=720;
            initConfig.designHeight=1280;
            initConfig.fitMode=Boo::UIDesignFitMode::Width;
            this->_mEngine->init(this->_mHarmonyOS,initConfig);
            this->_mLaunch=new Launch();
            this->_mLaunch->init();
            return true;
        } catch (const std::exception &e)
        {
            LOGE("JNI:initialized Exception %s", e.what());
            return false;
        }
    }
public:
    static BooEngineOHOS& getInstance(){
        static BooEngineOHOS instance;
        return instance;
    }
    void Start(OHNativeWindow* window) {
       _mThread = new std::thread(&BooEngineOHOS::Run, this);
    }
    void resize(int width,int height){
        
    }
    void touch(float x,float y){
        
    }
    void resume(){
        
    }
    void pause(){
        
    }
    void stop(){
        
    }
    void Run(){
        this->_mInitialized=this->_engineInit();
    }
    
};