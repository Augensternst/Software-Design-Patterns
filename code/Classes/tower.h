#pragma once
#include <cmath>
#include <cstdint>
#include <queue>
#include "monster_distance_calculator.h"
#include "cocos2d.h"

class Bullet;
class Position;
class Effect;
class Carrot;

class Tower : public cocos2d::Sprite {
 public:
  Tower(Position* p, std::double_t range, MonsterDistanceComparator comp) noexcept;
  virtual ~Tower() = default;
  void onMonsterInRange(Monster* m) override;
  void onMonsterOutRange(Monster* m) override;
  virtual Bullet* attack(Monster* m);
  Position* getPosition() const;
  virtual void setPosition(const cocos2d::Vec2& position) override;
  virtual void setVisible(bool visible) override;
 protected:
  void rotateToTarget(Monster* m);
  virtual Effect* createEffect() const = 0;
  AttackStrategy* m_attack_strategy;
  void updateAttackQueue();
 private:
  std::uint8_t m_level;
  std::double_t m_range;
  Position* m_position;
  std::priority_queue<Monster*, std::vector<Monster*>, MonsterDistanceComparator> m_attack_queue;
};

/*具体塔*/
class BottleTower : public Tower {
 public:
  BottleTower(Position* p) noexcept;
  ~BottleTower() override;
  void setPosition(const cocos2d::Vec2& position) override;
  void setVisible(bool visible) override;
 protected:
  Effect* createEffect() const override;
};

class FireTower : public Tower {
 public:
  FireTower(Position* p) noexcept;
  ~FireTower() override;
  Bullet* attack(Monster* m) override;
  void setPosition(const cocos2d::Vec2& position) override;
  void setVisible(bool visible) override;
 protected:
  Effect* createEffect() const override;
};

class IceTower : public Tower {
 public:
  IceTower(Position* p) noexcept;
  ~IceTower() override;
  Bullet* attack(Monster* m) override;
  void setPosition(const cocos2d::Vec2& position) override;
  void setVisible(bool visible) override;
 protected:
  Effect* createEffect() const override;
};

class PoisonTower : public Tower {
 public:
  PoisonTower(Position* p) noexcept;
  ~PoisonTower() override;
  Bullet* attack(Monster* m) override;
  void setPosition(const cocos2d::Vec2& position) override;
  void setVisible(bool visible) override;
 protected:
  Effect* createEffect() const override;
};

/*工厂*/
class TowerFactory {
 public:
  TowerFactory() noexcept = default;
  virtual ~TowerFactory();
  virtual Tower* createTower(Position* p) const = 0;
};

class BottleTowerFactory : public TowerFactory {
 public:
  BottleTowerFactory() noexcept;
  ~BottleTowerFactory() override;
  Tower* createTower(Position* p) const override;
};

class FireTowerFactory : public TowerFactory {
 public:
  FireTowerFactory() noexcept;
  ~FireTowerFactory() override;
  Tower* createTower(Position* p) const override;
};

class IceTowerFactory : public TowerFactory {
 public:
  IceTowerFactory() noexcept;
  ~IceTowerFactory() override;
  Tower* createTower(Position* p) const override;
};

class PoisonTowerFactory : public TowerFactory {
 public:
  PoisonTowerFactory() noexcept;
  ~PoisonTowerFactory() override;
  Tower* createTower(Position* p) const override;
};
