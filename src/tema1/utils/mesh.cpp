#include "tema1/utils/mesh.h"

Mesh* mesh::CreatePoly(
    int n, float r,
    float z,
    glm::vec3 color,
    bool fill
) {
    Mesh* poly = new Mesh("poly");
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    for (int i = 0; i < n; i++)
        vertices.push_back(VertexFormat(
        glm::vec3(
            r * cos(Theta(n,i)),
            r * sin(Theta(n,i)),
            z
        ),
        color
    ));

    if (!fill) {
        poly->SetDrawMode(GL_LINE_LOOP);
        for (int i = 0; i < n; i++)
            indices.push_back(i);
    } else
        for (int i = 1; i <= n-2; i++) {
            indices.push_back(0);
            indices.push_back(i);
            indices.push_back(i+1);
    }

    poly->InitFromData(vertices, indices);
    return poly;
}

Mesh* mesh::CreateHeart(int n, float r, float z, glm::vec3 color, bool fill) {
    Mesh* heart = new Mesh("heart");
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    for (int i = 0; i < n; i++)
        vertices.push_back(VertexFormat(
        glm::vec3(
            r * 4 * pow(sin(Theta(n,i)), 3),
            r * (3*cos(Theta(n,i)) - cos(2*Theta(n,i)) - 0.5*cos(3*Theta(n,i)) - 0.2*cos(4*Theta(n,i))),
            z
        ),
        color
    ));

    if (!fill) {
        heart->SetDrawMode(GL_LINE_LOOP);
        for (int i = 0; i < n; i++)
            indices.push_back(i);
    } else
        for (int i = 1; i <= n-2; i++) {
            indices.push_back(0);
            indices.push_back(i);
            indices.push_back(i+1);
    }

    heart->InitFromData(vertices, indices);
    return heart;
}

Mesh* mesh::CreateAnemo(float z) {

}

Mesh* mesh::CreateGeo(float z) {
    Mesh* geo = new Mesh("geo");
    glm::vec3 color = glm::vec3(0xf1/255.0, 0xd9/255.0, 0x62/255.0);

    std::vector<VertexFormat> vertices;
    
    vertices.push_back(VertexFormat(glm::vec3( 1.00,  0.00, z), color));        // 0-3: big point
    vertices.push_back(VertexFormat(glm::vec3( 0.00,  1.00, z), color));
    vertices.push_back(VertexFormat(glm::vec3(-1.00,  0.00, z), color));
    vertices.push_back(VertexFormat(glm::vec3( 0.00, -1.00, z), color));
    
    vertices.push_back(VertexFormat(glm::vec3( 0.75, -0.25, z), color));        // 4, 5: big triangle corner
    vertices.push_back(VertexFormat(glm::vec3(-0.75,  0.25, z), color));

    vertices.push_back(VertexFormat(glm::vec3( 0.70, -0.30, z), color));        // 6-9:`small triangle corner
    vertices.push_back(VertexFormat(glm::vec3( 0.60, -0.15, z), color));
    vertices.push_back(VertexFormat(glm::vec3(-0.70,  0.30, z), color));
    vertices.push_back(VertexFormat(glm::vec3(-0.60,  0.15, z), color));
    
    vertices.push_back(VertexFormat(glm::vec3( 0.50,  0.00, z), color));        // 10-13: small point
    vertices.push_back(VertexFormat(glm::vec3( 0.00,  0.50, z), color));
    vertices.push_back(VertexFormat(glm::vec3(-0.50,  0.00, z), color));
    vertices.push_back(VertexFormat(glm::vec3( 0.00, -0.50, z), color));
    
    vertices.push_back(VertexFormat(glm::vec3( 0.05, -0.20, z), color));        // 14-17: centre triangles
    vertices.push_back(VertexFormat(glm::vec3( 0.40,  0.10, z), color));
    vertices.push_back(VertexFormat(glm::vec3(-0.05,  0.20, z), color));
    vertices.push_back(VertexFormat(glm::vec3(-0.40,  0.10, z), color));
    
    std::vector<unsigned int> indices = {
         0,  1,  4,
         2,  3,  5,
         3,  6,  7,
         1,  8,  9,
        11,  9, 12,
        13,  7, 10,
        11, 14, 15,
        13, 16, 17
    };

    geo->InitFromData(vertices, indices);
    return geo;
}

Mesh* mesh::CreateElectro(float z) {

}

Mesh* mesh::CreateDendro(float z) {

}

Mesh* mesh::CreateHydro(float z) {

}

// fix this!!
Mesh* mesh::CreatePyro(float z) {
    Mesh* pyro = new Mesh("pyro");
    glm::vec3 color = glm::vec3(0xff/255.0, 0xa9/255.0, 0x70/255.0);
    
    std::vector<VertexFormat> vertices;

    vertices.push_back(VertexFormat(glm::vec3( 1.00,  0.00, z), color));    //  0
    vertices.push_back(VertexFormat(glm::vec3(-0.30,  0.50, z), color));    //  1
    vertices.push_back(VertexFormat(glm::vec3( 0.35,  0.10, z), color));    //  2

                                                                            //  2
    vertices.push_back(VertexFormat(glm::vec3( 0.00,  0.00, z), color));    //  3
    vertices.push_back(VertexFormat(glm::vec3( 0.55, -0.20, z), color));    //  4

    vertices.push_back(VertexFormat(glm::vec3( 0.30,  0.65, z), color));    //  5
                                                                            //  4
    vertices.push_back(VertexFormat(glm::vec3( 0.80,  0.20, z), color));    //  6

                                                                            //  4
    vertices.push_back(VertexFormat(glm::vec3( 0.30, -0.60, z), color));    //  7
    vertices.push_back(VertexFormat(glm::vec3( 0.50, -0.50, z), color));    //  8

    vertices.push_back(VertexFormat(glm::vec3(-0.50,  0.50, z), color));    //  9
    vertices.push_back(VertexFormat(glm::vec3(-0.80, -0.10, z), color));    // 10
    vertices.push_back(VertexFormat(glm::vec3(-0.05, -0.25, z), color));    // 11

                                                                            // 11
    vertices.push_back(VertexFormat(glm::vec3(-0.50, -0.05, z), color));    // 12
    vertices.push_back(VertexFormat(glm::vec3(-0.50, -0.40, z), color));    // 13

    vertices.push_back(VertexFormat(glm::vec3(-0.15, -0.25, z), color));    // 14
    vertices.push_back(VertexFormat(glm::vec3(-0.35, -0.60, z), color));    // 15
    vertices.push_back(VertexFormat(glm::vec3(-0.50, -0.40, z), color));    // 16

                                                                            // 16
                                                                            // 15
    vertices.push_back(VertexFormat(glm::vec3( 0.20, -0.65, z), color));    // 17

    vertices.push_back(VertexFormat(glm::vec3(-0.70, -0.20, z), color));    // 18
    vertices.push_back(VertexFormat(glm::vec3(-0.80, -0.65, z), color));    // 19
    vertices.push_back(VertexFormat(glm::vec3(-0.60, -0.55, z), color));    // 20

                                                                            // 20
                                                                            // 19
    vertices.push_back(VertexFormat(glm::vec3( 0.00, -1.00, z), color));    // 21

    vertices.push_back(VertexFormat(glm::vec3( 0.70, -0.20, z), color));    // 22
    vertices.push_back(VertexFormat(glm::vec3( 0.80, -0.65, z), color));    // 23
    vertices.push_back(VertexFormat(glm::vec3( 0.60, -0.55, z), color));    // 24

                                                                            // 24
                                                                            // 23
                                                                            // 21

    vertices.push_back(VertexFormat(glm::vec3( 0.15, -0.55, z), color));    // 25
    vertices.push_back(VertexFormat(glm::vec3( 0.35, -0.20, z), color));    // 26
    vertices.push_back(VertexFormat(glm::vec3( 0.20, -0.30, z), color));    // 27

                                                                            // 27
                                                                            // 26
    vertices.push_back(VertexFormat(glm::vec3(-0.30, -0.15, z), color));    // 28

    std::vector<unsigned int> indices = {
         0,  1,  2,
         2,  3,  4,
         5,  4,  6,
         4,  7,  8,
         9, 10, 11,
        11, 12, 13,
        14, 15, 16,
        16, 15, 17,
        18, 19, 20,
        20, 19, 21,
        22, 23, 24,
        24, 23, 21,
        25, 26, 27,
        27, 26, 28
    };

    pyro->InitFromData(vertices, indices);
    return pyro;
}

Mesh* mesh::CreateCryo(float z) {
    Mesh* cryo = new Mesh("cryo");
    glm::vec3 color = glm::vec3(0xcd/255.0, 0xfd/255.0, 0xfd/255.0);

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    vertices.push_back(VertexFormat(glm::vec3(0, 0, z), color));    // 0: centre

    for (int i = 0; i < 6; i++) {                                   
        float t0 = RADIANS(30 + i * 60);                            // 6k+1: point
        float t1 = t0 - RADIANS(12);                                // 6k+2, 6k+3: corner
        float t2 = t0 + RADIANS(12);

        float t3 = t0 + RADIANS(30);                                // 6k+4: subpoint
        float t4 = t1 + RADIANS(30);                                // 6k+5, 6k+6: subcorner
        float t5 = t2 + RADIANS(30);
        
        vertices.push_back(VertexFormat(glm::vec3(     cos(t0),      sin(t0), z), color));
        vertices.push_back(VertexFormat(glm::vec3(0.65*cos(t1), 0.65*sin(t1), z), color));
        vertices.push_back(VertexFormat(glm::vec3(0.65*cos(t2), 0.65*sin(t2), z), color));

        vertices.push_back(VertexFormat(glm::vec3(0.40*cos(t3), 0.40*sin(t3), z), color));
        vertices.push_back(VertexFormat(glm::vec3(0.25*cos(t4), 0.25*sin(t4), z), color));
        vertices.push_back(VertexFormat(glm::vec3(0.25*cos(t5), 0.25*sin(t5), z), color));

        indices.push_back(0);
        indices.push_back(6 * i + 2);
        indices.push_back(6 * i + 1);
        indices.push_back(0);
        indices.push_back(6 * i + 1);
        indices.push_back(6 * i + 3);
        indices.push_back(0);
        indices.push_back(6 * i + 5);
        indices.push_back(6 * i + 4);
        indices.push_back(0);
        indices.push_back(6 * i + 4);
        indices.push_back(6 * i + 6);
    }

    cryo->InitFromData(vertices, indices);
    return cryo;
}
