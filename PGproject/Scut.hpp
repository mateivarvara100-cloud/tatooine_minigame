#pragma once

#include <glm/glm.hpp>
#include "Shader.hpp"

class Scut {
public:
	bool incarca();
	void incepe();
	void lovitura(glm::vec3 loc, float tarie);
	void actualizeaza(float dt);
	void deseneaza(const glm::mat4& vedere, const glm::mat4& proiectie, glm::vec3 camera, glm::vec3 colt0, glm::vec3 colt1, float intreg, float cazut, float timp);
	float palpaire() const { return palpaire_; }

private:
	static constexpr int LOVITURI = 12;

	glm::vec4 lovituri_[LOVITURI];
	int urmatoarea_ = 0;
	float palpaire_ = 0.0f;
	gps::Shader shader_;
	GLuint vao_ = 0;
};
