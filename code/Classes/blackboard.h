
#pragma once
#include <unordered_map>
#include <vector>

class Tower;
class Monster;

// Refactored with Blackboard pattern
// Refactored with Singleton pattern

// 黑板知识源接口
class BlackboardSource {
 public:
  virtual ~BlackboardSource() = default;
  virtual void update() = 0;
};

// 怪物追踪器
class MonsterTracker : public BlackboardSource {
 public:
  void update() override;
  void setBlackboard(class Blackboard* bb);
 private:
  Blackboard* m_blackboard;
};

// 黑板控制器
class BlackboardController {
 public:
  void update();
  void addSource(BlackboardSource* source);
 private:
  std::vector<BlackboardSource*> m_sources;
};

// 黑板主类
class Blackboard {
 public:
  static Blackboard* getInstance();
  void registerTower(Tower* tower);
  void unregisterTower(Tower* tower);
  void updateMonsterPosition(Monster* monster);
  std::vector<Monster*> getMonstersInRange(Tower* tower);

 private:
  Blackboard() = default;
  static Blackboard* instance;
  std::unordered_map<Tower*, std::vector<Monster*>> m_tower_targets;
};