#pragma once

#ifndef __HELPERBASE_SCENE_H__
#define __HELPERBASE_SCENE_H__

#include "cocos2d.h"
#include "OutSceneBuilder.h"

// Refactored with Builder Pattern

class HelperBase : public OutSceneBuilder
{
public:

	HelperBase();

	void HelperBase::toMenuScene(cocos2d::Ref* pSender);

	cocos2d::Vector<cocos2d::Node*> Build();
};


#endif // __HELPERBASE_H__