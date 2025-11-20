#include "OutSceneBuilder.h"
#include "Setting.h"
#include "MenuScene.h"
USING_NS_CC;

Scene* Setting::createScene()//创建舞台
{
    return Setting::create();
}

// on "init" you need to initialize your instance
bool Setting::init()
{
    if (!Scene::init())
    {
        return false;
    }
    //获取分辨率（窗口大小）
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    OutSceneBuilder* builder = new OutSceneBuilder;
    //大背景
    builder = builder->buildBackground("/SettingScene/SettingBG1.png", Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y), 0);
    //提示
    builder = builder->buildBackground("/SettingScene/setting02-hd_0.PNG", Vec2(140 + visibleSize.width / 4 + origin.x, visibleSize.height * 0.7 + origin.y), 1);
    //音乐字样
    builder = builder->buildBackground("/SettingScene/setting02-hd_2.PNG", Vec2(350 + visibleSize.width / 4 + origin.x, visibleSize.height * 0.7 + origin.y), 1);
    //选项字样
    builder = builder->buildBackground("/SettingScene/setting02-hd_45.PNG", Vec2(visibleSize.width / 2 + origin.x, -25 + visibleSize.height + origin.y), 1);
    //文字描述
    builder = builder->buildLabels("ABOUT US", "fonts/Marker Felt.ttf", 26, Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y), 2);
    builder = builder->buildLabels("GongChenhao DuanPeiyi", "fonts/Marker Felt.ttf", 26, Vec2(visibleSize.width / 2 + origin.x, -60 + visibleSize.height / 2 + origin.y), 2);
    builder = builder->buildLabels(" ChenPubin  YangHenghe", "fonts/Marker Felt.ttf", 26, Vec2(visibleSize.width / 2 + origin.x, -60 + visibleSize.height / 2 + origin.y), 2);
    //to 主菜单
    builder = builder->buildButtons("/SettingScene/Btn_Return.PNG", "/SettingScene/Btn_ReturnLight.PNG",
              Vec2(0, visibleSize.height),
              CC_CALLBACK_1(Setting::toMenuScene, this));
    //音乐开关
    builder = builder->buildSwitch("/SettingScene/setting02-hd_15.PNG", "/SettingScene/setting02-hd_21.PNG", 
                                   Vec2(290 + visibleSize.width / 4 + origin.x, -20 + visibleSize.height * 0.7 + origin.y));
    //音效开关
    builder = builder->buildSwitch("/SettingScene/setting02-hd_6.PNG", "/SettingScene/setting02-hd_11.PNG",
                                   Vec2(80 + visibleSize.width / 4 + origin.x, -20 + visibleSize.height * 0.7 + origin.y));
    auto result = builder->Build();
    for (int i = 0; i < result.size(); i++) {
        this->addChild(result.at(0));
    }
    return true;
}


void Setting::toMenuScene(Ref* pSender)
{
    auto menuscene = MenuScene::createScene();
    //淡出，切换场景
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, menuscene));
}

void Setting::open_music(Ref* pSender) {
    /*return fun from AudioController*/
}
void Setting::close_music(Ref* pSender) {
    /*return fun from AudioController*/
}
void Setting::open_hit(Ref* pSender) {
    /*return fun from AudioController*/
}
void Setting::close_hit(Ref* pSender) {
    /*return fun from AudioController*/
}
