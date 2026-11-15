#include "tema1/core/player.h"

using namespace std;
using namespace m1;

void Player::NextHero() {
    if (heroes[heroSelected]->GetState() == value::CardState::ACTIVE && heroes[heroSelected + 1]->GetHP()) {
        heroes[heroSelected]->NextState();
        heroSelected = (heroSelected + 1) % 3;
    }
}