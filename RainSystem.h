#pragma once

#include <vector>
#include "Shader.h"

struct Raindrop
{
    glm::vec3 pos;
    float speed;
};

class RainSystem
{
public:
    RainSystem() = default;

    void init(int maxDrops);

    void update(float dt, bool raining);

    void draw(const glm::mat4& vp);

private:
    void resetDrop(Raindrop& d);

    std::vector<Raindrop> drops;

    float spawnXMin = -5.0f;
    float spawnXMax = 5.0f;
    float spawnZMin = -5.0f;
    float spawnZMax = 5.0f;
    float spawnYMin = -5.0f;
    float spawnYMax = 5.0f;

    float bottomY = 0.0f;

    GLuint vao = 0;
    GLuint vbo = 0;

    Shader rainShader;
};
