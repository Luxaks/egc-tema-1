#pragma once

#include "core/engine.h"
#include "core/gpu/mesh.h"
#include "utils/gl_utils.h"
#include "utils/glm_utils.h"

#include <vector>

namespace tmesh {
    Mesh* CreateSquare(float length, glm::vec3 color, bool fill, float z);
    Mesh* CreateHex(float length, glm::vec3 color, bool fill, float z);
}
