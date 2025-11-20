#include "position.h"

Position::Position(std::size_t pixel_x, std::size_t pixel_y) 
  : m_pixel_x(pixel_x), m_pixel_y(pixel_y) {}

Position::Position(const cocos2d::Vec2& position) {
  m_pixel_x = position[0];
  m_pixel_y = position[1];
}

std::size_t Position::getGridX() const {
  return m_pixel_x / grid_size;
}

std::size_t Position::getGridY() const {
  return m_pixel_y / grid_size;
}

std::size_t Position::getPixelX() const {
  return m_pixel_x;
}

std::size_t Position::getPixelY() const {
  return m_pixel_y;
}

const std::size_t Position::grid_size{10};