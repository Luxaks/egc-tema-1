#pragma once

#include "tema1/core/scene.h"
#include "tema1/utils.h"
#include "tema1/sprites/dice.h"
#include "tema1/sprites/card/hero.h"

#include <vector>

namespace m1 {
    class Player {
    public:
        Player(Scene *scene);

        void NextHero();

        void  Update(float deltaTime);
        void OnMouseBtnPress(float mouseX, float mouseY);
        void  OnMouseBtnMove(float deltaX, float deltaY);
        void  OnMouseBtnRelease();

    protected:
        Scene *scene;

        int heroSelected;
        Hero* heroes[3];                // always have three chars
        std::vector<Card*> hand;        // hard limit of 10
        std::vector<CardFormat> deck;   // hard limit of 30

        std::vector<Dice*> dice;

        Mesh *deckArea, *handArea, *playArea, *supportArea, *summonArea;
    };
}