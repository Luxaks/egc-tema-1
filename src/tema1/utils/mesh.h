#pragma once

#include "core/engine.h"
#include "core/gpu/mesh.h"
#include "utils/gl_utils.h"
#include "utils/glm_utils.h"

#include <vector>
#include <numeric>

namespace mesh {
    inline double Theta(int n, int i) {
        return 2 * i * M_PI / n;
    }

    Mesh* CreatePoly(int n, float r, float z, glm::vec3 color, bool fill);
    Mesh* CreateHeart(int n, float r, float z, glm::vec3 color, bool fill);

    Mesh* CreateAnemo(float z);
    Mesh* CreateGeo(float z);
    Mesh* CreateElectro(float z);
    Mesh* CreateDendro(float z);
    Mesh* CreateHydro(float z);
    Mesh* CreatePyro(float z);
    Mesh* CreateCryo(float z);
}
