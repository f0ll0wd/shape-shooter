#include "MyMath.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <iostream>
#include <list>
#include <vector>

int main() {
  sf::RenderWindow window(sf::VideoMode({1920, 1080}), "Shooter");
  window.setFramerateLimit(60);

  Player player1;

  player1.Initialize();
  player1.Load();
  std::vector<Bullet> bullets;
  std::vector<std::vector<Bullet>::iterator> removefrombullets;
  std::list<Enemy> Enemys;
  std::vector<std::list<Enemy>::iterator> removefromEnemys;

  int seconds = 0;
  int globalid = 0;

  sf::Clock clock;
  while (window.isOpen()) {
    while (std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }
    if (!removefromEnemys.empty()) {
      removefromEnemys.clear();
    }

    if (!removefrombullets.empty()) {
      removefrombullets.clear();
    }

    seconds++;
    if (seconds == 60) {
      Enemy enemy;
      enemy.Initialize(window);
      enemy.Load();
      enemy.id = globalid;
      Enemys.push_back(enemy);
      seconds = 0;
      ++globalid;
    }
    auto Timer = clock.restart();
    float deltaTimer = Timer.asMicroseconds() / 1000.f;
    player1.Update(deltaTimer, window);
    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
      Bullet bullet;
      bullet.Initialize(player1);
      bullet.Load(sf::Vector2f(sf::Mouse::getPosition(window)));
      bullets.push_back(bullet);
    }

    for (auto b = bullets.begin(); b != bullets.end(); b++) {
      if (b->m_ttl == 0) {
        removefrombullets.push_back(b);
      }
      b->Update(deltaTimer);
    }

    for (auto b = Enemys.begin(); b != Enemys.end(); b++) {
      b->Update(deltaTimer, window);
    }
    for (auto b = bullets.begin(); b != bullets.end(); b++) {
      for (auto e = Enemys.begin(); e != Enemys.end(); e++) {
        if (MyMath::collisionchek(b->GetGlobalBounds(), e->GetGlobalBounds())) {
          if (e->m_tag == "Parent") {
            std::cout << "Erasing Enemy with GID: " << e->id << std::endl;
            auto v = e->children(deltaTimer);
            for (auto g : v) {
              g.id = globalid;
              ++globalid;
              std::cout << "Added children with GID: " << g.id << std::endl;
              Enemys.push_back(g);
            }
          }
          e = Enemys.erase(e);
          --e;
          b = bullets.erase(b);
          --b;
        }
      }
    }

    for (auto a : removefrombullets) {
      bullets.erase(a);
    }

    for (auto eb = Enemys.begin(); eb != Enemys.end(); eb++) {
      if (MyMath::collisionchek(player1.GetGlobalBounds(),
                                eb->GetGlobalBounds())) {
        player1.SetPosition(
            sf::Vector2f(window.getSize().x / 2, window.getSize().y / 2));
        std::cout << "Erasing Enemy with GID: " << eb->id << std::endl;
        eb = Enemys.erase(eb);
        --eb;
      }
      if (eb->m_ttl <= 0) {
        std::cout << "Erasing Enemy with GID: " << eb->id
                  << ", TAG: " << eb->m_tag << std::endl;
        eb = Enemys.erase(eb);
        --eb;
      }
    }

    window.clear(sf::Color::Black);
    player1.Draw(window);
    for (auto b : bullets) {
      b.Draw(window);
    }
    for (auto b : Enemys) {
      b.Draw(window);
    }

    window.display();
  }
}
