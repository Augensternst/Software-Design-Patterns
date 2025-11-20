#pragma once

#include <queue>
#include "monster_distance_calculator.h"

// Refactored with Strategy pattern

class AttackStrategy {
 public:
  using MonsterQueue = std::priority_queue<Monster*, std::vector<Monster*>, MonsterDistanceComparator>;

  AttackStrategy(MonsterQueue& queue) noexcept;
  virtual ~AttackStrategy() = default;
  virtual Monster* getEnemy() const = 0;
 protected:
  std::priority_queue<Monster*, std::vector<Monster*>, MonsterDistanceComparator>& m_monsters;
};

class TargetStrategy : public AttackStrategy {
 public:
  TargetStrategy(MonsterQueue& queue, Monster* target) noexcept;
  ~TargetStrategy() override = default;
  Monster* getEnemy() const override;
 private:
  bool attackable() const;
  Monster* m_target;
};

class NormalStrategy : public AttackStrategy {
 public:
  NormalStrategy(MonsterQueue& queue) noexcept;
  ~NormalStrategy() override = default;
  Monster* getEnemy() const override;
};