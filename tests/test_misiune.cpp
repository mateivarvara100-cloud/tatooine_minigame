#include <cstdio>
#include "../PGproject/Misiune.hpp"
#include "../PGproject/lume.h"

static int picate = 0;
#define VERIFICA(conditie) \
	do { if (!(conditie)) { printf("PICAT %s:%d  %s\n", __FILE__, __LINE__, #conditie); picate++; } } while (0)

static void testMisiune() {
	Misiune m;
	VERIFICA(!m.primeste(Eveniment::MemorieLuata));
	VERIFICA(!m.primeste(Eveniment::MemoriePredata));
	VERIFICA(m.etapa() == Etapa::Curier);

	VERIFICA(m.primeste(Eveniment::CurierAscultat));
	VERIFICA(!m.primeste(Eveniment::CurierAscultat));
	VERIFICA(m.etapa() == Etapa::Releu && !m.areMemoria());

	VERIFICA(m.primeste(Eveniment::MemorieLuata));
	VERIFICA(!m.primeste(Eveniment::MemorieLuata));
	VERIFICA(m.areMemoria());

	m.focTras();
	m.actualizeaza(2.0f);
	VERIFICA(m.primeste(Eveniment::MemoriePredata));
	VERIFICA(m.terminata());

	m.focTras();
	m.folosesteSpeeder();
	m.actualizeaza(5.0f);
	VERIFICA(m.focuri() == 1 && !m.cuSpeeder() && m.timp() == 2.0);

	m.incepe();
	VERIFICA(m.etapa() == Etapa::Curier && m.timp() == 0.0 && m.focuri() == 0);
}

static void dreptunghi(Lume& l, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d) {
	for (const glm::vec3& p : { a, b, c, a, c, d }) l.tri.push_back(p);
}

static bool aproape(float a, float b) { return std::fabs(a - b) < 0.01f; }

static void testRaza() {
	Lume l;
	dreptunghi(l, { -100, 0, -100 }, { -100, 0, 100 }, { 100, 0, 100 }, { 100, 0, -100 });
	dreptunghi(l, { 30, 0, -10 }, { 30, 0, 10 }, { 30, 8, 10 }, { 30, 8, -10 });
	dreptunghi(l, { 60, 0, -50 }, { 60, 0, 50 }, { 60, 8, 50 }, { 60, 8, -50 });
	l.construieste();
	float t;

	VERIFICA(l.raza({ 0, 4, 0 }, { 1, 0, 0 }, 200.0f, t) && aproape(t, 30.0f));
	VERIFICA(!l.raza({ 0, 4, 0 }, { 1, 0, 0 }, 29.0f, t));
	VERIFICA(l.raza({ 0, 4, 20 }, { 1, 0, 0 }, 200.0f, t) && aproape(t, 60.0f));
	VERIFICA(!l.raza({ 0, 12, 0 }, { 1, 0, 0 }, 200.0f, t));
	VERIFICA(l.raza({ 45, 4, 0 }, { -1, 0, 0 }, 200.0f, t) && aproape(t, 15.0f));
	VERIFICA(l.raza({ 5, 10, 5 }, { 0, -1, 0 }, 200.0f, t) && aproape(t, 10.0f));
	VERIFICA(l.raza({ -300, 4, 0 }, { 1, 0, 0 }, 1000.0f, t) && aproape(t, 330.0f));

	const glm::vec3 d = glm::normalize(glm::vec3(1.0f, -0.05f, 0.3f));
	VERIFICA(l.raza({ -20, 6, -12 }, d, 500.0f, t));
	const glm::vec3 p = glm::vec3(-20, 6, -12) + d * t;
	VERIFICA(aproape(p.x, 30.0f) && p.z > -10.0f && p.z < 10.0f && p.y > 0.0f);
}

int main() {
	testMisiune();
	testRaza();
	printf(picate ? "%d verificari picate\n" : "toate testele au trecut\n", picate);
	return picate ? 1 : 0;
}
