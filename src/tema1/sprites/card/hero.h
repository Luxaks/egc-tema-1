#pragma once

#include "tema1/sprites/card/card.h"

namespace m1 {
    class Hero : public Card {
    public:
        Hero(const std::string &name, value::Element elem, int hp, Scene *scene);

        int GetHP();

        void  Update(float deltaTime) override;
        Card* OnMousePress(float mouseX, float mouseY) override;

    protected:
        int hp, maxHp;
        value::Element elem, applied;
        Mesh* heart;
    };
}
