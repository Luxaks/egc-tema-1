#include "tema1/core/scene.h"

using namespace std;
using namespace m1;

void Scene::Init() {
    alphaShader = new Shader("Alpha");
    alphaShader->AddShader(PATH_JOIN(window->props.selfDir, "src/tema1/Alpha.VS.glsl"), GL_VERTEX_SHADER);
    alphaShader->AddShader(PATH_JOIN(window->props.selfDir, "src/tema1/Alpha.FS.glsl"), GL_FRAGMENT_SHADER);
    alphaShader->CreateAndLink();

    glm::ivec2 resolution = window->GetResolution();

    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    glLineWidth(3);

    // width and height actually refer to screen resolution, assume maximum of 1920x1080
    txt = new TRender(window->props.selfDir, baseResX, baseResY);

    for (int e = value::Element::OMNI; e < value::Element::EL_LENGTH; e++)
        eMeshes[e] = mesh::CreateElement(value::asElem(e), value::Layer::ELEMENT);
}

void Scene::NextTurn() {
    printf("nothing lol\n");
}

void Scene::EndTurn(int pid) {
    printf("nothing again\n");
}

void Scene::EnemySignal(int pid, value::DmgResult what) {
    printf("you're not gonna believe it's nothing for a third time!!\n");
}

void Scene::EnemyAttack(int pid, value::CardCost dmg) {
    printf("nothing!!!!\n");
}

void Scene::GRenderMesh(Mesh *mesh, const glm::mat3 &modelMatrix, float depth, float alpha) {
    if (!mesh) return;

    GLboolean isMask;
    glGetBooleanv(GL_DEPTH_WRITEMASK, &isMask);

    if (alpha != 1.0) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
    }

    alphaShader->Use();
    auto camera = GetSceneCamera();
    glUniformMatrix4fv(alphaShader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(camera->GetViewMatrix()));
    glUniformMatrix4fv(alphaShader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(camera->GetProjectionMatrix()));

    glm::mat3 mm = modelMatrix;
    glm::mat4 model = glm::mat4(
        mm[0][0], mm[0][1], mm[0][2], 0.f,
        mm[1][0], mm[1][1], mm[1][2], 0.f,
        0.f,      0.f,      mm[2][2], 0.f,
        mm[2][0], mm[2][1], depth,    1.f
    );

    // printf("\n%s\n%.2f %.2f %.2f %.2f\n%.2f %.2f %.2f %.2f\n%.2f %.2f %.2f %.2f\n%.2f %.2f %.2f %.2f\n",
    //     mesh->GetMeshID(),
    //     model[0][0], model[1][0], model[2][0], model[3][0],
    //     model[0][1], model[1][1], model[2][1], model[3][1],
    //     model[0][2], model[1][2], model[2][2], model[3][2],
    //     model[0][3], model[1][3], model[2][3], model[3][3]
    // );

    glUniformMatrix4fv(alphaShader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(model));
    glUniform1f(glGetUniformLocation(alphaShader->program, "v_alpha"), alpha);
    mesh->Render();

    glDepthMask(isMask);
    glDisable(GL_BLEND);
}

void Scene::GRenderText(Fonts fontID, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color, bool above) {
    txt->RenderText(fontID, text, x, y, scale, color, above);
}

void Scene::GRenderElement(value::Element elem, const glm::mat3 &modelMatrix) {
    GRenderMesh(eMeshes[elem], modelMatrix);
}

glm::vec2 Scene::GetResolution() { return res; }
