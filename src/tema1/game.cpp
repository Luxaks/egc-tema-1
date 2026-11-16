#include "tema1/game.h"

using namespace std;
using namespace m1;

void Game::Init() {
    // call upstream initialiser for basic setup (text etc)
    Scene::Init();

    // then initialise players and cards here
    p1 = new Player(1, this);
    p2 = new Player(2, this);

    circle = mesh::CreatePoly(16, 0, glm::vec3(1,1,0), true);
}

void Game::FrameStart() {
    glClearColor(0x4d/255.0, 0x6b/255.0, 0x86/255.0, 1);
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    
    res = window->GetResolution();
    glViewport(0, 0, res.x, res.y);
}

void Game::Update(float deltaTimeSeconds) {
    p1->Update(deltaTimeSeconds);
    p2->Update(deltaTimeSeconds);
    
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
    // if (key == GLFW_KEY_P) printf(
        //     "Card: %4d %4d\nMaus: %4d %4d %4d %4d\n",
        //     cardx, cardy,
        //     mausx, mausy, maudx, maudy
        // );
        
        // if (key == GLFW_KEY_O) cardSelected = true;
        
    if (key == GLFW_KEY_ENTER) {
        p1->NextTurn();
        p2->NextTurn();
    }
}

void Game::OnInputUpdate(float deltaTime, int mods) {}

void Game::OnKeyRelease(int key, int mods) {
    // if (key == GLFW_KEY_O) cardSelected = false;
}

void Game::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {
    if (!IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT)) return;

    p1->OnMousePress(mouseX, mouseY);
    p2->OnMousePress(mouseX, mouseY);
}

void Game::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
    p1->OnMouseMove(mouseX, mouseY, deltaX, deltaY);
    p2->OnMouseMove(mouseX, mouseY, deltaX, deltaY);
}

void Game::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {
    if (!IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT)) return;

    p1->OnMouseRelease();
    p2->OnMouseRelease();
}
