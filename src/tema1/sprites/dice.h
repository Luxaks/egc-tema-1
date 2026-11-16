#pragma once

#include "tema1/core/scene.h"
#include "tema1/utils.h"

#include <cstdlib>
#include <ctime>

namespace m1 {
    class Dice {
    public:
        Dice(Scene *scene);

        void SetCoords(float x, float y);
        void SetSize(float r);

        void Update(float deltaTime);
        void Signal();

        inline static void Init() {
            srand(time(nullptr));
        }
    
        inline static value::Element Roll() {
            return value::asElem(rand() % value::Element::NONE);
        }
    
    protected:
        Scene *scene;

        glm::vec3 pos, col;
        float rd;
        Mesh *face, *borderN, *borderS;

        bool cycle, selected;
        float timePassed;
    };
}