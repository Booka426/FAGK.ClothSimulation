#pragma once
#include <glm/glm.hpp>
#include <vector>


struct ClothNode {
	glm::vec3 pos{};
	glm::vec3 prev{};
	glm::vec3 acc{};
	bool pinned = false;
};


struct ClothEdge { int i = 0, j = 0; float rest = 0.f; };


class ClothPhysics {
public:
	// Global parameters
	int nx = 30, ny = 20;
	float width = 1.2f, height = 0.9f;
	float mass = 0.2f; // kg
	float globalDrag = 0.01f; // 0..1
	glm::vec3 gravity = { 0.f, -9.81f, 0.f };
	float stiffness = 0.9f; // 0..1
	int iterations = 5; // solver interations

	//humidity

	float humidity = 0.0f;    // 0..1
	bool  raining = false;

	float rainRate = 0.3f; // sec
	float dryRate = 0.1f;  // sec

	float wetMassFactor = 3.0f;
	float dryDrag = 0.01f;
	float wetDrag = 0.04f;
	float extraWeight = 25.0f;

	void updateMoisture(float dt);

	std::vector<ClothNode> nodes; // (nx+1)*(ny+1)
	std::vector<ClothEdge> edges;
	std::vector<glm::vec3> normals;

	void setRaining(bool on) { raining = on; }

	void buildGrid();

	void setPinnedTopOnBar(float y, float xLeft, float xRight);
	void pinNode(int i, int j);
	void pinNodes(std::vector<glm::vec2> nodes);

	void simulate(float dt, const glm::vec3& windDir, float windSpeed);

	inline int id(int i, int j) const { return j * (nx + 1) + i; }
	void translate(const glm::vec3& offset);
	std::vector<glm::vec3> getPositions();
	

private:
	void recomputeNormals();
	void applyForces(const glm::vec3& windDir, float windSpeed);
	void verlet(float dt);
	void satisfyConstraints();
};