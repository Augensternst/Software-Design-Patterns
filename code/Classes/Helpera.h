
#ifndef __HELPERA_SCENE_H__
#define __HELPERA_SCENE_H__

#include "cocos2d.h"

class Helpera : public cocos2d::Scene
{
private:
    int Chapter = 0; //保存当前在几页
public:

    //场景函数声明
    static cocos2d::Scene* createScene();

    //初始化函数声明
    virtual bool init();

    void Helpera::toHelper(Ref* pSender);
    void Helpera::toHelper2(Ref* pSender);
    void Helpera::toMenuScene(cocos2d::Ref* pSender);
};

#endif // __HELPERA_H__

