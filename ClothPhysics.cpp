#include "ClothPhysics.h"
#include <algorithm>
#include <cmath>
#include <iostream>
using glm::vec3;


void ClothPhysics::buildGrid() {
	nodes.clear(); edges.clear(); normals.clear();
	nodes.resize((nx + 1) * (ny + 1));

	const float x0 = -width * 0.5f;
	const float yTop = 1.0f;


	for (int j = 0; j <= ny; ++j) {
		for (int i = 0; i <= nx; ++i) {
			float u = float(i) / nx; 
			float v = float(j) / ny;
			vec3 p{ x0 + u * width, yTop - v * height, 0.0f };
			auto& n = nodes[id(i, j)];
			n.pos = n.prev = p; n.acc = vec3(0); n.pinned = false;
		}
	}
	auto addEdge = [&](int a, int b) {
		vec3 d = nodes[a].pos - nodes[b].pos;
		edges.push_back({ a,b, glm::length(d) });
		};
	for (int j = 0; j <= ny; ++j) {
		for (int i = 0; i <= nx; ++i) {
			if (i < nx) addEdge(id(i, j), id(i + 1, j));
			if (j < ny) addEdge(id(i, j), id(i, j + 1));
			
			 if(i<nx && j<ny){ 
				 addEdge(id(i,j), id(i+1,j+1)); addEdge(id(i+1,j), id(i,j+1)); 
			 }
		}
	}
	normals.resize(nodes.size(), vec3(0));
}


void ClothPhysics::setPinnedTopOnBar(float y, float xLeft, float xRight) {
	for (int i = 0; i <= nx; ++i) {
		float u = float(i) / nx;
		float x = xLeft + u * (xRight - xLeft);
		int k = id(i, 0);
		nodes[k].pinned = true;
		nodes[k].pos = nodes[k].prev = { x, y, 0.0f };
	}
}

void ClothPhysics::pinNode(int i, int j) {
	int idx = j * (nx + 1) + i;
	if (idx >= 0 && idx < nodes.size())
		nodes[idx].pinned = true;
		nodes[idx].prev = nodes[idx].pos;
		nodes[idx].acc = glm::vec3(0.0f);
}

void ClothPhysics::pinNodes(std::vector<glm::vec2> nodes)
{
	for(glm::vec2 node : nodes)
	{
		pinNode(node.x, node.y);
	}
}


void ClothPhysics::recomputeNormals() {
	std::fill(normals.begin(), normals.end(), vec3(0));

	auto addTri = [&](int a, int b, int c) {
		vec3 n = glm::normalize(glm::cross(
			nodes[b].pos - nodes[a].pos,
			nodes[c].pos - nodes[a].pos));
		normals[a] += n; normals[b] += n; normals[c] += n;
	};

	for (int j = 0; j < ny; ++j) {
		for (int i = 0; i < nx; ++i) {
			int a = id(i, j), b = id(i + 1, j), c = id(i + 1, j + 1), d = id(i, j + 1);
			addTri(a, b, c); addTri(a, c, d);
		}
	}
	for (auto& n : normals) { float L = glm::length(n); if (L > 0) n /= L; }
}


void ClothPhysics::applyForces(const vec3& windDir, float windSpeed) {
	const vec3 v_air = glm::length(windDir) > 0 ? glm::normalize(windDir) * windSpeed : vec3(0);

	for (size_t k = 0; k < nodes.size(); ++k) {
		auto& n = nodes[k];
		n.acc = gravity;

		if (!n.pinned && humidity > 0.0f) {
			n.acc += vec3(0.0f, -extraWeight * humidity, 0.0f);
		}

		float facing = glm::max(0.0f, glm::dot(normals[k], glm::normalize(v_air + vec3(1e-6f))));
	
		vec3 Fwind = (0.8f * facing) * v_air;
		float effMass = mass * (1.0f + humidity * wetMassFactor);
		n.acc += Fwind / effMass;
	}
}


void ClothPhysics::verlet(float dt) {

	float effDrag = glm::mix(dryDrag, wetDrag, humidity);

	for (auto& n : nodes) {
		if (n.pinned) { n.acc = vec3(0); continue; }
		vec3 curr = n.pos;
		vec3 vel = (n.pos - n.prev) * (1.0f - effDrag);
		n.pos = n.pos + vel + n.acc * (dt * dt);
		n.prev = curr;
		n.acc = vec3(0);
	}
}


void ClothPhysics::satisfyConstraints() {
	for (int it = 0; it < iterations; ++it) {
		for (const auto& e : edges) {
			auto& A = nodes[e.i];
			auto& B = nodes[e.j];
			vec3 delta = B.pos - A.pos;
			float dist = glm::length(delta);
			if (dist < 1e-6f) continue;
			float diff = (dist - e.rest) / dist;
			vec3 corr = stiffness * 0.5f * diff * delta;
			if (!A.pinned) A.pos += corr;
			if (!B.pinned) B.pos -= corr;
		}
	}
}


void ClothPhysics::simulate(float dt, const vec3& windDir, float windSpeed) {
	updateMoisture(dt);
	applyForces(windDir, windSpeed);
	verlet(dt);
	satisfyConstraints();
	recomputeNormals();
}

void ClothPhysics::translate(const glm::vec3& offset)
{
	for (auto& n : nodes)
	{
		n.pos += offset;
		n.prev += offset;
	}
}

std::vector<glm::vec3> ClothPhysics::getPositions()
{
	std::vector<glm::vec3> pos;
	pos.reserve(nodes.size());

	for (const auto& n : nodes)
		pos.push_back(n.pos);
	
	return pos;
}

void ClothPhysics::updateMoisture(float dt)
{
	float delta = raining ? (rainRate * dt) : (-dryRate * dt);
	humidity += delta;
	if (humidity < 0.0f) humidity = 0.0f;
	if (humidity > 1.0f) humidity = 1.0f;
}
