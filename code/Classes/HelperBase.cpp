
#include"HelperBase.h"
#include"MenuScene.h"
USING_NS_CC;

HelperBase::HelperBase() {
    auto visibleSize = Director::getInstance()->getVisibleSize();  //获取分辨率（窗口大小）
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    OutSceneBuilder* builder = new OutSceneBuilder;
    //大背景
    builder = builder->buildBackground("/HelperScene/help_3-hd_bg.png", Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y), 0);
    //顶部装饰
    builder = builder->buildBackground("/HelperScene/help_1-hd_33.PNG", Vec2(visibleSize.width / 2 - 30 + origin.x, -28 + visibleSize.height + origin.y), 0);
    //底部装饰
    builder = builder->buildBackground("/HelperScene/help_1-hd_0.PNG", Vec2(origin.x + visibleSize.width / 2 + 13, origin.y + 35), 0);
    //to主菜单界面
    builder = builder->buildButtons("/HelperScene/help_1-hd_67.PNG", "/HelperScene/help_1-hd_38.PNG",
                                    Vec2(0, visibleSize.height),
                                    CC_CALLBACK_1(HelperBase::toMenuScene, this));
}

void HelperBase::toMenuScene(cocos2d::Ref* pSender)
{
    auto MenuScene = MenuScene::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, MenuScene));
}

cocos2d::Vector<cocos2d::Node*> HelperBase::Build() {
    return this->OutSceneBuilder::Build();
}