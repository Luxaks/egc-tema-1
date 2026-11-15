#include "tema1/sprites/card/hero.h"

using namespace std;
using namespace m1;

Hero::Hero(const std::string &name, Scene *scene):
  Card(name, value::CardState::ACTIVE, scene) {
    state = value::CardState::INACTIVE;
}

int Hero::GetHP() { return hp; }