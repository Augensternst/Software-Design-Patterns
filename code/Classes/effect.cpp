#include "effect.h"

FireEffect::FireEffect(std::chrono::milliseconds duration,
                       std::size_t damage) 
                       : m_damage(damage) {
  m_duration = duration;
}

std::size_t FireEffect::getDamage() const {
  return m_damage;
}

IceEffect::IceEffect(std::chrono::milliseconds duration,
                     std::double_t percentage) 
                     : m_percentage(percentage) {
  m_duration = duration;
}

std::double_t IceEffect::getPercentage() const {
  return m_percentage;
}

PoisonEffect::PoisonEffect(std::chrono::milliseconds duration,
                           std::size_t speed) 
                           : m_speed(speed) {
  m_duration = duration;
}

std::size_t PoisonEffect::getSpeed() const {
  return m_speed;
}
