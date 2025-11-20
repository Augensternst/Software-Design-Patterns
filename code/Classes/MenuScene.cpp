#include "OutSceneBuilder.h"
#include "MenuScene.h"
#include "ThemeChooseScene.h"
#include "Setting.h"
#include "Helper.h"
#include <string>
USING_NS_CC;

Scene* MenuScene::createScene()
{
    return MenuScene::create();
}

bool MenuScene::init()
{
    //初始化场景
    if (!Scene::init())  
    {
        return false;
    }

    //获取分辨率（窗口大小）
    auto visibleSize = Director::getInstance()->getVisibleSize();  
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    OutSceneBuilder* builder = new OutSceneBuilder;
    //大背景
    builder = builder->buildBackground("/MenuScene/mainbackground.png", Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y),0);
    //大云朵
    builder = builder->buildBackground("/MenuScene/bigcloud.png", Vec2(origin.x + 100, origin.y + visibleSize.height * 0.85), 1);
    //小云朵
    builder = builder->buildBackground("/MenuScene/smallcloud.png", Vec2(origin.x + 150, origin.y + visibleSize.height * 0.85), 2);
    //萝卜左叶子
    builder = builder->buildBackground("/MenuScene/leaf1.png", Vec2(origin.x + visibleSize.width / 2 - 60, origin.y / 2 + visibleSize.height / 2 + 130), 1);
    //萝卜右叶子
    builder = builder->buildBackground("/MenuScene/leaf2.png", Vec2(origin.x + visibleSize.width / 2 + 90, origin.y + visibleSize.height / 2 + 130), 1);
    //萝卜中叶子
    builder = builder->buildBackground("/MenuScene/leaf3.png", Vec2(origin.x + visibleSize.width / 2 + 10, origin.y + visibleSize.height / 2 + 160), 2);
    //萝卜
    builder = builder->buildBackground("/MenuScene/carrot.png", Vec2(origin.x + visibleSize.width / 2 + 10, origin.y + visibleSize.height / 2 + 40), 3);
    //标题
    builder = builder->buildBackground("/MenuScene/title.png", Vec2(origin.x + visibleSize.width / 2 + 35, origin.y + visibleSize.height / 2 - 40), 4);
    //怪物
    builder = builder->buildBackground("/MenuScene/monster.png", Vec2(origin.x + visibleSize.width / 5, origin.y + visibleSize.height * 0.8), 4);
    //to 冒险模式
    builder = builder->buildButtons("/MenuScene/AdventureModel.png", "/MenuScene/AdventureModelSelected.png", 
                                    Vec2(origin.x + visibleSize.width / 5, origin.y + visibleSize.height / 8), 
                                    CC_CALLBACK_1(MenuScene::toAdventure, this));
    //to BOSS模式
    builder = builder->buildButtons("/MenuScene/BossModel.png", "/MenuScene/BossModelSelected.png", 
                                    Vec2(origin.x + visibleSize.width / 2, origin.y + visibleSize.height / 8), 
                                    CC_CALLBACK_1(MenuScene::preparing, this));
    //to 怪物窝
    builder = builder->buildButtons("/MenuScene/MonsterNest.png", "/MenuScene/MonsterNestSelected.png",
                                    Vec2(origin.x + visibleSize.width / 5 * 4, origin.y + visibleSize.height / 8),
                                    CC_CALLBACK_1(MenuScene::preparing, this));
    //to 设置
    builder = builder->buildButtons("/MenuScene/Set.png", "/MenuScene/SetSelected.png",
                                    Vec2(origin.x + visibleSize.width / 5, origin.y + visibleSize.height / 3),
                                    CC_CALLBACK_1(MenuScene::toSetting, this));
    //to 帮助
    builder = builder->buildButtons("/MenuScene/Help.png", "/MenuScene/HelpSelected.png",
                                    Vec2(origin.x + visibleSize.width / 5 * 4, origin.y + visibleSize.height / 3),
                                    CC_CALLBACK_1(MenuScene::toHelper, this));
    auto nodes = builder->Build();
    for (auto node : nodes) {
        this->addChild(node);
    }
    return true;
}

void MenuScene::toAdventure(Ref* psender)
{
    auto ThemeChoose = ThemeChooseScene::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(1.0f, ThemeChoose));
}

void MenuScene::toSetting(Ref* psender)
{
    auto Setting = Setting::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, Setting));
}

void MenuScene::toHelper(Ref* psender)
{
    auto Helper = Helper::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, Helper));
}

void MenuScene::preparing(Ref* pSender) {
    // 获取屏幕的可见尺寸和原点
    auto visibleSize = Director::getInstance()->getVisibleSize();
    auto origin = Director::getInstance()->getVisibleOrigin();
    // 创建倒计时层
    auto countDownLayer = Layer::create();
    countDownLayer->setPosition(Vec2::ZERO);
    // 创建标签并配置属性
    auto word = Label::createWithTTF("UNFINISHED", "fonts/Marker Felt.ttf", 50);
    word->setTextColor(Color4B::WHITE);              // 设置文字颜色
    word->enableOutline(Color4B::BLACK, 1);          // 设置黑色描边
    word->setPosition(Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
    // 将标签添加到层
    countDownLayer->addChild(word);
    // 创建动作序列：延迟 1 秒后向上移动 500 像素
    countDownLayer->runAction(Sequence::create(
        DelayTime::create(1),
        MoveBy::create(1, Vec2(0, 500)),
        nullptr));
    // 将层添加到当前场景
    this->addChild(countDownLayer);
}


