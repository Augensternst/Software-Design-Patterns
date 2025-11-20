#ifndef OUT_SCENE_BUILDER_H
#define OUT_SCENE_BUILDER_H

#include "cocos2d.h"
#include <vector>

class OutSceneBuilder {
    cocos2d::Scene* scene;
    cocos2d::Layer* currentLayer;
    cocos2d::Menu* currentMenu;
    int level_number = 3;
public:
    OutSceneBuilder();

    virtual ~OutSceneBuilder() {}

    cocos2d::Scene* OutSceneBuilder::getScene();

    cocos2d::Layer* OutSceneBuilder::getCurrentLayer();

    cocos2d::Menu* OutSceneBuilder::getCurrentMenu();

    // 构建场景的各部分
    OutSceneBuilder* buildBackground(const std::string& backgroundImage, const cocos2d::Vec2& position, int zPosition = 0);
    OutSceneBuilder* buildButtons(const std::string& normalImage, const std::string& selectedImage, const cocos2d::Vec2& position, const std::function<void(cocos2d::Ref*)>& callback);
    OutSceneBuilder* buildLabels(const std::string& text, const std::string& font, int fontSize, const cocos2d::Vec2& position, int zPosition);
    OutSceneBuilder* buildSwitch(const std::string& Image1, const std::string& Image2, const cocos2d::Vec2& position);
    //TBD
    OutSceneBuilder* buildLayer(const cocos2d::Vec2& position = cocos2d::Vec2::ZERO, int zOrder = 0);
    OutSceneBuilder* buildMenu(const cocos2d::Vec2& position = cocos2d::Vec2::ZERO, int zOrder = 1);
    OutSceneBuilder* buildMenuItem(const std::string& normalImage, const std::string& selectedImage, const cocos2d::Vec2& position, const std::function<void(cocos2d::Ref*)>& callback);
    OutSceneBuilder* buildTouchListener();
    
    // 获取构建完成的场景
    cocos2d::Vector<cocos2d::Node*> Build();
};

#endif // OUT_SCENE_BUILDER_H
