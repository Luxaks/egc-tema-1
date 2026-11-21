#pragma once

#include "utils/glm_utils.h"

namespace transform {
    inline glm::mat3 CreateMatrix(
        glm::f32 a0, glm::f32 a1, glm::f32 a2,
        glm::f32 b0, glm::f32 b1, glm::f32 b2,
        glm::f32 c0, glm::f32 c1, glm::f32 c2
    ) {
        return glm::transpose(glm::mat3(a0,a1,a2,b0,b1,b2,c0,c1,c2));
    }

    inline glm::mat3 Identity() { return glm::mat3(1); }

    inline glm::mat3 Translate(float translateX, float translateY) {
        return CreateMatrix(
            1,  0,  translateX,
            0,  1,  translateY,
            0,  0,  1
        );
    }

    inline glm::mat3 Scale(float scaleX, float scaleY) {
        return CreateMatrix(
            scaleX, 0,      0,
            0,      scaleY, 0,
            0,      0,      1
        );
    }

    inline glm::mat3 Rotate(float radians) {
        return CreateMatrix(
            cos(radians),  -sin(radians),   0,
            sin(radians),   cos(radians),   0,
            0,              0,              1
        );
    }

    inline glm::mat3 Shear(float xradians, float yradians) {
        return CreateMatrix(
            1,                  1/tan(xradians),    0,
            1/tan(yradians),    1,                  0,
            0,                  0,                  1
        );
    }
}
