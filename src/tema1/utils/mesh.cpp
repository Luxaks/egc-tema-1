#include "tema1/utils/mesh.h"

Mesh* tmesh::CreateSquare(
    float length,
    glm::vec3 color,
    bool fill,
    float z
) {
    // corner = 0, 0

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(glm::vec3(0,      0,      z), color),
        VertexFormat(glm::vec3(length, 0,      z), color),
        VertexFormat(glm::vec3(length, length, z), color),
        VertexFormat(glm::vec3(0,      length, z), color)
    };

    Mesh* square = new Mesh("square");
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* tmesh::CreateHex(
    float length,
    glm::vec3 color,
    bool fill,
    float z
) {
    glm::vec3 corner = glm::vec3(length, length/2 * tan(RADIANS(60)), z);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner + glm::vec3( length  ,  0,                           0), color),
        VertexFormat(corner + glm::vec3( length/2,  length/2 * tan(RADIANS(60)), 0), color),
        VertexFormat(corner + glm::vec3(-length/2,  length/2 * tan(RADIANS(60)), 0), color),
        VertexFormat(corner + glm::vec3(-length  ,  0,                           0), color),
        VertexFormat(corner + glm::vec3(-length/2, -length/2 * tan(RADIANS(60)), 0), color),
        VertexFormat(corner + glm::vec3( length/2, -length/2 * tan(RADIANS(60)), 0), color)
    };

    Mesh* hex = new Mesh("hex");
    std::vector<unsigned int> indices = { 0, 1, 2, 3, 4, 5 };

    if (!fill) {
        hex->SetDrawMode(GL_LINE_LOOP);
    } else {
        // complete indices for filled hex
        indices.push_back(0);
        indices.push_back(2);
        indices.push_back(5);
        indices.push_back(2);
        indices.push_back(3);
        indices.push_back(5);
    }

    hex->InitFromData(vertices, indices);
    return hex;
}
