#pragma once

#include "tema1/utils.h"
#include "tema1/core/scene.h"

#include <iostream>

namespace m1 {
    class Card {
    public:
        Card(const std::string &name, value::CardState next, Scene *scene);

        // getters might be unnecessary
        Mesh*            GetMesh();
        std::string      GetName();
        value::CardState GetState();
        glm::vec3        GetCoords();

        void SetCoords(float x, float y);
        void NextState();

        void  Update(float deltaTime);
        Card* OnMouseBtnPress(float mouseX, float mouseY);
        void  OnMouseBtnMove(float deltaX, float deltaY);
        void  OnMouseBtnRelease();

    private:

    protected:
        Scene *scene;
        std::string name;
        Mesh *mesh, *overlay;
        glm::vec3 pos;
        float rx, ry, opq;
        value::CardState state, next;
    };
}