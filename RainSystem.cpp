#include "RainSystem.h"
#include <glm/gtc/random.hpp>

void RainSystem::init(int count) {
	rainShader = Shader("shaders/Rain.vert", "shaders/Rain.frag");

	drops.resize(count);
	for (auto& d : drops) {
		resetDrop(d);
	}

	glGenVertexArrays(1, &vao);
	glGenBuffers(1, &vbo);

	glBindVertexArray(vao);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, count * 2 * sizeof(glm::vec3), nullptr, GL_DYNAMIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);

	glBindVertexArray(0);
}

void RainSystem::resetDrop(Raindrop& d) {
	float x = glm::linearRand(spawnXMin, spawnXMax);
	float z = glm::linearRand(spawnZMin, spawnZMax);
	float y = glm::linearRand(spawnYMin, spawnYMax);

	d.pos = glm::vec3(x, y, z);
	d.speed = glm::linearRand(3.0f, 7.0f);
}

void RainSystem::update(float dt, bool raining) {
	if (!raining) return;
	for (auto& d : drops) {
		d.pos.y -= d.speed * dt;
		if (d.pos.y < bottomY) {
			resetDrop(d);
		}
	}
}

void RainSystem::draw(const glm::mat4& vp) {
	std::vector<glm::vec3> verts;
	verts.reserve(drops.size() * 2);

	for (auto& d : drops) {
		verts.push_back(d.pos);
		verts.push_back(d.pos + glm::vec3(0.0f, -0.2f, 0.0f));
	}

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferSubData(GL_ARRAY_BUFFER, 0, verts.size() * sizeof(glm::vec3), verts.data());

	rainShader.use();
	rainShader.setMat4("uVP", vp);

	glBindVertexArray(vao);
	glDrawArrays(GL_LINES, 0, (GLsizei)verts.size());
	glBindVertexArray(0);
}
