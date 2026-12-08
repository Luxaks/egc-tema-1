#include "tema1/game.h"

using namespace std;
using namespace m1;

void Game::Init() {
    // call upstream initialiser for basic setup (text etc)
    Scene::Init();

    glm::vec3 boardCol = glm::vec3(0xd1 / 255.0, 0xc6 / 255.0, 0xb5 / 255.0);

    // initialise game specifics here
    squareButton = mesh::CreateRounded( value::Layer::BOARD, boardCol, true);
    squareBorder = mesh::CreateRounded( value::Layer::BOARD + 0.1, glm::vec3(0x63/255.0, 0x5d/255.0, 0x64/255.0), false);
    circleButton = mesh::CreatePoly(12, value::Layer::BOARD, boardCol, true);
    circleBorder = mesh::CreatePoly(12, value::Layer::BOARD + 0.1, glm::vec3(0x63/255.0, 0x5d/255.0, 0x64/255.0), false);
    endBanner    = mesh::CreateRounded( value::Layer::BOARD, glm::vec3(0x26/255.0, 0x26/255.0, 0x96/255.0), true);

    sparkle = mesh::CreateEnergy(value::Layer::BOARD);
    shadow  = mesh::CreatePoly(4, value::Layer::ELEMENT, glm::vec3(0.3, 0.3, 0.3), true);

    endTurnHg   = mesh::CreateHourglass(value::Layer::BOARD + 0.1, glm::vec3(0x63/255.0, 0x5d/255.0, 0x64/255.0), false);
    endTurnSand = mesh::CreatePoly(3,   value::Layer::BOARD + 0.1, glm::vec3(0x63/255.0, 0x5d/255.0, 0x64/255.0), true);
    
    boardLine = mesh::CreatePoly(3, value::Layer::BOARD, boardCol, true);
    logo      = mesh::CreateOmni(value::Layer::BOARD);
    for (VertexFormat &v : logo->vertices) {
        v.color = boardCol;
        logo->InitFromData(logo->vertices, logo->indices);
    }

    for (int i = 0; i < 8; i++) {
        dummyDice[i] = new Dice(value::Element::NONE, this);
        dummyDice[i]->SetZ(value::Layer::ELEMENT);
        dummyDice[i]->SetSize(50);
    }

    endedOnThisFrame = resolved = false;

    /*  vector maths time!
     *
     *  1. pick starting positions
     *  2. pick ending positions
     *  3. subtract start from end => change vector
     *    - specifically we have cx = x0 and cy = +-.12
     *  4. divide change vectors by N => dx and dy
     *    - N = number of seconds animation is running for
     *  5. when updating, multiply by dt to get movement
     *  do these and you get moving dice yayyy i love maths and physics
     */
    diceDirs = {{
        glm::vec2(meshResX * 0.1, meshResY * 0.42),
        glm::vec2(meshResX * 0.2, meshResY * 0.42),
        glm::vec2(meshResX * 0.3, meshResY * 0.42),
        glm::vec2(meshResX * 0.4, meshResY * 0.42),
        glm::vec2(meshResX * 0.1, meshResY * 0.58),
        glm::vec2(meshResX * 0.2, meshResY * 0.58),
        glm::vec2(meshResX * 0.3, meshResY * 0.58),
        glm::vec2(meshResX * 0.4, meshResY * 0.58),
    }};

    // decks will pick from these
    heroes = {
        Card::Format("Venti",  value::Element::ANEMO,   10),
        Card::Format("Noelle", value::Element::GEO,     10),
        Card::Format("Fischl", value::Element::ELECTRO, 10),
        Card::Format("Collei", value::Element::DENDRO,  10),
        Card::Format("Mona",   value::Element::HYDRO,   10),
        Card::Format("Hu Tao", value::Element::PYRO,    10),
        Card::Format("Ganyu",  value::Element::CRYO,    10),
    };
    // std::string name, value::Element elem, int costOrHP, value::CardState type = value::CardState::ACTIVE,
    // value::Action act = value::Action::NOTHING, int value, value::Element elem2
    cards = {
        Card::Format("Roll 2 Any",     value::Element::NONE, 2, value::CardState::EVENT, value::Action::DRAWD, 2),
        Card::Format("Roll 2 Any",     value::Element::NONE, 2, value::CardState::EVENT, value::Action::DRAWD, 2),
        Card::Format("Roll 2 Any",     value::Element::NONE, 2, value::CardState::EVENT, value::Action::DRAWD, 2),
        Card::Format("Roll 2 Anemo",   value::Element::OMNI, 2, value::CardState::EVENT, value::Action::DRAWD, 2, value::Element::ANEMO),
        Card::Format("Roll 2 Geo",     value::Element::OMNI, 2, value::CardState::EVENT, value::Action::DRAWD, 2, value::Element::GEO),
        Card::Format("Roll 2 Electro", value::Element::OMNI, 2, value::CardState::EVENT, value::Action::DRAWD, 2, value::Element::ELECTRO),
        Card::Format("Roll 2 Dendro",  value::Element::OMNI, 2, value::CardState::EVENT, value::Action::DRAWD, 2, value::Element::DENDRO),
        Card::Format("Roll 2 Hydro",   value::Element::OMNI, 2, value::CardState::EVENT, value::Action::DRAWD, 2, value::Element::HYDRO),
        Card::Format("Roll 2 Pyro",    value::Element::OMNI, 2, value::CardState::EVENT, value::Action::DRAWD, 2, value::Element::PYRO),
        Card::Format("Roll 2 Cryo",    value::Element::OMNI, 2, value::CardState::EVENT, value::Action::DRAWD, 2, value::Element::CRYO),
        Card::Format("Roll 2 Omni",    value::Element::OMNI, 2, value::CardState::EVENT, value::Action::DRAWD, 2, value::Element::OMNI),
        Card::Format("Roll 2 Omni",    value::Element::OMNI, 2, value::CardState::EVENT, value::Action::DRAWD, 2, value::Element::OMNI),

        Card::Format("Draw 1 Card",  value::Element::OMNI, 1, value::CardState::EVENT, value::Action::DRAWC, 1),
        Card::Format("Draw 1 Card",  value::Element::OMNI, 1, value::CardState::EVENT, value::Action::DRAWC, 1),
        Card::Format("Draw 1 Card",  value::Element::OMNI, 1, value::CardState::EVENT, value::Action::DRAWC, 1),
        Card::Format("Draw 2 Cards", value::Element::OMNI, 2, value::CardState::EVENT, value::Action::DRAWC, 2),
        Card::Format("Draw 2 Cards", value::Element::NONE, 2, value::CardState::EVENT, value::Action::DRAWC, 2),
        Card::Format("Draw 2 Cards", value::Element::NONE, 2, value::CardState::EVENT, value::Action::DRAWC, 2),
        Card::Format("Draw 3 Cards", value::Element::OMNI, 3, value::CardState::EVENT, value::Action::DRAWC, 3),
        Card::Format("Draw 3 Cards", value::Element::OMNI, 3, value::CardState::EVENT, value::Action::DRAWC, 3),

        Card::Format("Deal 1 Anemo DMG",   value::Element::ANEMO,   1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::ANEMO),
        Card::Format("Deal 1 Anemo DMG",   value::Element::ANEMO,   1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::ANEMO),
        Card::Format("Deal 1 Geo DMG",     value::Element::GEO,     1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::GEO),
        Card::Format("Deal 1 Geo DMG",     value::Element::GEO,     1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::GEO),
        Card::Format("Deal 1 Electro DMG", value::Element::ELECTRO, 1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::ELECTRO),
        Card::Format("Deal 1 Electro DMG", value::Element::ELECTRO, 1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::ELECTRO),
        Card::Format("Deal 1 Dendro DMG",  value::Element::DENDRO,  1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::DENDRO),
        Card::Format("Deal 1 Dendro DMG",  value::Element::DENDRO,  1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::DENDRO),
        Card::Format("Deal 1 Hydro DMG",   value::Element::HYDRO,   1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::HYDRO),
        Card::Format("Deal 1 Hydro DMG",   value::Element::HYDRO,   1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::HYDRO),
        Card::Format("Deal 1 Pyro DMG",    value::Element::PYRO,    1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::PYRO),
        Card::Format("Deal 1 Pyro DMG",    value::Element::PYRO,    1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::PYRO),
        Card::Format("Deal 1 Cryo DMG",    value::Element::CRYO,    1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::CRYO),
        Card::Format("Deal 1 Cryo DMG",    value::Element::CRYO,    1, value::CardState::EVENT, value::Action::ATTACK, 1, value::Element::CRYO),

        Card::Format("Heal 1 HP", value::Element::OMNI, 0, value::CardState::EVENT, value::Action::HEAL, 1),
        Card::Format("Heal 1 HP", value::Element::OMNI, 0, value::CardState::EVENT, value::Action::HEAL, 1),
        Card::Format("Heal 1 HP", value::Element::OMNI, 1, value::CardState::EVENT, value::Action::HEAL, 1),
        Card::Format("Heal 1 HP", value::Element::OMNI, 1, value::CardState::EVENT, value::Action::HEAL, 1),
        Card::Format("Heal 1 HP", value::Element::OMNI, 1, value::CardState::EVENT, value::Action::HEAL, 1),
        Card::Format("Heal 2 HP", value::Element::OMNI, 2, value::CardState::EVENT, value::Action::HEAL, 2),
        Card::Format("Heal 2 HP", value::Element::OMNI, 2, value::CardState::EVENT, value::Action::HEAL, 2),
        Card::Format("Heal 2 HP", value::Element::NONE, 2, value::CardState::EVENT, value::Action::HEAL, 2),

        Card::Format("Simple Shield", value::Element::NONE, 2, value::CardState::EVENT, value::Action::SHIELD, 1),
        Card::Format("Simple Shield", value::Element::NONE, 2, value::CardState::EVENT, value::Action::SHIELD, 1),
        Card::Format("Simple Shield", value::Element::NONE, 2, value::CardState::EVENT, value::Action::SHIELD, 1),
        Card::Format("Simple Shield", value::Element::NONE, 2, value::CardState::EVENT, value::Action::SHIELD, 1),
        Card::Format("Simple Shield", value::Element::NONE, 2, value::CardState::EVENT, value::Action::SHIELD, 1),
        Card::Format("Better Shield", value::Element::OMNI, 2, value::CardState::EVENT, value::Action::SHIELD, 2),
        Card::Format("Better Shield", value::Element::OMNI, 2, value::CardState::EVENT, value::Action::SHIELD, 2),
        Card::Format("Better Shield", value::Element::OMNI, 2, value::CardState::EVENT, value::Action::SHIELD, 2),
        Card::Format("Better Shield", value::Element::OMNI, 2, value::CardState::EVENT, value::Action::SHIELD, 2),
        Card::Format("Better Shield", value::Element::OMNI, 2, value::CardState::EVENT, value::Action::SHIELD, 2),

        Card::Format("Bandana",    value::Element::OMNI, 1, value::CardState::EQUIP, value::Action::HEAL, 1),
        Card::Format("Circlet",    value::Element::NONE, 2, value::CardState::EQUIP, value::Action::HEAL, 1),
        Card::Format("Ocean Clam", value::Element::OMNI, 2, value::CardState::EQUIP, value::Action::HEAL, 2),
        Card::Format("Torrent",    value::Element::OMNI, 3, value::CardState::EQUIP, value::Action::HEAL, 3),

        Card::Format("Crown Ring",  value::Element::OMNI, 1, value::CardState::EQUIP, value::Action::ATTACK, 1),
        Card::Format("Tassel Ring", value::Element::NONE, 2, value::CardState::EQUIP, value::Action::ATTACK, 1),
        Card::Format("Flower Ring", value::Element::OMNI, 2, value::CardState::EQUIP, value::Action::ATTACK, 2),
        Card::Format("Finale Ring", value::Element::OMNI, 3, value::CardState::EQUIP, value::Action::ATTACK, 3),
        Card::Format("Breezy Ring",    value::Element::ANEMO,   2, value::CardState::EQUIP, value::Action::ATTACK, 1, value::Element::ANEMO),
        Card::Format("Binding Ring",   value::Element::GEO,     2, value::CardState::EQUIP, value::Action::ATTACK, 1, value::Element::GEO),
        Card::Format("Brilliant Ring", value::Element::ELECTRO, 2, value::CardState::EQUIP, value::Action::ATTACK, 1, value::Element::ELECTRO),
        Card::Format("Blossom Ring",   value::Element::DENDRO,  2, value::CardState::EQUIP, value::Action::ATTACK, 1, value::Element::DENDRO),
        Card::Format("Bountiful Ring", value::Element::HYDRO,   2, value::CardState::EQUIP, value::Action::ATTACK, 1, value::Element::HYDRO),
        Card::Format("Blazing Ring",   value::Element::PYRO,    2, value::CardState::EQUIP, value::Action::ATTACK, 1, value::Element::PYRO),
        Card::Format("Boreal Ring",    value::Element::CRYO,    2, value::CardState::EQUIP, value::Action::ATTACK, 1, value::Element::CRYO),

        Card::Format("Shadow",     value::Element::OMNI, 1, value::CardState::EQUIP, value::Action::DRAWC, 1),
        Card::Format("Greataxe",   value::Element::NONE, 2, value::CardState::EQUIP, value::Action::DRAWC, 1),
        Card::Format("Fruit",      value::Element::OMNI, 2, value::CardState::EQUIP, value::Action::DRAWC, 2),
        Card::Format("Quickblade", value::Element::OMNI, 3, value::CardState::EQUIP, value::Action::DRAWC, 3),
        Card::Format("Visage",     value::Element::OMNI, 1, value::CardState::EQUIP, value::Action::DRAWD, 1),
        Card::Format("Prayer",     value::Element::NONE, 2, value::CardState::EQUIP, value::Action::DRAWD, 1),
        Card::Format("Blizzard",   value::Element::OMNI, 2, value::CardState::EQUIP, value::Action::DRAWD, 2),
        Card::Format("Memory",     value::Element::OMNI, 3, value::CardState::EQUIP, value::Action::DRAWD, 3),
    
        Card::Format("Paimon", value::Element::OMNI, 3, value::CardState::SUPPORT, value::Action::DRAWD, 2, value::Element::OMNI),
        Card::Format("Paimon", value::Element::OMNI, 3, value::CardState::SUPPORT, value::Action::DRAWD, 2, value::Element::OMNI),
        Card::Format("Paimon", value::Element::OMNI, 3, value::CardState::SUPPORT, value::Action::DRAWD, 2, value::Element::OMNI),
        Card::Format("Shiny Sapphire", value::Element::NONE, 2, value::CardState::SUPPORT, value::Action::DRAWC, 1),
        Card::Format("Lustrous Lapis", value::Element::NONE, 2, value::CardState::SUPPORT, value::Action::DRAWC, 2),
        Card::Format("Greedy Pot",     value::Element::OMNI, 2, value::CardState::SUPPORT, value::Action::DRAWC, 2),
        Card::Format("Hoggish Pot",    value::Element::OMNI, 2, value::CardState::SUPPORT, value::Action::DRAWC, 3),
        Card::Format("Rapacious Pot",  value::Element::OMNI, 2, value::CardState::SUPPORT, value::Action::DRAWC, 4),
        Card::Format("Shiny Sapphire", value::Element::NONE, 2, value::CardState::SUPPORT, value::Action::DRAWC, 1),
        Card::Format("Lustrous Lapis", value::Element::NONE, 2, value::CardState::SUPPORT, value::Action::DRAWC, 2),
        Card::Format("Greedy Pot",     value::Element::OMNI, 2, value::CardState::SUPPORT, value::Action::DRAWC, 2),
        Card::Format("Hoggish Pot",    value::Element::OMNI, 2, value::CardState::SUPPORT, value::Action::DRAWC, 3),
        Card::Format("Rapacious Pot",  value::Element::OMNI, 2, value::CardState::SUPPORT, value::Action::DRAWC, 4),

        Card::Format("Shrine", value::Element::NONE, 2, value::CardState::SUPPORT, value::Action::HEAL, 2),
        Card::Format("Shrine", value::Element::NONE, 2, value::CardState::SUPPORT, value::Action::HEAL, 2),
        Card::Format("Inn", value::Element::OMNI, 2, value::CardState::SUPPORT, value::Action::HEAL, 2),
        Card::Format("Inn", value::Element::OMNI, 2, value::CardState::SUPPORT, value::Action::HEAL, 2),
        Card::Format("Inn", value::Element::OMNI, 2, value::CardState::SUPPORT, value::Action::HEAL, 2),
        Card::Format("Shelter", value::Element::NONE, 3, value::CardState::SUPPORT, value::Action::SHIELD, 2),
        Card::Format("Shelter", value::Element::NONE, 3, value::CardState::SUPPORT, value::Action::SHIELD, 2),

        Card::Format("Taroumaru", value::Element::NONE, 3, value::CardState::SUPPORT, value::Action::ATTACK, 2),
        Card::Format("Taroumaru", value::Element::NONE, 3, value::CardState::SUPPORT, value::Action::ATTACK, 2),
        Card::Format("Windy Peak",        value::Element::ANEMO,   2, value::CardState::SUPPORT, value::Action::ATTACK, 1, value::Element::ANEMO),
        Card::Format("Trembling Gorge",   value::Element::GEO,     2, value::CardState::SUPPORT, value::Action::ATTACK, 1, value::Element::GEO),
        Card::Format("Thundering Valley", value::Element::ELECTRO, 2, value::CardState::SUPPORT, value::Action::ATTACK, 1, value::Element::ELECTRO),
        Card::Format("Overgrown Jungle",  value::Element::DENDRO,  2, value::CardState::SUPPORT, value::Action::ATTACK, 1, value::Element::DENDRO),
        Card::Format("Misty Shore",       value::Element::HYDRO,   2, value::CardState::SUPPORT, value::Action::ATTACK, 1, value::Element::HYDRO),
        Card::Format("Blazing Desert",    value::Element::PYRO,    2, value::CardState::SUPPORT, value::Action::ATTACK, 1, value::Element::PYRO),
        Card::Format("Frigid Tundra",     value::Element::CRYO,    2, value::CardState::SUPPORT, value::Action::ATTACK, 1, value::Element::CRYO),
    };
    
    state = value::GameState::TITLE;

    // test = mesh::CreateLobed(24, value::Layer::BOARD, 1.7, 3.2, 5, 6, glm::vec3(0x9d/255.0, 0xd2/255.0, 0xff/255.0), false);
}

// also add decks
void Game::InitPlayers() {
    printf("\n[GAME LOG] Start game\n");

    int a, b, c, i, k;
    vector<bool> seen1(cards.size()), seen2(cards.size());

    a = rand() % 7; b = a; c = a;
    while (b == a) b = rand() % 7;
    while (c == a || c == b) c = rand() % 7;
    i = 0;

    deckP1.push_back(heroes[a]);
    deckP1.push_back(heroes[b]);
    deckP1.push_back(heroes[c]);

    // this method is potentially slow, but ensures unique cards (i.e. can't get deck full of a single card)
    // (but some repeats are allowed, therefore the cards are repeated inside the initial vector)
    while (i < 30) {
        k = rand() % cards.size();
        if (!seen1[k]) {
            i++;
            seen1[k] = true;
            deckP1.push_back(cards[k]);
        }
    }

    // for (Card::Format &c : deckP1)
    //     printf("%s\n", c.name.c_str());

    p1 = new Player(1, deckP1, this);
    // printf("1 %p\n", (void*)p1);

    a = rand() % 7; b = a; c = a;
    while (b == a) b = rand() % 7;
    while (c == a || c == b) c = rand() % 7;
    i = 0;

    deckP2.push_back(heroes[a]);
    deckP2.push_back(heroes[b]);
    deckP2.push_back(heroes[c]);

    while (i < 30) {
        k = rand() % cards.size();
        if (!seen2[k]) {
            i++;
            seen2[k] = true;
            deckP2.push_back(cards[k]);
        }
    }

    p2 = new Player(2, deckP2, this);
    // printf("2 %p\n", (void*)p2);

    // on the first turn: first player is p1, draw 5 cards
    fp = 1; nc = 5;
    StartTurn();
}

// game start goes here via InitPlayers, subsequent turns go here directly
void Game::StartTurn() {
    // p1 is the "default" player so pass true, then in p2 pass false
    p1->StartTurn(fp, nc, true);
    p2->StartTurn(fp, nc, false);
    // draw 2 cards on subsequent turns
    nc = 2;
    // playeres start as not ended
    ended[0] = ended[1] = false;
    fp = 0;

    state = value::GameState::ROLL;
    timePassed = 0;
    for (int i = 0; i < 8; i++) {
        dummyDice[i]->SetCoords(diceDirs[i].x, diceDirs[i].y);
        dummyDice[i]->Signal();
        setDice[i] = true;
    }
}

void Game::NextTurn() {
    if (ended[0] || ended[1]) {
        printf("[GAME LOG] The turn continues...\n");
        return;
    }

    p1->NextTurn();
    p2->NextTurn();
}

void Game::EndTurn(int pid) {
    if (fp == 0) fp = pid;
    ended[pid-1] = true;
    endedOnThisFrame = true;
}

void Game::EnemyAttack(int pid, value::CardCost dmg) {
    pid == 1 ? p2->Damage(dmg) : p1->Damage(dmg);
}

void Game::EnemySignal(int pid, value::DmgResult what) {
    if (what == value::DmgResult::RES_CRYST)
        pid == 1 ? p2->ShieldCrystallize() : p1->ShieldCrystallize();
    if (what == value::DmgResult::RES_BLOOM)
        pid == 1 ? p2->SpawnBloom() : p1->SpawnBloom();
    // nothing else should be passed anyway
}

void Game::FrameStart() {
    // glClearColor(0x4d/255.0, 0x6b/255.0, 0x86/255.0, 1);
    glClearColor(0x5f/255.0, 0x72/255.0, 0x83/255.0, 1);
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    
    res = window->GetResolution();
    glViewport(0, 0, res.x, res.y);
}

void Game::Update(float deltaTimeSeconds) {
    endedOnThisFrame = false;

    switch (state) {
    case value::GameState::TITLE: {
        // GRenderMesh(test, transform::Translate(200,200) * transform::Scale(50,50));
        GRenderText(
            Fonts::MERMAID, "G",
            620, 250, 8,
            glm::vec3(1)
        );
        GRenderText(
            Fonts::MERMAID, "RAPHICS  ",
            680, 270, 5,
            glm::vec3(1)
        );
        GRenderText(
            Fonts::MERMAID, "I",
            940, 250, 8,
            glm::vec3(1)
        );
        GRenderText(
            Fonts::MERMAID, "NVOKATION",
            970, 270, 5,
            glm::vec3(1)
        );
        GRenderMesh(sparkle,
            transform::Translate(meshResX * 0.5 - 260, meshResY * 0.75 - 20)
          * transform::Scale(15, 15)
        );
        GRenderMesh(sparkle,
            transform::Translate(meshResX * 0.5 - 200, meshResY * 0.75 - 60)
          * transform::Scale(15, 15)
        );
        GRenderMesh(sparkle,
            transform::Translate(meshResX * 0.5 - 100, meshResY * 0.75 + 30)
          * transform::Scale(15, 15)
        );
        GRenderMesh(sparkle,
            transform::Translate(meshResX * 0.5, meshResY * 0.75 + 50)
          * transform::Scale(15, 15)
        );
        GRenderMesh(sparkle,
            transform::Translate(meshResX * 0.5 + 100, meshResY * 0.75 + 30)
          * transform::Scale(15, 15)
        );
        GRenderMesh(sparkle,
            transform::Translate(meshResX * 0.5 + 200, meshResY * 0.75 - 60)
          * transform::Scale(15, 15)
        );
        GRenderMesh(sparkle,
            transform::Translate(meshResX * 0.5 + 260, meshResY * 0.75 - 20)
          * transform::Scale(15, 15)
        );
        for (int k = 0; k < 2; k++) {       // for edit deck: k < 3
            GRenderMesh(squareButton,
                transform::Translate(meshResX * 0.5, meshResY * 0.43 - k * 100)
              * transform::Scale(200, 35)
              * transform::Rotate(RADIANS(45))
            );
            GRenderMesh(squareBorder,
                transform::Translate(meshResX * 0.5, meshResY * 0.43 - k * 100)
              * transform::Scale(190, 30)
              * transform::Rotate(RADIANS(45))
            );
        }
        GRenderText(
            Fonts::WENHEI, "Play Against AI",
            815, 600, 3,
            glm::vec3(0x3e/255.0, 0x56/255.0, 0x68/255.0)
        );
        GRenderText(
            Fonts::WENHEI, "Play Against Human",
            775, 750, 3,
            glm::vec3(0x3e/255.0, 0x56/255.0, 0x68/255.0)
        );
        // GRenderText(
        //     Fonts::WENHEI, "Edit Decks",
        //     855, 900, 3,
        //     glm::vec3(0x3e/255.0, 0x56/255.0, 0x68/255.0)
        // );
        break;
    }

    case value::GameState::ROLL:
        for (int i  = 0; i < 8; i++) {
            if (timePassed <= rollSeconds)
                dummyDice[i]->ChangeCoords(
                    diceDirs[i].x * deltaTimeSeconds / rollSeconds,
                    (i < 4 ? -1 : 1) * meshResY * 0.12 * deltaTimeSeconds / rollSeconds
                );
            else if (setDice[i]) {
                dummyDice[i]->Signal();
                dummyDice[i]->SetElem(i < 4 ? p1->GetValueOfDieForFlavour(2*i) : p2->GetValueOfDieForFlavour(2*(i-4)));
                setDice[i] = false;    // use flag so we don't access this.player.dice.element each frame for no reason
            }
            dummyDice[i]->Update(deltaTimeSeconds);
        }
        timePassed += deltaTimeSeconds;
        if (timePassed >= 1.8)
            state = value::GameState::TURN;
        break;

    case value::GameState::TURN:
        if (ended[0] && ended[1]) {
            state = value::GameState::RESOLVE;
            resolved   = false;
            timePassed = 0;
        }
        if (!p2->StillAlive()) {
            winner = 1;
            state = value::GameState::ENDGAME;
        }
        if (!p1->StillAlive()) {
            winner = 2;
            state = value::GameState::ENDGAME;
        }
        break;

    case value::GameState::RESOLVE:
        if (!resolved) {
            p1->Resolve();
            p2->Resolve();
            resolved = true;
        }
        timePassed += deltaTimeSeconds;
        if (!p2->StillAlive()) {
            winner = 1;
            state = value::GameState::ENDGAME;
        }
        if (!p1->StillAlive()) {
            winner = 2;
            state = value::GameState::ENDGAME;
        }
        // a bit of delay for next turn
        if (timePassed >= 1.2)
            StartTurn();
        break;

    case value::GameState::ENDGAME:
        for (int k = 0; k < 2; k++) {
            GRenderMesh(squareButton,
                transform::Translate(meshResX * 0.5, meshResY * 0.5 - k * 120)
              * transform::Scale(200, 35)
              * transform::Rotate(RADIANS(45))
            , value::Layer::ELEMENT);
            GRenderMesh(squareBorder,
                transform::Translate(meshResX * 0.5, meshResY * 0.5 - k * 120)
              * transform::Scale(190, 30)
              * transform::Rotate(RADIANS(45))
            , value::Layer::ELEMENT + 0.1);
        }
        GRenderMesh(endBanner,
            transform::Translate(meshResX * 0.5, meshResY * 0.7)
              * transform::Scale(220, 35)
              * transform::Rotate(RADIANS(45))
        , value::Layer::ELEMENT);
        GRenderText(
            Fonts::MERMAID,
            std::string("Player ") + std::to_string(winner) + std::string(" wins!"),
            800, 300, 5,
            glm::vec3(1)
        );
        GRenderText(
            Fonts::WENHEI, "Rematch",
            880, 525, 3,
            glm::vec3(0x3e/255.0, 0x56/255.0, 0x68/255.0)
        );
        GRenderText(
            Fonts::WENHEI, "Main menu",
            860, 705, 3,
            glm::vec3(0x3e/255.0, 0x56/255.0, 0x68/255.0)
        );
        break;

    default:
        break;
    }

    if (state != value::GameState::TITLE && state != value::GameState::CONFIG) {
        p1->Update(deltaTimeSeconds);
        p2->Update(deltaTimeSeconds);
        GRenderMesh(logo, transform::Translate(meshResX/2, meshResY/2) * transform::Scale(16,16));
        GRenderMesh(boardLine,
            transform::Translate(meshResX/2 - 80, meshResY/2)
          * transform::Scale(120, 2)
          * transform::Rotate(M_PI)
        );
        GRenderMesh(boardLine,
            transform::Translate(meshResX/2 + 80, meshResY/2)
          * transform::Scale(120, 2)
        );
        GRenderMesh(circleButton,
            transform::Translate(70, meshResY/2.0)
          * transform::Scale(40,40)
        );
        GRenderMesh(circleBorder,
            transform::Translate(70, meshResY/2.0)
          * transform::Scale(36,36)
        );
        GRenderMesh(endTurnHg,
            transform::Translate(70, meshResY/2.0)
          * transform::Scale(25,25)
        );
        GRenderMesh(endTurnSand,
            transform::Translate(70, meshResY/2.0 - 12)
          * transform::Scale(12,10)
          * transform::Rotate(RADIANS(90))
        );
        GRenderText(Fonts::WENHEI, "F",
            baseResX * 70 / meshResX + 28,
            baseResY / 2.0 - 10,
            2, glm::vec3(0x63/255.0, 0x5d/255.0, 0x64/255.0)
        );
    }

    // render stupid useless alpha value last
    if (state == value::GameState::ROLL || state == value::GameState::ENDGAME)
        GRenderMesh(shadow,
            transform::Translate(meshResX / 2., meshResY / 2.)
          * transform::Scale(meshResX, meshResY)
          * transform::Rotate(RADIANS(45))
        , -0.1, 0.9);

    // coords are real = (0,0) is top left
    // scale is exponential-ish (1 is very small, but 2 is already quite big)
    // txt->RenderText(Fonts::HACK, "Hello world!", 500, 550, 1.5);
    // txt->RenderText(Fonts::WENHEI, "Overload", 500, 600, 1.67, value::eColors[value::Element::ELECTRO], true);

    // GRenderMesh(circle, transform::Translate(700, 250) * transform::Scale(40, 40));
    // GRenderMesh(heart,  transform::Translate(950, 250) * transform::Scale(20, 20));

    // for (int e = value::Element::OMNI; e < value::Element::EL_LENGTH; e++)    
    //     GRenderElement(value::asElem(e), transform::Translate(200 + e * 100, 450) * transform::Scale(40,40));
}

void Game::FrameEnd() {}

void Game::OnKeyPress(int key, int mods) {
    if (key == GLFW_KEY_F) {
        p1->EndTurn();
        p2->EndTurn();
    }

    if (key == GLFW_KEY_Q) {
        p1->Attack();
        p2->Attack();
    }

    if (key == GLFW_KEY_W) {
        p1->Skill();
        p2->Skill();
    }

    // dev keybinds work only if L CTRL pressed
    if (!(mods & 2)) return;

    // force pass turn
    if (key == GLFW_KEY_ENTER) {
        p1->NextTurn();
        p2->NextTurn();
    }

    // force toggle reroll
    if (key == GLFW_KEY_R) {
        p1->Signal();
        p2->Signal();
    }

    // clear dice in case of mismatch
    if (key == GLFW_KEY_C) {
        p1->ClearDice();
        p2->ClearDice();
    }
}

void Game::OnInputUpdate(float deltaTime, int mods) {}

void Game::OnKeyRelease(int key, int mods) {
    // if (key == GLFW_KEY_O) cardSelected = false;
}

void Game::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {
    if (!IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT)) return;
    if (state == value::GameState::ROLL)             return;
    if (state == value::GameState::RESOLVE)          return;

    // normalised mouse coords
    float mx = mouseX / res.x;
    float my = (res.y - mouseY) / res.y;

    if (state == value::GameState::TITLE) {
        for (int k = 0; k < 2; k++) {
            bool nextState = false;

            // normalised button coords
            float bx0 = (meshResX * 0.5 - 100) / meshResX;
            float by0 = (meshResY * 0.43 - k * 100 - 17.5) / meshResY;
            float bx1 = (meshResX * 0.5 + 100) / meshResX;
            float by1 = (meshResY * 0.43 - k * 100 + 17.5) / meshResY;

            if (bx0 <= mx && mx <= bx1
             && by0 <= my && my <= by1)
            switch (k) {
            case 0:     // play AI
                AIOpponent = true;
                nextState  = true;
                break;
            case 1:     // play human
                AIOpponent = false;
                nextState  = true;
                break;
            case 2:     // edit decks: unused
                state = value::GameState::CONFIG;
                break;
            }

            if (nextState) {
                InitPlayers();
                break;
            }
        }

        return;
    }

    if (state == value::GameState::ENDGAME) {
         for (int k = 0; k < 2; k++) {
            bool nextState = false;

            // normalised button coords
            float bx0 = (meshResX * 0.5 - 100) / meshResX;
            float by0 = (meshResY * 0.5 - k * 120 - 17.5) / meshResY;
            float bx1 = (meshResX * 0.5 + 100) / meshResX;
            float by1 = (meshResY * 0.5 - k * 120 + 17.5) / meshResY;

            if (bx0 <= mx && mx <= bx1
             && by0 <= my && my <= by1)
            switch (k) {
            case 0:     // rematch
                InitPlayers();  // AI remains set/unset like last game
                break;
            case 1:     // main menu
                state = value::GameState::TITLE;
                break;
            }
        }

        return;
    }

    if (!endedOnThisFrame) p1->OnMousePress(mx, my);
    if (!endedOnThisFrame) p2->OnMousePress(mx, my);
}

void Game::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
    if (state == value::GameState::TITLE) return;
    if (state == value::GameState::ROLL)  return;

    p1->OnMouseMove(
        mouseX / res.x, (res.y - mouseY) / res.y,
        deltaX / res.x, - deltaY / res.y
    );
    p2->OnMouseMove(
        mouseX / res.x, (res.y - mouseY) / res.y,
        deltaX / res.x, - deltaY / res.y
    );
}

void Game::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {
    if (!IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT)) return;
    if (state == value::GameState::TITLE)            return;
    if (state == value::GameState::ROLL)             return;

    p1->OnMouseRelease(mouseX / res.x, (res.y - mouseY) / res.y);
    p2->OnMouseRelease(mouseX / res.x, (res.y - mouseY) / res.y);
}
