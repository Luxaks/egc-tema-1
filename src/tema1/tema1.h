#pragma once

#include "tema1/utils.h"
#include "tema1/sprites/dice.h"
#include "tema1/sprites/card/card.h"

#include "components/simple_scene.h"

#include <iostream>
#include <vector>

namespace m1 {
    class Tema1 : public gfxc::SimpleScene {
    public:
        Tema1();
       ~Tema1();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

    protected:
        glm::vec2 res;

        float cardx, cardy;
        int mausx, mausy, maudx, maudy;
        bool cardSelected;
        Card *selected;

        std::vector<Card*> cards;
        Mesh *hex, *hexborder;

        Element diceroll;
    };
}
