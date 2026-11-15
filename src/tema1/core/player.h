#pragma once

#include "tema1/core/scene.h"
#include "tema1/utils.h"
#include "tema1/sprites/card/hero.h"

#include <vector>

namespace m1 {
    class Player {
    public:
        void NextHero();

        void  Update(float deltaTime);
        Card* OnMouseBtnPress(float mouseX, float mouseY);
        void  OnMouseBtnMove(float deltaX, float deltaY);
        void  OnMouseBtnRelease();

    protected:
        int heroSelected;
        Hero* heroes[3];                // always have three chars
        std::vector<Card*> hand;        // hard limit of 10
        std::vector<CardFormat> deck;   // hard limit of 30
    };
}