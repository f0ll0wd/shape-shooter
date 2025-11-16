#include "Bullet.h"
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <iostream>

Bullet::Bullet() : m_ttl(125) {}
Bullet::~Bullet() {}

void Bullet::Initialize(Player &player) {
  m_bullet.setRadius(15.f);
  m_bullet.setFillColor(sf::Color::White);
  m_bulletspeed = 0.2f;
  m_bullet.setPosition(player.GetPosition());
}

void Bullet::Load(sf::Vector2f realmousepos) {
  m_mpos = realmousepos;
  distance = m_mpos - m_bullet.getPosition();
}

void Bullet::Update(float &deltaTime) {
  auto hypot = std::sqrt(distance.x * distance.x + distance.y * distance.y);
  auto norms = sf::Vector2f(distance.x / hypot, distance.y / hypot);
  auto newpos = sf::Vector2f({norms.x * m_bulletspeed * deltaTime,
                              norms.y * m_bulletspeed * deltaTime});
  m_bullet.setPosition(m_bullet.getPosition() + newpos);
  // std::cout << "Norm X: " << norms.x << ", Y: " << norms.y
  //           << "\nMPOS X: " << m_mpos.x << ", Y: " << m_mpos.y
  //           << "\nOBJ POS X: " << m_bullet.getPosition().x
  //           << ", Y: " << m_bullet.getPosition().y
  //           << "\nNeW Pos X: " << newpos.x << ", Y: " << newpos.y <<
  //           std::endl;
  m_ttl--;
  m_bullet.setFillColor({255, 255, 255, static_cast<uint8_t>(m_ttl * 2)});
}

void Bullet::Draw(sf::RenderWindow &window) { window.draw(m_bullet); }
