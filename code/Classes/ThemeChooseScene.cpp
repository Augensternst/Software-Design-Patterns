#include "ThemeChooseScene.h"
#include "MenuScene.h"
#include "LevelSelectionScene.h"
#include "Helper.h"
USING_NS_CC;

/*创建场景*/
Scene* ThemeChooseScene::createScene()
{
    return ThemeChooseScene::create();
}

/*初始化场景*/
bool ThemeChooseScene::init()
{

    if (!Scene::init())  //初始化场景
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();  //获取分辨率（窗口大小）
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    OutSceneBuilder* builder = new OutSceneBuilder;
    //大背景
    builder = builder->buildBackground("/ThemeChooseScene/background.png", Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y), 0);
    //主题图片
    builder = builder->buildBackground("/ThemeChooseScene/map1.png", Vec2(origin.x + visibleSize.width / 2 + 10, origin.y + visibleSize.height / 2 - 30), 0);
    //to 主菜单
    builder = builder->buildButtons("/ThemeChooseScene/BackHome.png", "/ThemeChooseScene/BackHomeSelected.png",
                                    Vec2(origin.x + visibleSize.width * 0.05, origin.y + visibleSize.height * 0.95),
                                    CC_CALLBACK_1(ThemeChooseScene::toMenuscene, this));
    //to帮助界面
    builder = builder->buildButtons("/ThemeChooseScene/Helper.png", "/ThemeChooseScene/HelperSelected.png",
                                    Vec2(origin.x + visibleSize.width * 0.95, origin.y + visibleSize.height * 0.95),
                                    CC_CALLBACK_1(ThemeChooseScene::toHelper, this));

    auto result = builder->Build();
    for (int i = 0; i < result.size(); i++) {
        this->addChild(result.at(0));
    }
    return true;
}

void ThemeChooseScene::toHelper(cocos2d::Ref* pSender) 
{
    auto Helper = Helper::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, Helper));
}
void ThemeChooseScene::toMenuscene(Ref* pSender)
{
    auto menuscene = MenuScene::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, menuscene));
}