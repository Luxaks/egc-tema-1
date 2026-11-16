#include "tema1/sprites/card/hero.h"

using namespace std;
using namespace m1;

Hero::Hero(const std::string &name, value::Element elem, int hp, Scene *scene): Card() {
    this->name  = name;
    this->elem  = elem;
    this->scene = scene;
    this->maxHp = this->hp = hp;

    state = value::CardState::INACTIVE;
    next  = value::CardState::ACTIVE;

    heart = mesh::CreateHeart(0, glm::vec3(0x96/255.0, 0x32/255.0, 0x54/255.0), true);
}

int Hero::GetHP() { return hp; }

void Hero::Update(float deltaTime) {
    scene->GRenderMesh(base,
        transform::Translate(pos.x, pos.y)
      * transform::Scale(rx, ry)
      * transform::Rotate(RADIANS(45))
    );
}

Card* Hero::OnMousePress(float mouseX, float mouseY) {
    Card *ret = nullptr;
    float px0 = (pos.x - rx) / meshResX;
    float py0 = (pos.y - ry) / meshResY;
    float px1 = (pos.x + rx) / meshResX;
    float py1 = (pos.y + ry) / meshResY;

    if (px0 <= mouseX && mouseX <= px1
     && py0 <= mouseY && mouseY <= py1)
        ret = this;

    return ret;
}