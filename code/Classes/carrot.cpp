#include "carrot.h"

Carrot::Carrot() : m_hp(10), m_image("carrot.png") {}

void Carrot::attacked(std::size_t damage) {
  m_hp -= damage;
}