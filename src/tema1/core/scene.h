#pragma once

#include "tema1/utils.h"

#include "components/simple_scene.h"

namespace m1 {
    class Scene : public gfxc::SimpleScene {
    public:
        virtual void RenderTMesh(Mesh *mesh, const glm::mat3 &modelMatrix);
        virtual void RenderText(Fonts fontID, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color = glm::vec3(1.0f), bool above = false);
    };
}