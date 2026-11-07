#pragma once

#include "tema1/utils.h"

namespace m1 {
    class Card {
    public:
        Card();
       ~Card();

        Card(const std::string &name, glm::vec3 color);

        Mesh* GetMesh();
        std::string GetName();
        glm::vec3 GetCoords();
        void SetCoords(float x, float y);

        void Update(float deltaTime);
        Card* OnMouseBtnPress(float mouseX, float mouseY);
        void OnMouseBtnMove(float deltaX, float deltaY);
        void OnMouseBtnRelease();

    private:

    protected:
        int health;
        std::string name;
        Element applied;
        Mesh *mesh;
        glm::vec3 pos;
    };
}