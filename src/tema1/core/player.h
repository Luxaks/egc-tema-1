#pragma once

#include "tema1/core/scene.h"
#include "tema1/utils.h"
#include "tema1/sprites/dice.h"
#include "tema1/sprites/card/hero.h"

#include <vector>
#include <algorithm>
#include <random>

namespace m1 {
    class Player {
    public:
        Player(int id, Scene *scene);

        void NextTurn();
        void NextHero();
        void Draw(int n);
        void Signal();

        void Update(float deltaTime);
        void OnMousePress(float mouseX, float mouseY);
        void OnMouseMove(float mouseX, float mouseY, float deltaX, float deltaY);
        void OnMouseRelease(float mouseX, float mouseY);

    private:
        void RenderCardBack(const glm::mat3 &model, float zoft = 0.0);
        bool AddDice(Dice::Ret die);
        void RemoveDice();
        void CheckCost();

    protected:
        int id;
        Scene *scene;
        bool AIHuman, AISelf, AITurn, myTurn;

        Hero* heroes[3];                        // always have three chars
        std::vector<Card::Format> deck;         // hard limit of 30
        std::vector<Card*> hand;                // hard limit of 10
        std::vector<Card*> support, summon;     // hard limit of 4 each
        std::vector<Dice*> dice;                // hard limit of 12
        
        Card *selectCard, *playCard;
        int   selectHero;
        int   selectDice[value::Element::NONE] = {0};

        const int maxHandSize = 10;
        const int maxDeckSize = 30;
        const int maxDiceSize = 12;
        const int maxPlaySize = 4;

        Mesh *areaLine, *areaFill;
        Mesh *dummyCard, *dummyBorder, *dummySymbol;
        float timePassed;
        float diceTrayX; int diceTrayState;
    };
}