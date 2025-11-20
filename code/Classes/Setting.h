#ifndef __SETTING_SCENE_H__
#define __SETTING_SCENE_H__

#include "cocos2d.h"

class Setting : public cocos2d::Scene
{
public:

    static cocos2d::Scene* createScene();

    virtual bool init();
    //返回主菜单界面
    void Setting::toMenuScene(Ref* pSender);
    //调用音乐控制器的接口
    void Setting::open_music(Ref* pSender);
    void Setting::close_music(Ref* pSender);
    void Setting::open_hit(Ref* pSender);
    void Setting::close_hit(Ref* pSender);
};

#endif // __SETTING_SCENE_H__
