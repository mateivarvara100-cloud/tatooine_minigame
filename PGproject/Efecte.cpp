#include "Efecte.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <glm/gtc/type_ptr.hpp>

bool Efecte::incarca() {
	shader_.loadShader("shaders/efecte.vert", "shaders/efecte.frag");
	GLint gata = 0;
	glGetProgramiv(shader_.shaderProgram, GL_LINK_STATUS, &gata);
	glGenVertexArrays(1, &vao_);
	glGenBuffers(1, &vbo_);
	glBindVertexArray(vao_);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Varf), (void*)offsetof(Varf, poz));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Varf), (void*)offsetof(Varf, uv));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Varf), (void*)offsetof(Varf, culoare));
	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(Varf), (void*)offsetof(Varf, fel));
	glBindVertexArray(0);
	return gata == GL_TRUE;
}

void Efecte::sterge() {
	particule_.clear();
	urme_.clear();
	lasere_.clear();
	stele_.clear();
	conuri_.clear();
}

void Efecte::adauga(const Particula& p) {
	if (particule_.size() < 4000) particule_.push_back(p);
}

void Efecte::laser(glm::vec3 coada, glm::vec3 varf, float grosime, glm::vec3 culoare) { lasere_.push_back({ coada, varf, culoare, grosime }); }
void Efecte::lumina(glm::vec3 poz, float marime, glm::vec3 culoare, float tarie) { stele_.push_back({ poz, culoare, marime, tarie }); }
void Efecte::con(glm::vec3 varf, glm::vec3 directie, float lungime, float raza, glm::vec3 culoare, float tarie) {
	conuri_.push_back({ varf, directie, culoare, lungime, raza, tarie });
}

void Efecte::fulger(glm::vec3 poz, float marime, glm::vec3 culoare, float durata) {
	adauga({ STRALUCIRE, poz, glm::vec3(0.0f), glm::vec4(culoare, 1.0f), marime, marime * 0.4f, 0.0f, durata, 0.0f, 0.0f });
	adauga({ STRALUCIRE, poz, glm::vec3(0.0f), glm::vec4(1.0f, 0.95f, 0.85f, 1.0f), marime * 0.4f, marime * 0.2f, 0.0f, durata, 0.0f, 0.0f });
}

void Efecte::scantei(glm::vec3 poz, glm::vec3 normala, int cate, glm::vec3 culoare, float viteza) {
	for (int i = 0; i < cate; i++) {
		glm::vec3 d(aleator(-1.0f, 1.0f), aleator(-1.0f, 1.0f), aleator(-1.0f, 1.0f));
		d = glm::normalize(d + normala * 1.1f + glm::vec3(0.0001f));
		adauga({ DARA, poz + normala * 0.05f, d * aleator(0.3f, 1.0f) * viteza, glm::vec4(culoare, 1.0f), aleator(0.03f, 0.07f), 0.01f, 0.0f, aleator(0.2f, 0.65f), 30.0f, 1.5f });
	}
}

void Efecte::fum(glm::vec3 poz, glm::vec3 viteza, float marime, float durata, float tarie) {
	const float g = aleator(0.10f, 0.22f);
	adauga({ FUM, poz, viteza, glm::vec4(g * 1.15f, g, g * 0.85f, tarie), marime, marime * 3.2f, 0.0f, durata, -1.2f, 1.2f });
}

void Efecte::praf(glm::vec3 poz, glm::vec3 viteza, float marime, float durata, float tarie) {
	const float g = aleator(0.85f, 1.1f);
	adauga({ FUM, poz, viteza, glm::vec4(0.66f * g, 0.53f * g, 0.38f * g, tarie), marime, marime * 3.0f, 0.0f, durata, -0.4f, 1.6f });
}

void Efecte::urma(glm::vec3 poz, glm::vec3 normala, float marime) {
	if (urme_.size() >= 96) urme_.erase(urme_.begin());
	urme_.push_back({ poz, normala, marime, 0.0f, aleator(0.0f, 6.28f) });
}

void Efecte::explozie(glm::vec3 poz) {
	fulger(poz, 13.0f, glm::vec3(1.0f, 0.55f, 0.18f), 0.16f);
	adauga({ INEL, poz, glm::vec3(0.0f), glm::vec4(1.0f, 0.6f, 0.25f, 0.8f), 1.0f, 15.0f, 0.0f, 0.38f, 0.0f, 0.0f });
	for (int i = 0; i < 14; i++) {
		const glm::vec3 d(aleator(-1.0f, 1.0f), aleator(-0.1f, 1.2f), aleator(-1.0f, 1.0f));
		adauga({ STRALUCIRE, poz + d * 0.7f, d * aleator(3.0f, 9.0f), glm::vec4(1.0f, aleator(0.30f, 0.6f), 0.10f, 1.0f), aleator(1.6f, 3.2f), 0.4f, 0.0f, aleator(0.2f, 0.5f), -3.0f, 3.0f });
		fum(poz + d * 0.8f, d * aleator(2.0f, 6.0f) + glm::vec3(0.0f, 2.0f, 0.0f), aleator(1.2f, 2.2f), aleator(1.0f, 2.4f), 0.5f);
	}
	scantei(poz, glm::vec3(0.0f, 0.6f, 0.0f), 60, glm::vec3(1.0f, 0.65f, 0.25f), 34.0f);
}

void Efecte::actualizeaza(float dt) {
	for (Particula& p : particule_) {
		p.varsta += dt;
		p.viteza.y -= p.greutate * dt;
		p.viteza *= std::max(0.0f, 1.0f - p.franare * dt);
		p.poz += p.viteza * dt;
	}
	particule_.erase(std::remove_if(particule_.begin(), particule_.end(), [](const Particula& p) { return p.varsta >= p.durata; }), particule_.end());
	for (Urma& u : urme_) u.varsta += dt;
	urme_.erase(std::remove_if(urme_.begin(), urme_.end(), [](const Urma& u) { return u.varsta >= 25.0f; }), urme_.end());
}

void Efecte::colturi(glm::vec3 c, glm::vec3 x, glm::vec3 y, glm::vec4 culoare, Fel fel) {
	const Varf a = { c - x - y, { -1, -1 }, culoare, (float)fel }, b = { c + x - y, { 1, -1 }, culoare, (float)fel };
	const Varf d = { c + x + y, { 1, 1 }, culoare, (float)fel }, e = { c - x + y, { -1, 1 }, culoare, (float)fel };
	for (const Varf& v : { a, b, d, a, d, e }) varfuri_.push_back(v);
}

void Efecte::deseneaza(const glm::mat4& vedere, const glm::mat4& proiectie, glm::vec3 camera, float inapoi, float furtuna) {
	const glm::mat4 inv = glm::inverse(vedere);
	const glm::vec3 dreapta(inv[0]), sus(inv[1]);
	varfuri_.clear();

	for (const Urma& u : urme_) {
		const glm::vec3 alta = std::fabs(u.normala.y) > 0.9f ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.0f, 1.0f, 0.0f);
		const glm::vec3 x0 = glm::normalize(glm::cross(alta, u.normala)), y0 = glm::cross(u.normala, x0);
		const glm::vec3 x = x0 * std::cos(u.rotire) + y0 * std::sin(u.rotire), y = glm::cross(u.normala, x);
		const float stinge = 1.0f - glm::smoothstep(20.0f, 25.0f, u.varsta);
		colturi(u.poz + u.normala * 0.06f, x * u.marime, y * u.marime, glm::vec4(std::max(0.0f, 1.0f - u.varsta * 1.4f), 0.0f, 0.0f, 0.85f * stinge), URMA);
	}

	std::vector<const Particula*> fumuri;
	for (const Particula& p : particule_) if (p.fel == FUM) fumuri.push_back(&p);
	std::sort(fumuri.begin(), fumuri.end(), [&](const Particula* a, const Particula* b) {
		return glm::dot(a->poz - camera, a->poz - camera) > glm::dot(b->poz - camera, b->poz - camera);
	});
	for (const Particula* p : fumuri) {
		const float f = glm::clamp(p->varsta / p->durata, 0.0f, 1.0f);
		const float m = glm::mix(p->marime0, p->marime1, std::sqrt(f));
		colturi(p->poz - p->viteza * inapoi, dreapta * m, sus * m, glm::vec4(glm::vec3(p->culoare), p->culoare.a * std::min(1.0f, f * 8.0f) * (1.0f - f)), FUM);
	}

	for (const Fascicul& c : conuri_) {
		const int FETE = 28;
		const glm::vec3 alta = std::fabs(c.directie.y) > 0.9f ? glm::vec3(1.0f, 0.0f, 0.0f) : glm::vec3(0.0f, 1.0f, 0.0f);
		const glm::vec3 x = glm::normalize(glm::cross(alta, c.directie)), y = glm::cross(c.directie, x);
		Varf inel[FETE + 1][2];
		for (int i = 0; i <= FETE; i++) {
			const float u = 6.2831853f * i / FETE;
			const glm::vec3 afara = x * std::cos(u) + y * std::sin(u);
			const glm::vec3 capat = c.varf + c.directie * c.lungime + afara * c.raza;
			const glm::vec3 normala = glm::normalize(afara * c.lungime - c.directie * c.raza);
			const glm::vec3 spre = glm::normalize(camera - glm::mix(c.varf, capat, 0.4f));
			const float margine = std::pow(std::fabs(glm::dot(normala, spre)), 1.4f) * c.tarie;
			inel[i][0] = { c.varf, { 0.0f, 0.0f }, glm::vec4(c.culoare, margine), (float)CON };
			inel[i][1] = { capat, { 0.0f, 1.0f }, glm::vec4(c.culoare, margine), (float)CON };
		}
		for (int i = 0; i < FETE; i++)
			for (const Varf& v : { inel[i][0], inel[i][1], inel[i + 1][1], inel[i][0], inel[i + 1][1], inel[i + 1][0] }) varfuri_.push_back(v);
	}

	for (const Particula& p : particule_) {
		if (p.fel == FUM) continue;
		const float f = glm::clamp(p.varsta / p.durata, 0.0f, 1.0f), m = glm::mix(p.marime0, p.marime1, f);
		const glm::vec3 poz = p.poz - p.viteza * inapoi;
		const glm::vec4 culoare(glm::vec3(p.culoare), p.culoare.a * (1.0f - f * f));
		if (p.fel == DARA) {
			const glm::vec3 lung = p.viteza * 0.022f;
			const glm::vec3 lat = glm::cross(lung, camera - poz);
			if (glm::dot(lat, lat) < 1e-8f) continue;
			colturi(poz, glm::normalize(lat) * m, lung + glm::normalize(lung) * m, culoare, DARA);
		}
		else colturi(poz, dreapta * m, sus * m, culoare, p.fel);
	}
	for (const Stea& s : stele_) colturi(s.poz, dreapta * s.marime, sus * s.marime, glm::vec4(s.culoare, s.tarie), STRALUCIRE);
	for (const Trasat& l : lasere_) {
		const glm::vec3 mijloc = (l.a + l.b) * 0.5f, lung = (l.b - l.a) * 0.5f;
		glm::vec3 lat = glm::cross(lung, camera - mijloc);
		if (glm::dot(lat, lat) < 1e-10f) lat = dreapta;
		lat = glm::normalize(lat);
		const glm::vec3 capat = glm::length(lung) > 1e-4f ? glm::normalize(lung) : sus;
		colturi(mijloc, lat * l.grosime * 3.2f, lung + capat * l.grosime * 2.0f, glm::vec4(l.culoare, 0.55f), DARA);
		colturi(mijloc, lat * l.grosime, lung + capat * l.grosime * 0.5f, glm::vec4(glm::mix(l.culoare, glm::vec3(1.0f), 0.75f), 1.0f), DARA);
	}
	lasere_.clear();
	stele_.clear();
	conuri_.clear();
	if (varfuri_.empty()) return;

	shader_.useShaderProgram();
	glUniformMatrix4fv(glGetUniformLocation(shader_.shaderProgram, "vedereProiectie"), 1, GL_FALSE, glm::value_ptr(proiectie * vedere));
	glUniform3fv(glGetUniformLocation(shader_.shaderProgram, "pozCamera"), 1, glm::value_ptr(camera));
	glUniform1f(glGetUniformLocation(shader_.shaderProgram, "furtuna"), furtuna);
	glDisable(GL_CULL_FACE);
	glDepthMask(GL_FALSE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(-1.0f, -1.0f);
	glBindVertexArray(vao_);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_);
	glBufferData(GL_ARRAY_BUFFER, varfuri_.size() * sizeof(Varf), varfuri_.data(), GL_STREAM_DRAW);
	glDrawArrays(GL_TRIANGLES, 0, (GLsizei)varfuri_.size());
	glBindVertexArray(0);
	glDisable(GL_POLYGON_OFFSET_FILL);
	glDisable(GL_BLEND);
	glDepthMask(GL_TRUE);
	glEnable(GL_CULL_FACE);
}
