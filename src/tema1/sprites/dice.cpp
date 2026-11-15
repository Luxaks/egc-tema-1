#include "tema1/sprites/dice.h"

using namespace std;
using namespace m1;

Dice::Dice(Scene *scene) {
    face   = mesh::CreatePoly(6, value::Layer::DICE, value::eColors[value::Element::NONE], true);
    border = mesh::CreatePoly(6, value::Layer::DICE, glm::vec3(0), false);

    this->scene = scene;

    pos = glm::vec3(0);

    timePassed = 0;
    cycle      = false;
}

void Dice::Update(float deltaTime) {
    if (cycle) {
        timePassed += deltaTime;
        if (timePassed >= 0.1) {
            timePassed = 0;
            
            // from testing it appears that rerolls arent too necessary
            glm::vec3 ncol = col;
            while (ncol == col)
                ncol = value::eColors[Roll()];
            col = ncol;

            for (VertexFormat &v : face->vertices)
                v.color = col;
            face->InitFromData(face->vertices, face->indices);
        }
    }

    scene->GRenderMesh(border,
        transform::Translate(550, 250)
      * transform::Rotate(RADIANS(90))
      * transform::Scale(50, 50)
    );
    scene->GRenderMesh(face,
        transform::Translate(550, 250)
      * transform::Rotate(RADIANS(90))
      * transform::Scale(50, 50)
    );
}

void Dice::Signal() {
    cycle = !cycle;
    if (!cycle) timePassed = 0;
}