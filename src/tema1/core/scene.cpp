#include "tema1/core/scene.h"

using namespace std;
using namespace m1;

void Scene::GRenderMesh(Mesh *mesh, const glm::mat3 &modelMatrix) {
    RenderMesh2D(mesh, shaders["VertexColor"], modelMatrix);
}

void Scene::GRenderText(Fonts fontID, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color, bool above) {
    txt->RenderText(fontID, text, x, y, scale, color, above);
}

void Scene::GRenderElement(value::Element elem, const glm::mat3 &modelMatrix) {
    GRenderMesh(eMeshes[elem], modelMatrix);
}
