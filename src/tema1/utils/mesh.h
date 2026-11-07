#pragma once

#include "core/engine.h"
#include "core/gpu/mesh.h"
#include "utils/gl_utils.h"
#include "utils/glm_utils.h"

#include <vector>
#include <string>

namespace tmesh {
    Mesh* CreateSquare(const std::string &name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill);
}
