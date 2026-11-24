#include "tema1/utils/mesh.h"

Mesh* mesh::CreatePoly(int n, float z, glm::vec3 color, bool fill) {
    Mesh* poly = new Mesh("poly");
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    for (int i = 0; i < n; i++)
        vertices.push_back(VertexFormat(
        glm::vec3(
            cos(Theta(n,i)),
            sin(Theta(n,i)),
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

Mesh* mesh::CreateSemi(int n, float z, glm::vec3 color, bool fill) {
    Mesh* semi = new Mesh("semi");
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    vertices.push_back(VertexFormat(glm::vec3(-1,0,z), color));

    for (int i = 0; i < n/2; i++)
        vertices.push_back(VertexFormat(
        glm::vec3(
            cos(Theta(n,i)),
            sin(Theta(n,i)),
            z
        ),
        color
    ));

    if (!fill) {
        semi->SetDrawMode(GL_LINE_LOOP);
        for (int i = 0; i < n; i++)
            indices.push_back(i);
    } else
        for (int i = 1; i < n/2.0; i++) {
            indices.push_back(0);
            indices.push_back(i);
            indices.push_back(i+1);
    }

    semi->InitFromData(vertices, indices);
    return semi;
}

Mesh* mesh::CreateRounded(float z, glm::vec3 color, bool fill) {
    Mesh* round = new Mesh("rounded");

    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3( 0.9,  0.1, z), color),
        VertexFormat(glm::vec3( 0.1,  0.9, z), color),
        VertexFormat(glm::vec3(-0.1,  0.9, z), color),
        VertexFormat(glm::vec3(-0.9,  0.1, z), color),
        VertexFormat(glm::vec3(-0.9, -0.1, z), color),
        VertexFormat(glm::vec3(-0.1, -0.9, z), color),
        VertexFormat(glm::vec3( 0.1, -0.9, z), color),
        VertexFormat(glm::vec3( 0.9, -0.1, z), color),
    };

    std::vector<unsigned int> indices;

    if (!fill) {
        round->SetDrawMode(GL_LINE_LOOP);
        for (int i = 0; i < 8; i++)
            indices.push_back(i);
    } else indices = {
        0, 1, 3,
        1, 2, 3,
        4, 5, 7,
        5, 6, 7,
        0, 3, 4,
        0, 4, 7,
    };

    round->InitFromData(vertices, indices);
    return round;
}

Mesh* mesh::CreateLobed(int nRes, float z, float bClose, float cSpread, int nCount, int mSharp, glm::vec3 color, bool fill) {
    Mesh* lob = new Mesh("lobed");
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    vertices.push_back(VertexFormat(glm::vec3(0,0,z), color));

    for (int i = 0; i < nRes; i++)
        vertices.push_back(VertexFormat(
        glm::vec3(
            (1 + bClose * sin(nCount * Theta(nRes,i)) / (cSpread + cos(mSharp * Theta(nRes,i)))) * cos(Theta(nRes,i)),
            (1 + bClose * sin(nCount * Theta(nRes,i)) / (cSpread + cos(mSharp * Theta(nRes,i)))) * sin(Theta(nRes,i)),
            z
        ),
        color
    ));

    if (!fill) {
        lob->SetDrawMode(GL_LINE_LOOP);
        for (int i = 1; i <= nRes; i++)
            indices.push_back(i);
    } else
        for (int i = 1; i <= nRes; i++) {
            indices.push_back(0);
            indices.push_back(i);
            indices.push_back(i+1);
    }

    lob->InitFromData(vertices, indices);
    return lob;
}

Mesh* mesh::CreateHeart(float z, glm::vec3 color, bool fill) {
    Mesh* heart = new Mesh("heart");
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    for (int i = 0; i < 16; i++)
        vertices.push_back(VertexFormat(
        glm::vec3(
            4 * pow(sin(Theta(16,i)), 3),
            (3*cos(Theta(16,i)) - cos(2*Theta(16,i)) - 0.5*cos(3*Theta(16,i)) - 0.2*cos(4*Theta(16,i))),
            z
        ),
        color
    ));

    if (!fill) {
        heart->SetDrawMode(GL_LINE_LOOP);
        for (int i = 0; i < 16; i++)
            indices.push_back(i);
    } else
        for (int i = 1; i <= 14; i++) {
            indices.push_back(0);
            indices.push_back(i);
            indices.push_back(i+1);
    }

    heart->InitFromData(vertices, indices);
    return heart;
}

Mesh* mesh::CreateHourglass(float z, glm::vec3 color, bool fill) {
    Mesh* hglass = new Mesh("hourglass");
    
    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3( 0.3,  0.0, z), color),
        VertexFormat(glm::vec3( 0.6,  0.8, z), color),
        VertexFormat(glm::vec3(-0.6,  0.8, z), color),
        VertexFormat(glm::vec3(-0.3,  0.0, z), color),
        VertexFormat(glm::vec3(-0.6, -0.8, z), color),
        VertexFormat(glm::vec3( 0.6, -0.8, z), color),
        VertexFormat(glm::vec3( 0.0,  0.8, z), color),
        VertexFormat(glm::vec3( 0.0, -0.8, z), color),
    };
    
    std::vector<unsigned int> indices;

    if (!fill) {
        hglass->SetDrawMode(GL_LINE_LOOP);
        indices = { 0, 1, 2, 3, 4, 5 };
    } else
        indices = { 1, 2, 7, 4, 5, 6 };

    hglass->InitFromData(vertices, indices);
    return hglass;
}

Mesh* mesh::CreateCross(float z, glm::vec3 color, bool fill) {
    Mesh* cross = new Mesh("cross");

    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3( 1.00, -0.25, z), color),
        VertexFormat(glm::vec3( 1.00,  0.25, z), color),
        VertexFormat(glm::vec3( 0.25,  0.25, z), color),
        VertexFormat(glm::vec3( 0.25,  1.00, z), color),
        VertexFormat(glm::vec3(-0.25,  1.00, z), color),
        VertexFormat(glm::vec3(-0.25,  0.25, z), color),
        
        VertexFormat(glm::vec3(-1.00,  0.25, z), color),
        VertexFormat(glm::vec3(-1.00, -0.25, z), color),
        VertexFormat(glm::vec3(-0.25, -0.25, z), color),
        VertexFormat(glm::vec3(-0.25, -1.00, z), color),
        VertexFormat(glm::vec3( 0.25, -1.00, z), color),
        VertexFormat(glm::vec3( 0.25, -0.25, z), color),
    };

    std::vector<unsigned int> indices;

    if (!fill) {
        cross->SetDrawMode(GL_LINE_LOOP);
        indices = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
    } else
        indices = { 0, 1, 6, 0, 6, 7, 3, 4, 9, 3, 9, 10 };

    cross->InitFromData(vertices, indices);
    return cross;
}

Mesh *mesh::CreateElement(value::Element elem, float z) {
    switch (elem) {
    case value::Element::ANEMO:
        return CreateAnemo(z);
        break;
    case value::Element::GEO:
        return CreateGeo(z);
        break;
    case value::Element::ELECTRO:
        return CreateElectro(z);
        break;
    case value::Element::DENDRO:
        return CreateDendro(z);
        break;
    case value::Element::HYDRO:
        return CreateHydro(z);
        break;
    case value::Element::PYRO:
        return CreatePyro(z);
        break;
    case value::Element::CRYO:
        return CreateCryo(z);
        break;
    case value::Element::OMNI:
        return CreateOmni(z);
        break;
    case value::Element::NONE:
        return CreateNone(z);
        break;
    case value::Element::ENERGY:
        return CreateEnergy(z);
        break;
    default:
        return nullptr;
        break;
    }
}

Mesh* mesh::CreateAnemo(float z) {
    Mesh* anemo = new Mesh("anemo");
    glm::vec3 color = glm::vec3(0xab/255.0, 0xf4/255.0, 0xcf/255.0);

    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3(-0.30,  0.95, z), color),        // 0-5: wing 1 left
        VertexFormat(glm::vec3(-0.60,  0.75, z), color),
        VertexFormat(glm::vec3(-0.40,  0.75, z), color),
        VertexFormat(glm::vec3(-0.35,  0.35, z), color),
        VertexFormat(glm::vec3(-0.55,  0.35, z), color),
        VertexFormat(glm::vec3(-0.10,  0.05, z), color),

        VertexFormat(glm::vec3(-0.75,  0.65, z), color),        // 6-12: wing 2 left
        VertexFormat(glm::vec3(-0.80,  0.45, z), color),
        VertexFormat(glm::vec3(-0.65,  0.40, z), color),
        VertexFormat(glm::vec3(-0.80,  0.20, z), color),
        VertexFormat(glm::vec3(-0.45,  0.15, z), color),
        VertexFormat(glm::vec3(-0.60,  0.05, z), color),
        VertexFormat(glm::vec3(-0.20,  0.00, z), color),

        VertexFormat(glm::vec3(-0.90,  0.30, z), color),        // 13-20: wing 3 left
        VertexFormat(glm::vec3(-0.95,  0.10, z), color),
        VertexFormat(glm::vec3(-0.80,  0.10, z), color),
        VertexFormat(glm::vec3(-0.90, -0.10, z), color),
        VertexFormat(glm::vec3(-0.65,  0.00, z), color),
        VertexFormat(glm::vec3(-0.70, -0.25, z), color),
        VertexFormat(glm::vec3(-0.50, -0.25, z), color),
        VertexFormat(glm::vec3(-0.25, -0.10, z), color),
        
        VertexFormat(glm::vec3( 0.30,  0.95, z), color),        // 21-26: wing 1 right
        VertexFormat(glm::vec3( 0.60,  0.75, z), color),
        VertexFormat(glm::vec3( 0.40,  0.75, z), color),
        VertexFormat(glm::vec3( 0.35,  0.35, z), color),
        VertexFormat(glm::vec3( 0.55,  0.35, z), color),
        VertexFormat(glm::vec3( 0.10,  0.05, z), color),
        
        VertexFormat(glm::vec3( 0.75,  0.65, z), color),        // 27-33: wing 2 right
        VertexFormat(glm::vec3( 0.80,  0.45, z), color),
        VertexFormat(glm::vec3( 0.65,  0.40, z), color),
        VertexFormat(glm::vec3( 0.80,  0.20, z), color),
        VertexFormat(glm::vec3( 0.45,  0.15, z), color),
        VertexFormat(glm::vec3( 0.60,  0.05, z), color),
        VertexFormat(glm::vec3( 0.20,  0.00, z), color),

        VertexFormat(glm::vec3( 0.90,  0.30, z), color),        // 34-41: wing 3 right
        VertexFormat(glm::vec3( 0.95,  0.10, z), color),
        VertexFormat(glm::vec3( 0.80,  0.10, z), color),
        VertexFormat(glm::vec3( 0.90, -0.10, z), color),
        VertexFormat(glm::vec3( 0.65,  0.00, z), color),
        VertexFormat(glm::vec3( 0.70, -0.25, z), color),
        VertexFormat(glm::vec3( 0.50, -0.25, z), color),
        VertexFormat(glm::vec3( 0.25, -0.10, z), color),

        VertexFormat(glm::vec3( 0.20, -0.05, z), color),        // 42-48: base
        VertexFormat(glm::vec3(-0.20, -0.05, z), color),
        VertexFormat(glm::vec3( 0.00, -0.45, z), color),
        VertexFormat(glm::vec3( 0.30, -0.50, z), color),
        VertexFormat(glm::vec3(-0.30, -0.50, z), color),
        VertexFormat(glm::vec3( 0.00, -0.55, z), color),
        VertexFormat(glm::vec3( 0.00, -0.90, z), color),
    };

    std::vector<unsigned int> indices = {
         0,  1,  2,     // wing 1 left
         1,  3,  2,
         1,  4,  3,
         4,  5,  3,
         6,  7,  8,     // wing 2 left
         7,  9,  8,
         9, 10,  8,
         9, 11, 10,
        11, 12, 10,
        13, 14, 15,     // wing 3 left
        14, 16, 15,
        16, 17, 15,
        16, 18, 17,
        18, 19, 17,
        19, 20, 17,
        21, 22, 23,     // wing 1 right
        22, 24, 23,
        22, 25, 24,
        25, 26, 24,
        27, 28, 29,     // wing 2 right
        28, 30, 29,
        30, 31, 29,
        30, 32, 31,
        32, 33, 31,
        34, 35, 36,     // wing 3 right
        35, 37, 36,
        37, 38, 36,
        37, 39, 38,
        39, 40, 38,
        40, 41, 38,
        42, 43, 44,     // base
        45, 47, 48,
        47, 46, 48,
    };
    
    anemo->InitFromData(vertices, indices);
    return anemo;
}

Mesh* mesh::CreateGeo(float z) {
    Mesh* geo = new Mesh("geo");
    glm::vec3 color = glm::vec3(0xf1/255.0, 0xd9/255.0, 0x62/255.0);

    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3( 1.00,  0.00, z), color),        // 0-3: big point
        VertexFormat(glm::vec3( 0.00,  1.00, z), color),
        VertexFormat(glm::vec3(-1.00,  0.00, z), color),
        VertexFormat(glm::vec3( 0.00, -1.00, z), color),

        VertexFormat(glm::vec3( 0.75, -0.25, z), color),        // 4, 5: big triangle corner
        VertexFormat(glm::vec3(-0.75,  0.25, z), color),

        VertexFormat(glm::vec3( 0.70, -0.30, z), color),        // 6-9:`small triangle corner
        VertexFormat(glm::vec3( 0.60, -0.15, z), color),
        VertexFormat(glm::vec3(-0.70,  0.30, z), color),
        VertexFormat(glm::vec3(-0.60,  0.15, z), color),

        VertexFormat(glm::vec3( 0.50,  0.00, z), color),        // 10-13: small point
        VertexFormat(glm::vec3( 0.00,  0.60, z), color),
        VertexFormat(glm::vec3(-0.50,  0.00, z), color),
        VertexFormat(glm::vec3( 0.00, -0.60, z), color),

        VertexFormat(glm::vec3( 0.10, -0.10, z), color),        // 14-17: centre triangles
        VertexFormat(glm::vec3( 0.40,  0.10, z), color),
        VertexFormat(glm::vec3(-0.10,  0.10, z), color),
        VertexFormat(glm::vec3(-0.40, -0.10, z), color),
    };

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
    Mesh* electro = new Mesh("electro");
    glm::vec3 color = glm::vec3(0xde/255.0, 0xba/255.0, 0xff/255.0);    // debaff ICANT

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    
    for (int i = 0; i < 3; i++) {
        glm::mat3 r = transform::Rotate(Theta(3,i));

        vertices.push_back(VertexFormat(r * glm::vec3(0.65,  0.70, z), color));     // 9i+0,1,2: outer
        vertices.push_back(VertexFormat(r * glm::vec3(0.00,  0.95, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3(0.90,  0.20, z), color));

        vertices.push_back(VertexFormat(r * glm::vec3(0.70,  0.10, z), color));     // 9i+3,4,5: inner
        vertices.push_back(VertexFormat(r * glm::vec3(0.45,  0.50, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3(0.40, -0.25, z), color));

        vertices.push_back(VertexFormat(r * glm::vec3(0.40, -0.05, z), color));     // 9i+6,7,8: bridge
        vertices.push_back(VertexFormat(r * glm::vec3(0.45,  0.20, z), color));

        vertices.push_back(VertexFormat(r * glm::vec3(0.20,  0.00, z), color));     // 9i+8:     centre

        for (int j = 0; j < 9; j++) indices.push_back(9 * i + j);
    }

    indices.push_back( 8);
    indices.push_back(17);
    indices.push_back(26);

    electro->InitFromData(vertices, indices);
    return electro;
}

Mesh* mesh::CreateDendro(float z) {
    Mesh* dendro = new Mesh("dendro");
    glm::vec3 color = glm::vec3(0xb2/255.0, 0xec/255.0, 0x2b/255.0);

    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3( 0.00,  0.90, z), color),        // 0-3: leaf top
        VertexFormat(glm::vec3(-0.15,  0.60, z), color),
        VertexFormat(glm::vec3( 0.15,  0.60, z), color),
        VertexFormat(glm::vec3( 0.00,  0.40, z), color),

        VertexFormat(glm::vec3(-0.70,  0.50, z), color),        // 4-7: leaf mid left
        VertexFormat(glm::vec3(-0.90,  0.55, z), color),
        VertexFormat(glm::vec3(-0.85,  0.35, z), color),
        VertexFormat(glm::vec3(-0.65,  0.30, z), color),

        VertexFormat(glm::vec3( 0.70,  0.50, z), color),        // 8-11: leaf mid right
        VertexFormat(glm::vec3( 0.90,  0.55, z), color),
        VertexFormat(glm::vec3( 0.85,  0.35, z), color),
        VertexFormat(glm::vec3( 0.65,  0.30, z), color),

        VertexFormat(glm::vec3(-0.90, -0.10, z), color),        // 12-15: leaf bottom left
        VertexFormat(glm::vec3(-1.00, -0.15, z), color),
        VertexFormat(glm::vec3(-0.90, -0.20, z), color),
        VertexFormat(glm::vec3(-0.80, -0.15, z), color),

        VertexFormat(glm::vec3( 0.90, -0.10, z), color),        // 16-19: leaf bottom right
        VertexFormat(glm::vec3( 1.00, -0.15, z), color),
        VertexFormat(glm::vec3( 0.90, -0.20, z), color),
        VertexFormat(glm::vec3( 0.80, -0.15, z), color),

        VertexFormat(glm::vec3(-0.05,  0.25, z), color),        // 20-38: shell left
        VertexFormat(glm::vec3(-0.05,  0.35, z), color),
        VertexFormat(glm::vec3(-0.20,  0.45, z), color),
        VertexFormat(glm::vec3(-0.30,  0.40, z), color),
        VertexFormat(glm::vec3(-0.50,  0.45, z), color),
        VertexFormat(glm::vec3(-0.40,  0.40, z), color),
        VertexFormat(glm::vec3(-0.60,  0.25, z), color),
        VertexFormat(glm::vec3(-0.75,  0.20, z), color),
        VertexFormat(glm::vec3(-0.65,  0.10, z), color),
        VertexFormat(glm::vec3(-0.80,  0.00, z), color),
        VertexFormat(glm::vec3(-0.65, -0.15, z), color),
        VertexFormat(glm::vec3(-0.55, -0.30, z), color),
        VertexFormat(glm::vec3(-0.70, -0.35, z), color),
        VertexFormat(glm::vec3(-0.35, -0.45, z), color),
        VertexFormat(glm::vec3(-0.50, -0.55, z), color),
        VertexFormat(glm::vec3(-0.10, -0.55, z), color),
        VertexFormat(glm::vec3(-0.10, -0.75, z), color),
        VertexFormat(glm::vec3( 0.00, -0.70, z), color),
        VertexFormat(glm::vec3( 0.00, -1.00, z), color),

        VertexFormat(glm::vec3( 0.05,  0.25, z), color),        // 39-56: shell right
        VertexFormat(glm::vec3( 0.05,  0.35, z), color),
        VertexFormat(glm::vec3( 0.20,  0.45, z), color),
        VertexFormat(glm::vec3( 0.30,  0.40, z), color),
        VertexFormat(glm::vec3( 0.50,  0.45, z), color),
        VertexFormat(glm::vec3( 0.40,  0.40, z), color),
        VertexFormat(glm::vec3( 0.60,  0.25, z), color),
        VertexFormat(glm::vec3( 0.75,  0.20, z), color),
        VertexFormat(glm::vec3( 0.65,  0.10, z), color),
        VertexFormat(glm::vec3( 0.80,  0.00, z), color),
        VertexFormat(glm::vec3( 0.65, -0.15, z), color),
        VertexFormat(glm::vec3( 0.55, -0.30, z), color),
        VertexFormat(glm::vec3( 0.70, -0.35, z), color),
        VertexFormat(glm::vec3( 0.35, -0.45, z), color),
        VertexFormat(glm::vec3( 0.50, -0.55, z), color),
        VertexFormat(glm::vec3( 0.10, -0.55, z), color),
        VertexFormat(glm::vec3( 0.10, -0.75, z), color),
        VertexFormat(glm::vec3( 0.00, -0.70, z), color),

        VertexFormat(glm::vec3(-0.15,  0.15, z), color),        // 57-63: core left
        VertexFormat(glm::vec3(-0.30,  0.25, z), color),
        VertexFormat(glm::vec3(-0.50,  0.15, z), color),
        VertexFormat(glm::vec3(-0.25,  0.15, z), color),
        VertexFormat(glm::vec3(-0.50, -0.10, z), color),  
        VertexFormat(glm::vec3(-0.35,  0.05, z), color),
        VertexFormat(glm::vec3(-0.20, -0.30, z), color),

        VertexFormat(glm::vec3( 0.15,  0.15, z), color),        // 54-70: core right
        VertexFormat(glm::vec3( 0.30,  0.25, z), color),
        VertexFormat(glm::vec3( 0.50,  0.15, z), color),
        VertexFormat(glm::vec3( 0.25,  0.15, z), color),
        VertexFormat(glm::vec3( 0.50, -0.10, z), color),  
        VertexFormat(glm::vec3( 0.35,  0.05, z), color),
        VertexFormat(glm::vec3( 0.20, -0.30, z), color),
    };

    std::vector<unsigned int> indices= {
         0,  1,  2,     // leaf top
         2,  1,  3,
         4,  5,  6,     // leaf mid left
         4,  6,  7,
         8, 10,  9,     // leaf mid right
         8, 11, 10,
        12, 13, 14,     // leaf bottom left
        12, 14, 15,
        16, 18, 17,     // leaf bottom right
        16, 19, 18,
        20, 21, 22,     // shell left
        20, 22, 23,
        22, 24, 23,
        23, 24, 25,
        25, 24,  7,
        25,  7, 26,
        26,  7, 27,
        26, 27, 28,
        28, 27, 29,
        28, 29, 30,
        30, 29, 15,
        30, 15, 31,
        31, 15, 32,
        31, 32, 33,
        33, 32, 34,
        33, 34, 35,
        35, 34, 36,
        35, 36, 37,
        37, 36, 38,
        39, 41, 40,     // shell right
        39, 42, 41,
        41, 42, 43,
        42, 44, 43,
        43, 44, 11,
        44, 45, 11,
        45, 46, 11,
        45, 47, 46,
        46, 47, 48,
        47, 49, 48,
        48, 49, 19,
        49, 50, 19,
        50, 51, 19,
        50, 52, 51,
        51, 52, 53,
        52, 54, 53,
        53, 54, 55,
        54, 56, 55,
        55, 56, 38,
        57, 58, 59,     // core left
        60, 59, 61,
        62, 61, 63,
        64, 66, 65,     // core right
        67, 68, 66,
        68, 69, 70,
    };

    dendro->InitFromData(vertices, indices);
    return dendro;
}

Mesh* mesh::CreateHydro(float z) {
    Mesh* hydro = new Mesh("hydro");
    glm::vec3 color = glm::vec3(0x05/255.0, 0xe4/255.0, 0xfd/255.0);

    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3(-0.70,  0.05, z), color),        // 0-7: big circle
        VertexFormat(glm::vec3(-0.75,  0.10, z), color),
        VertexFormat(glm::vec3(-0.90,  0.10, z), color),
        VertexFormat(glm::vec3(-0.95,  0.05, z), color),
        VertexFormat(glm::vec3(-0.95, -0.10, z), color),
        VertexFormat(glm::vec3(-0.90, -0.15, z), color),
        VertexFormat(glm::vec3(-0.75, -0.15, z), color),
        VertexFormat(glm::vec3(-0.70, -0.10, z), color),

        VertexFormat(glm::vec3(-0.55, -0.40, z), color),        // 8-15: small circle
        VertexFormat(glm::vec3(-0.60, -0.35, z), color),
        VertexFormat(glm::vec3(-0.70, -0.35, z), color),
        VertexFormat(glm::vec3(-0.75, -0.40, z), color),
        VertexFormat(glm::vec3(-0.75, -0.50, z), color),
        VertexFormat(glm::vec3(-0.70, -0.55, z), color),
        VertexFormat(glm::vec3(-0.60, -0.55, z), color),
        VertexFormat(glm::vec3(-0.55, -0.50, z), color),

        VertexFormat(glm::vec3( 0.10, -0.55, z), color),        // 16-31: small swirl
        VertexFormat(glm::vec3( 0.30, -0.55, z), color),
        VertexFormat(glm::vec3( 0.30, -0.30, z), color),
        VertexFormat(glm::vec3( 0.10, -0.10, z), color),
        VertexFormat(glm::vec3( 0.10, -0.40, z), color),
        VertexFormat(glm::vec3(-0.20, -0.10, z), color),
        VertexFormat(glm::vec3( 0.00, -0.20, z), color),
        VertexFormat(glm::vec3(-0.40, -0.20, z), color),
        VertexFormat(glm::vec3(-0.10, -0.20, z), color),
        VertexFormat(glm::vec3(-0.40, -0.60, z), color),
        VertexFormat(glm::vec3(-0.20, -0.30, z), color),
        VertexFormat(glm::vec3(-0.20, -0.80, z), color),
        VertexFormat(glm::vec3(-0.20, -0.60, z), color),
        VertexFormat(glm::vec3(-0.10, -0.70, z), color),
        VertexFormat(glm::vec3( 0.15, -0.80, z), color),
        VertexFormat(glm::vec3( 0.25, -0.70, z), color),

        VertexFormat(glm::vec3(-0.50, -0.70, z), color),        // 32-49: big swirl outer
        VertexFormat(glm::vec3(-0.50, -0.80, z), color),
        VertexFormat(glm::vec3(-0.30, -0.90, z), color),
        VertexFormat(glm::vec3(-0.30, -1.00, z), color),
        VertexFormat(glm::vec3( 0.20, -0.90, z), color),
        VertexFormat(glm::vec3( 0.40, -1.00, z), color),
        VertexFormat(glm::vec3( 0.75, -0.35, z), color),
        VertexFormat(glm::vec3( 1.00, -0.40, z), color),
        VertexFormat(glm::vec3( 1.00,  0.30, z), color),
        VertexFormat(glm::vec3( 0.75,  0.20, z), color),
        VertexFormat(glm::vec3( 0.35,  0.95, z), color),
        VertexFormat(glm::vec3( 0.35,  0.60, z), color),
        VertexFormat(glm::vec3(-0.35,  0.95, z), color),
        VertexFormat(glm::vec3(-0.35,  0.60, z), color),
        VertexFormat(glm::vec3(-0.95,  0.45, z), color),
        VertexFormat(glm::vec3(-0.70,  0.25, z), color),
        VertexFormat(glm::vec3(-0.90,  0.30, z), color),
        VertexFormat(glm::vec3(-0.85,  0.25, z), color),

        VertexFormat(glm::vec3( 0.45, -0.65, z), color),        // 50-59: big swirl inner
        VertexFormat(glm::vec3( 0.65, -0.45, z), color),
        VertexFormat(glm::vec3( 0.65,  0.00, z), color),
        VertexFormat(glm::vec3( 0.45, -0.10, z), color),
        VertexFormat(glm::vec3( 0.30,  0.10, z), color),
        VertexFormat(glm::vec3( 0.25,  0.40, z), color),
        VertexFormat(glm::vec3(-0.25,  0.40, z), color),
        VertexFormat(glm::vec3(-0.25,  0.10, z), color),
        VertexFormat(glm::vec3(-0.35,  0.30, z), color),
        VertexFormat(glm::vec3(-0.35,  0.20, z), color),
    };

    std::vector<unsigned int> indices = {
         0,  1,  4,     // big circle
         1,  2,  4,
         2,  3,  4,
         4,  5,  0,
         5,  6,  0,
         6,  7,  0,
         8,  9, 12,     // small circle
         9, 10, 12,
        10, 11, 12,
        12, 13,  8,
        13, 14,  8,
        14, 15,  8,
        16, 17, 18,     // small swirl
        16, 18, 19,
        20, 19, 21,
        22, 21, 23,
        24, 23, 25,
        26, 25, 27,
        28, 27, 29,
        29, 27, 30,
        29, 30, 31,
        32, 33, 34,     // big swirl outer
        35, 34, 33,
        34, 35, 36,
        37, 36, 35,
        37, 38, 36,
        37, 39, 38,
        39, 40, 41,
        38, 39, 41,
        40, 42, 41,
        42, 43, 41,
        42, 44, 43,
        44, 45, 43,
        44, 46, 45,
        46, 47, 45,
        47, 46, 48,
        47, 48, 49,
        50, 51, 52,     // big swirl inner
        50, 52, 53,
        52, 54, 53,
        52, 55, 54,
        55, 56, 54,
        56, 57, 54,
        57, 56, 58,
        57, 58, 59,
    };

    hydro->InitFromData(vertices, indices);
    return hydro;
}

Mesh* mesh::CreatePyro(float z) {
    Mesh* pyro = new Mesh("pyro");
    glm::vec3 color = glm::vec3(0xff/255.0, 0xa9/255.0, 0x70/255.0);
    
    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3( 0.00,  1.00, z), color),        // 0-2: top middle
        VertexFormat(glm::vec3(-0.30,  0.50, z), color),
        VertexFormat(glm::vec3( 0.40,  0.10, z), color),
        
        VertexFormat(glm::vec3(-0.50,  0.50, z), color),        // 3-5: top left
        VertexFormat(glm::vec3(-0.80, -0.10, z), color),
        VertexFormat(glm::vec3(-0.05,  0.25, z), color),

        VertexFormat(glm::vec3( 0.80,  0.30, z), color),        // 6-8: top right
        VertexFormat(glm::vec3( 0.25,  0.65, z), color),
        VertexFormat(glm::vec3( 0.65, -0.05, z), color),

        VertexFormat(glm::vec3( 0.20,  0.00, z), color),        // 9-12: centre upper
        VertexFormat(glm::vec3(-0.30, -0.05, z), color),
        VertexFormat(glm::vec3( 0.05, -0.15, z), color),
        VertexFormat(glm::vec3( 0.25, -0.40, z), color),

        VertexFormat(glm::vec3(-0.05, -0.45, z), color),        // 13-16: centre lower
        VertexFormat(glm::vec3(-0.25, -0.20, z), color),
        VertexFormat(glm::vec3(-0.20, -0.60, z), color),
        VertexFormat(glm::vec3( 0.25, -0.55, z), color),

        VertexFormat(glm::vec3( 0.00, -1.00, z), color),        // 17: bottom point

        VertexFormat(glm::vec3(-0.40, -0.05, z), color),        // 18-20 + 17: bottom left
        VertexFormat(glm::vec3(-0.85, -0.40, z), color),
        VertexFormat(glm::vec3(-0.50, -0.45, z), color),

        VertexFormat(glm::vec3( 0.40, -0.05, z), color),      // 21-23 + 17: bottom right
        VertexFormat(glm::vec3( 0.50, -0.45, z), color),
        VertexFormat(glm::vec3( 0.85, -0.40, z), color),
    };

    std::vector<unsigned int> indices = {
         0,  1,  2,
         3,  4,  5,
         6,  7,  8,
         9, 10, 11,
         9, 11, 12,
        13, 14, 15,
        13, 15, 16,
        18, 19, 20,
        20, 19, 17,
        21, 22, 23,
        23, 22, 17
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

        vertices.push_back(VertexFormat(glm::vec3(0.55*cos(t3), 0.55*sin(t3), z), color));
        vertices.push_back(VertexFormat(glm::vec3(0.35*cos(t4), 0.35*sin(t4), z), color));
        vertices.push_back(VertexFormat(glm::vec3(0.30*cos(t5), 0.30*sin(t5), z), color));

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

Mesh* mesh::CreateOmni(float z) {
    Mesh* omni = new Mesh("omni");
    glm::vec3 color = glm::vec3(1);

    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3( 0.00,  1.00, z), color),        // upper
        VertexFormat(glm::vec3(-0.30,  0.25, z), color),
        VertexFormat(glm::vec3( 0.30,  0.25, z), color),

        VertexFormat(glm::vec3(-0.85, -0.50, z), color),        // left
        VertexFormat(glm::vec3(-0.05, -0.35, z), color),
        VertexFormat(glm::vec3(-0.32,  0.15, z), color),

        VertexFormat(glm::vec3( 0.85, -0.50, z), color),       // right
        VertexFormat(glm::vec3( 0.32,  0.15, z), color),
        VertexFormat(glm::vec3( 0.05, -0.35, z), color),

        VertexFormat(glm::vec3( 0.00, -0.35, z), color),       // centre
        VertexFormat(glm::vec3( 0.30,  0.20, z), color),
        VertexFormat(glm::vec3(-0.30,  0.20, z), color),
    };

    std::vector<unsigned int> indices = {
         0,  1,  2,
         3,  4,  5,
         6,  7,  8,
         9, 10, 11
    };

    omni->InitFromData(vertices, indices);
    return omni;
}

Mesh* mesh::CreateNone(float z) {
    Mesh* none = new Mesh("none");
    glm::vec3 color = glm::vec3(0x26/255.0, 0x26/255.0, 0x96/255.0);

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    for (int k = 0; k < 3; k++) {
        glm::mat3 r = transform::Rotate(Theta(3,k));

        vertices.push_back(VertexFormat(r * glm::vec3( 0.00, -1.00, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3( 0.00, -0.75, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3(-0.10, -0.60, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3(-0.30, -0.55, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3(-0.15, -0.25, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3(-0.30, -0.20, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3( 0.00,  0.05, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3(-0.15,  0.15, z), color));

        vertices.push_back(VertexFormat(r * glm::vec3( 0.20, -0.60, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3( 0.30, -0.30, z), color));
        vertices.push_back(VertexFormat(r * glm::vec3( 0.00, -0.40, z), color));

        indices.push_back(11 * k + 0);
        indices.push_back(11 * k + 1);
        indices.push_back(11 * k + 2);
        indices.push_back(11 * k + 0);
        indices.push_back(11 * k + 2);
        indices.push_back(11 * k + 3);
        indices.push_back(11 * k + 2);
        indices.push_back(11 * k + 4);
        indices.push_back(11 * k + 3);
        indices.push_back(11 * k + 4);
        indices.push_back(11 * k + 5);
        indices.push_back(11 * k + 3);
        indices.push_back(11 * k + 4);
        indices.push_back(11 * k + 6);
        indices.push_back(11 * k + 5);
        indices.push_back(11 * k + 6);
        indices.push_back(11 * k + 7);
        indices.push_back(11 * k + 5);
        indices.push_back(11 * k + 8);
        indices.push_back(11 * k + 9);
        indices.push_back(11 * k + 10);
    }

    none->InitFromData(vertices, indices);
    return none;
}

Mesh* mesh::CreateEnergy(float z) {
    Mesh* energy = new Mesh("energy");
    glm::vec3 color  = glm::vec3(0xed/255.0, 0xb8/255.0, 0x49/255.0);
    glm::vec3 color2 = glm::vec3(0xe6/255.0, 0x9f/255.0, 0x3a/255.0);

    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3( 0.00,  0.00, z), color ),        // 0: centre

        VertexFormat(glm::vec3( 1.00,  0.00, z), color ),        // 1-4: points
        VertexFormat(glm::vec3( 0.00,  1.00, z), color2),
        VertexFormat(glm::vec3(-1.00,  0.00, z), color ),
        VertexFormat(glm::vec3( 0.00, -1.00, z), color ),
                                                                // 5-8: halfpoints

        VertexFormat(glm::vec3(0.4*cos(RADIANS(  45)), 0.4*sin(RADIANS(  45)), z), color2),
        VertexFormat(glm::vec3(0.4*cos(RADIANS( 135)), 0.4*sin(RADIANS( 135)), z), color ),
        VertexFormat(glm::vec3(0.4*cos(RADIANS(-135)), 0.4*sin(RADIANS(-135)), z), color ),
        VertexFormat(glm::vec3(0.4*cos(RADIANS(- 45)), 0.4*sin(RADIANS(- 45)), z), color ),
    };

    std::vector<unsigned int> indices = {
        1, 5, 0,
        2, 0, 5,
        2, 6, 0,
        3, 0, 6,
        3, 7, 0,
        4, 0, 7,
        4, 8, 0,
        1, 0, 8,
    };

    energy->InitFromData(vertices, indices);
    return energy;
}