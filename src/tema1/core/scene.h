#pragma once

#include "tema1/utils.h"

#include "components/simple_scene.h"

namespace m1 {
    const int baseResX = 1920;
    const int baseResY = 1080;
    const int meshResX = 1280;
    const int meshResY =  720;

    class Scene : public gfxc::SimpleScene {
    public:
        bool AIOpponent;

        void Init() override;
        virtual void NextTurn();
        virtual void EndTurn(int pid);
        virtual void EnemyAttack(int pid, value::CardCost dmg);
        virtual void EnemySignal(int pid, value::DmgResult what);

        void GRenderMesh(Mesh *mesh, const glm::mat3 &modelMatrix, float depth = 0.0, float alpha = 1.0);
        void GRenderText(Fonts fontID, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color = glm::vec3(1.0f), bool above = true);
        void GRenderElement(value::Element elem, const glm::mat3 &modelMatrix);

        glm::vec2 GetResolution();
    
    protected:
        glm::vec2 res;
        Shader* alphaShader;
        TRender *txt;
        Mesh* eMeshes[value::Element::EL_LENGTH];
    };
}