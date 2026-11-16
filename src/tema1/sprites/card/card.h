#pragma once

#include "tema1/utils.h"
#include "tema1/core/scene.h"
#include "tema1/sprites/dice.h"

#include <iostream>

namespace m1 {
    class Card {
    public:
        struct Cost { value::Element elem; int amnt; };
        // hold attribs of card before creating actual object and mesh
        struct Format {
            Format(std::string name, value::Element elem, int costOrHP, value::CardState type = value::CardState::ACTIVE):
            name(name), type(type), elem(elem), costOrHP(costOrHP) {}

            std::string name;
            value::CardState type;
            value::Element elem;
            int costOrHP;
        };

        Card();
        Card(const std::string &name, value::CardState next, value::Element ecost, int icost, Scene *scene);

        std::string      GetName();
        Cost             GetCost();
        value::CardState GetState();

        void SetCoords(float x, float y);
        void NextState();

        virtual void  Update(float deltaTime);
        virtual Card* OnMousePress(float mouseX, float mouseY);
        virtual void  OnMouseMove(float deltaX, float deltaY);
        virtual void  OnMouseRelease();

    private:

    protected:
        Scene *scene;
        
        glm::vec3 pos;
        float rx, ry, opq;
        Mesh *base, *mesh, *overlay;
        Dice *hcost;
        
        std::string name;
        value::CardState state, next;
        Cost cost;
    };
}