
#include "blackboard.h"
#include "tower.h"
#include "monster.h"

Blackboard* Blackboard::instance = nullptr;

Blackboard* Blackboard::getInstance() {
  if (!instance) {
    instance = new Blackboard();
  }
  return instance;
}

void Blackboard::registerTower(Tower* tower) {
  if (m_tower_targets.find(tower) == m_tower_targets.end()) {
    m_tower_targets[tower] = std::vector<Monster*>();
  }
}

void Blackboard::unregisterTower(Tower* tower) {
  m_tower_targets.erase(tower);
}

void Blackboard::updateMonsterPosition(Monster* monster) {
  for (auto& pair : m_tower_targets) {
    Tower* tower = pair.first;
    // 检查怪物是否在塔的攻击范围内
    if (/* 计算距离逻辑 */) {
      pair.second.push_back(monster);
    } else {
      auto& monsters = pair.second;
      monsters.erase(
        std::remove(monsters.begin(), monsters.end(), monster),
        monsters.end()
      );
    }
  }
}

void MonsterTracker::update() {
  // 更新所有怪物位置信息
}

void MonsterTracker::setBlackboard(Blackboard* bb) {
  m_blackboard = bb;
}

void BlackboardController::update() {
  for (auto source : m_sources) {
    source->update();
  }
}

void BlackboardController::addSource(BlackboardSource* source) {
  m_sources.push_back(source);
}