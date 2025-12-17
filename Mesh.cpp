#include "Mesh.h"
#include <glm/gtc/constants.hpp>

Mesh Mesh::makeClothGrid(int nx, int ny, float width, float height) {
    std::vector<Vertex> v;
    std::vector<unsigned> idx;

    float x0 = -width * 0.5f, yTop = 2.0f;
    for (int j = 0; j <= ny; ++j)
        for (int i = 0; i <= nx; ++i) {
            float u = float(i) / nx, vv = float(j) / ny;
            v.push_back({ {x0 + u * width, yTop - vv * height, 0},{0,0,1},{u,vv} });
        }

    auto id = [&](int i, int j) {return j * (nx + 1) + i; };

    for (int j = 0; j < ny; ++j)
        for (int i = 0; i < nx; ++i) {
            unsigned a = id(i, j), b = id(i + 1, j), c = id(i + 1, j + 1), d = id(i, j + 1);
            idx.insert(idx.end(), { a,b,c,a,c,d });
        }

    return upload(v, idx);
}

void Mesh::draw() const {
    glBindVertexArray(vao);
    if (ebo) glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);
    else glDrawArrays(GL_LINES, 0, indexCount);
    glBindVertexArray(0);
}

void Mesh::updatePositionsAndNormals(const std::vector<glm::vec3>& positions,
    const std::vector<glm::vec3>& normals)
{
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    const size_t count = positions.size();

    std::vector<Vertex> tmp(count);

    for (size_t i = 0; i < count; ++i) {
        tmp[i].pos = positions[i];
        tmp[i].nrm = (i < normals.size()) ? normals[i] : glm::vec3(0, 0, 1);
        tmp[i].uv = baseUV[i];
    }
    glBufferSubData(GL_ARRAY_BUFFER, 0, tmp.size() * sizeof(Vertex), tmp.data());
}

Mesh Mesh::makeSkySphere(int segments = 32, int rings = 16, float radius = 50.0f)
{
    std::vector<Vertex> verts;
    std::vector<unsigned> inds;

    for (int y = 0; y <= rings; ++y) {
        for (int x = 0; x <= segments; ++x) {
            float u = (float)x / segments;
            float v = (float)y / rings;
            float theta = u * glm::two_pi<float>();
            float phi = v * glm::pi<float>();

            float sx = radius * sin(phi) * cos(theta);
            float sy = radius * cos(phi);
            float sz = radius * sin(phi) * sin(theta);

            glm::vec3 pos = glm::vec3(sx, sy, sz);
            verts.push_back({ pos, -glm::normalize(pos), glm::vec2(u, v) });
        }
    }

    for (int y = 0; y < rings; ++y)
        for (int x = 0; x < segments; ++x) {
            unsigned int a = y * (segments + 1) + x;
            unsigned int b = a + segments + 1;
            inds.insert(inds.end(), { a, b, a + 1, b, b + 1, a + 1 });
        }

    return upload(verts, inds);
}

Mesh Mesh::upload(std::vector<Vertex> verts, std::vector<unsigned> inds)
{
    Mesh m{};

    glGenVertexArrays(1, &m.vao);
    glGenBuffers(1, &m.vbo);
    glGenBuffers(1, &m.ebo);
    glBindVertexArray(m.vao);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(Vertex), verts.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, inds.size() * sizeof(unsigned), inds.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, nrm));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
    glBindVertexArray(0);
    m.baseUV.reserve(verts.size());
    for (auto& vert : verts) m.baseUV.push_back(vert.uv);
    m.indexCount = (GLsizei)inds.size();
    return m;
}
