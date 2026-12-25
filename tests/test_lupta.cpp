#include <cstdio>
#include <functional>
#include <glm/gtc/matrix_transform.hpp>
#include "../PGproject/Arma.hpp"
#include "../PGproject/Raze.hpp"
#include "../PGproject/Santinela.hpp"

static int picate = 0;
#define VERIFICA(conditie) \
	do { if (!(conditie)) { printf("PICAT %s:%d  %s\n", __FILE__, __LINE__, #conditie); picate++; } } while (0)

static const float DT = 1.0f / 120.0f;
static const glm::vec3 INAINTE(0.0f, 0.0f, 1.0f);

static bool aproape(float a, float b) { return std::fabs(a - b) < 0.01f; }

static void testArma() {
	Arma a;
	int focuri = 0;
	for (float t = 0.0f; t < 5.0f && !a.blocata(); t += DT) {
		focuri += a.trage();
		a.actualizeaza(DT);
	}
	VERIFICA(focuri == 10 && a.blocata() && !a.poateTrage());
	for (float t = 0.0f; t < Arma::SECUNDE_BLOCATA + 0.1f; t += DT) a.actualizeaza(DT);
	VERIFICA(!a.blocata() && a.poateTrage() && a.caldura() == 0.0f);
	a.trage();
	VERIFICA(!a.trage());
	for (float t = 0.0f; t < 2.0f; t += DT) a.actualizeaza(DT);
	VERIFICA(a.caldura() == 0.0f);
}

static void testViata() {
	Viata v;
	VERIFICA(!v.loveste(40.0f) && v.puncte() == 60.0f);
	for (float t = 0.0f; t < 5.5f; t += DT) v.actualizeaza(DT);
	VERIFICA(v.puncte() == 60.0f);
	for (float t = 0.0f; t < 5.5f; t += DT) v.actualizeaza(DT);
	VERIFICA(v.puncte() == Viata::PLINA);
	VERIFICA(v.loveste(120.0f) && !v.inViata() && !v.loveste(5.0f));
	v.actualizeaza(30.0f);
	VERIFICA(!v.inViata());
}

static void testRaze() {
	glm::vec3 n;
	glm::mat4 usa = glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, 0.0f, 5.0f));
	usa = glm::rotate(usa, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	usa = glm::scale(usa, glm::vec3(8.0f, 9.0f, 0.4f));
	const glm::vec3 o(0.0f, 4.0f, 5.5f), d(1.0f, 0.0f, 0.0f);
	VERIFICA(aproape(razaUsaGlisanta(o, d, usa, 0.0f, n), 9.8f) && aproape(n.x, -1.0f));
	VERIFICA(razaUsaGlisanta(o, d, usa, 0.5f, n) < 0.0f);
	VERIFICA(aproape(razaUsaGlisanta(o + glm::vec3(0.0f, 0.0f, 2.5f), d, usa, 0.5f, n), 9.8f));
	VERIFICA(razaUsaGlisanta(o + glm::vec3(0.0f, 0.0f, 2.5f), d, usa, 1.0f, n) < 0.0f);
	VERIFICA(razaUsaGlisanta(o + glm::vec3(0.0f, 6.0f, 0.0f), d, usa, 0.0f, n) < 0.0f);

	VERIFICA(aproape(razaCilindru(o, d, 20.0f, 5.5f, 1.0f, 0.0f, 6.0f, n), 19.0f) && aproape(n.x, -1.0f));
	VERIFICA(razaCilindru(o, d, 20.0f, 7.0f, 1.0f, 0.0f, 6.0f, n) < 0.0f);
	VERIFICA(razaCilindru(o, d, 20.0f, 5.5f, 1.0f, 0.0f, 3.0f, n) < 0.0f);
	VERIFICA(razaCilindru(o, d, -20.0f, 5.5f, 1.0f, 0.0f, 6.0f, n) < 0.0f);
	VERIFICA(aproape(razaCilindru({ 20.0f, 10.0f, 5.5f }, { 0.0f, -1.0f, 0.0f }, 20.0f, 5.5f, 1.0f, 0.0f, 6.0f, n), 4.0f) && aproape(n.y, 1.0f));

	VERIFICA(aproape(razaSfera(o, d, glm::vec3(30.0f, 4.0f, 5.5f), 1.5f, n), 28.5f));
	VERIFICA(razaSfera(o, d, glm::vec3(30.0f, 6.0f, 5.5f), 1.5f, n) < 0.0f);
	VERIFICA(razaSfera(o, d, glm::vec3(-30.0f, 4.0f, 5.5f), 1.5f, n) < 0.0f);
}

static void adaugaPerete(Lume& l, glm::vec3 a, glm::vec3 b, float inaltime) {
	const glm::vec3 sus(0.0f, inaltime, 0.0f);
	for (const glm::vec3& p : { a, b, b + sus, a, b + sus, a + sus }) l.tri.push_back(p);
}

struct Arena {
	Lume lume;
	Navigatie harta;
	std::vector<EvenimentSantinela> evenimente;
	Imprejurimi in;
	int focuri = 0, alarme = 0;

	explicit Arena(bool cuZid) {
		for (const glm::vec3& p : { glm::vec3(-100, 0, -100), glm::vec3(-100, 0, 100), glm::vec3(100, 0, 100), glm::vec3(-100, 0, -100), glm::vec3(100, 0, 100), glm::vec3(100, 0, -100) })
			lume.tri.push_back(p);
		if (cuZid) adaugaPerete(lume, glm::vec3(-100, 0, 15), glm::vec3(60, 0, 15), 14.0f);
		lume.construieste();
		harta.construieste(lume, glm::vec2(-90.0f), glm::vec2(90.0f), 1.8f, 6.5f);
		in.harta = &harta;
		in.seVede = [this](glm::vec3 a, glm::vec3 b) {
			float t;
			const float l = glm::distance(a, b);
			return !lume.raza(a, (b - a) / l, l - 0.2f, t);
		};
	}

	void ruleaza(Santinela& s, float secunde) {
		for (float t = 0.0f; t < secunde; t += DT) {
			evenimente.clear();
			s.actualizeaza(DT, in, evenimente);
			for (const EvenimentSantinela& e : evenimente) {
				focuri += e.ce == Semnal::Trage;
				if (e.ce == Semnal::Alarma) { alarme++; in.alarmaData = true; }
			}
		}
	}
};

static void testSantinela() {
	const std::vector<glm::vec2> traseu = { { 0.0f, 0.0f }, { 0.0f, 6.0f } };
	{
		Arena a(false);
		Santinela s;
		s.incepePatrula(0, traseu, false, a.harta);
		a.in.jucator = glm::vec3(0.0f, 0.0f, 40.0f);
		a.ruleaza(s, 0.2f);
		VERIFICA(s.stare() == StareSantinela::Patrula);
		a.ruleaza(s, 12.0f);
		VERIFICA(s.ataca() && a.alarme == 1 && a.focuri > 5);
	}
	{
		Arena a(true);
		Santinela s;
		s.incepePatrula(0, traseu, false, a.harta);
		a.in.jucator = glm::vec3(0.0f, 0.0f, 30.0f);
		a.ruleaza(s, 15.0f);
		VERIFICA(s.stare() == StareSantinela::Patrula && s.atentie() == 0.0f && a.focuri == 0);
		s.cheama(a.in.jucator);
		a.ruleaza(s, 25.0f);
		VERIFICA(s.ataca() || a.focuri > 0);
		VERIFICA(s.poz().z > 15.0f);
	}
	{
		Arena a(false);
		Santinela s;
		s.incepePatrula(0, traseu, false, a.harta);
		a.in.jucator = glm::vec3(0.0f, 0.0f, -80.0f);
		VERIFICA(!s.loveste(Arma::PUTERE, INAINTE, a.in.jucator));
		VERIFICA(!s.loveste(Arma::PUTERE, INAINTE, a.in.jucator));
		VERIFICA(!s.loveste(Arma::PUTERE, INAINTE, a.in.jucator));
		VERIFICA(s.loveste(Arma::PUTERE, INAINTE, a.in.jucator));
		VERIFICA(!s.loveste(Arma::PUTERE, INAINTE, a.in.jucator));
		a.ruleaza(s, 3.0f);
		VERIFICA(s.stare() == StareSantinela::Distrusa && a.focuri == 0);
	}
	{
		Arena a(false);
		Santinela s;
		s.incepePatrula(0, traseu, false, a.harta);
		a.in.jucator = glm::vec3(0.0f, 0.0f, 25.0f);
		s.opreste();
		a.ruleaza(s, 10.0f);
		VERIFICA(!s.activa() && a.focuri == 0 && a.alarme == 0);
	}
	{
		Arena a(false);
		Santinela s;
		s.incepeVanatoarea(3, glm::vec2(0.0f), glm::vec3(0.0f, 0.0f, 30.0f), a.harta);
		a.in.jucator = glm::vec3(0.0f, 0.0f, 30.0f);
		a.ruleaza(s, 8.0f);
		VERIFICA(s.ataca() && a.focuri > 3 && a.alarme == 0);
		a.in.seVede = [](glm::vec3, glm::vec3) { return false; };
		a.ruleaza(s, 40.0f);
		VERIFICA(s.stare() == StareSantinela::Cauta);
		a.in.jucator = glm::vec3(0.0f, 0.0f, -30.0f);
		a.ruleaza(s, 12.0f);
		VERIFICA(s.poz().z < -15.0f);
	}
}

static void testDrum() {
	Arena a(true);
	const std::vector<glm::vec2> drum = a.harta.drum(glm::vec2(0.0f, 0.0f), glm::vec2(0.0f, 30.0f));
	VERIFICA(drum.size() >= 2 && glm::distance(drum.back(), glm::vec2(0.0f, 30.0f)) < 2.0f);
	glm::vec2 p(0.0f, 0.0f);
	for (const glm::vec2& q : drum) { VERIFICA(a.harta.linieLibera(p, q)); p = q; }
}

int main() {
	testArma();
	testViata();
	testRaze();
	testSantinela();
	testDrum();
	printf(picate ? "%d verificari picate\n" : "toate testele au trecut\n", picate);
	return picate ? 1 : 0;
}
