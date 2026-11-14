#include "tema1/game.h"

using namespace std;
using namespace m1;

void Game::Init() {
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    cardx = cardy = 0;
    mausx = mausy = 0;
    selected = nullptr;

    cards.push_back(new Card("test 1", value::CardState::EQUIP,   this));
    cards.push_back(new Card("test 2", value::CardState::SUPPORT, this));

    cards[0]->SetCoords(150, 250); cards[0]->SetZ(-1);
    cards[1]->SetCoords(350, 250); cards[1]->SetZ(-2);

    diceroll  = value::Element::NONE;
    hex       = mesh::CreatePoly(6, 60, value::Layer::DICE, value::eColors[diceroll], true);
    hexborder = mesh::CreatePoly(6, 60, value::Layer::DICE - 0.1, glm::vec3(0), true);

    timePassed = 0;
    enableDiceCycle = false;

    // width and height actually refer to screen resolution, so they are hardcoded to a regular value
    txt = new TRender(window->props.selfDir, 1920, 1080);

    circle = mesh::CreatePoly(16, 50, 0, glm::vec3(1,1,0), true);
    heart  = mesh::CreateHeart(16, 20, 0, glm::vec3(0x96/255.0, 0x32/255.0, 0x54/255.0), true);

    for (int e = value::Element::OMNI; e < value::Element::EL_LENGTH; e++)
        eMeshes[e] = mesh::CreateElement(value::asElem(e), value::Layer::ELEMENT);
}

void Game::FrameStart() {
    glClearColor(0x89 / 255.0, 0xac / 255.0, 0xa7 / 255.0, 1);
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    
    res = window->GetResolution();
    glViewport(0, 0, res.x, res.y);
}

void Game::Update(float deltaTimeSeconds) {
    int i = 0;
    for (Card* &c : cards) {
        glm::vec3 pos = c->GetCoords();
        GRenderMesh(c->GetMesh(),
            transform::Translate(pos.x, pos.y)
        //   * transform::Rotate(RADIANS(45))
        );
        i++;
    }
    
    if (enableDiceCycle) {
        timePassed += deltaTimeSeconds;
        if (timePassed >= 0.1) {
            timePassed = 0;
            diceroll = value::asElem((diceroll+1) % value::Element::NONE);
            hex = mesh::CreatePoly(6, 60, value::Layer::DICE, value::eColors[diceroll], true);
        }
    }

    GRenderMesh(hex,
          transform::Translate(550, 250)
        * transform::Rotate(RADIANS(90))
    );
    GRenderMesh(hexborder,
          transform::Translate(550, 250)
        * transform::Scale(1.05, 1.05)
        * transform::Rotate(RADIANS(90))
    );
    
    // coords are real = (0,0) is top left
    // scale is exponential-ish (1 is very small, but 2 is already quite big)
    txt->RenderText(Fonts::HACK, "Hello world!", 500, 550, 1.5);
    txt->RenderText(Fonts::WENHEI, "Overload", 500, 600, 1.67, value::eColors[value::Element::ELECTRO], true);

    GRenderMesh(circle, transform::Translate(700, 250));
    GRenderMesh(heart, transform::Translate(950, 250));

    for (int e = value::Element::OMNI; e < value::Element::EL_LENGTH; e++)    
        GRenderElement(value::asElem(e), transform::Translate(200 + e * 100, 450) * transform::Scale(40,40));
}

void Game::FrameEnd() {}

void Game::OnInputUpdate(float deltaTime, int mods) {
}

void Game::OnKeyPress(int key, int mods) {
    // if (key == GLFW_KEY_P) printf(
    //     "Card: %4d %4d\nMaus: %4d %4d %4d %4d\n",
    //     cardx, cardy,
    //     mausx, mausy, maudx, maudy
    // );

    // if (key == GLFW_KEY_O) cardSelected = true;

    if (key == GLFW_KEY_ENTER)
        enableDiceCycle = !enableDiceCycle;

    if (key == GLFW_KEY_F) {
        printf("%d %d %d %d\n", mausx, mausy, maudx, maudy);
    }
}

void Game::OnKeyRelease(int key, int mods) {
    // if (key == GLFW_KEY_O) cardSelected = false;
}

void Game::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
    mausx = mouseX;
    mausy = mouseY;
    maudx = deltaX;
    maudy = deltaY;

    if (selected != nullptr)
        selected->OnMouseBtnMove(deltaX / res.x, - deltaY / res.y);
}

void Game::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {
    if (IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT)) for (Card* &c : cards) {
        printf("i attempted a touch\n");
        selected = c->OnMouseBtnPress(mouseX / res.x, (res.y - mouseY) / res.y);
        if (selected != nullptr) break;
    }
}

void Game::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {
    selected = nullptr;
}

void Game::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {}

void Game::OnWindowResize(int width, int height) {}
