#pragma once

#include "tema1/core/scene.h"
#include "tema1/utils.h"
#include "tema1/sprites/dice.h"
#include "tema1/sprites/card/hero.h"

#include <vector>

namespace m1 {
    class Player {
    public:
        Player(int id, Scene *scene);

        void NextTurn();
        void NextHero();
        void Draw();

        void Update(float deltaTime);
        void OnMousePress(float mouseX, float mouseY);
        void OnMouseMove(float mouseX, float mouseY, float deltaX, float deltaY);
        void OnMouseRelease();

    private:
        void RenderCardBack(const glm::mat3 &model, float zoft = 0.0);

    protected:
        int id;
        Scene *scene;
        bool myTurn;

        Hero* heroes[3];                // always have three chars
        std::vector<Card*> hand;        // hard limit of 10
        std::vector<CardFormat> deck;   // hard limit of 30
        std::vector<Dice*> dice;

        Card* selectCard;
        int   selectHero;
        int   selectDice[value::Element::NONE];

        Mesh *areaLine, *areaFill;
        Mesh *dummyCard, *dummyBorder, *dummySymbol;
        float timePassed;
        float diceTrayX; bool diceTrayCome, diceTrayGo;
    };
}