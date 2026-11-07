#include "tema1/card/card.h"

#include <iostream>

using namespace std;
using namespace m1;

Card::Card() : Card::Card("default", glm::vec3(1,0,0)) {}
Card::~Card() {
    printf("%s gone\n", name.c_str());
}

Card::Card(const string &name, glm::vec3 color) {
    this->name = name;
    mesh = tmesh::CreateSquare(name, glm::vec3(0), 100, color, true);
}

Mesh* Card::GetMesh() { return mesh; }

string Card::GetName() { return name; }
