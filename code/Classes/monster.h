#pragma once
#include "monster_effect_handler.h"
#include <cstddef>
#include <vector>
#include <unordered_set>
#include "cocos2d.h"

// Refactored with Factory pattern

class MonsterEffectHandler;
class Position;
class Carrot;
class Bullet;
class Tower;
class AttackStrategy;
class Observer;

class Monster : public cocos2d::Sprite {
  friend class MonsterEffectHandlerHandlerFacade;
 public:
  Monster() noexcept;
  virtual ~Monster();
  virtual void attack(Carrot* c) const = 0;
  virtual void moveTo(Position* p) = 0;
  virtual void updateHp() const = 0;
  virtual void attacked(Bullet* b) = 0;
  
  void setNextTarget(Position* p);
  bool isAlive() const;

  Position* getPosition() const;
  void setPosition(const cocos2d::Vec2& position) override;
  void setVisible(bool visible) override;
 protected:
  std::size_t m_hp;
  std::size_t m_damage;
  std::size_t m_speed;
  std::size_t m_value;
  Position* m_position;
  Position* m_next_target;
  std::vector<MonsterEffectHandler*> m_effects;

  virtual void updateEffects() = 0;
};

class FlyMonster : public Monster {
 public:
  FlyMonster() noexcept;
  ~FlyMonster() override = default;
  void attack(Carrot* c) const override;
  void moveTo(Position* p) override;
  void updateHp() const override;
  void attacked(Bullet* b) override;
  void setPosition(const cocos2d::Vec2& position) override;
  void setVisible(bool visible) override;
 private:
  void updateEffects() override;
};

class MonsterFactory {
 public:
  MonsterFactory() noexcept = default;
  virtual Monster* createMonster() const = 0;
  virtual ~MonsterFactory();
};

class FlyMonsterFactory : public MonsterFactory {
 public:
  FlyMonsterFactory() noexcept = default;
  Monster* createMonster() const override;
  ~FlyMonsterFactory() override;
};
