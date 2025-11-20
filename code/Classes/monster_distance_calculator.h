#pragma once
#include "monster.h"

class MonsterDistanceComparator {
 public:
  MonsterDistanceComparator(Position* carrotPosition) : m_carrot_position(carrotPosition) {}

  // 比较函数，返回 true 表示 lhs 的优先级低于 rhs
  bool operator()(Monster* lhs, Monster* rhs) const {
    return calculateDistance(lhs->getPosition(), m_carrot_position) >
           calculateDistance(rhs->getPosition(), m_carrot_position);
  }

 private:
  Position* m_carrot_position; // 萝卜的位置
  double calculateDistance(Position* p1, Position* p2) const;
};
