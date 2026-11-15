#include "tema1/sprites/card/card.h"

using namespace std;
using namespace m1;

Card::Card(const string &name, value::CardState next, Scene *scene) {
    this->name  = name;
    this->next  = next;
    this->scene = scene;

    state = value::CardState::HAND;
    
    pos = glm::vec3(0, 0, value::Layer::CARD);
    rx = ry = 50; opq = 0;
    mesh = mesh::CreatePoly(4, pos.z, glm::vec3(0xd1 / 255.0, 0xc6 / 255.0, 0xb5 / 255.0), true);
    overlay = mesh::CreatePoly(4, pos.z + 0.1, glm::vec3(0x5f/255.0, 0xa4/255.0, 0xd5/255.0), true);
}

Mesh* Card::GetMesh() { return mesh; }
string Card::GetName() { return name; }
value::CardState Card::GetState() { return state; }
glm::vec3 Card::GetCoords() { return pos; }

void Card::SetCoords(float x, float y) {
    pos = glm::vec3(x, y, pos.z);
}

// for regular cards, this doesn't matter since they are gone after play
// for hero cards, this is used to swap between on-field and off-field
void Card::NextState() {
    swap(state, next);
}

void Card::Update(float deltaTime) {
    scene->GRenderMesh(mesh,
        transform::Translate(pos.x, pos.y)
      * transform::Rotate(RADIANS(45))
      * transform::Scale(rx, ry)
    );

    scene->GRenderMesh(overlay,
        transform::Translate(pos.x, pos.y)
      * transform::Rotate(RADIANS(45))
      * transform::Scale(rx + 20, ry + 20),
    opq);
}

Card* Card::OnMouseBtnPress(float mouseX, float mouseY) {
    Card *ret = nullptr;
    float px0 = (pos.x - rx) / 1280;
    float py0 = (pos.y - ry) / 720;
    float px1 = (pos.x + rx) / 1280;
    float py1 = (pos.y + ry) / 720;

    // printf("%s\n", name.c_str());
    // printf("l/bot: %.4f %.4f\n", px0, py0);
    // printf("mouse: %.4f %.4f\n", mouseX, mouseY);
    // printf("r/top: %.4f %.4f\n", px1, py1);

    if (px0 <= mouseX && mouseX <= px1
     && py0 <= mouseY && mouseY <= py1) {
        printf("i have been touched\n");
        ret = this;
        opq = 0.5;
    }

    return ret;
}

void Card::OnMouseBtnMove(float deltaX, float deltaY) {
    pos.x += deltaX * 1280;
    pos.y += deltaY * 720;
}

void Card::OnMouseBtnRelease() {
    opq = 0;
}
