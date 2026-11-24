#pragma once

#include "tema1/utils/transform.h"
#include "tema1/utils/value.h"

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

    Mesh* CreatePoly(int n, float z, glm::vec3 color, bool fill);
    Mesh* CreateSemi(int n, float z, glm::vec3 color, bool fill);

    Mesh* CreateRounded(float z, glm::vec3 color, bool fill);
    Mesh* CreateLobed(int nRes, float z, float bClose, float cSpread, int nCount, int mSharp, glm::vec3 color, bool fill);
    Mesh* CreateHeart(float z, glm::vec3 color, bool fill);
    Mesh* CreateHourglass(float z, glm::vec3 color, bool fill);
    Mesh* CreateCross(float z, glm::vec3 color, bool fill);

    Mesh* CreateElement(value::Element elem, float z);

    Mesh* CreateAnemo(float z);
    Mesh* CreateGeo(float z);
    Mesh* CreateElectro(float z);
    Mesh* CreateDendro(float z);
    Mesh* CreateHydro(float z);
    Mesh* CreatePyro(float z);
    Mesh* CreateCryo(float z);

    Mesh* CreateOmni(float z);
    Mesh* CreateNone(float z);
    Mesh* CreateEnergy(float z);
}
