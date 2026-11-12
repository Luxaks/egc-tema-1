#pragma once

#include "tema1/utils.h"
#include "tema1/core/scene.h"

#include <iostream>

namespace m1 {
    class Card {
    public:
        Card(const std::string &name, value::CardState next, Scene *scene);
       ~Card();

        Mesh* GetMesh();
        std::string GetName();
        value::CardState GetState();
        glm::vec3 GetCoords();
        void SetCoords(float x, float y);
        void SetZ(float z);

        void Update(float deltaTime);
        Card* OnMouseBtnPress(float mouseX, float mouseY);
        void OnMouseBtnMove(float deltaX, float deltaY);
        void OnMouseBtnRelease();

    private:

    protected:
        Scene *scene;
        std::string name;
        Mesh *mesh;
        glm::vec3 pos;
        value::CardState state, next;
    };
}