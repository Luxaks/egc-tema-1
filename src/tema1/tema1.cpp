#include "tema1.h"

#include <iostream>

using namespace std;
using namespace m1;

Tema1::Tema1() {}
Tema1::~Tema1() {}

void Tema1::Init() {
    meshes["box"] = new Mesh("box");
    meshes["box"]->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");

    {
        vector<VertexFormat> vertices = {
            VertexFormat(glm::vec3(0,0,0)),
            VertexFormat(glm::vec3(1,0,0)),
            VertexFormat(glm::vec3(1,-1,0)),
            VertexFormat(glm::vec3(0,-1,0))
        };
        vector<unsigned int> indices {
            0, 1, 2,
            0, 2, 3
        };
        meshes["testcard"] = new Mesh("testcard");
        meshes["testcard"]->InitFromData(vertices, indices);
    }

    cardx = cardy = 0;
    mausx = mausy = 0;
    cardSelected = false;
}

void Tema1::FrameStart() {}

void Tema1::Update(float deltaTimeSeconds) {
    glm::ivec2 res = window->GetResolution();

    glClearColor(176 / 255.0, 57 / 255.0, 57 / 255.0, 0.7);
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    glViewport(0, 0, res.x, res.y);

    // glm::mat4 model =
    //     transform3D::Translate(-2.5f, 0.5f, -1.5f)
    //   * transform3D::Translate(dx, dy, dz)
    //   * transform3D::RotateOZ(rz)
    //   * transform3D::RotateOY(ry)
    //   * transform3D::RotateOX(rx);
    // RenderMesh(meshes["box"], shaders["VertexNormal"], model);

    // model =
    //     transform3D::Translate(0, 2, 0)
    //   * transform3D::Translate(cardx, cardy, 0);
    RenderMesh(meshes["testcard"], shaders["VertexNormal"], glm::mat4(1));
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

    if (key == GLFW_KEY_O) cardSelected = true;
}

void Tema1::OnKeyRelease(int key, int mods) {
    if (key == GLFW_KEY_O) cardSelected = false;
}

void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
    mausx = mouseX;
    mausy = mouseY;
    maudx = deltaX;
    maudy = deltaY;

    if (deltaX <  5 && deltaY <  5)
    if (deltaX > -5 && deltaY > -5)
    if (cardSelected) {
        cardx += deltaX / 10;
        cardy -= deltaY / 10;
    }
}

void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) cardSelected = true;
}

void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) cardSelected = false;
}

void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) {}

void Tema1::OnWindowResize(int width, int height) {}