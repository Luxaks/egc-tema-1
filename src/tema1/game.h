#pragma once

#include "tema1/utils.h"

#include "tema1/core/scene.h"
#include "tema1/core/player.h"

#include "tema1/sprites/dice.h"
#include "tema1/sprites/card/card.h"
#include "tema1/sprites/card/hero.h"

#include <iostream>
#include <vector>

namespace m1 {
    class Game : public Scene {
    public:
        void Init() override;

    private:
        void InitPlayers();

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

        Mesh *squareButton, *squareBorder, *circleButton, *circleBorder;

        Player *p1, *p2;
    };
}
