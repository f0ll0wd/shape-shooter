#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#pragma one

class Player {
  sf::CircleShape m_player;
  float playermovementspeed;

public:
  Player();
  ~Player();

  sf::Vector2f GetPosition() { return this->m_player.getPosition(); }
  sf::FloatRect GetGlobalBounds() { return this->m_player.getGlobalBounds(); }

  void SetPosition(sf::Vector2f newpos) { m_player.setPosition(newpos); }
  void Initialize();
  void Load();
  void Update(float &deltaTime, sf::RenderWindow &window);
  void Draw(sf::RenderWindow &);
};
