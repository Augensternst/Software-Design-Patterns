#pragma once
#include <cstddef>
#include "cocos2d.h"

class Position : public cocos2d::Sprite {
 public:
  Position(std::size_t pixel_x, std::size_t pixel_y);
  Position(const cocos2d::Vec2& position);
  std::size_t getGridX() const;
  std::size_t getGridY() const;
  std::size_t getPixelX() const;
  std::size_t getPixelY() const;
  void setPosition(const cocos2d::Vec2& position) override;
  void setVisible(bool visible) override;
  static const std::size_t grid_size;
 private:
  std::size_t m_pixel_x;
  std::size_t m_pixel_y;
};