#pragma once
#include <cstddef>
#include <string>
#include "cocos2d.h"

class Carrot : public cocos2d::Sprite {
 public:
  Carrot();
  virtual ~Carrot() = default;
  void attacked(std::size_t damage);
  void setPosition(const cocos2d::Vec2& position) override;
  void setVisible(bool visible) override;
 private:
  std::size_t m_hp;
  std::string m_image;
};