#pragma once

#include "tema1/core/scene.h"
#include "tema1/utils.h"

#include <random>

namespace m1 {
    class Dice {
    public:
        struct Ret { value::Element elem; bool selected; };

        Dice(value::Element elem, Scene *scene);

        bool IsSelected();
        value::Element GetElem();
        void SetElem(value::Element elem);

        void SetCoords(float x, float y);
        void ChangeCoords(float x, float y);     // same as SetCoords(GetCoords + x)
        void SetSize(float r);
        void SetZ(float z);

        void Update(float deltaTime);
        void Signal();
        Ret OnMousePress(float mouseX, float mouseY, float override = false);

        inline static void Init() {
            srand(time(nullptr));
        }

        inline static value::Element Roll() {
            return value::asElem(rand() % value::Element::NONE);
        }

    protected:
        Scene *scene;

        glm::vec3 pos;
        float rd;
        Mesh *face, *borderN, *borderS;

        value::Element elem;

        bool cycle, selected;
        float timePassed;
    };
}