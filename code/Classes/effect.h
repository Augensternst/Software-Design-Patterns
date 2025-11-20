#pragma once
#include <string>
#include <chrono>
#include <cmath>

// Refactored with Bridge Pattern

class Effect {
 public:
  std::chrono::milliseconds getDuration() const;
 protected:
  std::chrono::milliseconds m_duration;
  Effect() = default;
  virtual ~Effect() = default;
};

class FireEffect : public Effect {
 public:
  FireEffect(std::chrono::milliseconds duration, std::size_t damage);
  ~FireEffect() = default;
  std::size_t getDamage() const;
 private:
  std::size_t m_damage;
};

class IceEffect : public Effect {
 public:
  IceEffect(std::chrono::milliseconds duration, std::double_t percentage);
  ~IceEffect() = default;
  double_t getPercentage() const;
 private:
  std::double_t m_percentage;
};

class PoisonEffect : public Effect {
 public:
  PoisonEffect(std::chrono::milliseconds duration, std::size_t speed);
  ~PoisonEffect() = default;
  std::size_t getSpeed() const;
 private:
  std::size_t m_speed;
};
