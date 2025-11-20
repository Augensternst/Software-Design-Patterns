#include "MenuScene.h"
#include "Helperb.h"
#include "Helpera.h"
#include "Helper.h"
#include "HelperBase.h"
USING_NS_CC;

/*创建场景*/
Scene* Helperb::createScene()
{
    return Helperb::create();
}

/*错误处理*/
static void problemLoading(const char* filename)
{
    printf("Error while loading: %s\n", filename);
    printf("Depending on how you compiled you might have to add 'Resources/' in front of filenames in Helper.cpp\n");
}

/*初始化场景*/
bool Helperb::init()
{
    if (!Scene::init())  //初始化场景
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();  //获取分辨率（窗口大小）
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    HelperBase* builder = new HelperBase();
    //to第一个helper
    builder->buildButtons("/HelperScene/help_1-hd_33_normal.PNG", "/HelperScene/help_1-hd_33.PNG",
                          Vec2(visibleSize.width / 2 + origin.x, -17 + visibleSize.height + origin.y),
                          CC_CALLBACK_1(Helperb::toHelper, this));
    //to第二个helper
    builder->buildButtons("/HelperScene/help_1-hd_71_normal.PNG", "/HelperScene/help_1-hd_71.PNG",
                          Vec2(visibleSize.width / 2 + origin.x, -20 + visibleSize.height + origin.y),
                          CC_CALLBACK_1(Helperb::toHelper1, this));
    //本页标题
    builder->buildBackground("/HelperScene/help_1-hd_66.PNG", Vec2(visibleSize.width / 2 + origin.x, -28 + visibleSize.height + origin.y), 0);

    // 创建地图所在的层
    builder->buildLayer(Vec2::ZERO, 0);

    // 添加地图按键到层
    builder->buildMenuItem(
        "/HelperScene/tower_1.png",
        "/HelperScene/tower_1.png",
        Vec2(origin.x + visibleSize.width / 2, origin.y + visibleSize.height / 2 + 10),
        [this](Ref*) {}
    );

    builder->buildMenuItem(
        "/HelperScene/tower_2.png",
        "/HelperScene/tower_2.png",
        Vec2(origin.x + visibleSize.width / 2 * 3, origin.y + visibleSize.height / 2 + 10),
        [this](Ref*) {}
    );

    builder->buildMenuItem(
        "/HelperScene/tower_4.png",
        "/HelperScene/tower_4.png",
        Vec2(origin.x + visibleSize.width / 2 * 5, origin.y + visibleSize.height / 2 + 10),
        [this](Ref*) {}
    );

    // 添加翻页按钮
    builder->buildMenuItem(
        "/MapChooseScene/LeftArrow.png",
        "/MapChooseScene/LeftArrowSelected.png",
        Vec2(origin.x + visibleSize.width * 0.04 + 5, origin.y + visibleSize.height / 2),
        [this, visibleSize](Ref*) {
            if (Chapter >= 1) {
                Chapter--;
                currentLayer->runAction(MoveBy::create(0.4, Vec2(visibleSize.width, 0)));
            }
        }
    );

    builder->buildMenuItem(
        "/MapChooseScene/RightArrow.png",
        "/MapChooseScene/RightArrowSelected.png",
        Vec2(origin.x + visibleSize.width * 0.96 - 5, origin.y + visibleSize.height / 2),
        [this, visibleSize](Ref*) {
            if (Chapter <= 1) {
                Chapter++;
                currentLayer->runAction(MoveBy::create(0.4, Vec2(-visibleSize.width, 0)));
            }
        }
    );
    
    // 获取构建完成的节点并添加到当前场景
    auto nodes = builder->Build();
    for (auto node : nodes) {
        this->addChild(node);
    }
    return true;
}

void Helperb::toHelper(Ref* pSender)
{
    auto helper = Helper::createScene();
    Director::getInstance()->replaceScene(helper);
}
void Helperb::toHelper1(Ref* pSender)
{
    auto helper = Helpera::createScene();
    Director::getInstance()->replaceScene( helper);
}

void Helperb::toMenuScene(cocos2d::Ref* pSender)
{
    auto MenuScene = MenuScene::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, MenuScene));
}