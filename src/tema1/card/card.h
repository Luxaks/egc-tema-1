#pragma once

#include "tema1/utils.h"

namespace m1 {
    class Card {
    public:
        Card();
       ~Card();

        Card(const std::string &name, glm::vec3 color);

        Mesh* GetMesh();
        std::string GetName();

    private:

    protected:
        int health;
        std::string name;
        Element applied;
        Mesh *mesh;
    };
}