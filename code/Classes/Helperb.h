
#ifndef __HELPERB_SCENE_H__
#define __HELPERB_SCENE_H__

#include "cocos2d.h"



class Helperb : public cocos2d::Scene
{
private:
    int Chapter = 0;
    cocos2d::Layer* currentLayer;
    cocos2d::Menu* currentMenu;
public:

    //场景函数声明
    static cocos2d::Scene* createScene();

    //初始化函数声明
    virtual bool init();

    void Helperb::toHelper(Ref* pSender);
    void Helperb::toHelper1(Ref* pSender);
    void Helperb::toMenuScene(Ref* pSender);

};


#endif // __HELPERB_H__
