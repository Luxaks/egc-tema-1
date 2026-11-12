#pragma once

#include "tema1/utils.h"
#include "tema1/core/scene.h"
#include "tema1/sprites/dice.h"
#include "tema1/sprites/card/card.h"
#include "tema1/sprites/card/hero.h"

#include <iostream>
#include <vector>

namespace m1 {
    class Game : public Scene {
    public:
        void Init() override;

        void RenderText(Fonts fontID, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color = glm::vec3(1.0f), bool above = false) override;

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
        TRender *txt;

        float cardx, cardy;
        int mausx, mausy, maudx, maudy;
        Card *selected; Hero *active;

        float timePassed;
        bool enableDiceCycle;

        std::vector<Card*> cards;
        Mesh *hex, *hexborder;

        value::Element diceroll;

        Mesh *circle, *heart;
    };
}
