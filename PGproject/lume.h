#pragma once

#include <vector>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

struct Lume {
	std::vector<glm::vec3> tri;
	std::vector<glm::vec3> normala;
	float celula = 8.0f;
	float x0 = 0, z0 = 0;
	int nx = 0, nz = 0;
	std::vector<int> start;
	std::vector<int> lista;

	struct Cilindru { float x, z, raza, y0, y1; };
	std::vector<Cilindru> cilindri;
	void adaugaCilindru(float x, float z, float raza, float y0, float y1) { Cilindru c = { x, z, raza, y0, y1 }; cilindri.push_back(c); }

	bool impingeDinCilindri(glm::vec3& centru, float raza) const {
		bool atins = false;
		for (size_t i = 0; i < cilindri.size(); i++) {
			const Cilindru& c = cilindri[i];
			if (centru.y < c.y0 - raza || centru.y > c.y1 + raza) continue;
			float dx = centru.x - c.x, dz = centru.z - c.z;
			float r = raza + c.raza;
			float d2 = dx * dx + dz * dz;
			if (d2 >= r * r) continue;
			float d = sqrtf(d2);
			if (d < 1e-4f) { dx = 1.0f; dz = 0.0f; d = 1.0f; }
			centru.x = c.x + dx / d * r; centru.z = c.z + dz / d * r;
			atins = true;
		}
		return atins;
	}
	int celulaX(float x) const { return std::min(nx - 1, std::max(0, (int)((x - x0) / celula))); }
	int celulaZ(float z) const { return std::min(nz - 1, std::max(0, (int)((z - z0) / celula))); }

	void construieste() {
		int n = (int)tri.size() / 3;
		normala.resize(n);
		float mnx = 1e9f, mnz = 1e9f, mxx = -1e9f, mxz = -1e9f;
		for (int i = 0; i < n; i++) {
			glm::vec3 a = tri[3 * i], b = tri[3 * i + 1], c = tri[3 * i + 2];
			glm::vec3 nr = glm::cross(b - a, c - a);
			float l = glm::length(nr);
			normala[i] = l > 1e-12f ? nr / l : glm::vec3(0.0f, 1.0f, 0.0f);
			mnx = std::min(mnx, std::min(a.x, std::min(b.x, c.x))); mxx = std::max(mxx, std::max(a.x, std::max(b.x, c.x)));
			mnz = std::min(mnz, std::min(a.z, std::min(b.z, c.z))); mxz = std::max(mxz, std::max(a.z, std::max(b.z, c.z)));
		}
		while (((mxx - mnx) / celula) * ((mxz - mnz) / celula) > 4.0e6f) celula *= 2.0f;
		x0 = mnx; z0 = mnz;
		nx = (int)((mxx - mnx) / celula) + 1; nz = (int)((mxz - mnz) / celula) + 1;
		start.assign((size_t)nx * nz + 1, 0);
		for (int pas = 0; pas < 2; pas++) {
			std::vector<int> pozitie;
			if (pas == 1) {
				for (size_t c = 1; c < start.size(); c++) start[c] += start[c - 1];
				lista.resize(start.back());
				pozitie.assign(start.begin(), start.end() - 1);
			}
			for (int i = 0; i < n; i++) {
				glm::vec3 a = tri[3 * i], b = tri[3 * i + 1], c = tri[3 * i + 2];
				int ax = celulaX(std::min(a.x, std::min(b.x, c.x))), bx = celulaX(std::max(a.x, std::max(b.x, c.x)));
				int az = celulaZ(std::min(a.z, std::min(b.z, c.z))), bz = celulaZ(std::max(a.z, std::max(b.z, c.z)));
				
				for (int z = az; z <= bz; z++)
					for (int x = ax; x <= bx; x++) {
						size_t k = (size_t)z * nx + x;
						if (pas == 0) start[k + 1]++;
						else lista[pozitie[k]++] = i;
					}
			}
		}
	}

	float inaltimeSol(float x, float z, float yMax, float yLipsa = -1e9f) const {
		if (nx == 0) return yLipsa;
		size_t k = (size_t)celulaZ(z) * nx + celulaX(x);
		float best = yLipsa;
		for (int j = start[k]; j < start[k + 1]; j++) {
			int i = lista[j];
			if (std::fabs(normala[i].y) < 0.6f) continue;
			glm::vec3 a = tri[3 * i], b = tri[3 * i + 1], c = tri[3 * i + 2];
			float d = (b.z - c.z) * (a.x - c.x) + (c.x - b.x) * (a.z - c.z);
			if (std::fabs(d) < 1e-9f) continue;
			float u = ((b.z - c.z) * (x - c.x) + (c.x - b.x) * (z - c.z)) / d;
			float v = ((c.z - a.z) * (x - c.x) + (a.x - c.x) * (z - c.z)) / d;
			if (u < -1e-4f || v < -1e-4f || u + v > 1.0001f) continue;
			float y = u * a.y + v * b.y + (1.0f - u - v) * c.y;
			if (y <= yMax && y > best) best = y;
		}
		return best;
	}

	static glm::vec3 punctPeTriunghi(glm::vec3 p, glm::vec3 a, glm::vec3 b, glm::vec3 c) {
		glm::vec3 ab = b - a, ac = c - a, ap = p - a;
		float d1 = glm::dot(ab, ap), d2 = glm::dot(ac, ap);
		if (d1 <= 0 && d2 <= 0) return a;
		glm::vec3 bp = p - b; float d3 = glm::dot(ab, bp), d4 = glm::dot(ac, bp);
		if (d3 >= 0 && d4 <= d3) return b;
		float vc = d1 * d4 - d3 * d2;
		if (vc <= 0 && d1 >= 0 && d3 <= 0) return a + ab * (d1 / (d1 - d3));
		glm::vec3 cp = p - c; float d5 = glm::dot(ab, cp), d6 = glm::dot(ac, cp);
		if (d6 >= 0 && d5 <= d6) return c;
		float vb = d5 * d2 - d1 * d6;
		if (vb <= 0 && d2 >= 0 && d6 <= 0) return a + ac * (d2 / (d2 - d6));
		float va = d3 * d6 - d5 * d4;
		if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) return b + (c - b) * ((d4 - d3) / ((d4 - d3) + (d5 - d6)));
		float den = 1.0f / (va + vb + vc);
		return a + ab * (vb * den) + ac * (vc * den);
	}

	bool raza(glm::vec3 o, glm::vec3 d, float departe, float& t, int* care = nullptr) const {
		t = departe;
		if (nx == 0) return false;
		bool lovit = false;
		int cx = (int)floorf((o.x - x0) / celula), cz = (int)floorf((o.z - z0) / celula);
		const int sensX = d.x > 0.0f ? 1 : -1, sensZ = d.z > 0.0f ? 1 : -1;
		const float pasX = std::fabs(d.x) > 1e-7f ? celula / std::fabs(d.x) : 1e30f;
		const float pasZ = std::fabs(d.z) > 1e-7f ? celula / std::fabs(d.z) : 1e30f;
		float urmX = pasX < 1e30f ? (x0 + (cx + (sensX > 0 ? 1 : 0)) * celula - o.x) / d.x : 1e30f;
		float urmZ = pasZ < 1e30f ? (z0 + (cz + (sensZ > 0 ? 1 : 0)) * celula - o.z) / d.z : 1e30f;
		for (float intrare = 0.0f; intrare <= t;) {
			if (cx >= 0 && cx < nx && cz >= 0 && cz < nz) {
				size_t k = (size_t)cz * nx + cx;
				for (int j = start[k]; j < start[k + 1]; j++) {
					const int i = lista[j];
					const float dist = razaTriunghi(o, d, tri[3 * i], tri[3 * i + 1], tri[3 * i + 2]);
					if (dist >= 0.0f && dist < t) { t = dist; lovit = true; if (care) *care = i; }
				}
			}
			if (urmX < urmZ) { intrare = urmX; urmX += pasX; cx += sensX; }
			else { intrare = urmZ; urmZ += pasZ; cz += sensZ; }
		}
		return lovit;
	}

	static float razaTriunghi(glm::vec3 o, glm::vec3 d, glm::vec3 a, glm::vec3 b, glm::vec3 c) {
		const glm::vec3 ab = b - a, ac = c - a, p = glm::cross(d, ac);
		const float det = glm::dot(ab, p);
		if (std::fabs(det) < 1e-9f) return -1.0f;
		const glm::vec3 ao = o - a, q = glm::cross(ao, ab);
		const float u = glm::dot(ao, p) / det, v = glm::dot(d, q) / det;
		if (u < 0.0f || v < 0.0f || u + v > 1.0f) return -1.0f;
		return glm::dot(ac, q) / det;
	}

	bool impingeSfera(glm::vec3& centru, float raza) const {
		if (nx == 0) return false;
		bool atins = false;
		int ax = celulaX(centru.x - raza), bx = celulaX(centru.x + raza);
		int az = celulaZ(centru.z - raza), bz = celulaZ(centru.z + raza);
		for (int z = az; z <= bz; z++)
			for (int x = ax; x <= bx; x++) {
				size_t k = (size_t)z * nx + x;
				for (int j = start[k]; j < start[k + 1]; j++) {
					int i = lista[j];
					if (std::fabs(normala[i].y) >= 0.6f) continue;
					if (impingeDinTriunghi(centru, raza, tri[3 * i], tri[3 * i + 1], tri[3 * i + 2], normala[i])) atins = true;
				}
			}
		if (impingeDinCilindri(centru, raza)) atins = true;
		return atins;
	}

	static bool impingeDinTriunghi(glm::vec3& centru, float raza, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 n) {
		glm::vec3 q = punctPeTriunghi(centru, a, b, c);
		glm::vec3 d = centru - q;
		if (glm::dot(d, d) >= raza * raza) return false;
		glm::vec3 h(d.x, 0.0f, d.z);
		float lh = glm::length(h);
		if (lh < 1e-4f) {
			h = glm::vec3(n.x, 0.0f, n.z); lh = glm::length(h);
			if (lh < 1e-4f) return false;
			if (glm::dot(h, centru - a) < 0) h = -h;
			h /= lh; centru += h * raza; return true;
		}
		float dist = glm::length(d);
		centru += (h / lh) * (raza - dist + 0.001f);
		return true;
	}
};
