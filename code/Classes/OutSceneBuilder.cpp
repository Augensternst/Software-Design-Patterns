
#include"OutSceneBuilder.h"
USING_NS_CC;

OutSceneBuilder::OutSceneBuilder() {
	scene = Scene::create();
	currentLayer = nullptr;
	currentMenu = nullptr;
}

cocos2d::Scene* OutSceneBuilder::getScene()
{
    return scene;
}

cocos2d::Layer* OutSceneBuilder::getCurrentLayer()
{
    return currentLayer;
}
cocos2d::Menu* OutSceneBuilder::getCurrentMenu()
{
    return currentMenu;
}

// 构建场景的各部分
OutSceneBuilder* OutSceneBuilder::buildBackground(const std::string& backgroundImage, const cocos2d::Vec2& position, int zPosition)
{
	//设置背景
	auto Background = Sprite::create(backgroundImage);
	if (Background == nullptr){   //找不到该图片
		return this;
	}
	else{
		Background->setPosition(position);
		this->scene->addChild(Background, zPosition);
		return this;
	}
}

OutSceneBuilder* OutSceneBuilder::buildButtons(const std::string& normalImage, const std::string& selectedImage, const cocos2d::Vec2& position, const std::function<void(cocos2d::Ref*)>& callback)
{ 
	//设置按键
	//auto Set_Item = MenuItemImage::create("/MenuScene/Set.png", "/MenuScene/SetSelected.png", CC_CALLBACK_1(MenuScene::goto_setting, this));
	auto button = cocos2d::MenuItemImage::create(normalImage, selectedImage, callback);
	if (button == nullptr) {
		return this;
	}
	else {
		button->setPosition(position);
		auto menu = cocos2d::Menu::create(button, nullptr);
		menu->setPosition(cocos2d::Vec2::ZERO);
		scene->addChild(menu);
		return this;
	}
}

OutSceneBuilder* OutSceneBuilder::buildLabels(const std::string& text, const std::string& font, int fontSize, const cocos2d::Vec2& position, int zPosition)
{ 
	auto label = cocos2d::Label::createWithTTF(text, font, fontSize);
	label->setPosition(position);
	scene->addChild(label);
	return this;
}

OutSceneBuilder* OutSceneBuilder::buildSwitch(const std::string& Image1, const std::string& Image2, const cocos2d::Vec2& position) 
{
	//设置背景
	auto Switch = Sprite::create(Image2);
	if (Switch == nullptr) {   //找不到该图片
		return this;
	}
	else {
		Switch->setPosition(position);
		this->scene->addChild(Switch);
		return this;
	}
}


OutSceneBuilder* OutSceneBuilder::buildLayer(const cocos2d::Vec2& position, int zOrder) {
    auto layer = Layer::create();
    layer->setPosition(position);
    scene->addChild(layer, zOrder);
    this->currentLayer = layer; // 设置当前层，便于后续添加菜单或其他节点
    return this;
}

OutSceneBuilder* OutSceneBuilder::buildMenu(const cocos2d::Vec2& position, int zOrder) {
    if (currentLayer == nullptr) {
        // 如果没有创建层，则创建一个默认层
        buildLayer();
    }
    auto menu = Menu::create();
    menu->setPosition(position);
    currentLayer->addChild(menu, zOrder);
    this->currentMenu = menu; // 设置当前菜单，便于后续添加菜单项
    return this;
}

OutSceneBuilder* OutSceneBuilder::buildMenuItem(const std::string& normalImage, const std::string& selectedImage, const cocos2d::Vec2& position, const std::function<void(cocos2d::Ref*)>& callback) {
    if (currentMenu == nullptr) {
        // 如果没有创建菜单，则创建一个默认菜单
        buildMenu();
    }
    auto menuItem = MenuItemImage::create(normalImage, selectedImage, callback);
    if (menuItem != nullptr) {
        menuItem->setPosition(position);
        currentMenu->addChild(menuItem);
    }
    return this;
}

OutSceneBuilder* OutSceneBuilder::buildTouchListener() {
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    cocos2d::Layer* targetLayer = this->currentLayer;
    int levelNumber = this->level_number;
    auto listener = EventListenerTouchOneByOne::create();
    listener->onTouchBegan = [targetLayer](Touch* touch, Event* event) -> bool {
        return true;
    };

    listener->onTouchMoved = [targetLayer](Touch* touch, Event* event) {
        float distance = touch->getLocation().x - touch->getPreviousLocation().x;
        targetLayer->setPositionX(targetLayer->getPositionX() + distance);
    };

    listener->onTouchEnded = [=](Touch* touch, Event* event) {
        float distance = touch->getLocation().x - touch->getStartLocation().x;

        if (distance > visibleSize.width / 4) {  // 向左划页
            if (level_number >= 2) {
                level_number--;
                targetLayer->runAction(MoveTo::create(0.2, Vec2(origin.x - visibleSize.width * (0.55f * level_number - 0.55f), 0)));
            }
            else {
                targetLayer->runAction(MoveTo::create(0.2, Vec2(0, 0)));
                // 播放音效
            }
        }
        else if (distance < -visibleSize.width / 4) { // 向右划页
            if (level_number <= 2) {
                level_number++;
                targetLayer->runAction(MoveTo::create(0.2, Vec2(origin.x - visibleSize.width * (0.55f * level_number - 0.55f), 0)));
            }
            else {
                targetLayer->runAction(MoveTo::create(0.2, Vec2(origin.x - visibleSize.width * 1.1f, 0)));
                // 播放音效
            }
        }
        else { // 取消翻页
            targetLayer->runAction(MoveTo::create(0.2, Vec2(origin.x - visibleSize.width * (0.55f * level_number - 0.55f), 0)));
        }
    };

    Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, targetLayer);
    return this;
}



cocos2d::Vector<cocos2d::Node*> OutSceneBuilder::Build()
{ 
	return OutSceneBuilder::scene->getChildren();
}