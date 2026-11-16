#include "tema1/sprites/card/card.h"

using namespace std;
using namespace m1;

// use this only as base for constructors with args
Card::Card() {
    state = value::CardState::HAND;
    
    pos = glm::vec3(0, 0, value::Layer::CARD);
    rx = 60;
    ry = 90;
    opq = 0;

    base    = mesh::CreatePoly(4, pos.z, glm::vec3(1), true);
    overlay = mesh::CreatePoly(4, pos.z + 0.1, glm::vec3(0x5f/255.0, 0xa4/255.0, 0xd5/255.0), true);
}

Card::Card(const string &name, value::CardState next, value::Element ecost, int icost, Scene *scene): Card() {
    this->name  = name;
    this->next  = next;
    this->scene = scene;

    cost.elem = ecost;
    cost.amnt = icost;

    hcost = new Dice(cost.elem, scene);
    hcost->SetSize(15);
}

string           Card::GetName()  { return  name; }
Card::Cost       Card::GetCost()  { return  cost; }
value::CardState Card::GetState() { return state; }

void Card::SetCoords(float x, float y) {
    pos.x = x;
    pos.y = y;
}

// for regular cards, this doesn't matter since they are gone after play
// for hero cards, this is used to swap between on-field and off-field
void Card::NextState() {
    swap(state, next);
}

void Card::Update(float deltaTime) {
    float cx = pos.x - rx * 0.75;
    float cy = pos.y + ry * 0.65;

    scene->GRenderMesh(base,
        transform::Translate(pos.x, pos.y)
      * transform::Scale(rx, ry)
      * transform::Rotate(RADIANS(45))
    );

    hcost->SetCoords(cx, cy);
    hcost->Update(deltaTime);
    scene->GRenderText(Fonts::WENHEI, to_string(cost.amnt),
        baseResX * cx / meshResX - 6,
        baseResY * (meshResY - cy) / meshResY - 7,
    2, glm::vec3(1));

    // scene->GRenderMesh(overlay,
    //     transform::Translate(pos.x, pos.y)
    //   * transform::Scale(rx + 5, ry + 5)
    //   * transform::Rotate(RADIANS(45))
    // , 0.0, opq);
}

Card* Card::OnMousePress(float mouseX, float mouseY) {
    Card *ret = nullptr;
    float px0 = (pos.x - rx) / meshResX;
    float py0 = (pos.y - ry) / meshResY;
    float px1 = (pos.x + rx) / meshResX;
    float py1 = (pos.y + ry) / meshResY;

    // printf("%s\n", name.c_str());
    // printf("l/bot: %.4f %.4f\n", px0, py0);
    // printf("mouse: %.4f %.4f\n", mouseX, mouseY);
    // printf("r/top: %.4f %.4f\n", px1, py1);

    if (px0 <= mouseX && mouseX <= px1
     && py0 <= mouseY && mouseY <= py1) {
        ret = this;
        opq = 0.5;
    }

    return ret;
}

void Card::OnMouseMove(float deltaX, float deltaY) {
    pos.x += deltaX * meshResX;
    pos.y += deltaY * meshResY;
}

void Card::OnMouseRelease() {
    opq = 0;
}
