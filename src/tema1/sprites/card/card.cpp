#include "tema1/sprites/card/card.h"

using namespace std;
using namespace m1;

bool Card::meshesCreated;
Mesh
    *Card::circleStorm, *Card::wispStorm,
    *Card::triOz,
    *Card::squMirror, *Card::circMirror2, *Card::triMirror3, *Card::circMirror4,
    *Card::leafLotus,
    *Card::heartBloom, *Card::wispBloom;

// use this only as base for constructors with args
Card::Card() {
    state = value::CardState::HAND;
    
    pos = glm::vec3(0, 0, value::Layer::CARD);
    rx  = 60;
    ry  = 90;
    rs  = 50;
    opq = 0;

    base    = mesh::CreatePoly(4, pos.z, glm::vec3(0xa1/255.0, 0x89/255.0, 0x5f/255.0), true);
    timer   = mesh::CreateHourglass(pos.z + 0.1, glm::vec3(0x94/255.0, 0x79/255.0, 0x5e/255.0), true);
    counter = mesh::CreatePoly(12,  pos.z + 0.1, glm::vec3(0x84/255.0, 0xb9/255.0, 0xc6/255.0), true);
    tborder = mesh::CreateHourglass(pos.z + 0.2, glm::vec3(0x5b/255.0, 0x50/255.0, 0x43/255.0), false);
    cborder = mesh::CreatePoly(12,  pos.z + 0.2, glm::vec3(0x49/255.0, 0x71/255.0, 0x7d/255.0), false);
}

Card::Card(Format f, Scene *scene): Card(f.name, f.type, value::CardCost{ f.elem, f.costOrHP }, Action{ 0, f.value, f.act, f.elem2 }, scene) {}

Card::Card(const string &name, value::CardState next, value::CardCost cost, Action action, Scene *scene): Card() {
    this->name  = name;
    this->next  = next;
    this->cost  = cost;
    this->act   = action;
    this->scene = scene;

    amSelected = false;
    counterValue = action.value;
    if (next == value::CardState::SUMMON)
        timerValue = 3;
    if (next == value::CardState::SUPPORT)
        timerValue = 2;

    hcost = new Dice(cost.elem, scene);
    hcost->SetSize(15);

    circleEventEquip = mesh::CreatePoly(16, pos.z + 0.1,
        next == value::CardState::EVENT ? glm::vec3(0) : glm::vec3(0xff/255.0, 0xff/255.0, 0x35/255.0), false);
    squareEquipGem   = mesh::CreatePoly(4,  pos.z + 0.2, value::eColors[action.elem], true);
    houseSupport     = mesh::CreatePoly(5, pos.z + 0.1, glm::vec3(0), false);

    elemAtkSymbol    = mesh::CreateElement(action.elem, pos.z + 0.9);
    crossHealShield  = mesh::CreateCross(pos.z + 0.9,
        action.act == value::Action::HEAL ? glm::vec3(0x4f/255.0, 0xc7/255.0, 0x29/255.0) : glm::vec3(0xeb/255.0, 0xda/255.0, 0x30/255.0), true);
    squareShieldBase = mesh::CreatePoly(4, pos.z + 0.2, glm::vec3(0x9a/255.0, 0x9a/255.0, 0x9a/255.0), true);
    triShieldEnd     = mesh::CreatePoly(3, pos.z + 0.2, glm::vec3(0x9a/255.0, 0x9a/255.0, 0x9a/255.0), true);
    squareDrawCard   = mesh::CreatePoly(4, pos.z + 0.2, glm::vec3(0x19/255.0, 0x59/255.0, 0x8a/255.0), true);
    hexDrawDice      = mesh::CreatePoly(6, pos.z + 0.9, value::eColors[action.elem], true);
    hexDrawBorder    = mesh::CreatePoly(6, pos.z + 0.9, glm::vec3(0), false);

    randOfftAngle = RADIANS(rand() % 90);

    if (!meshesCreated) {
        meshesCreated = true;

        circleStorm = mesh::CreatePoly(16, pos.z + 0.1, value::eColors[value::Element::ANEMO], true);
        wispStorm   = mesh::CreatePoly(4,  pos.z + 0.1, value::eColors[value::Element::ANEMO], false);

        triOz = mesh::CreatePoly(3, pos.z + 0.1, value::eColors[value::Element::ELECTRO], true);

        squMirror   = mesh::CreatePoly(4,  pos.z + 0.1, value::eColors[value::Element::HYDRO], true);
        circMirror2 = mesh::CreatePoly(16, pos.z + 0.1, value::eColors[value::Element::HYDRO], true);
        triMirror3  = mesh::CreatePoly(3,  pos.z + 0.1, value::eColors[value::Element::HYDRO], true);
        circMirror4 = mesh::CreatePoly(16, pos.z + 0.1, value::eColors[value::Element::HYDRO], false);

        leafLotus = mesh::CreatePoly(3, pos.z + 0.1, value::eColors[value::Element::CRYO], true);

        heartBloom = mesh::CreateHeart(  pos.z + 0.1, value::eColors[value::Element::DENDRO], true);
        wispBloom  = mesh::CreatePoly(4, pos.z + 0.1, value::eColors[value::Element::DENDRO], true);
    }
}

Card::~Card() { printf("[CARD LOG] Card died\n"); }

string           Card::GetName()   { return  name; }
value::CardCost  Card::GetCost()   { return  cost; }
value::CardState Card::GetState()  { return state; }
value::CardState Card::GetNext()   { return  next; }
Card::Action     Card::GetAction() { return   act; }

void Card::SetCoords(float x, float y) {
    pos.x = x;
    pos.y = y;
}

// for regular cards, this doesn't matter since they are gone after play
// for hero cards, this is used to swap between on-field and off-field
void Card::NextState() {
    swap(state, next);
}

bool Card::DecrementCounter() {
    // function only gets called after this card is put on the field,
    // so we KNOW that count is nonzero
    timerValue--;
    // also move these around a bit why not
    randOfftAngle = RADIANS(rand() % 90);
    return timerValue > 0;
}

void Card::RenderMain() {
    value::CardState sel = next;

    if (next == value::CardState::SUMMON) return;
    if (next == value::CardState::HAND) {
        if (state == value::CardState::SUMMON) return;
        sel = state;
    }

    switch (sel) {
    case value::CardState::EQUIP:
        scene->GRenderMesh(squareEquipGem,
            transform::Translate(pos.x, pos.y + 30)
          * transform::Scale(7,7),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        __attribute__((fallthrough));

    case value::CardState::EVENT:
        scene->GRenderMesh(circleEventEquip,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(30,30),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        break;

    case value::CardState::SUPPORT:
        scene->GRenderMesh(houseSupport,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(30,30)
          * transform::Rotate(RADIANS(90)),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        break;

    default:
        printf("3\n");
        break;
    }

    switch (act.act) {
    case value::Action::ATTACK:
        scene->GRenderMesh(elemAtkSymbol,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(18,18),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        break;

    case value::Action::HEAL:
        scene->GRenderMesh(crossHealShield,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(14,14),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        break;

    case value::Action::SHIELD:
        scene->GRenderMesh(crossHealShield,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(6,6),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        scene->GRenderMesh(triShieldEnd,
            transform::Translate(pos.x, pos.y + 15)
          * transform::Scale(15,4)
          * transform::Rotate(RADIANS(90)),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        scene->GRenderMesh(squareShieldBase,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(18,18)
          * transform::Rotate(RADIANS(45)),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        scene->GRenderMesh(triShieldEnd,
            transform::Translate(pos.x, pos.y - 15)
          * transform::Scale(15,4)
          * transform::Rotate(RADIANS(-90)),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        break;

    case value::Action::DRAWC:
        scene->GRenderMesh(squareDrawCard,
            transform::Translate(pos.x - 8, pos.y - 5)
          * transform::Rotate(RADIANS(5))
          * transform::Scale(10,15)
          * transform::Rotate(RADIANS(45)),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        scene->GRenderMesh(squareDrawCard,
            transform::Translate(pos.x + 8, pos.y + 5)
          * transform::Rotate(RADIANS(-5))
          * transform::Scale(10,15)
          * transform::Rotate(RADIANS(45)),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        break;

    case value::Action::DRAWD:
        scene->GRenderMesh(hexDrawDice,
            transform::Translate(pos.x - 10, pos.y - 5)
          * transform::Rotate(RADIANS(5))
          * transform::Scale(10,10)
          * transform::Rotate(RADIANS(90)),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        scene->GRenderMesh(hexDrawBorder,
            transform::Translate(pos.x - 10, pos.y - 5)
          * transform::Rotate(RADIANS(5))
          * transform::Scale(10,10)
          * transform::Rotate(RADIANS(90)),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        scene->GRenderMesh(hexDrawDice,
            transform::Translate(pos.x + 10, pos.y + 5)
          * transform::Rotate(RADIANS(-5))
          * transform::Scale(10,10)
          * transform::Rotate(RADIANS(90)),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        scene->GRenderMesh(hexDrawBorder,
            transform::Translate(pos.x + 10, pos.y + 5)
          * transform::Rotate(RADIANS(-5))
          * transform::Scale(10,10)
          * transform::Rotate(RADIANS(90)),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        break;

    default:
        printf("4\n");
        break;
    }
}

void Card::RenderSpecial() {
    if (name == "Stormzone") {
        scene->GRenderMesh(circleStorm,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(10,10)
        );
        for (int i = 0; i < 6; i++)
            scene->GRenderMesh(wispStorm,
                transform::Translate(pos.x, pos.y)
              * transform::Rotate(mesh::Theta(6,i) + randOfftAngle)
              * transform::Translate(20,0)
              * transform::Scale(i % 2 ? 6 : 10, 5)
              * transform::Rotate(RADIANS(45))
            );
    }

    if (name == "Oz") {
        scene->GRenderMesh(triOz,
            transform::Translate(pos.x, pos.y - 5)
          * transform::Scale(12, 16)
          * transform::Rotate(RADIANS(-90))
        );
        scene->GRenderMesh(triOz,
            transform::Translate(pos.x - 12, pos.y + 4)
          * transform::Scale(2, 1)
          * transform::Shear(RADIANS(90), RADIANS(150))
          * transform::Scale(8, 10)
          * transform::Rotate(M_PI)
        );
        scene->GRenderMesh(triOz,
            transform::Translate(pos.x + 12, pos.y + 4)
          * transform::Scale(2, 1)
          * transform::Shear(RADIANS(90), RADIANS(30))
          * transform::Scale(8, 10)
        );
        scene->GRenderMesh(triOz,
            transform::Translate(pos.x, pos.y + 6)
          * transform::Scale(8,8)
          * transform::Rotate(RADIANS(-90))
        );
        scene->GRenderMesh(triOz,
            transform::Translate(pos.x - 3, pos.y + 12)
          * transform::Scale(3,7)
          * transform::Rotate(RADIANS(90))
        );
        scene->GRenderMesh(triOz,
            transform::Translate(pos.x + 3, pos.y + 12)
          * transform::Scale(3,7)
          * transform::Rotate(RADIANS(90))
        );
    }

    if (name == "Reflection") {
        scene->GRenderMesh(squMirror,
            transform::Translate(pos.x, pos.y - 7)
          * transform::Scale(7.5, 12.5)
        );
        scene->GRenderMesh(circMirror2,
            transform::Translate(pos.x, pos.y + 8)
          * transform::Scale(7.5, 7.5)
        );
        scene->GRenderMesh(circMirror2,
            transform::Translate(pos.x, pos.y + 14)
          * transform::Scale(12,4)
        );
        scene->GRenderMesh(triMirror3,
            transform::Translate(pos.x + 3, pos.y + 18)
          * transform::Shear(RADIANS(65), RADIANS(90))
          * transform::Rotate(RADIANS(90))
          * transform::Scale(10, 7.5)
        );
        scene->GRenderMesh(circMirror4,
            transform::Translate(pos.x, pos.y - 18)
          * transform::Scale(16, 3)
        );
    }

    if (name == "Ice Lotus") {
        for (int i = 0; i < 5; i++)
            scene->GRenderMesh(leafLotus,
                transform::Translate(pos.x + 10 - 5 * i, pos.y -  (i-2) * (i-2))
            * transform::Shear(RADIANS(50 + 20 * i), RADIANS(90))
            * transform::Scale(6, 15 - 2 * (i-2) * (i-2))
            * transform::Rotate(RADIANS(90))
            );
        scene->GRenderMesh(leafLotus,
            transform::Translate(pos.x, pos.y - 10)
          * transform::Scale(30, 3)
          * transform::Rotate(RADIANS(-90))
        );
    }

    if (name == "Bloom Core") {
        scene->GRenderMesh(heartBloom,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(4,4)
        );
        for (int i = 0; i < 6; i++)
            scene->GRenderMesh(wispBloom,
                transform::Translate(pos.x, pos.y)
              * transform::Rotate(mesh::Theta(6,i) + randOfftAngle)
              * transform::Translate(25,0)
              * transform::Scale(6,3)
              * transform::Rotate(RADIANS(45))
            );
    }
}

void Card::Update(float deltaTime) {
    float xL1 = pos.x - rx * 0.75;
    float xL2 = pos.x - rx * 0.65;
    float xL3 = pos.x - rx * 0.45;
    float xR  = pos.x + rs * 0.75;

    float yU1 = pos.y + ry * 0.65;
    float yU2 = pos.y + rs * 0.75;
    float yD1 = pos.y - rs * 0.65;
    float yD2 = pos.y - rs * 0.95;

    if (state == value::CardState::HAND) {
        // since GRenderMesh's depth is an offset, make sure the original is subtracted before going to an absolute value
        scene->GRenderMesh(base,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(rx, ry)
          * transform::Rotate(RADIANS(45)),
        amSelected ? value::Layer::SELECT - pos.z : 0);

        hcost->SetCoords(xL1, yU1);
        hcost->Update(deltaTime);

        scene->GRenderText(Fonts::WENHEI, to_string(cost.amnt),
            baseResX * xL1 / meshResX - 6,
            baseResY * (meshResY - yU1) / meshResY - 9,
        2, cost.elem == value::Element::OMNI ? glm::vec3(0) : glm::vec3(1));

        scene->GRenderMesh(counter,
            transform::Translate(xL3, yD2)
            * transform::Scale(15, 15),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        scene->GRenderMesh(cborder,
            transform::Translate(xL3, yD2)
            * transform::Scale(15, 15),
        amSelected ? value::Layer::SELECT - pos.z : 0);
        scene->GRenderText(
            Fonts::WENHEI, to_string(counterValue),
            baseResX * xL3 / meshResX - 8,
            baseResY * (meshResY - yD2) / meshResY - 10,
        2);
    } else {
        scene->GRenderMesh(base,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(rs, rs)
          * transform::Rotate(RADIANS(45))
        );

        scene->GRenderMesh(timer,
            transform::Translate(xR, yU2)
            * transform::Scale(20, 18)
        );
        scene->GRenderMesh(tborder,
            transform::Translate(xR, yU2)
            * transform::Scale(20, 18)
        );
        scene->GRenderText(
            Fonts::WENHEI, to_string(timerValue),
            baseResX * xR / meshResX - 8,
            baseResY * (meshResY - yU2) / meshResY - 10,
        2);

        scene->GRenderMesh(counter,
            transform::Translate(xL2, yD1)
            * transform::Scale(15, 15)
        );
        scene->GRenderMesh(cborder,
            transform::Translate(xL2, yD1)
            * transform::Scale(15, 15)
        );
        scene->GRenderText(
            Fonts::WENHEI, to_string(counterValue),
            baseResX * xL2 / meshResX - 8,
            baseResY * (meshResY - yD1) / meshResY - 10,
        2);
    }

    RenderMain();
    RenderSpecial();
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
        amSelected = true;
        opq = 0.5;
    }

    return ret;
}

void Card::OnMouseMove(float deltaX, float deltaY) {
    pos.x += deltaX * meshResX;
    pos.y += deltaY * meshResY;
}

void Card::OnMouseRelease() {
    amSelected = false;
    opq = 0;
}
