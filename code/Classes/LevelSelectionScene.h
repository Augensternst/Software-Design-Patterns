
#ifndef __LEVELSELECTION_SCENE_H__
#define __LEVELSELECTION_SCENE_H__

#include "cocos2d.h"


class LevelSelectionScene : public cocos2d::Scene
{
public:

    //场景函数声明
    static cocos2d::Scene* createScene();
    //初始化函数声明
    virtual bool init();

    void LevelSelectionScene::toHelper(cocos2d::Ref* pSender);

    void LevelSelectionScene::toThemeChooseScene(cocos2d::Ref* pSender);
};


#endif // __LEVELSELECTION_SCENE_H__

