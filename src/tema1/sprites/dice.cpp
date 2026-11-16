#include "tema1/sprites/dice.h"

using namespace std;
using namespace m1;

Dice::Dice(Scene *scene) {
    this->scene = scene;

    face    = mesh::CreatePoly(6, value::Layer::DICE, value::eColors[value::Element::NONE], true);
    borderN = mesh::CreatePoly(6, value::Layer::DICE + 0.1, glm::vec3(0), false);
    borderS = mesh::CreatePoly(6, value::Layer::DICE + 0.1, glm::vec3(0xf7/255.0, 0xb6/255.0, 0x79/255.0), false);

    pos = glm::vec3(0);
    rd  = 20;

    timePassed = 0;
    cycle      = false;
    selected   = false;
}

void Dice::SetCoords(float x, float y) {
    pos.x = x;
    pos.y = y;
}

void Dice::SetSize(float r) {
    rd    = r;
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

    scene->GRenderMesh(selected ? borderS : borderN,
        transform::Translate(pos.x, pos.y)
      * transform::Rotate(RADIANS(90))
      * transform::Scale(rd, rd)
    );
    scene->GRenderMesh(face,
        transform::Translate(pos.x, pos.y)
      * transform::Rotate(RADIANS(90))
      * transform::Scale(rd, rd)
    );
}

void Dice::Signal() {
    cycle = !cycle;
    if (!cycle) timePassed = 0;
}