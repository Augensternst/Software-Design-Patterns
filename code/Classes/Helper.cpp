#include "MenuScene.h"
#include "Helperb.h"
#include "Helpera.h"
#include "Helper.h"
#include"HelperBase.h"
USING_NS_CC;

/*创建场景*/
Scene* Helper::createScene()
{
    return Helper::create();
}

/*错误处理*/
static void problemLoading(const char* filename)
{
    printf("Error while loading: %s\n", filename);
    printf("Depending on how you compiled you might have to add 'Resources/' in front of filenames in Helper.cpp\n");
}


/*初始化场景*/
bool Helper::init()
{
    if (!Scene::init())  //初始化场景
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();  //获取分辨率（窗口大小）
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    HelperBase* builder = new HelperBase();
    //to第二个helper
    builder->buildButtons("/HelperScene/help_1-hd_71_normal.PNG", "/HelperScene/help_1-hd_71.PNG",
                          Vec2(visibleSize.width / 2 + origin.x, -20 + visibleSize.height + origin.y),
                          CC_CALLBACK_1(Helper::toHelper1, this));
    //to第三个helper
    builder->buildButtons("/HelperScene/help_1-hd_66_normal.PNG", "/HelperScene/help_1-hd_66.PNG",
                          Vec2(visibleSize.width / 2 + origin.x, -17 + visibleSize.height + origin.y),
                          CC_CALLBACK_1(Helper::toHelper2, this));
    //本页标题
    builder->buildBackground("/HelperScene/help_1-hd_33.PNG", Vec2(visibleSize.width / 2 + origin.x, -17 + visibleSize.height + origin.y), 0);

    // 创建展示层
    builder->buildLayer(Vec2::ZERO, 0);

    // 添加展示项 1
    builder->buildMenuItem(
        "/HelperScene/help_3-hd_1.png",
        "/HelperScene/help_3-hd_1.png",
        Vec2(origin.x + visibleSize.width / 2, origin.y + visibleSize.height / 2 + 30),
        [](Ref*) {}
    );

    builder->buildMenuItem(
        "/HelperScene/help_1-hd_73.PNG",
        "/HelperScene/help_1-hd_73.PNG",
        Vec2(origin.x + visibleSize.width / 2, origin.y + visibleSize.height / 2 - 160),
        [](Ref*) {}
    );

    // 添加展示项 2
    builder->buildMenuItem(
        "/HelperScene/help_3-hd_2.png",
        "/HelperScene/help_3-hd_2.png",
        Vec2(origin.x + visibleSize.width * 1.5, origin.y + visibleSize.height / 2 + 30),
        [](Ref*) {}
    );

    builder->buildMenuItem(
        "/HelperScene/help_1-hd_4.PNG",
        "/HelperScene/help_1-hd_4.PNG",
        Vec2(origin.x + visibleSize.width * 1.5, origin.y + visibleSize.height / 2 - 160),
        [](Ref*) {}
    );

    // 创建翻页按钮
    builder->buildMenuItem(
        "/MapChooseScene/LeftArrow.png",
        "/MapChooseScene/LeftArrowSelected.png",
        Vec2(origin.x + visibleSize.width * 0.04 + 5, origin.y + visibleSize.height / 2),
        [this, visibleSize](Ref*) {
            if (Chapter >= 1) {
                Chapter--;
                this->currentLayer->runAction(MoveBy::create(0.4, Vec2(visibleSize.width, 0)));
            }
        }
    );

    builder->buildMenuItem(
        "/MapChooseScene/RightArrow.png",
        "/MapChooseScene/RightArrowSelected.png",
        Vec2(origin.x + visibleSize.width * 0.96 - 5, origin.y + visibleSize.height / 2),
        [this, visibleSize](Ref*) {
            if (Chapter <= 2) {
                Chapter++;
                this->currentLayer->runAction(MoveBy::create(0.4, Vec2(-visibleSize.width, 0)));
            }
        }
    );

    // 添加滑动手势监听器
    builder->buildTouchListener();

    // 获取构建完成的节点并添加到当前场景
    auto nodes = builder->Build();
    for (auto node : nodes) {
        this->addChild(node);
    }
    return true;
}

void Helper::toHelper1(Ref* pSender)
{
    auto helper1 = Helpera::createScene();
    Director::getInstance()->replaceScene(helper1);
}
void Helper::toHelper2(Ref* pSender)
{
    auto helper = Helperb::createScene();
    Director::getInstance()->replaceScene(helper);
}

void Helper::toMenuScene(cocos2d::Ref* pSender) 
{
    auto MenuScene = MenuScene::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(0.5, MenuScene));
}

