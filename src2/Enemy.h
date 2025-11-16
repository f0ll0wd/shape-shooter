#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <cstdint>
#include <vector>

class Enemy {
  sf::CircleShape m_enemy;
  float enemymovementspeed;
  sf::Vector2f m_increment;
  sf::Vector2f m_dpos;
  int d = 0;
  uint8_t R;
  uint8_t G;
  uint8_t B;

public:
  std::string m_tag = "Parent";
  int m_ttl = 125;
  int id = 0;

public:
  Enemy();
  ~Enemy();

  sf::Vector2f GetPosition() { return this->m_enemy.getPosition(); }

  std::vector<Enemy> children(float deltaTime);

  sf::FloatRect GetGlobalBounds() { return this->m_enemy.getGlobalBounds(); }
  void Initialize(sf::RenderWindow &window);
  void Load();
  void Update(float &deltaTime, sf::RenderWindow &window);
  void Draw(sf::RenderWindow &window);
};
