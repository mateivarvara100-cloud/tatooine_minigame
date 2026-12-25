#include "Navigatie.hpp"

#include <queue>
#include <utility>

void Navigatie::construieste(const Lume& lume, glm::vec2 colt0, glm::vec2 colt1, float raza, float inaltimeMaxima) {
	colt_ = colt0;
	nx_ = (int)((colt1.x - colt0.x) / PAS);
	nz_ = (int)((colt1.y - colt0.y) / PAS);
	sol_.assign((size_t)nx_ * nz_, -1e9f);
	ocupat_.assign((size_t)nx_ * nz_, 1);
	for (int c = 0; c < nx_ * nz_; c++) {
		const glm::vec2 m = mijloc(c);
		sol_[c] = lume.inaltimeSol(m.x, m.y, inaltimeMaxima, -1e9f);
		if (sol_[c] < -1e8f) continue;
		bool atins = false;
		for (float h : { 2.2f, 4.4f }) {
			glm::vec3 p(m.x, sol_[c] + h, m.y);
			if (lume.impingeSfera(p, raza)) { atins = true; break; }
		}
		ocupat_[c] = atins;
	}
}

void Navigatie::blocheaza(glm::vec2 colt0, glm::vec2 colt1) {
	for (int c = 0; c < nx_ * nz_; c++) {
		const glm::vec2 m = mijloc(c);
		if (m.x >= colt0.x && m.x <= colt1.x && m.y >= colt0.y && m.y <= colt1.y) ocupat_[c] = 1;
	}
}

int Navigatie::celula(glm::vec2 p) const {
	const glm::vec2 d = (p - colt_) / PAS;
	const int x = (int)std::floor(d.x), z = (int)std::floor(d.y);
	return x < 0 || z < 0 || x >= nx_ || z >= nz_ ? -1 : z * nx_ + x;
}

bool Navigatie::liber(glm::vec2 p) const {
	const int c = celula(p);
	return c >= 0 && !ocupat_[c];
}

float Navigatie::sol(glm::vec2 p) const {
	const glm::vec2 d = (p - colt_) / PAS - 0.5f;
	const int x = (int)std::floor(d.x), z = (int)std::floor(d.y);
	if (x < 0 || z < 0 || x + 1 >= nx_ || z + 1 >= nz_) return -1e9f;
	const float fx = d.x - x, fz = d.y - z;
	const float a = sol_[z * nx_ + x], b = sol_[z * nx_ + x + 1], e = sol_[(z + 1) * nx_ + x], f = sol_[(z + 1) * nx_ + x + 1];
	const float mic = std::min(std::min(a, b), std::min(e, f)), mare = std::max(std::max(a, b), std::max(e, f));
	if (mic < -1e8f || mare - mic > 3.0f) return sol_[celula(p)];
	return (a * (1.0f - fx) + b * fx) * (1.0f - fz) + (e * (1.0f - fx) + f * fx) * fz;
}

bool Navigatie::linieLibera(glm::vec2 a, glm::vec2 b) const {
	const int pasi = std::max(1, (int)std::ceil(glm::length(b - a) / (PAS * 0.5f)));
	for (int i = 0; i <= pasi; i++)
		if (!liber(a + (b - a) * ((float)i / pasi))) return false;
	return true;
}

glm::vec2 Navigatie::loculLiber(glm::vec2 p, float departe) const {
	if (liber(p)) return p;
	glm::vec2 cel = p;
	float dmin = departe * departe;
	for (float z = -departe; z <= departe; z += PAS)
		for (float x = -departe; x <= departe; x += PAS) {
			const float d = x * x + z * z;
			const int c = celula(p + glm::vec2(x, z));
			if (d < dmin && c >= 0 && !ocupat_[c]) { dmin = d; cel = mijloc(c); }
		}
	return cel;
}

std::vector<glm::vec2> Navigatie::drum(glm::vec2 a, glm::vec2 b) const {
	a = loculLiber(a);
	b = loculLiber(b);
	if (linieLibera(a, b)) return { b };
	const int start = celula(a), tinta = celula(b);
	if (start < 0 || tinta < 0 || ocupat_[start] || ocupat_[tinta]) return {};

	std::vector<float> cost(sol_.size(), 1e30f);
	std::vector<int> parinte(sol_.size(), -1);
	std::priority_queue<std::pair<float, int>> coada;
	const auto ramas = [&](int c) { return glm::length(mijloc(c) - b); };
	cost[start] = 0.0f;
	coada.push({ -ramas(start), start });
	while (!coada.empty()) {
		const float estimat = -coada.top().first;
		const int c = coada.top().second;
		coada.pop();
		if (c == tinta) break;
		if (estimat > cost[c] + ramas(c) + 1e-3f) continue;
		const int x = c % nx_, z = c / nx_;
		for (int dz = -1; dz <= 1; dz++)
			for (int dx = -1; dx <= 1; dx++) {
				if ((dx == 0 && dz == 0) || x + dx < 0 || z + dz < 0 || x + dx >= nx_ || z + dz >= nz_) continue;
				const int v = (z + dz) * nx_ + x + dx;
				if (ocupat_[v] || ocupat_[z * nx_ + x + dx] || ocupat_[(z + dz) * nx_ + x]) continue;
				if (std::fabs(sol_[v] - sol_[c]) > 2.5f) continue;
				const float nou = cost[c] + PAS * (dx && dz ? 1.4142f : 1.0f);
				if (nou >= cost[v]) continue;
				cost[v] = nou;
				parinte[v] = c;
				coada.push({ -(nou + ramas(v)), v });
			}
	}
	if (parinte[tinta] < 0) return {};

	std::vector<glm::vec2> celule;
	for (int c = tinta; c >= 0; c = parinte[c]) celule.push_back(mijloc(c));
	std::reverse(celule.begin(), celule.end());
	celule.back() = b;
	std::vector<glm::vec2> puncte;
	glm::vec2 aici = a;
	for (size_t i = 0; i < celule.size();) {
		size_t k = i;
		while (k + 1 < celule.size() && linieLibera(aici, celule[k + 1])) k++;
		puncte.push_back(celule[k]);
		aici = celule[k];
		i = k + 1;
	}
	return puncte;
}
