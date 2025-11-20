#pragma once
#include <cmath>
#include <vector>
#include <chrono>
#include <cstddef>
#include <random>

class Effect;
class Monster;


// Refactored with Chain of Responsibility pattern
// Refactored with Prototype pattern
// Refactored with Facade pattern

class MonsterEffectHandler {
 public:
  MonsterEffectHandler() = default;
  virtual ~MonsterEffectHandler() = default;
  virtual void handle(Effect* effect) = 0;
  virtual MonsterEffectHandler* clone() = 0;
 protected:
  bool m_is_active;
  std::chrono::milliseconds m_rest_duration;
};

class FireEffectHandler : public MonsterEffectHandler {
 public:
  FireEffectHandler() = default;
  ~FireEffectHandler() override = default;
  void handle(Effect* effect) override;
  MonsterEffectHandler* clone() override;
 private:
  std::size_t m_damage;
};

class IceEffectHandler : public MonsterEffectHandler {
 public:
  IceEffectHandler() = default;
  ~IceEffectHandler() override = default;
  void handle(Effect* effect) override;
  MonsterEffectHandler* clone() override;
 private:
  static std::mt19937 gen;
  static std::uniform_real_distribution<> dis;
};

class PoisonEffectHandler : public MonsterEffectHandler {
 public:
  PoisonEffectHandler() = default;
  ~PoisonEffectHandler() override = default;
  void handle(Effect* effect) override;
  MonsterEffectHandler* clone() override;
 private:
  std::size_t m_speed;
};


/*获取完整的链条*/
class MonsterEffectHandlerHandlerFacade {
 public:
  MonsterEffectHandlerHandlerFacade() = default;
  ~MonsterEffectHandlerHandlerFacade() = default;
  void addHandler(MonsterEffectHandler* handler, Monster* monster);
  void removeHandler(MonsterEffectHandler* handler, Monster* monster);
  std::vector<MonsterEffectHandler*> getHandlers() const;
 private:
  static std::vector<MonsterEffectHandler*> m_handlers_template;
};
