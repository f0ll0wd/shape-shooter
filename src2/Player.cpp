#include "Player.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Angle.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Keyboard.hpp>

Player::Player() {}
Player::~Player() {}

void Player::Initialize() {
  m_player.setPosition({450, 350});
  m_player.setRadius(40.f);
  m_player.setOrigin({m_player.getRadius(), m_player.getRadius()});
  m_player.setOutlineThickness(5.f);
  m_player.setOutlineColor(sf::Color::Red);
  m_player.setPointCount(7);
  m_player.setFillColor(sf::Color::Transparent);

  playermovementspeed = 0.5f;
}
void Player::Load() {}

void Player::Update(float &deltaTime, sf::RenderWindow &window) {
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
    m_player.setPosition(
        m_player.getPosition() +
        sf::Vector2f(0.f, -0.5f - playermovementspeed * deltaTime));
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
    m_player.setPosition(
        m_player.getPosition() +
        sf::Vector2f(0.f, +0.5f + playermovementspeed * deltaTime));
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
    m_player.setPosition(
        m_player.getPosition() +
        sf::Vector2f(-0.5f - playermovementspeed * deltaTime, 0.0f));
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
    m_player.setPosition(
        m_player.getPosition() +
        sf::Vector2f(+0.5f + playermovementspeed * deltaTime, 0.0f));
  }

  if (m_player.getPosition().x + m_player.getRadius() > window.getSize().x) {
    m_player.setPosition(
        {window.getSize().x - m_player.getRadius(), m_player.getPosition().y});
  }
  if (m_player.getPosition().y + m_player.getRadius() > window.getSize().y) {
    m_player.setPosition(
        {m_player.getPosition().x, window.getSize().y - m_player.getRadius()});
  }
  if (m_player.getPosition().x - m_player.getRadius() < 0) {
    m_player.setPosition({0 + m_player.getRadius(), m_player.getPosition().y});
  }
  if (m_player.getPosition().y - m_player.getRadius() < 0) {
    m_player.setPosition({m_player.getPosition().x, 0 + m_player.getRadius()});
  }

  m_player.rotate(sf::radians(.00040f + 0.1f * deltaTime));
}
void Player::Draw(sf::RenderWindow &window) { window.draw(m_player); }
