#include "tema1/core/player.h"

using namespace std;
using namespace m1;

Player::Player(int id, vector<Card::Format>& deck, Scene* scene) {
    this->id    = id;
    this->deck  = deck;
    this->scene = scene;

    selectCard  = nullptr;
    selectHero  = 0;

    timePassed    = 0;
    diceTrayX     = 1370;
    diceTrayState = 0;
    rolling = false;

    glm::vec3 boardCol = glm::vec3(0xd1 / 255.0, 0xc6 / 255.0, 0xb5 / 255.0);
    areaLine = mesh::CreateRounded(value::Layer::BOARD, boardCol, false);
    areaFill = mesh::CreateRounded(value::Layer::BOARD, boardCol, true);

    dummyCard   = mesh::CreatePoly(4, value::Layer::BOARD, glm::vec3(0x19/255.0, 0x59/255.0, 0x8a/255.0), true);
    dummyBorder = mesh::CreatePoly(4, value::Layer::BOARD, glm::vec3(0x87/255.0, 0x7b/255.0, 0x7c/255.0), false);
    dummySymbol = mesh::CreateNone(   value::Layer::BOARD);

    button      = mesh::CreatePoly(16, value::Layer::BOARD, boardCol, true);
    hgEnded     = mesh::CreateHourglass(value::Layer::BOARD, boardCol, true);
    squEnded    = mesh::CreatePoly(4, value::Layer::BOARD + 0.1, glm::vec3(0x63/255.0, 0x5d/255.0, 0x64/255.0), true);
    atkSymbol   = mesh::CreateLobed(24, value::Layer::BOARD + 0.1, 1.7, 3.2,  5, 6, value::eColors[value::Element::NONE], false);
    skillSymbol = mesh::CreateLobed(24, value::Layer::BOARD + 0.1, 1.7, 3.2, 15, 6, value::eColors[value::Element::NONE], false);

    atkCost   = new Dice(value::Element::NONE, scene);
    skillCost = new Dice(value::Element::NONE, scene);
    atkCost->SetSize(15);
    skillCost->SetSize(15);

    // first 3 cards of deck are always heroes
    heroes[0] = new Hero(deck[0].name, deck[0].elem, deck[0].costOrHP, scene);
    heroes[1] = new Hero(deck[1].name, deck[1].elem, deck[1].costOrHP, scene);
    heroes[2] = new Hero(deck[2].name, deck[2].elem, deck[2].costOrHP, scene);
    this->deck.erase(this->deck.begin() + 0, this->deck.begin() + 3);
    // shuffle rest of deck to get playable cards
    // (actually we shuffle it in game already)
    // auto rng = default_random_engine { Dice::Roll() };
    // shuffle(deck.begin(), deck.end(), rng);

    // PSEUDO -> get cost and ATTACK / SKILL
    abilities[0] = new Card(
        "Skill 0", value::CardState::PSEUDO, { heroes[0]->GetElem(), 3 },
        { id, 0, value::Action::SKILL, value::Element::NONE }, scene
    );
    abilities[1] = new Card(
        "Skill 1", value::CardState::PSEUDO, { heroes[1]->GetElem(), 3 },
        { id, 0, value::Action::SKILL, value::Element::NONE }, scene
    );
    abilities[2] = new Card(
        "Skill 2", value::CardState::PSEUDO, { heroes[2]->GetElem(), 3 },
        { id, 0, value::Action::SKILL, value::Element::NONE }, scene
    );
    abilities[3] = new Card(
        "Attack", value::CardState::PSEUDO, { value::Element::NONE, 2 },
        { id, 0, value::Action::ATTACK, value::Element::NONE }, scene
    );
}

void Player::StartTurn(int first, int nCards, bool baseVisible) {
    myTurn = firstTurn = id == first;
    ended  = false;
    this->baseVisible = baseVisible;
    visible = scene->AIOpponent ? baseVisible : myTurn;

    dice.clear();
    AddDice(8);
    Draw(nCards);

    // not a problem if we do this turn 1 since there will be no supports :D
    bool cont; int k;
    do {
        k = 0; cont = false;
        for (Card* &c : support) {
            Card::Action a = c->GetAction();
            selectCard = new Card(Card::Format(
                string("Resolve ") + c->GetName(), value::Element::NONE, 0,
                value::CardState::EVENT, a.act, a.value, a.elem
            ), scene);
            PlayCard();
            selectCard = nullptr;

            if (!c->DecrementCounter()) {
                cont = true;
                break;
            } else k++;
        }
        if (cont)
            support.erase(support.begin() + k);
    } while (cont);

    // AI gets 4-7 actions to ensure it doesn't go on for too long
    if (scene->AIOpponent && id == 2) {
        playLimitAI = rand() % 4 + 4;
        printf("[AI LOG] Will take %d actions\n", playLimitAI);
    }

    // clear freeze status between rounds
    // (optionally clear applied element, but this is not the case in the original game)
    for (k = 0; k < 3; k++) {
        // heroes[k]->applied = value::Element::NONE;
        heroes[k]->frozen  = false;
    }
}

void Player::NextTurn() {
    myTurn = !myTurn;
    timeAI = 0;
    visible = scene->AIOpponent ? baseVisible : myTurn;
    if (!myTurn) diceTrayState = 4;
}

void Player::MakeAIChoice() {
    int prev  = selectHero - 1; if (prev < 0) prev = 2;
    int succ  = selectHero + 1; if (succ > 2) succ = 0;
    int card  = rand() % hand.size();
    int chn   = rand() % 17; value::AIChoice choice;

    playLimitAI--;

    /*  action weights:
     *
     *      card:       6
     *      attack:     4
     *      skill:      2
     *      switch:     2
     *      end:        3
     */
    
         if (chn <  6)    choice = value::AIChoice::PLAY_CARD;
    else if (chn < 10)    choice = value::AIChoice::HERO_ATK;
    else if (chn < 12)    choice = value::AIChoice::HERO_SKILL;
    else if (chn < 13)    choice = value::AIChoice::HERO_CHANGE_A;
    else if (chn < 14)    choice = value::AIChoice::HERO_CHANGE_B;
    else if (chn < 17)    choice = value::AIChoice::END_ROUND;
    if (playLimitAI == 0) choice = value::AIChoice::END_ROUND;
    
    switch (choice) {
    case value::AIChoice::PLAY_CARD:
        printf("[AI LOG] Play card\n");
        selectCard = hand[card];
        PlayCard();
        break;

    case value::AIChoice::HERO_ATK:
        printf("[AI LOG] Use attack\n");
        selectCard = abilities[3];
        PlayCard();
        break;

    case value::AIChoice::HERO_SKILL:
        printf("[AI LOG] Use skill\n");
        selectCard = abilities[selectHero];
        PlayCard();
        break;

    case value::AIChoice::HERO_CHANGE_A:
        printf("[AI LOG] Change next hero\n");
        if (heroes[succ]->GetHP()) {
            selectCard = heroes[succ]->OnMousePress((500.0 + succ * 140) / meshResX, 490.0 / meshResY);
            PlayCard();
        }
        break;

    case value::AIChoice::HERO_CHANGE_B:
        printf("[AI LOG] Change prev hero\n");
        if (heroes[prev]->GetHP()) {
            selectCard = heroes[prev]->OnMousePress((500.0 + prev * 140) / meshResX, 490.0 / meshResY);
            PlayCard();
        }
        break;

    case value::AIChoice::END_ROUND:
        printf("[AI LOG] End round\n");
        EndTurn();
        break;

    default:
        printf("lol\n");
        break;
    }

    selectCard = nullptr;
}

// at least one hero still alive
// (and when they're dying we'll be still alive)
bool Player::StillAlive() {
    return heroes[0]->GetHP() || heroes[1]->GetHP() || heroes[2]->GetHP();
}

void Player::Resolve() {
    bool cont; int k;
    do {
        k = 0; cont = false;
        for (Card* &c : summon) {
            Card::Action a = c->GetAction();
            selectCard = new Card(Card::Format(
                string("Resolve ") + c->GetName(), value::Element::NONE, 0,
                value::CardState::EVENT, a.act, a.value, a.elem
            ), scene);
            PlayCard();
            selectCard = nullptr;

            if (!c->DecrementCounter()) {
                cont = true;
                break;
            } else k++;
        }
        if (cont)
            summon.erase(summon.begin() + k);
    } while (cont);
}

void Player::NextHero() {
    int prev = selectHero - 1; if (prev < 0) prev = 2;
    int succ = selectHero + 1; if (succ > 2) succ = 0;

    if (heroes[succ]->GetHP() != 0) {
        heroes[selectHero]->NextState();
        heroes[succ]->NextState();
        selectHero = succ;
    } else
    if (heroes[prev]->GetHP() != 0) {
        heroes[selectHero]->NextState();
        heroes[prev]->NextState();
        selectHero = prev;
    }
}

void Player::Damage(value::CardCost dmg) {
    int prev = selectHero - 1; if (prev < 0) prev = 2;
    int succ = selectHero + 1; if (succ > 2) succ = 0;

    value::DmgResult res = heroes[selectHero]->Damage(dmg);

    // btw reactions arent recursive
    // so even if current attack causes an inactive hero to react,
    // nothing will happen further (discard res of those dmg steps)
    switch (res) {
    case value::DmgResult::RES_SWIRL:
        printf("[PLAYER LOG] Attack swirled [%d]\n", id);
        heroes[prev]->Damage(value::CardCost{ dmg.elem, 1 });
        heroes[succ]->Damage(value::CardCost{ dmg.elem, 1 });
        break;
    case value::DmgResult::RES_CRYST:
        printf("[PLAYER LOG] Attack crystallized [%d]\n", id);
        break;
    case value::DmgResult::RES_PIERCE:
        printf("[PLAYER LOG] Attack pierced [%d]\n", id);
        heroes[prev]->Damage(value::CardCost{ value::Element::NONE, 1 });
        heroes[succ]->Damage(value::CardCost{ value::Element::NONE, 1 });
        break;
    case value::DmgResult::RES_SWITCH:
        printf("[PLAYER LOG] Attack forced a switch [%d]\n", id);
        NextHero();
        break;
    case value::DmgResult::RES_BLOOM:
        printf("[PLAYER LOG] Attack bloomed [%d]\n", id);
        break;
    default:
        printf("[PLAYER LOG] No attack effect [%d]\n", id);
        break;
    }

    scene->EnemySignal(id, res);

    if (heroes[selectHero]->GetHP() == 0)
        NextHero();
}

void Player::Attack() {
    if (!visible || !myTurn)        return;
    if (heroes[selectHero]->frozen) return;
    selectCard = abilities[3];
    CheckCost();
    selectCard = nullptr;
}

void Player::Skill() {
    if (!visible || !myTurn)        return;
    if (heroes[selectHero]->frozen) return;
    selectCard = abilities[selectHero];
    CheckCost();
    selectCard = nullptr;
}

void Player::EndTurn() {
    if (!myTurn) return;
    printf("[PLAYER LOG] End turn [%d]\n", id);
    scene->NextTurn();
    scene->EndTurn(id);
    ended = true;
}

void Player::ClearDice() {
    for (int i = 0; i < 8; i++) selectDice[i] = 0;
}

void Player::ShieldCrystallize() {
    // thx my opponent for the crystallize
    printf("yeah\n");
    heroes[selectHero]->Shield(1);
}

void Player::SpawnBloom() {
    // thx my opponent for the bloom
    selectCard = new Card(Card::Format(
        "Bloom Core", value::Element::NONE, 0, value::CardState::SUMMON,
        value::Action::ATTACK, 1, value::Element::DENDRO
    ), scene);
    PlayCard();
    selectCard = nullptr;
}

void Player::Draw(int n) {
    while (n--) {
        if (hand.size() == maxHandSize || !deck.size())
            break;
        Card::Format newCard = deck.back();
        deck.pop_back();
        hand.push_back(new Card(newCard, scene));
    }

    // sadly we have to sort for every draw
    sort(hand.begin(), hand.end(), [](Card* a, Card* b) {
        value::CardState as = a->GetNext(),       bs = b->GetNext();
        value::Action    aa = a->GetAction().act, ba = b->GetAction().act;
        value::CardCost  ac =  a->GetCost(),      bc = b->GetCost();

        if (as != bs)
            return      as < bs;
        if (aa != ba)
            return      aa < ba;
        if (ac.amnt != bc.amnt)
            return ac.amnt < bc.amnt;
        return     ac.elem < bc.elem;
    });
}

void Player::AddDice(int n, value::Element elem) {
    value::Element elem0 = elem;
    while (n--) {
        if (dice.size() == maxDiceSize)
            break;
        if (elem0 == value::Element::NONE)
            elem = Dice::Roll();
        dice.push_back(new Dice(elem, scene));
    }

    sort(dice.begin(), dice.end(), [](Dice* a, Dice* b) {
        return a->GetElem() < b->GetElem();
    });
}

void Player::Signal() {
    if (!myTurn) return;

    rolling = !rolling;
    if (rolling) for (int &x : selectDice) x = 0;
    else sort(dice.begin(), dice.end(), [](Dice* a, Dice* b) {
        return a->GetElem() < b->GetElem();
    });
    for (Dice* &d : dice)
        d->Signal();
}

value::Element Player::GetValueOfDieForFlavour(int i) { return dice[i]->GetElem(); }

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

bool Player::CountDice(Dice::Ret die) {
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
            CountDice(dice[k]->OnMousePress(0,0,true));
            dice.erase(dice.begin() + k);
            k--;
        }
}

void Player::PlayCard() {
    Card::Action a;
    vector<Card::Action> selectAttack;
    Card *nextSelect = nullptr;
    bool ok = false;

    printf("[PLAYER LOG] %s played [%d]\n", selectCard->GetName().c_str(), id);
    selectCard->NextState();

    switch(selectCard->GetState()) {
    case value::CardState::SUPPORT:
        ok = AddCard(selectCard, support);
        break;
    case value::CardState::SUMMON:
        ok = AddCard(selectCard, summon);
        break;
    case value::CardState::EQUIP:
        ok = heroes[selectHero]->Equip(selectCard);
        break;
    case value::CardState::EVENT:
        a = selectCard->GetAction(); ok = true;
        switch (a.act) {
        case value::Action::ATTACK:
            scene->EnemyAttack(id, value::CardCost{ a.elem, a.value });
            break;
        case value::Action::HEAL:
            heroes[selectHero]->Heal(a.value);
            break;
        case value::Action::SHIELD:
            // printf("[PLAYER LOG] Give %d shield [%d]\n", a.value, id);
            heroes[selectHero]->Shield(a.value);
            break;
        case value::Action::DRAWC:
            Draw(a.value);
            break;
        case value::Action::DRAWD:
            AddDice(a.value, a.elem);
            break;
        default:
            printf("oh noes!\n");
            break;
        }
        break;
    case value::CardState::PSEUDO:
        a = selectCard->GetAction();
        // switch char
        if (a.act == value::Action::GATHER) {
            int prev = selectHero - 1; if (prev < 0) prev = 2;
            int succ = selectHero + 1; if (succ > 2) succ = 0;
            if (heroes[prev]->GetName() == selectCard->GetName())
                selectHero = prev;
            if (heroes[succ]->GetName() == selectCard->GetName())
                selectHero = succ;
        }
        // attack opponent
        if (a.act == value::Action::ATTACK) {
            selectAttack = heroes[selectHero]->Attack();
        }
        // use ur skill
        if (a.act == value::Action::SKILL) {
            Card::Format selectSkill = heroes[selectHero]->Skill();
            nextSelect = new Card(selectSkill, scene);
        }
        // specifically for pseudo cards, switch them back so they can be "played" again
        // (attack / use skill / switch to a char more than once)
        selectCard->NextState();
        // then finish action and pass turn
        scene->NextTurn();
        ok = true;
        break;
    default:
        printf("oh noes!\n");
        // exit(EXIT_FAILURE);
        break;
    }

    if (ok) {
        RemoveDice(); int k = 0;
        // its safe to always do this since pseudo cards will simply not be found
        for (Card* &c : hand) if (c == selectCard) {
            hand.erase(hand.begin() + k);
            break;
        } else k++;
    } else selectCard->NextState();     // in case it fails, i.e. no room to play

    // skills -> actually activate the effect
    // CheckCost can be skipped since the skill is "free"
    // (...and am now realising i could have passed the skill directly into the button, but whatever)
    if (nextSelect != nullptr) {
        selectCard = nextSelect;
        PlayCard();
    }

    // attacks -> resolve attack effects
    // (first is the actual attack, second is the equipment effect if applicable)
    for (Card::Action &a : selectAttack)
    switch (a.act) {
    case value::Action::ATTACK:
        scene->EnemyAttack(id, value::CardCost{ a.elem, a.value });
        break;
    case value::Action::HEAL:
        heroes[selectHero]->Heal(a.value);
        break;
    case value::Action::SHIELD:
        heroes[selectHero]->Shield(a.value);
        break;
    case value::Action::DRAWC:
        Draw(a.value);
        break;
    case value::Action::DRAWD:
        AddDice(a.value, a.elem);
        break;
    default:
        printf("whar\n");
        break;
    }
}

bool Player::AddCard(Card* card, std::vector<Card*> &group) {
    if (group.size() == maxPlaySize)
        return false;

    group.push_back(card);
    return true;
}

void Player::CheckCost() {
    // shouldn't fail, but just make sure
    if (selectCard == nullptr) return;

    value::CardCost cost = selectCard->GetCost();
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
        // printf("any: ");
        hasAmnt = mcost[value::Element::OMNI] == cost.amnt;
        break;

    case value::Element::OMNI:
        // printf("match: ");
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
        // printf("exact: ");
        hasAmnt = mcost[cost.elem] == cost.amnt;
        for (int e = value::Element::ANEMO; e < value::Element::NONE && !tooMuch; e++)
            if ((mcost[value::asElem(e)] - selectDice[value::Element::OMNI]) && value::asElem(e) != cost.elem)
                tooMuch = true;
        break;
    }

    if (hasAmnt && !tooMuch)
        PlayCard();
}

void Player::UpdateBoard(float bySelf, float byPlay, float deltaTime) {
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

    if (visible) scene->GRenderMesh(areaFill,
        transform::Translate(diceTrayX, 6 * bySelf)
      * transform::Scale(90, 220)
      * transform::Rotate(RADIANS(45))
    );

    if (deck.size() > 0) RenderCardBack(
        transform::Translate(70, bySelf)
      * transform::Rotate(visible ? RADIANS(-2) : RADIANS(185))
    );
    if (deck.size() > 1) RenderCardBack(
        transform::Translate(70, bySelf)
      * transform::Rotate(visible ? RADIANS(5) : RADIANS(178))
    , 0.3);

    scene->GRenderMesh(areaLine,
        transform::Translate(240, byPlay)
      * transform::Scale(160, 130)
      * transform::Rotate(RADIANS(45))
    );

    scene->GRenderMesh(areaLine,
        transform::Translate(1040, byPlay)
      * transform::Scale(160, 130)
      * transform::Rotate(RADIANS(45))
    );

    if (visible) {
        scene->GRenderMesh(button,
            transform::Translate(1210, bySelf)
          * transform::Scale(40,40)
        );
        scene->GRenderMesh(skillSymbol,
            transform::Translate(1210, bySelf)
          * transform::Scale(20,20)
        );
        scene->GRenderText(Fonts::WENHEI, "W",
            baseResX * 1210 / meshResX - 55,
            baseResY * (meshResY - bySelf) / meshResY - 10,
            2, glm::vec3(0x63/255.0, 0x5d/255.0, 0x64/255.0)
        );
        
        scene->GRenderMesh(button,
            transform::Translate(1210, bySelf + 100)
          * transform::Scale(40,40)
        );
        scene->GRenderMesh(atkSymbol,
            transform::Translate(1210, bySelf + 100)
          * transform::Scale(15,15)
        );
        scene->GRenderText(Fonts::WENHEI, "Q",
            baseResX * 1210 / meshResX - 55,
            baseResY * (meshResY - bySelf - 100) / meshResY - 10,
            2, glm::vec3(0x63/255.0, 0x5d/255.0, 0x64/255.0)
        );
    }

    timeEndRotate += deltaTime;
    if (timeEndRotate >= 2 * M_PI)
        timeEndRotate  = 0;
    // printf("%d : %.2f\n", id, timeEndRotate);
    if (ended) scene->GRenderMesh(hgEnded,
        transform::Translate(70, byPlay)
      * transform::Rotate(-timeEndRotate)
      * transform::Scale(20,20)
    );
    if (ended) scene->GRenderMesh(squEnded,
        transform::Translate(70, byPlay)
      * transform::Rotate(-timeEndRotate)
      * transform::Scale(5,5)
    );
}

void Player::UpdateCards(float bySelf, float byPlay, float deltaTime) {
    int k;

    float cardPosDiv = 1000.0 / (hand.size() + 1); k = 1;
    if (visible) for (Card* &c : hand) {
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
    if (visible) {
        for (Dice* &d : dice) {
            d->SetCoords(diceTrayX - 30 + (k%2) * 60, 7.67 * bySelf - (k/2) * 50);
            d->Update(deltaTime);
            k++;
        }
        atkCost->SetCoords(1195, bySelf + 60);
        atkCost->Update(deltaTime);
        atkCost->SetCoords(1225, bySelf + 60);
        atkCost->Update(deltaTime);

        skillCost->SetCoords(1180, bySelf - 40);
        skillCost->Update(deltaTime);
        skillCost->SetCoords(1210, bySelf - 40);
        skillCost->Update(deltaTime);
        skillCost->SetCoords(1240, bySelf - 40);
        skillCost->Update(deltaTime);
    }

    k = 0;
    for (Card* &sup : support) {
        sup->SetCoords(190 + (k%2) * 90, byPlay + 50 - (k/2) * 90);
        sup->Update(deltaTime);
        k++;
    }

    k = 0;
    for (Card* &sum : summon) {
        sum->SetCoords(990 + (k%2) * 90, byPlay + 50 - (k/2) * 90);
        sum->Update(deltaTime);
        k++;
    }

    k = 0;
    for (Hero* &h : heroes) {
        int offt = 0;
        if (k != selectHero) offt =  30;
        if (visible) offt = -offt;

        h->SetCoords(500 + k * 140, byPlay + offt);
        h->Update(deltaTime);
        k++;
    }
}

void Player::Update(float deltaTime) {
    int k;
    float bySelf = visible ?  75 : 645;
    float byPlay = visible ? 260 : 460;

    value::Element activeElem = heroes[selectHero]->GetElem();
    if (skillCost->GetElem() != activeElem) {
        skillCost->SetElem(activeElem);
        for (VertexFormat &v : skillSymbol->vertices)
            v.color = value::eColors[activeElem];
        skillSymbol->InitFromData(skillSymbol->vertices, skillSymbol->indices);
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

    UpdateBoard(bySelf, byPlay, deltaTime);
    UpdateCards(bySelf, byPlay, deltaTime);

    // if it is my turn as the AI, wait a bit then make a play
    // (and wait longer if I begin the round, for the dice roll anim)
    if (myTurn && !ended && id == 2 && scene->AIOpponent) {
        timeAI += deltaTime;
        if (timeAI >= (firstTurn ? 2.6 : 0.8)) {
            timeAI  = 0; firstTurn = false;
            MakeAIChoice();
        }
    }
}

void Player::OnMousePress(float mouseX, float mouseY) {
    if (!visible || !myTurn) return;

    float bySelf = visible ?  75 : 645;
    float dx  = mouseX * meshResX - 1210.0;
    float dyA = mouseY * meshResY - bySelf - 100;
    float dyS = mouseY * meshResY - bySelf;
    float dxB = mouseX * meshResX - 70.0;
    float dyB = mouseY * meshResY - meshResY / 2.0;
    dx *= dx; dyA *= dyA; dyS *= dyS;
    dxB *= dxB; dyB *= dyB;

    for (Card* &c : hand) {
        selectCard = c->OnMousePress(mouseX, mouseY);
        if (selectCard != nullptr) return;
    }

    int k = 0;
    for (Hero* &h : heroes) {
        selectCard = h->OnMousePress(mouseX, mouseY);
        if (selectCard != nullptr) {
            if (k != selectHero && heroes[k]->GetHP())
                CheckCost();
            selectCard = nullptr;
            return;
        }
        k++;
    }

    if (!rolling)
    for (Dice* &d : dice) {
        if (CountDice(d->OnMousePress(mouseX, mouseY)))
            return;
    }

    if (dx + dyA <= 1600)
        Attack();

    if (dx + dyS <= 1600)
        Skill();

    if (dxB + dyB <= 1600)
        EndTurn();
}

void Player::OnMouseMove(float mouseX, float mouseY, float deltaX, float deltaY) {
    if (!visible || !myTurn) return;

    if (selectCard != nullptr)
        selectCard->OnMouseMove(deltaX, deltaY);

    if ((diceTrayState == 0 || diceTrayState == 3)
     && meshResX * mouseX > 1140
     && meshResY * mouseY < 600
     && meshResY * mouseY > 300
    ) {
        diceTrayState = 1;
        timePassed    = 0;
    }

    if (diceTrayState == 2
     && (meshResX * mouseX < 1140
     ||  meshResY * mouseY > 600
     ||  meshResY * mouseY < 300)
    )
        diceTrayState = 3;
}

void Player::OnMouseRelease(float mouseX, float mouseY) {
    if (!visible || !myTurn || selectCard == nullptr) return;

    if (meshResY * mouseY > 320)
        CheckCost();

    selectCard->OnMouseRelease();
    selectCard = nullptr;
}
