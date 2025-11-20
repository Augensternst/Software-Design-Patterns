#pragma once
#ifndef __MAPCHOOSE_SCENE_H__
#define __MAPCHOOSE_SCENE_H__

#include "cocos2d.h"


class ThemeChooseScene : public cocos2d::Scene
{
public:

    //场景函数声明
    static cocos2d::Scene* createScene();
    //初始化函数声明
    virtual bool init();
    //去帮助界面
    void toHelper(cocos2d::Ref* pSender);
    //返回主菜单
    void toMenuscene(cocos2d::Ref* pSender);
};


#endif // __MAPCHOOSE_H__

