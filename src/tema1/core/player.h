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
        Player(int id, std::vector<Card::Format>& deck, Scene* scene);

        void StartTurn(int first, int nCards, bool baseVisible);
        void NextTurn();
        void NextHero();
        void Draw(int n);
        void Signal();
        void Damage(value::CardCost dmg);

        void Attack();
        void Skill();
        void EndTurn();
        void ClearDice();
        void ShieldCrystallize();
        void SpawnBloom();
        void Resolve();

        value::Element GetValueOfDieForFlavour(int i);
        bool StillAlive();

        void Update(float deltaTime);
        void OnMousePress(float mouseX, float mouseY);
        void OnMouseMove(float mouseX, float mouseY, float deltaX, float deltaY);
        void OnMouseRelease(float mouseX, float mouseY);

    private:
        void RenderCardBack(const glm::mat3 &model, float zoft = 0.0);
        void UpdateBoard(float bySelf, float byPlay, float deltaTime);
        void UpdateCards(float bySelf, float byPlay, float deltaTime);

        void AddDice(int n, value::Element elem = value::Element::NONE);
        bool CountDice(Dice::Ret die);
        void RemoveDice();

        void CheckCost();
        void PlayCard();
        bool AddCard(Card* card, std::vector<Card*> &group);
        void MakeAIChoice();

    protected:
        int id;
        Scene *scene;
        bool myTurn, visible, baseVisible, ended;

        Hero* heroes[3];                        // always have three chars
        Card* abilities[4];                     // 1 attack, 3 skills
        std::vector<Card::Format> deck;         // hard limit of 30
        std::vector<Card*> hand;                // hard limit of 10
        std::vector<Card*> support, summon;     // hard limit of 4 each
        std::vector<Dice*> dice;                // hard limit of 12

        Mesh *button, *atkSymbol, *skillSymbol, *hgEnded, *squEnded;
        Dice *atkCost, *skillCost;
        
        Card *selectCard;
        int   selectHero;
        int   selectDice[value::Element::NONE] = {0};

        const int maxHandSize = 10;
        const int maxDeckSize = 30;
        const int maxDiceSize = 12;
        const int maxPlaySize = 4;

        Mesh *areaLine, *areaFill;
        Mesh *dummyCard, *dummyBorder, *dummySymbol;
        float timePassed, timeAI, timeEndRotate;
        float diceTrayX; int diceTrayState;
        bool rolling;

        int playLimitAI; bool firstTurn;
    };
}