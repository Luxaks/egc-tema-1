#include "tema1/utils/text.h"

using namespace std;
using namespace m1;

TRender::TRender(const std::string &selfDir, GLuint width, GLuint height) {
    this->selfDir = selfDir;
    this->width   = width;
    this->height  = height;

    fonts[Fonts::HACK] = new gfxc::TextRenderer(selfDir, width, height);
    fonts[Fonts::HACK]->Load(PATH_JOIN(selfDir, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 12);

    fonts[Fonts::WENHEI] = new gfxc::TextRenderer(selfDir, width, height);
    fonts[Fonts::WENHEI]->Load(PATH_JOIN(selfDir, RESOURCE_PATH::FONTS, "HYWenhei85W.ttf"), 12);
    fonts[Fonts::HACK]->Load(PATH_JOIN(selfDir, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 12);

    fonts[Fonts::MERMAID] = new gfxc::TextRenderer(selfDir, width, height);
    fonts[Fonts::MERMAID]->Load(PATH_JOIN(selfDir, RESOURCE_PATH::FONTS, "Mermaid1001.ttf"), 12);
}

void TRender::RenderText(Fonts fontID, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color, bool above) {
    // retrieve depth data
    GLboolean isMask, isTest = glIsEnabled(GL_DEPTH_TEST);
    glGetBooleanv(GL_DEPTH_WRITEMASK, &isMask);
    
    // disable depth in order to render text above graphical elements
    if (above) {
        glDisable(GL_DEPTH_TEST);
        glDepthMask(GL_FALSE);
    }

    // actually render the text
    fonts[fontID]->RenderText(text, x, y, scale, color);

    // restore depth to initial values
    if (isTest) glEnable(GL_DEPTH_TEST);
    glDepthMask(isMask);
}