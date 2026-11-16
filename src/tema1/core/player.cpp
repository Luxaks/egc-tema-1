#include "tema1/core/player.h"

using namespace std;
using namespace m1;

Player::Player(int id, Scene *scene) {
    this->id    = id;
    this->scene = scene;

    myTurn  = (id == 1);  // first player always goes first
    AIHuman = (id == 1) && scene->AIOpponent;
    AISelf  = (id == 2) && scene->AIOpponent;

    playCard    = nullptr;
    selectCard  = nullptr;
    selectHero  = 0;

    timePassed    = 0;
    diceTrayX     = 1370;
    diceTrayState = 0;

    glm::vec3 boardCol = glm::vec3(0xd1 / 255.0, 0xc6 / 255.0, 0xb5 / 255.0);
    areaLine = mesh::CreateRounded(value::Layer::BOARD, boardCol, false);
    areaFill = mesh::CreateRounded(value::Layer::BOARD, boardCol, true);

    dummyCard   = mesh::CreatePoly(4, value::Layer::BOARD, glm::vec3(0x19/255.0, 0x59/255.0, 0x8a/255.0), true);
    dummyBorder = mesh::CreatePoly(4, value::Layer::BOARD, glm::vec3(0x87/255.0, 0x7b/255.0, 0x7c/255.0), false);
    dummySymbol = mesh::CreateNone(   value::Layer::BOARD);

    if (id == 1) dice = {
        new Dice(value::Element::NONE, scene),
        new Dice(value::Element::NONE, scene),
        new Dice(value::Element::NONE, scene),
        new Dice(value::Element::NONE, scene),
        new Dice(value::Element::NONE, scene),
        new Dice(value::Element::NONE, scene),
        new Dice(value::Element::NONE, scene),
        new Dice(value::Element::NONE, scene),
    };

    // first 3 cards are always heroes
    deck = {
        Card::Format("Ganyu",  value::Element::CRYO, 10),
        Card::Format("Shenhe", value::Element::CRYO, 10),
        Card::Format("Skirk",  value::Element::CRYO, 10),

        Card::Format("1", value::Element::NONE, 2, value::CardState::SUMMON),
        Card::Format("2", value::Element::OMNI, 2, value::CardState::SUMMON),
        Card::Format("3", value::Element::ANEMO, 2, value::CardState::SUMMON),
        Card::Format("1", value::Element::GEO, 2, value::CardState::SUPPORT),
        Card::Format("2", value::Element::PYRO, 2, value::CardState::SUPPORT),
        Card::Format("3", value::Element::CRYO, 2, value::CardState::SUPPORT),
        Card::Format("4", value::Element::DENDRO, 2, value::CardState::SUPPORT),
    };

    heroes[0] = new Hero(deck[0].name, deck[0].elem, deck[0].costOrHP, scene);
    heroes[1] = new Hero(deck[1].name, deck[1].elem, deck[1].costOrHP, scene);
    heroes[2] = new Hero(deck[2].name, deck[2].elem, deck[2].costOrHP, scene);
    deck.erase(deck.begin() + 0, deck.begin() + 3);

    auto rng = default_random_engine { Dice::Roll() };
    shuffle(deck.begin(), deck.end(), rng);
}

void Player::NextTurn() {
    myTurn = !myTurn;
    if (myTurn) Draw(2);
    else        diceTrayState = 4;
}

void Player::NextHero() {
    if (heroes[selectHero + 1]->GetHP()) {
        heroes[selectHero]->NextState();
        selectHero = (selectHero + 1) % 3;
        heroes[selectHero]->NextState();
    }
}

void Player::Draw(int n) {
    while (n--) {
        if (hand.size() == maxHandSize || !deck.size())
            break;
        Card::Format newCard = deck.back();
        deck.pop_back();
        hand.push_back(new Card(newCard.name, newCard.type, newCard.elem, newCard.costOrHP, scene));
    }
}

void Player::Signal() {
    for (int &x : selectDice) x = 0;
    for (Dice* &d : dice)
        d->Signal();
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

bool Player::AddDice(Dice::Ret die) {
    if (die.elem == value::Element::NONE)
        return false;

    if (die.selected)
        selectDice[die.elem]++;
    else
        selectDice[die.elem]--;

    return true;
}

void Player::RemoveDice() {
    for (int k = 0; k < dice.size(); k++)
        if (dice[k]->IsSelected()) {
            AddDice(dice[k]->OnMousePress(0,0,true));
            dice.erase(dice.begin() + k);
            k--;
        }
}

void Player::CheckCost() {
    if (playCard == nullptr) return;

    Card::Cost cost = playCard->GetCost();
    int mcost[value::Element::NONE] = {0};

    /*  selectDice scheme:
     *      sD[OMNI] = omni dice, count towards all elements
     *      sD[elem] = elemental dice for each element
     *
     *  mcost scheme:
     *      mcost[OMNI] = sum of sD           -> any dice of any element
     *      mcost[elem] = sD[OMNI] + sD[elem] -> dice counting towards elem
     *
     *  for cost.elem == NONE: mcost[OMNI] == cost.amnt (any dice)
     *
     *  for cost.elem == elem: mcost[elem] == cost.amnt && mcost[!elem] == 0 (i.e. only OMNI and elem allowed)
     *
     *  for cost.elem == OMNI: like case 2, but for any elem (matching dice)
     */

        mcost[value::Element::OMNI] += selectDice[value::Element::OMNI];
    for (int e = value::Element::ANEMO; e < value::Element::NONE; e++) {
        mcost[value::asElem(e)]     += selectDice[value::Element::OMNI];
        mcost[value::asElem(e)]     += selectDice[value::asElem(e)];
        mcost[value::Element::OMNI] += selectDice[value::asElem(e)];
    }

    bool hasAmnt = false, tooMuch = false;
    switch (cost.elem) {
    case value::Element::NONE:
        printf("any: ");
        hasAmnt = mcost[value::Element::OMNI] == cost.amnt;
        break;

    case value::Element::OMNI:
        printf("match: ");
        for (int e = value::Element::ANEMO; e < value::Element::NONE && !tooMuch; e++) {
            if (mcost[value::asElem(e)] == cost.amnt) {
                if (!hasAmnt) hasAmnt = true;
                else          tooMuch = true;
            }
        }
        if (tooMuch && selectDice[value::Element::OMNI] == cost.amnt) {
            hasAmnt = true; tooMuch = false;
        }
        break;

    default:
        printf("exact: ");
        hasAmnt = mcost[cost.elem] == cost.amnt;
        for (int e = value::Element::ANEMO; e < value::Element::NONE && !tooMuch; e++)
            if ((mcost[value::asElem(e)] - selectDice[value::Element::OMNI]) && value::asElem(e) != cost.elem)
                tooMuch = true;
        break;
    }

    if (hasAmnt && !tooMuch)
        RemoveDice();
}

void Player::Update(float deltaTime) {
    AITurn  = AIHuman || (myTurn && !AISelf);

    float bySelf, byPlay;
    int k;
    
    if (scene->AIOpponent) {
        bySelf = (id == 1) ?  75 : 645;
        byPlay = (id == 1) ? 260 : 460;
    } else {
        bySelf = myTurn ?  75 : 645;
        byPlay = myTurn ? 260 : 460;
    }

    switch (diceTrayState) {
    case 1:
        diceTrayX -= deltaTime * 500;
        if (diceTrayX <= 1210) {
            diceTrayX  = 1210;
            diceTrayState = 2;
        }
        break;
    case 3:
        timePassed += deltaTime;
        if (timePassed >= 0.3) {
            timePassed = 0;
            diceTrayState = 4;
        }
        break;
    case 4:
        diceTrayX += deltaTime * 500;
        if (diceTrayX >= 1370) {
            diceTrayX  = 1370;
            diceTrayState = 0;
        }
        break;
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
    if (AITurn)
    scene->GRenderMesh(areaFill,
        transform::Translate(diceTrayX, 2.2 * bySelf)
      * transform::Scale(90, 220)
      * transform::Rotate(RADIANS(45))
    );

    if (deck.size() > 0)
    RenderCardBack(
        transform::Translate(70, bySelf)
      * transform::Rotate(AITurn ? RADIANS(-2) : RADIANS(185))
    );
    if (deck.size() > 1)
    RenderCardBack(
        transform::Translate(70, bySelf)
      * transform::Rotate(AITurn ? RADIANS(5) : RADIANS(178))
    , 0.3);

    scene->GRenderMesh(areaLine,
        transform::Translate(100, byPlay)
      * transform::Scale(65, 100)
      * transform::Rotate(RADIANS(45))
    );

    k = 1; float cardPosDiv = 1000.0 / (hand.size() + 1);
    if (AITurn) for (Card* &c : hand) {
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
    if (AITurn) for (Dice* &d : dice) {
        d->SetCoords(diceTrayX - 30 + (k%2) * 60, 3.85 * bySelf - (k/2) * 50);
        d->Update(deltaTime);
        k++;
    }

    k = 0;
    for (Hero* &h : heroes) {
        int offt = 0;
        if (k != selectHero) offt =  30;
        if (AITurn) offt = -offt;

        h->SetCoords(500 + k * 140, byPlay + offt);
        h->Update(deltaTime);
        k++;
    }
}

void Player::OnMousePress(float mouseX, float mouseY) {
    if (AISelf)  return;
    if (!myTurn) return;

    for (Card* &c : hand) {
        selectCard = c->OnMousePress(mouseX, mouseY);
        if (selectCard != nullptr) break;
    }

    int k = 0;
    for (Hero* &h : heroes) {
        if (h->OnMousePress(mouseX, mouseY) != nullptr) {
            selectHero = k;
            break;
        }
        k++;
    }

    for (Dice* &d : dice) {
        if (AddDice(d->OnMousePress(mouseX, mouseY)))
            break;
    }
}

void Player::OnMouseMove(float mouseX, float mouseY, float deltaX, float deltaY) {
    if (AISelf)  return;
    if (!myTurn) return;

    if (selectCard != nullptr)
        selectCard->OnMouseMove(deltaX, deltaY);

    if ((diceTrayState == 0 || diceTrayState == 3)
     && meshResX * mouseX > 1140
     && meshResY * mouseY < 320
    ) {
        diceTrayState = 1;
        timePassed    = 0;
    }

    if (diceTrayState == 2
     && (meshResX * mouseX < 1140
     ||  meshResY * mouseY > 320)
    )
        diceTrayState = 3;
}

void Player::OnMouseRelease(float mouseX, float mouseY) {
    if (AISelf) return;
    if (!myTurn || selectCard == nullptr) return;

    if (meshResY * mouseY > 320)
        playCard = selectCard;

    CheckCost();
    selectCard->OnMouseRelease();
    selectCard = nullptr;
}

