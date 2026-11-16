#include "tema1/core/player.h"

using namespace std;
using namespace m1;

Player::Player(int id, Scene *scene) {
    this->id    = id;
    this->scene = scene;

    myTurn      = (id == 1);
    selectCard  = nullptr;

    timePassed   = 0;
    diceTrayX    = 1370;
    diceTrayCome = diceTrayGo = false;

    glm::vec3 boardCol = glm::vec3(0xd1 / 255.0, 0xc6 / 255.0, 0xb5 / 255.0);
    areaLine = mesh::CreateRounded(value::Layer::BOARD, boardCol, false);
    areaFill = mesh::CreateRounded(value::Layer::BOARD, boardCol, true);

    dummyCard   = mesh::CreatePoly(4, value::Layer::BOARD, glm::vec3(0x19/255.0, 0x59/255.0, 0x8a/255.0), true);
    dummyBorder = mesh::CreatePoly(4, value::Layer::BOARD, glm::vec3(0x87/255.0, 0x7b/255.0, 0x7c/255.0), false);
    dummySymbol = mesh::CreateNone(   value::Layer::BOARD);

    hand.push_back(new Card("hello", value::CardState::EQUIP, scene));
    hand.push_back(new Card("hello", value::CardState::EQUIP, scene));
    hand.push_back(new Card("hello", value::CardState::EQUIP, scene));
    hand.push_back(new Card("hello", value::CardState::EQUIP, scene));
    hand.push_back(new Card("hello", value::CardState::EQUIP, scene));
    hand.push_back(new Card("hello", value::CardState::EQUIP, scene));
    hand.push_back(new Card("hello", value::CardState::EQUIP, scene));
    hand.push_back(new Card("hello", value::CardState::EQUIP, scene));
    hand.push_back(new Card("hello", value::CardState::EQUIP, scene));
    hand.push_back(new Card("hello", value::CardState::EQUIP, scene));

    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
    dice.push_back(new Dice(scene));
}

void Player::NextTurn() { myTurn = !myTurn; }

void Player::NextHero() {
    if (heroes[selectHero]->GetState() == value::CardState::ACTIVE && heroes[selectHero + 1]->GetHP()) {
        heroes[selectHero]->NextState();
        selectHero = (selectHero + 1) % 3;
        heroes[selectHero]->NextState();
    }
}

void Player::Draw() {
    // draw 2 new cards
 
}

void Player::RenderCardBack(const glm::mat3 &model, float zoft) {
    scene->GRenderMesh(dummyCard,
        model
      * transform::Scale(60, 90)
      * transform::Rotate(RADIANS(45))
    , zoft + 0.1);
    scene->GRenderMesh(dummyBorder,
        model
      * transform::Scale(60, 90)
      * transform::Rotate(RADIANS(45))
    , zoft + 0.2);
    scene->GRenderMesh(dummySymbol,
        model
      * transform::Scale(40, 40)
    , zoft + 0.3);
}

void Player::Update(float deltaTime) {
    float bySelf = myTurn ? 75 : 645;
    float byPlay = myTurn ? 260 : 460;
    int k;

    timePassed += deltaTime;
    if (timePassed >= 2) {
        timePassed = 0;
        diceTrayGo = true;
    }
    if (diceTrayCome) {
        if (diceTrayX <= 1210) {
            diceTrayX  = 1210;
            diceTrayCome = false;
        }
        diceTrayX -= deltaTime * 500;
    }
    if (diceTrayGo) {
        if (diceTrayX >= 1370) {
            diceTrayX  = 1370;
            diceTrayGo = false;
        }
        diceTrayX += deltaTime * 500;
    }

    scene->GRenderMesh(areaLine,
        transform::Translate(70, bySelf)
      * transform::Scale(65, 100)
      * transform::Rotate(RADIANS(45))
    );
    scene->GRenderMesh(areaLine,
        transform::Translate(640, bySelf)
      * transform::Scale(700, 100)
      * transform::Rotate(RADIANS(45))
    );
    if (myTurn)
    scene->GRenderMesh(areaFill,
        transform::Translate(diceTrayX, 2.2 * bySelf)
      * transform::Scale(90, 220)
      * transform::Rotate(RADIANS(45))
    );

    RenderCardBack(
        transform::Translate(70, bySelf)
      * transform::Rotate(myTurn ? RADIANS(-2) : RADIANS(185))
    );
    RenderCardBack(
        transform::Translate(70, bySelf)
      * transform::Rotate(myTurn ? RADIANS(5) : RADIANS(178))
    , 0.3);

    scene->GRenderMesh(areaLine,
        transform::Translate(100, byPlay)
      * transform::Scale(65, 100)
      * transform::Rotate(RADIANS(45))
    );

    k = 1; float cardPosDiv = 1000.0 / (hand.size() + 1);
    if (myTurn) for (Card* &c : hand) {
        if (c != selectCard)
            c->SetCoords(140 + k * cardPosDiv, bySelf);
        c->Update(deltaTime);
        k++;
    } else for (k = 1; k <= hand.size(); k++)
        RenderCardBack(
            transform::Translate(140 + k * cardPosDiv, bySelf)
          * transform::Rotate(M_PI)
        );

    k = 0; // dicePosDiv = 180/3 = 60
    if (myTurn) for (Dice* &d : dice) {
        d->SetCoords(diceTrayX - 30 + (k%2) * 60, 3.85 * bySelf - (k/2) * 50);
        d->Update(deltaTime);
        k++;
    }
}

void Player::OnMousePress(float mouseX, float mouseY) {
    if (!myTurn) return;

    glm::vec2 res = scene->GetResolution();
    for (Card* &c : hand) {
        selectCard = c->OnMousePress(mouseX / res.x, (res.y - mouseY) / res.y);
        if (selectCard != nullptr) break;
    }
}

void Player::OnMouseMove(float mouseX, float mouseY, float deltaX, float deltaY) {
    if (!myTurn) return;
    glm::vec2 res = scene->GetResolution();

    if (selectCard == nullptr) {
        if (1280 * mouseX / res.x > 1140 && 720 * mouseY / res.y > 400) diceTrayCome = true;
        return;
    }

    selectCard->OnMouseMove(deltaX / res.x, - deltaY / res.y);
}

void Player::OnMouseRelease() {
    if (!myTurn || selectCard == nullptr) return;

    selectCard->OnMouseRelease();
    selectCard = nullptr;
}

