#pragma once

#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

class Furtuna {
public:
	static constexpr float SECUNDE_PORNIRE = 14.0f, SECUNDE_OPRIRE = 6.0f;

	void incepe(float tarie = 0.0f) {
		tarie_ = tarie;
		timp_ = 0.0f;
		drum_ = glm::vec3(0.0f);
	}

	void actualizeaza(float dt, bool activa) {
		tarie_ = glm::clamp(tarie_ + (activa ? dt / SECUNDE_PORNIRE : -dt / SECUNDE_OPRIRE), 0.0f, 1.0f);
		if (tarie_ == 0.0f) return;
		timp_ += dt;
		drum_ += viteza() * dt;
	}

	float tarie() const { return glm::smoothstep(0.0f, 1.0f, tarie_); }
	float rafala() const { return glm::smoothstep(0.15f, 0.85f, 0.5f + 0.5f * std::sin(timp_ * 0.75f + 1.6f * std::sin(timp_ * 0.31f))); }
	float suflu() const { return tarie() * (0.55f + 0.45f * rafala()); }

	static glm::vec3 directie() { return glm::vec3(0.8660f, 0.0f, -0.5f); }
	glm::vec3 viteza() const { return directie() * (24.0f + 34.0f * rafala()) * tarie(); }
	glm::vec3 drum() const { return drum_; }

	float densitate() const { return tarie() * (0.0085f + 0.0085f * rafala()); }
	float bataieVedere() const { return densitate() > 0.0001f ? 1.5f / densitate() : 1e9f; }
	float vedereaDroizilor() const { return 1.0f - 0.45f * suflu(); }
	float incetinire(glm::vec3 mers) const { return 1.0f - 0.14f * suflu() * std::max(0.0f, -glm::dot(mers, directie())); }

private:
	float tarie_ = 0.0f, timp_ = 0.0f;
	glm::vec3 drum_ = glm::vec3(0.0f);
};
