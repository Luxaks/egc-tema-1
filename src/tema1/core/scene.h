#pragma once

#include "tema1/utils.h"

#include "components/simple_scene.h"

namespace m1 {
    class Scene : public gfxc::SimpleScene {
    public:
        void GRenderMesh(Mesh *mesh, const glm::mat3 &modelMatrix);
        void GRenderText(Fonts fontID, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color = glm::vec3(1.0f), bool above = false);
        void GRenderElement(value::Element elem, const glm::mat3 &modelMatrix);
    
    protected:
        TRender *txt;
        Mesh* eMeshes[value::Element::EL_LENGTH];
    };
}