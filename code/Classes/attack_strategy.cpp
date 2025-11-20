#include "attack_strategy.h"

AttackStrategy::AttackStrategy(MonsterQueue& queue) noexcept : m_monsters(queue) {}

TargetStrategy::TargetStrategy(MonsterQueue& queue, Monster* target) noexcept : AttackStrategy(queue), m_target(target) {}

bool TargetStrategy::attackable() const {
  if (!(m_target && m_target->isAlive())) {
    return false;
  }

  auto tempQueue = m_monsters;
  while (!tempQueue.empty()) {
    if (tempQueue.top() == m_target) {
      return true;
    }
    tempQueue.pop();
  }
  return false;
}

Monster* TargetStrategy::getEnemy() const {
  if (!attackable()) {
    return m_monsters.top();
  }
  return m_target;
}

NormalStrategy::NormalStrategy(MonsterQueue& queue) noexcept : AttackStrategy(queue) {}

Monster* NormalStrategy::getEnemy() const {
  return m_monsters.top();
}
