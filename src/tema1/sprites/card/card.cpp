#include "tema1/sprites/card/card.h"

#include <iostream>

using namespace std;
using namespace m1;

Card::Card() : Card::Card("default", glm::vec3(1,0,0)) {}
Card::~Card() {
    printf("%s gone\n", name.c_str());
}

Card::Card(const string &name, glm::vec3 color) {
    this->name = name; pos = glm::vec3(0);
    mesh = tmesh::CreateSquare(100, color, true, 0);
}

Mesh* Card::GetMesh() { return mesh; }

string Card::GetName() { return name; }

glm::vec3 Card::GetCoords() { return pos; }
void Card::SetCoords(float x, float y) {
    pos = glm::vec3(x, y, pos.z);
    printf("%.2f %.2f\n", pos.x, pos.y);
}

void Card::Update(float deltaTime) {}

Card* Card::OnMouseBtnPress(float mouseX, float mouseY) {
    Card *ret = nullptr;
    float px0 = pos.x / 1280;
    float py0 = pos.y / 720;
    float px1 = (pos.x + 100) / 1280;
    float py1 = (pos.y + 100) / 720;

    printf("%s\n", name.c_str());
    printf("l/bot: %.4f %.4f\n", px0, py0);
    printf("mouse: %.4f %.4f\n", mouseX, mouseY);
    printf("r/top: %.4f %.4f\n", px1, py1);

    if (px0 <= mouseX && mouseX <= px1
     && py0 <= mouseY && mouseY <= py1) {
        printf("i have been touched\n");
        ret = this;
    }
    printf("\n");

    return ret;
}

void Card::OnMouseBtnMove(float deltaX, float deltaY) {
    pos.x += deltaX * 1280;
    pos.y += deltaY * 720;
}

void Card::OnMouseBtnRelease() {}
