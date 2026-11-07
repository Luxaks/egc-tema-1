#pragma once

#include "utils/glm_utils.h"

#include <vector>

enum Element {
    OMNI,
    ANEMO,
    GEO,
    ELECTRO,
    DENDRO,
    HYDRO,
    PYRO,
    CRYO,
    NONE    // none element also acts as enum length
};

const std::vector<glm::vec3> elemcols =
{
    glm::vec3(0xe1/255.0, 0xdb/255.0, 0xcc/255.0),
    glm::vec3(0x41/255.0, 0xab/255.0, 0x9e/255.0),
    glm::vec3(0xa7/255.0, 0x8f/255.0, 0x49/255.0),
    glm::vec3(0x90/255.0, 0x6e/255.0, 0xa5/255.0),
    glm::vec3(0x82/255.0, 0xa0/255.0, 0x46/255.0),
    glm::vec3(0x4b/255.0, 0x6f/255.0, 0x99/255.0),
    glm::vec3(0xa6/255.0, 0x61/255.0, 0x48/255.0),
    glm::vec3(0x77/255.0, 0xa1/255.0, 0xa1/255.0),
    glm::vec3(0x64/255.0, 0x64/255.0, 0x64/255.0),
};
