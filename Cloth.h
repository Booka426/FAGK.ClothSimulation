#pragma once

#include"ClothPhysics.h"
#include"Mesh.h"
#include "Shader.h"
#include <iostream>

class Cloth
{
public:
	ClothPhysics clothPhysics;
	Mesh clothMesh;
	Shader clothShader;
	unsigned int texCloth;
	void createCloth(	int nx = 30, int ny = 20,
						float width = 1.2f, float height = 0.9f,
						float mass = 0.08f,
						float globalDrag = 0.01f,
						float stiffness = 0.9f,
						int iterations = 5
	);
	void translateCloth(const glm::vec3& offset);
	void simulate(float dt, const glm::vec3& windDir, float windSpeed);
	void shader(glm::mat4 mvp, glm::mat4 model, glm::vec3 camPos, glm::vec3 lightPos) const;
	void draw();
};

