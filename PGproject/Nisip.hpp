#pragma once

#include <glm/glm.hpp>
#include "Shader.hpp"

class Nisip {
public:
	bool incarca();
	void deseneaza(const glm::mat4& vedere, const glm::mat4& proiectie, glm::vec3 camera, glm::vec3 drum, glm::vec3 viteza, glm::vec3 culoare, float tarie, float timp);

private:
	static constexpr int FIRE = 7000, NORI = 60;
	gps::Shader shader_;
	GLuint vao_ = 0;
};
