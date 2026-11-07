#include "tema1.h"

using namespace std;
using namespace m1;

Tema1::Tema1() {}
Tema1::~Tema1() {}

void Tema1::Init() {
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    // meshes["box"] = new Mesh("box");
    // meshes["box"]->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");

    // {
    //     vector<VertexFormat> vertices = {
    //         VertexFormat(glm::vec3(0,0,0)),
    //         VertexFormat(glm::vec3(1,0,0)),
    //         VertexFormat(glm::vec3(1,-1,0)),
    //         VertexFormat(glm::vec3(0,-1,0))
    //     };
    //     vector<unsigned int> indices {
    //         0, 1, 2,
    //         0, 2, 3
    //     };
    //     meshes["testcard"] = new Mesh("testcard");
    //     meshes["testcard"]->InitFromData(vertices, indices);
    // }

    cardx = cardy = 0;
    mausx = mausy = 0;
    cardSelected = false;
    selected = nullptr;

    cards.push_back(new Card());
    cards.push_back(new Card("test", glm::vec3(0,1,0)));

    cards.at(0)->SetCoords(150, 250);
    cards.at(1)->SetCoords(350, 250);

    diceroll = Element::NONE;
    hex       = tmesh::CreateHex(60, elemcols[diceroll], true, 5);
    hexborder = tmesh::CreateHex(60, glm::vec3(0), true, 4);
}

void Tema1::FrameStart() {
    glClearColor(0x89 / 255.0, 0xac / 255.0, 0xa7 / 255.0, 0.7);
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    
    res = window->GetResolution();
    glViewport(0, 0, res.x, res.y);
}

void Tema1::Update(float deltaTimeSeconds) {
    int i = 0;
    for (Card* &c : cards) {
        glm::vec3 pos = c->GetCoords();
        RenderMesh2D(c->GetMesh(), shaders["VertexColor"], transform::Translate(pos.x, pos.y));
        i++;
    }

    RenderMesh2D(hex, shaders["VertexColor"],
        transform::Translate(550, 250)
      * transform::Translate(60, 30 * tan(RADIANS(60)))
      * transform::Rotate(RADIANS(90))
      * transform::Translate(-60, -30 * tan(RADIANS(60)))
    );
    RenderMesh2D(hexborder, shaders["VertexColor"],
        transform::Translate(550, 250)
      * transform::Translate(60, 30 * tan(RADIANS(60)))
      * transform::Scale(1.05, 1.05)
      * transform::Rotate(RADIANS(90))
      * transform::Translate(-60, -30 * tan(RADIANS(60)))
    );
}

void Tema1::FrameEnd() {}

void Tema1::OnInputUpdate(float deltaTime, int mods) {
}

void Tema1::OnKeyPress(int key, int mods) {
    // if (key == GLFW_KEY_P) printf(
    //     "Card: %4d %4d\nMaus: %4d %4d %4d %4d\n",
    //     cardx, cardy,
    //     mausx, mausy, maudx, maudy
    // );

    // if (key == GLFW_KEY_O) cardSelected = true;

    if (key == GLFW_KEY_ENTER) {
        diceroll = static_cast<Element>((diceroll+1) % Element::NONE);
        hex = tmesh::CreateHex(60, elemcols[diceroll], true, 5);
    }

    if (key == GLFW_KEY_F) {
        printf("%d %d %d %d\n", mausx, mausy, maudx, maudy);
    }
}

void Tema1::OnKeyRelease(int key, int mods) {
    // if (key == GLFW_KEY_O) cardSelected = false;
}

void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
    mausx = mouseX;
    mausy = mouseY;
    maudx = deltaX;
    maudy = deltaY;

    if (selected != nullptr)
        selected->OnMouseBtnMove(deltaX / res.x, - deltaY / res.y);
}

void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {
    // extremely weird bug, my left mouse is considered my right and my right is considered my middle
    if (button == GLFW_MOUSE_BUTTON_RIGHT) for (Card* &c : cards) {
        selected = c->OnMouseBtnPress(mouseX / res.x, (res.y - mouseY) / res.y);
        if (selected != nullptr) break;
    }
}

void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {
    selected = nullptr;
}

void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {}

void Tema1::OnWindowResize(int width, int height) {}
