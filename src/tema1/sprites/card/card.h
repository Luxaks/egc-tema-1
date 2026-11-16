#pragma once

#include "tema1/utils.h"
#include "tema1/core/scene.h"

#include <iostream>

namespace m1 {
    class Card {
    public:
        Card();
        Card(const std::string &name, value::CardState next, Scene *scene);

        // getters might be unnecessary
        Mesh*            GetMesh();
        std::string      GetName();
        value::CardState GetState();
        glm::vec3        GetCoords();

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
        Mesh *mesh, *overlay;
        
        std::string name;
        value::CardState state, next;
    };
}