#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

struct Vertex {
    glm::vec3 pos;
    glm::vec3 nrm;
    glm::vec2 uv;
};

class Mesh {
public:
    GLuint vao = 0, vbo = 0, ebo = 0;
    GLsizei indexCount = 0;
    std::vector<glm::vec2> baseUV;

    static Mesh makeClothGrid(int nx, int ny, float w, float h);
    static Mesh makeSkySphere(int segments, int rings, float radius);
    static Mesh upload(std::vector<Vertex> verts, std::vector<unsigned> inds);
    void draw() const;

    void updatePositionsAndNormals(const std::vector<glm::vec3>& positions,
        const std::vector<glm::vec3>& normals);
};
