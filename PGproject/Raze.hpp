#pragma once

#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

inline float razaCutie(glm::vec3 o, glm::vec3 d, const glm::mat4& m, glm::vec3 mic, glm::vec3 mare, glm::vec3& normala) {
	const glm::mat4 inversa = glm::inverse(m);
	const glm::vec3 oi(inversa * glm::vec4(o, 1.0f)), di(inversa * glm::vec4(d, 0.0f));
	float intra = 0.0f, iese = 1e9f;
	int axa = -1;
	for (int k = 0; k < 3; k++) {
		if (std::fabs(di[k]) < 1e-9f) {
			if (oi[k] < mic[k] || oi[k] > mare[k]) return -1.0f;
			continue;
		}
		float a = (mic[k] - oi[k]) / di[k], b = (mare[k] - oi[k]) / di[k];
		if (a > b) std::swap(a, b);
		if (a > intra) { intra = a; axa = k; }
		iese = std::min(iese, b);
		if (intra > iese) return -1.0f;
	}
	if (axa < 0) { normala = -d; return 0.0f; }
	glm::vec4 n(0.0f);
	n[axa] = di[axa] > 0.0f ? -1.0f : 1.0f;
	normala = glm::normalize(glm::vec3(glm::transpose(inversa) * n));
	return intra;
}

inline float razaUsaGlisanta(glm::vec3 o, glm::vec3 d, const glm::mat4& m, float deschidere, glm::vec3& normala) {
	const float gol = 0.5f * deschidere;
	if (gol >= 0.499f) return -1.0f;
	glm::vec3 n;
	const float stanga = razaCutie(o, d, m, glm::vec3(-0.5f, 0.0f, -0.5f), glm::vec3(-gol, 1.0f, 0.5f), normala);
	const float dreapta = razaCutie(o, d, m, glm::vec3(gol, 0.0f, -0.5f), glm::vec3(0.5f, 1.0f, 0.5f), n);
	if (dreapta >= 0.0f && (stanga < 0.0f || dreapta < stanga)) { normala = n; return dreapta; }
	return stanga;
}

inline float razaCilindru(glm::vec3 o, glm::vec3 d, float x, float z, float raza, float y0, float y1, glm::vec3& normala) {
	const glm::vec2 oc(o.x - x, o.z - z), dc(d.x, d.z);
	const float a = std::max(glm::dot(dc, dc), 1e-9f), b = glm::dot(oc, dc), c = glm::dot(oc, oc) - raza * raza;
	float intra = 0.0f, iese = 1e9f;
	normala = -d;
	if (a > 1e-9f) {
		const float delta = b * b - a * c;
		if (delta < 0.0f) return -1.0f;
		const float r = std::sqrt(delta);
		iese = (-b + r) / a;
		if (iese < 0.0f) return -1.0f;
		intra = std::max(0.0f, (-b - r) / a);
		if (intra > 0.0f) {
			const glm::vec2 n = (oc + dc * intra) / raza;
			normala = glm::vec3(n.x, 0.0f, n.y);
		}
	}
	else if (c > 0.0f) return -1.0f;
	if (std::fabs(d.y) > 1e-9f) {
		const float pasY = std::fabs(d.y) > 1e-9f ? d.y : 1e-9f;
		float jos = (y0 - o.y) / pasY, sus = (y1 - o.y) / pasY;
		if (jos > sus) std::swap(jos, sus);
		if (jos > intra) { intra = jos; normala = glm::vec3(0.0f, d.y > 0.0f ? -1.0f : 1.0f, 0.0f); }
		iese = std::min(iese, sus);
	}
	else if (o.y < y0 || o.y > y1) return -1.0f;
	return intra <= iese ? intra : -1.0f;
}

inline float razaSfera(glm::vec3 o, glm::vec3 d, glm::vec3 centru, float raza, glm::vec3& normala) {
	const glm::vec3 oc = o - centru;
	const float b = glm::dot(oc, d), c = glm::dot(oc, oc) - raza * raza;
	normala = -d;
	if (c <= 0.0f) return 0.0f;
	const float delta = b * b - c;
	if (delta < 0.0f || b > 0.0f) return -1.0f;
	const float t = -b - std::sqrt(delta);
	normala = (oc + d * t) / raza;
	return t;
}
