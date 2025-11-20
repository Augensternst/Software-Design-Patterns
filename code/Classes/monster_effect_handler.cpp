#include "monster_effect_handler.h"

#include <chrono>

#include "effect.h"
#include "monster.h"

using namespace std::chrono_literals;

// Static member initialization
std::vector<MonsterEffectHandler*> MonsterEffectHandlerHandlerFacade::m_handlers_template {
  new FireEffectHandler(),
  new IceEffectHandler(),
  new PoisonEffectHandler()
};

std::mt19937 IceEffectHandler::gen(std::random_device{}());
std::uniform_real_distribution<> IceEffectHandler::dis(0.0, 1.0);

std::vector<MonsterEffectHandler*> MonsterEffectHandlerHandlerFacade::getHandlers() const {
  std::vector<MonsterEffectHandler*> handlers;
  for (auto& handler : m_handlers_template) {
    handlers.push_back(handler->clone());
  }
  return handlers;
}

void FireEffectHandler::handle(Effect* effect) {
  FireEffect* fire_effect = dynamic_cast<FireEffect*>(effect);
  if (!fire_effect) {
    return;
  }
  m_is_active = true;
  m_damage = fire_effect->getDamage();
  m_rest_duration = fire_effect->getDuration();

  delete fire_effect;
}

void IceEffectHandler::handle(Effect* effect) {
  IceEffect* ice_effect = dynamic_cast<IceEffect*>(effect);
  if (!ice_effect) {
    return;
  }
  
  if (dis(gen) < ice_effect->getPercentage()) {
    m_is_active = true;
    m_rest_duration = ice_effect->getDuration();
  }

  delete ice_effect;
}

void PoisonEffectHandler::handle(Effect* effect) {
  PoisonEffect* poison_effect = dynamic_cast<PoisonEffect*>(effect);
  if (!poison_effect) {
    return;
  }
  m_is_active = true;
  m_speed = poison_effect->getSpeed();
  m_rest_duration = poison_effect->getDuration();

  delete poison_effect;
}
