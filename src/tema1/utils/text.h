#include "components/text_renderer.h"
#include "core/managers/resource_path.h"

namespace m1 {
    enum Fonts {
        HACK,
        WENHEI,
        MERMAID,

        F_LENGTH
    };

    class TRender {
    public:
        TRender(const std::string &selfDir, GLuint width, GLuint height);
        void RenderText(Fonts fontID, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color = glm::vec3(1.0f), bool above = false);
    private:
        std::string selfDir;
        GLuint width, height;
        gfxc::TextRenderer* fonts[Fonts::F_LENGTH];
    };
}