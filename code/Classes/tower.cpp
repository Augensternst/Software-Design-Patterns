#include "tower.h"

#include <chrono>
#include "attack_strategy.h"
#include "bullet.h"
#include "effect.h"

Tower::Tower(Position* p, std::double_t range, MonsterDistanceComparator comp) noexcept : 
m_position(p), m_range(range), m_attack_queue(comp) {}

void Tower::onMonsterInRange(Monster* m) {
  m_attack_queue.push(m);
}

void Tower::onMonsterOutRange(Monster* m) {
  m_attack_queue.pop();
}

Bullet* FireTower::attack(Monster* m) {
  Bullet* bullet = nullptr;
  Monster* target = m_attack_strategy->getEnemy();
  rotateToTarget(target);
  BulletFactory factory;
  bullet = factory.createBullet(target, 10, BulletType::FIRE, getPosition());
  bullet->setEffect(createEffect());
  return bullet;
}

Effect* FireTower::createEffect() const {
  using namespace std::chrono_literals;
  return new FireEffect(5s, 10);
}