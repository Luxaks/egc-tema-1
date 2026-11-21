#include "tema1/sprites/dice.h"

using namespace std;
using namespace m1;

Dice::Dice(value::Element elem, Scene *scene) {
    this->elem  = elem;
    this->scene = scene;

    face    = mesh::CreatePoly(6, value::Layer::DICE, value::eColors[elem], true);
    borderN = mesh::CreatePoly(6, value::Layer::DICE + 0.1, glm::vec3(0), false);
    borderS = mesh::CreatePoly(6, value::Layer::DICE + 0.1, glm::vec3(0xf7/255.0, 0xb6/255.0, 0x79/255.0), false);

    pos = glm::vec3(0);
    rd  = 20;

    timePassed = 0;
    cycle      = false;
    selected   = false;
}

bool Dice::IsSelected() { return selected; }
value::Element Dice::GetElem() { return elem; }

void Dice::SetElem(value::Element elem) {
    this->elem = elem;
    for (VertexFormat &v : face->vertices)
        v.color = value::eColors[elem];
    face->InitFromData(face->vertices, face->indices);
}

void Dice::SetCoords(float x, float y) {
    pos.x = x;
    pos.y = y;
}

void Dice::ChangeCoords(float x, float y) {
    pos.x += x;
    pos.y += y;
}

void Dice::SetSize(float r) {
    rd    = r;
}

// borderS is not updated since these are unselectable anyway
void Dice::SetZ(float z) {
    for (VertexFormat &v : face->vertices)
        v.position = glm::vec3(v.position.x, v.position.y, z);
    for (VertexFormat &v : borderN->vertices)
        v.position = glm::vec3(v.position.x, v.position.y, z + 0.1);
}

void Dice::Update(float deltaTime) {
    if (cycle) {
        selected = false;
        timePassed += deltaTime;
        if (timePassed >= 0.1) {
            timePassed = 0;
            
            // from testing it appears that rerolls arent too necessary
            value::Element ne = elem;
            while (ne == elem) ne = Roll();
            elem = ne;

            for (VertexFormat &v : face->vertices)
                v.color = value::eColors[elem];
            face->InitFromData(face->vertices, face->indices);
        }
    }

    scene->GRenderMesh(face,
        transform::Translate(pos.x, pos.y)
      * transform::Rotate(RADIANS(90))
      * transform::Scale(rd, rd)
    );
    scene->GRenderMesh(selected ? borderS : borderN,
        transform::Translate(pos.x, pos.y)
      * transform::Rotate(RADIANS(90))
      * transform::Scale(rd, rd)
    );
}

void Dice::Signal() {
    cycle = !cycle;
    if (!cycle) timePassed = 0;
}

Dice::Ret Dice::OnMousePress(float mouseX, float mouseY, float override) {
    if (override) {
        selected = !selected;
        return { elem, selected };
    }

    // get square hitbox for simplicity (error is small either way)
    float px0 = (pos.x - rd) / meshResX;
    float py0 = (pos.y - rd) / meshResY;
    float px1 = (pos.x + rd) / meshResX;
    float py1 = (pos.y + rd) / meshResY;

    // return element + selection status if die has been touched
    if (px0 <= mouseX && mouseX <= px1
     && py0 <= mouseY && mouseY <= py1) {
        selected = !selected;
        return { elem, selected };
    }
    
    // NONE = the die has not been touched
    return { value::Element::NONE, false };
}