#include "tema1/sprites/card/hero.h"

using namespace std;
using namespace m1;

Hero::Hero(const std::string &name, Scene *scene) {
    this->name  = name;
    this->scene = scene;

    state = value::CardState::INACTIVE;
    next  = value::CardState::ACTIVE;

    heart = mesh::CreateHeart(0, glm::vec3(0x96/255.0, 0x32/255.0, 0x54/255.0), true);
}

int Hero::GetHP() { return hp; }

void Hero::Update(float deltaTime) {
    // scene->GRenderMesh(mesh,
    // );
}