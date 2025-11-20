#pragma once

#ifndef __MENU_SCENE_H__
#define __MENU_SCENE_H__

#include "cocos2d.h"
#include "OutSceneBuilder.h"

class MenuScene :public cocos2d::Scene
{
public:
    static Scene* MenuScene::createScene();    //创建场景

    virtual bool init();                //初始化函数声明
     
    void toSetting(Ref* pSender);   //去设置界面

    void toHelper(Ref* pSender);   //去帮助界面

    void toAdventure(Ref* psender);//去冒险模式

    void preparing(Ref* psender);     //去未写好的按钮
};

#endif //  __Menu_SCENE_H__
