
#ifndef __HELPER_SCENE_H__
#define __HELPER_SCENE_H__

#include "cocos2d.h"

class Helper : public cocos2d::Scene
{
    int Chapter = 0;
    cocos2d::Layer* currentLayer;
    cocos2d::Menu* currentMenu;
public:
    //场景函数声明
    static cocos2d::Scene* createScene();

    //初始化函数声明
    virtual bool init();

    void Helper::toHelper1(Ref* pSender);
    void Helper::toHelper2(Ref* pSender);
    void Helper::toMenuScene(Ref* pSender);
};

#endif // __HELPER_H__

