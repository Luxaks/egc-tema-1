#include "tema1/core/player.h"

using namespace std;
using namespace m1;

Player::Player(Scene *scene) {
    this->scene = scene;

    deckArea = mesh::CreateRounded(value::Layer::BOARD, glm::vec3(0xd1 / 255.0, 0xc6 / 255.0, 0xb5 / 255.0), false);
}

void Player::NextHero() {
    if (heroes[heroSelected]->GetState() == value::CardState::ACTIVE && heroes[heroSelected + 1]->GetHP()) {
        heroes[heroSelected]->NextState();
        heroSelected = (heroSelected + 1) % 3;
    }
}

void Player::Update(float deltaTime) {
    scene->GRenderMesh(deckArea,
        transform::Translate(100, 100)
      * transform::Scale(80, 120)
      * transform::Rotate(RADIANS(45))
    );
}

void Player::OnMouseBtnPress(float mouseX, float mouseY) {

}

void Player::OnMouseBtnMove(float deltaX, float deltaY) {

}

void Player::OnMouseBtnRelease() {

}

