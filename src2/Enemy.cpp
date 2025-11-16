#include "Enemy.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Angle.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

Enemy::Enemy() {}
Enemy::~Enemy() {}

std::vector<Enemy> Enemy::children(float deltaTime) {
  std::vector<Enemy> child;
  float angle = 360.f / this->m_enemy.getPointCount();
  float useonchild = 0.f;
  const double PIE = std::acos(-1.0);
  for (int x = 0; x < this->m_enemy.getPointCount(); x++) {
    useonchild += angle;
    std::cout << "Parent Shape Points: " << this->m_enemy.getPointCount()
              << ", Child: " << x << ", Angle: " << useonchild << std::endl;
    sf::CircleShape pchild(this->m_enemy.getRadius() / 2);
    pchild.setFillColor(this->m_enemy.getFillColor());
    pchild.setOrigin({pchild.getRadius(), pchild.getRadius()});
    pchild.setOutlineColor(this->m_enemy.getOutlineColor());
    pchild.setOutlineThickness(this->m_enemy.getOutlineThickness());
    pchild.setPointCount(this->m_enemy.getPointCount());
    pchild.setPosition(this->m_enemy.getPosition());
    Enemy ch1;
    ch1.m_enemy = pchild;
    ch1.R = this->R;
    ch1.R = this->G;
    ch1.R = this->B;
    std::cout << "Degree: " << useonchild;
    double degreetoradians = useonchild * (PIE / 180);
    std::cout << " To Radians: " << degreetoradians << "\n";
    float fx = std::cos(degreetoradians);
    float fy = std::sin(degreetoradians);
    if (fx > 0 && fy > 0) {
      ch1.d = 1;
    } else if (fx > 0 && fy < 0) {
      ch1.d = 2;
    } else if (fx < 0 && fy < 0) {
      ch1.d = 3;
    } else if (fx < 0 && fy > 0) {
      ch1.d = 4;
    }

    std::cout << "Child: " << x << ", COS: " << fx << ", SIN: " << fy << "\n";
    ch1.m_dpos =
        sf::Vector2f(fx - pchild.getPosition().x, fy - pchild.getPosition().y);
    ch1.m_tag = "Child";
    child.push_back(ch1);
  }
  return child;
}

void Enemy::Initialize(sf::RenderWindow &window) {
  srand(time(NULL));
  int points = rand() % 7 + 3;
  R = rand() % 255 + 1;
  G = rand() % 255 + 1;
  B = rand() % 255 + 1;

  int xyofshape = rand() % 4 + 1;
  int speeds = rand() % 6 + 1;

  if (speeds == 1) {
    m_increment = sf::Vector2f(1.f, 1.f);
  } else if (speeds == 2) {
    m_increment = sf::Vector2f(2.f, 2.f);
  } else if (speeds == 3) {
    m_increment = sf::Vector2f(3.f, 3.f);
  } else if (speeds == 4) {
    m_increment = sf::Vector2f(1.f, 2.f);
  } else if (speeds == 5) {
    m_increment = sf::Vector2f(3.f, 2.f);
  } else if (speeds == 6) {
    m_increment = sf::Vector2f(3.f, 1.f);
  }

  if (xyofshape == 1) {
    m_increment.x = -m_increment.x;
  } else if (xyofshape == 2) {
    m_increment.y = -m_increment.y;
  } else if (xyofshape == 3) {
    m_increment.x = -m_increment.x;
    m_increment.y = -m_increment.y;
  } else if (xyofshape == 4) {
    ;
  }

  m_enemy.setRadius(40.f);
  m_enemy.setOrigin({m_enemy.getRadius(), m_enemy.getRadius()});
  float m_enemy_rad = m_enemy.getRadius();

  int xxw = window.getSize().x - m_enemy_rad * 2;
  int xxy = window.getSize().y - m_enemy_rad * 2;

  sf::Vector2f pos(rand() % xxw + m_enemy_rad, rand() % xxy + m_enemy_rad);
  m_enemy.setPosition(pos);
  m_enemy.setOutlineThickness(5.f);
  m_enemy.setOutlineColor(sf::Color::White);
  m_enemy.setPointCount(points);
  m_enemy.setFillColor({R, G, B, 255});
  enemymovementspeed = 0.5f;
}

void Enemy::Load() {}

void Enemy::Update(float &deltaTime, sf::RenderWindow &window) {
  if (m_tag == "Child") {
    std::cout << "CHILD GID: " << id << "\n";
    std::cout << "Distance X: " << m_dpos.x << ", Y: " << m_dpos.y << "\n";
    std::cout << "Child Pos Before Move X: " << m_enemy.getPosition().x
              << ", Y: " << m_enemy.getPosition().y << std::endl;
    auto hypot = std::sqrt(m_dpos.x * m_dpos.x + m_dpos.y * m_dpos.y);
    std::cout << "L : " << hypot << "\n";
    auto norms = sf::Vector2f(m_dpos.x / hypot, m_dpos.y / hypot);
    std::cout << "Normalized X: " << norms.x << ", Y: " << norms.y << "\n";
    auto newpos =
        sf::Vector2f({norms.x * 0.1f * deltaTime, norms.y * 0.1f * deltaTime});
    if (d == 1) {
      if (newpos.x < 0) {
        newpos.x = -newpos.x;
      }
      if (newpos.y < 0) {
        newpos.y = -newpos.y;
      }
    }
    if (d == 2) {
      if (newpos.x < 0) {
        newpos.x = -newpos.x;
      }
      if (newpos.y > 0) {
        newpos.y = -newpos.y;
      }
    }
    if (d == 3) {
      if (newpos.x > 0) {
        newpos.x = -newpos.x;
      }
      if (newpos.y > 0) {
        newpos.y = -newpos.y;
      }
    }
    if (d == 4) {
      if (newpos.x > 0) {
        newpos.x = -newpos.x;
      }
      if (newpos.y < 0) {
        newpos.y = -newpos.y;
      }
    }
    std::cout << "D: " << d << "New POS: X: " << newpos.x << ", Y: " << newpos.y
              << std::endl;
    m_enemy.move(newpos);
    std::cout << "Child Pos After Move X: " << m_enemy.getPosition().x
              << ", Y: " << m_enemy.getPosition().y << std::endl;

    --m_ttl;
    m_enemy.setFillColor({R, G, B, static_cast<uint8_t>(m_ttl * 2)});
    m_enemy.setOutlineColor({255, 255, 255, static_cast<uint8_t>(m_ttl * 2)});

    std::cout << "CHILD: TTL: " << m_ttl << std::endl;
  }
  if ((m_enemy.getPosition().x + m_enemy.getRadius() > window.getSize().x) ||
      (m_enemy.getPosition().x - m_enemy.getRadius() < 0)) {
    m_increment.x = -m_increment.x;
  }
  if ((m_enemy.getPosition().y + m_enemy.getRadius() > window.getSize().y) ||
      (m_enemy.getPosition().y - m_enemy.getRadius() < 0)) {
    m_increment.y = -m_increment.y;
  }

  m_enemy.move(m_increment);
  m_enemy.rotate(sf::degrees(3.f));
}

void Enemy::Draw(sf::RenderWindow &window) { window.draw(m_enemy); }
