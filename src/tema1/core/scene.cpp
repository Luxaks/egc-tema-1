#include "tema1/core/scene.h"

using namespace std;
using namespace m1;

void Scene::RenderTMesh(Mesh *mesh, const glm::mat3 &modelMatrix) {
    RenderMesh2D(mesh, shaders["VertexColor"], modelMatrix);
}

void Scene::RenderText(Fonts fontID, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color, bool above) {}
