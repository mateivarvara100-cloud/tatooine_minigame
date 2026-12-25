#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "lume.h"

class Navigatie {
public:
	void construieste(const Lume& lume, glm::vec2 colt0, glm::vec2 colt1, float raza, float inaltimeMaxima);

	void blocheaza(glm::vec2 colt0, glm::vec2 colt1);

	bool liber(glm::vec2 p) const;
	float sol(glm::vec2 p) const;
	bool linieLibera(glm::vec2 a, glm::vec2 b) const;
	glm::vec2 loculLiber(glm::vec2 p, float departe = 20.0f) const;
	std::vector<glm::vec2> drum(glm::vec2 a, glm::vec2 b) const;

private:
	static constexpr float PAS = 2.0f;

	int celula(glm::vec2 p) const;
	glm::vec2 mijloc(int c) const { return colt_ + (glm::vec2((float)(c % nx_), (float)(c / nx_)) + 0.5f) * PAS; }

	glm::vec2 colt_ = glm::vec2(0.0f);
	int nx_ = 0, nz_ = 0;
	std::vector<float> sol_;
	std::vector<unsigned char> ocupat_;
};
