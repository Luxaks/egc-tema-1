#pragma once

#include "tema1/sprites/card/card.h"

namespace m1 {
    class Hero : public Card {
    public:
        Hero(const std::string &name, Scene *scene);

        int GetHP();

        void Update(float deltaTime) override;

    protected:
        int hp, maxHp;
        value::Element elem, applied;
        Mesh* heart;
    };
}
