#pragma once

#include "tema1/sprites/card/card.h"

namespace m1 {
    class Hero : public Card {
    public:
        using Card::Card;

        int GetHP();

    protected:
        int hp, maxHp;
        value::Element elem, applied;
    };
}
