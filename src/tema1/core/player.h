#pragma once

#include "tema1/core/scene.h"
#include "tema1/utils.h"
#include "tema1/sprites/card/hero.h"

#include <vector>

namespace m1 {
    // hold attribs of card before creating actual object and mesh
    struct CardFormat {
        std::string name;
        value::CardState type;
    };

    class Player {
    public:
        void NextHero();

    protected:
        int heroSelected;
        Hero* heroes[3];                // always have three chars
        std::vector<Card*> hand;        // hard limit of 10
        std::vector<CardFormat> deck;   // hard limit of 30
    };
}