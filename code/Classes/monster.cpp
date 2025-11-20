#include "monster.h"

#include "effect.h"
#include "monster_effect_handler.h"
#include "tower.h"
#include "carrot.h"
#include "bullet.h"

Monster::Monster() noexcept {
  m_effects = MonsterEffectHandlerHandlerFacade().getHandlers();
}

Monster::~Monster() {
  for (auto& effect : m_effects) {
    delete effect;
  }
}

// 移除 lockedByTower、removeTower 和 notifyTowers 的实现

void Monster::setNextTarget(Position* p) {
  m_next_target = p;
}

bool Monster::isAlive() const {
  return m_hp > 0;
}

Position* Monster::getPosition() const {
  return m_position;
}

FlyMonster::FlyMonster() noexcept {
  m_hp = 70;
  m_damage = 1;
  m_speed = 70;
  m_value = 10;
  m_position = nullptr;
  m_next_target = nullptr;
}

void FlyMonster::attack(Carrot* c) const {
  if (c) {
    c->attacked(m_damage);
  }
}

void FlyMonster::moveTo(Position* p) {
  if (p) { m_position = p; }
}

void FlyMonster::updateHp() const {
    // Custom logic for updating HP, if required
}

void FlyMonster::attacked(Bullet* b) {
  if (b) {
    m_hp -= b->getDamage();
    if (m_hp <= 0) {
      delete this;
      return;
    }

    Effect* effect = b->getEffect();
    for (auto* effect_handler : m_effects) {
      effect_handler->handle(effect);
    }

    delete b;
  }
}

void FlyMonster::updateEffects() {
  // Custom logic for updating effects, if required
}