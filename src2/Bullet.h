#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#pragma one
#include "Player.h"
#include <SFML/Graphics.hpp>

class Bullet {
  sf::CircleShape m_bullet;
  float m_bulletspeed;
  sf::Vector2f m_mpos;
  sf::Vector2f distance;

public:
  int m_ttl = 0;

public:
  Bullet();
  ~Bullet();

  sf::FloatRect GetGlobalBounds() { return this->m_bullet.getGlobalBounds(); }
  bool bullethitdest() { return this->m_bullet.getPosition() == m_mpos; }

  void Initialize(Player &player);
  void Load(sf::Vector2f realmousepos);
  void Update(float &);
  void Draw(sf::RenderWindow &);
};
