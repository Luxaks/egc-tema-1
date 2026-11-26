#pragma once

#include "tema1/utils.h"

#include "tema1/core/scene.h"
#include "tema1/core/player.h"

#include "tema1/sprites/dice.h"
#include "tema1/sprites/card/card.h"
#include "tema1/sprites/card/hero.h"

#include <iostream>
#include <vector>
#include <array>

namespace m1 {
    class Game : public Scene {
    public:
        void Init() override;

        void NextTurn() override;
        void EndTurn(int pid)  override;

        void EnemyAttack(int pid, value::CardCost dmg) override;
        void EnemySignal(int pid, value::DmgResult what) override;

    private:
        void InitPlayers();
        void StartTurn();

        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnKeyPress(int key, int mods) override;
        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyRelease(int key, int mods) override;

        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;

    protected:
        value::GameState state;
        int fp, nc; float timePassed; bool setDice[8], ended[2];
        const float rollSeconds = 0.6;
        bool endedOnThisFrame, resolved; int winner;

        Mesh *squareButton, *squareBorder, *circleButton, *circleBorder, *endBanner;
        Mesh *sparkle, *shadow, *logo, *boardLine, *endTurnHg, *endTurnSand;

        Dice* dummyDice[8];
        std::array<glm::vec2, 8> diceDirs;
        std::vector<Card::Format> heroes, cards, deckP1, deckP2;
        Player *p1, *p2;
    };
}
