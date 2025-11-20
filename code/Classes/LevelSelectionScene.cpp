#include "LevelSelectionScene.h"
#include "ThemeChooseScene.h"
#include "Helper.h"
#include "OutSceneBuilder.h"
USING_NS_CC;

/*创建场景*/
Scene* LevelSelectionScene::createScene()
{
    return LevelSelectionScene::create();
}

/*初始化场景*/
bool LevelSelectionScene::init()
{
    if (!Scene::init())  //初始化场景
    {
        return false;
    }
    //获取分辨率（窗口大小）
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    OutSceneBuilder* builder = new OutSceneBuilder;
    //大背景
    builder = builder->buildBackground("/LevelSelectionScene/background.png", Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y), 0);
    //to帮助界面
    builder = builder->buildButtons("/MenuScene/AdventureModel.png", "/MenuScene/AdventureModelSelected.png",
        Vec2(origin.x + visibleSize.width * 0.95, origin.y + visibleSize.height * 0.95),
        CC_CALLBACK_1(LevelSelectionScene::toHelper, this));
    //to主题选择界面
    builder = builder->buildButtons("/MenuScene/AdventureModel.png", "/MenuScene/AdventureModelSelected.png",
        Vec2(origin.x + visibleSize.width * 0.95, origin.y + visibleSize.height * 0.95),
        CC_CALLBACK_1(LevelSelectionScene::toThemeChooseScene, this));

    // 创建层1
    builder->buildLayer(Vec2::ZERO, 0)
        // 创建菜单并添加到层1
        ->buildMenu(Vec2::ZERO, 1)
        // 创建第一关菜单项
        ->buildMenuItem("/LevelSelectionScene/Level1.png", "/LevelSelectionScene/Level1.png",
            Vec2(origin.x + visibleSize.width * 0.5, origin.y + visibleSize.height * 0.53),
            [this](Ref* psender) {
                //auto Level1 = Scene1::createScene();
                //Director::getInstance()->replaceScene(TransitionFade::create(1.0f, Level1));
            })
        // 创建第二关菜单项
        ->buildMenuItem("/LevelSelectionScene/Level2.png", "/LevelSelectionScene/Level2.png",
            Vec2(origin.x + visibleSize.width * 1.05, origin.y + visibleSize.height * 0.53),
            [this](Ref* psender) {
                // 如果第二关未完成，可以保持注释
                // auto Level2 = Scene2::createScene();
                // Director::getInstance()->replaceScene(TransitionFade::create(1.0f, Level2));
            })
            // 创建第三关菜单项
        ->buildMenuItem("/LevelSelectionScene/Level3.png", "/LevelSelectionScene/Level3.png",
            Vec2(origin.x + visibleSize.width * 1.6, origin.y + visibleSize.height * 0.53),
            [this](Ref* psender) {
                // 如果第三关未完成，可以保持注释
                // auto Level3 = Scene3::createScene();
                // Director::getInstance()->replaceScene(TransitionFade::create(1.0f, Level3));
            });

    // 构建触摸事件监听器
    builder->buildTouchListener();

    // 获取构建完成的节点并添加到当前场景
    auto nodes = builder->Build();
    for (auto node : nodes) {
        this->addChild(node);
    }
    return true;
}



void LevelSelectionScene::toHelper(cocos2d::Ref* pSender) {
    auto Helper = Helper::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, Helper));
}

void LevelSelectionScene::toThemeChooseScene(cocos2d::Ref* pSender) {
    auto themechoosescene = ThemeChooseScene::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, themechoosescene));
}
