# include "bullet.h"

Bullet::Bullet(Monster* target, std::size_t damage, BulletFlyweight* flyweight, Position* position) noexcept
  : m_target(target), m_damage(damage), m_flyweight(flyweight), m_effect(nullptr), m_position(position) {}

void Bullet::setEffect(Effect* effect) {
  m_effect = effect;
}

Monster* Bullet::getTarget() const {
  return m_target;
}

std::size_t Bullet::getDamage() const {
  return m_damage;
}

Effect* Bullet::getEffect() const {
  return m_effect;
}

const BulletFlyweight* Bullet::getFlyweight() const {
  return m_flyweight;
}

Position* Bullet::getPosition() const {
  return m_position;
}

BulletFlyweight::BulletFlyweight(BulletType type) noexcept
  : m_type(type) {
  switch (type) {
    case BulletType::NORMAL:
      m_sound = "normal.wav";
      m_image = "normal.png";
      break;
    case BulletType::FIRE:
      m_sound = "fire.wav";
      m_image = "fire.png";
      break;
    case BulletType::ICE:
      m_sound = "ice.wav";
      m_image = "ice.png";
      break;
    case BulletType::POISON:
      m_sound = "poison.wav";
      m_image = "poison.png";
      break;
  }
}

BulletFactory::BulletFactory() noexcept {
  m_flyweights["normal"] = new BulletFlyweight(BulletType::NORMAL);
  m_flyweights["fire"] = new BulletFlyweight(BulletType::FIRE);
  m_flyweights["ice"] = new BulletFlyweight(BulletType::ICE);
  m_flyweights["poison"] = new BulletFlyweight(BulletType::POISON);
}

BulletFactory::~BulletFactory() {
  for (auto& flyweight : m_flyweights) {
    delete flyweight.second;
  }
}
