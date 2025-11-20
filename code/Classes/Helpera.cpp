#include "MenuScene.h"
#include "Helperb.h"
#include "Helpera.h"
#include "Helper.h"
#include"HelperBase.h"
USING_NS_CC;

/*创建场景*/
Scene* Helpera::createScene()
{
    return Helpera::create();
}

/*初始化场景*/
bool Helpera::init()
{
    if (!Scene::init())  //初始化场景
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();  //获取分辨率（窗口大小）
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    HelperBase* builder = new HelperBase();
    //to第一个helper
    builder->buildButtons("/HelperScene/help_1-hd_71_normal.PNG", "/HelperScene/help_1-hd_71.PNG",
        Vec2(visibleSize.width / 2 + origin.x, -20 + visibleSize.height + origin.y),
        CC_CALLBACK_1(Helpera::toHelper, this));
    //to第三个helper
    builder->buildButtons("/HelperScene/help_1-hd_66_normal.PNG", "/HelperScene/help_1-hd_66.PNG",
        Vec2(visibleSize.width / 2 + origin.x, -17 + visibleSize.height + origin.y),
        CC_CALLBACK_1(Helpera::toHelper2, this));
    //本页标题
    builder->buildBackground("/HelperScene/help_1-hd_71.PNG", Vec2(visibleSize.width / 2 + origin.x, -28 + visibleSize.height + origin.y), 0);
    //本页展示
    builder->buildBackground("/HelperScene/help_3-hd_monster.png", Vec2(visibleSize.width / 2 + origin.x, -90 + visibleSize.height + origin.y), 0);
    //相关文字的图片
    builder->buildBackground("/HelperScene/help_1-hd_29.PNG", Vec2(-155 + visibleSize.width / 2 + origin.x, -92 + visibleSize.height / 2 + origin.y), 0);
    builder->buildBackground("/HelperScene/help_1-hd_29.PNG", Vec2(138 + visibleSize.width / 2 + origin.x, -92 + visibleSize.height / 2 + origin.y), 1);
    builder->buildBackground("/HelperScene/help_1-hd_3.PNG", Vec2(-155 + visibleSize.width / 2 + origin.x, -139 + visibleSize.height / 2 + origin.y), 1);
    builder->buildBackground("/HelperScene/help_1-hd_3.PNG", Vec2(138 + visibleSize.width / 2 + origin.x, -139 + visibleSize.height / 2 + origin.y), 1);

    // 获取构建完成的节点并添加到当前场景
    auto nodes = builder->Build();
    for (auto node : nodes) {
        this->addChild(node);
    }
    return true;
}

void Helpera::toHelper(Ref* pSender)
{
    auto helper = Helper::createScene();
    Director::getInstance()->replaceScene(helper);
}

void Helpera::toHelper2(Ref* pSender)
{
    auto helper = Helperb::createScene();
    Director::getInstance()->replaceScene( helper);
}

void Helpera::toMenuScene(cocos2d::Ref* pSender) 
{
    auto MenuScene = MenuScene::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, MenuScene));
}

