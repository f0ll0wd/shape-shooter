#include "MyMath.h"
#include <SFML/Graphics/Rect.hpp>

bool MyMath::collisionchek(sf::FloatRect b, sf::FloatRect e) {
  if (b.findIntersection(e)) {
    return true;
  } else {
    return false;
  }
}
