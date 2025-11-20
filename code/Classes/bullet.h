#pragma once
#include "monster.h"
#include <string>
#include <unordered_map>
#include <cstddef>
#include "cocos2d.h"

class Monster;
class Effect;

// Refactored with Flyweight pattern
// Refactored with Factory pattern

enum class BulletType {
  NORMAL,
  FIRE,
  ICE,
  POISON
};

class BulletFlyweight {
 public:
  BulletFlyweight(BulletType type) noexcept;
  BulletType getType() const;

 private:
  BulletType m_type;    // 子弹类型
  std::string m_sound;  // 子弹音效
  std::string m_image;  // 子弹图片
};

class Bullet : public cocos2d::Sprite {
 public:
  Bullet() = delete;
  Bullet(Monster* target, std::size_t damage, BulletFlyweight* flyweight, Position* position) noexcept;
  ~Bullet() = default;

  void setEffect(Effect* effect);

  Monster* getTarget() const;
  std::size_t getDamage() const;
  Effect* getEffect() const;
  const BulletFlyweight* getFlyweight() const;
  Position* getPosition() const;

  void setPosition(const cocos2d::Vec2& position) override;
  void setVisible(bool visible) override;

 private:
  const BulletFlyweight* m_flyweight;
  std::size_t m_damage;
  Monster* m_target;
  Effect* m_effect;
  Position* m_position;
};

class BulletFactory {
 public:
  BulletFactory() noexcept;
  Bullet* createBullet(Monster* target, std::size_t damage, BulletType type, Position* position);
  
  ~BulletFactory();

 private:
  BulletFlyweight* getFlyweight(BulletType type, std::size_t damage);
  std::unordered_map<std::string, BulletFlyweight*> m_flyweights;
};
