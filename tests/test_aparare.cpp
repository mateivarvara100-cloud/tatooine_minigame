#include <cstdio>
#include "../PGproject/Aparare.hpp"
#include "../PGproject/Arma.hpp"

static int picate = 0;
#define VERIFICA(conditie) \
	do { if (!(conditie)) { printf("PICAT %s:%d  %s\n", __FILE__, __LINE__, #conditie); picate++; } } while (0)

static const float DT = 1.0f / 120.0f;

static void asteapta(Aparare& a, FazaAparare faza, int activi = 0) {
	for (float t = 0.0f; t < 60.0f && a.faza() != faza; t += DT) a.actualizeaza(DT, activi);
}

static int treciValul(Aparare& a, int dupaFel[3]) {
	int activi = 0, maxim = 0;
	asteapta(a, FazaAparare::Val);
	for (float t = 0.0f; t < 400.0f && a.faza() == FazaAparare::Val; t += DT) {
		FelSantinela fel;
		if (a.cereDroid(fel, activi)) { activi++; dupaFel[(int)fel]++; }
		maxim = std::max(maxim, activi);
		if (activi > 0 && std::fmod(t, 1.0f) < DT) { activi--; a.droidDoborat(FelSantinela::Obisnuita, true, true); }
		a.actualizeaza(DT, activi);
	}
	VERIFICA(a.faza() == FazaAparare::Alegere);
	return maxim;
}

static void testValuri() {
	Aparare a;
	a.incepe(3);
	VERIFICA(a.val() == 1 && a.faza() == FazaAparare::Pregatire && a.poarta() == Aparare::POARTA_PLINA);
	int inainte = 0, soldati = 0;
	for (int v = 1; v <= 40; v++) {
		int fel[3] = {};
		const int maxim = treciValul(a, fel);
		const int total = fel[0] + fel[1] + fel[2];
		VERIFICA(total >= inainte && maxim <= 24);
		VERIFICA((fel[1] > 0) == (v >= 2) && (fel[2] > 0) == (v >= 4));
		inainte = total;
		Bonus b;
		VERIFICA(a.variante().size() == 3 && !a.alege(3, b) && a.alege(v % 3, b));
		soldati += b == Bonus::Soldat;
		VERIFICA(a.val() == v + 1 && a.furtuna() == ((v + 1) % 4 == 0));
	}
	VERIFICA(a.soldati() == soldati && soldati == 13);
	a.lovestePoarta(80.0f);
	int fel[3] = {};
	treciValul(a, fel);
	Bonus b;
	VERIFICA(a.variante().size() == 4 && a.poarta() == 45.0f && a.alege(3, b) && b == Bonus::Reparatie && a.poarta() == 90.0f);
}

static void testForta() {
	Aparare a;
	a.incepe(1);
	VERIFICA(!a.folosesteForta());
	for (int i = 0; i < 9; i++) a.droidDoborat(FelSantinela::Obisnuita, true, false);
	a.droidDoborat(FelSantinela::Obisnuita, false, false);
	a.droidDoborat(FelSantinela::Obisnuita, true, true);
	VERIFICA(a.forte() == 0 && a.spreForta() == 9 && a.doborati() == 10);
	a.droidDoborat(FelSantinela::Rapida, true, false);
	VERIFICA(a.forte() == 1 && a.spreForta() == 0);
	for (int i = 0; i < 60; i++) a.droidDoborat(FelSantinela::Obisnuita, true, false);
	VERIFICA(a.forte() == 7 && a.spreForta() == 0);
	VERIFICA(a.folosesteForta() && a.forte() == 6);
}

static void testScor() {
	Aparare a;
	a.incepe(1);
	a.droidDoborat(FelSantinela::Obisnuita, true, false);
	VERIFICA(a.scor() == 100 && a.multiplicator() == 1);
	a.droidDoborat(FelSantinela::Obisnuita, true, false);
	a.droidDoborat(FelSantinela::Grea, true, false);
	VERIFICA(a.multiplicator() == 2 && a.scor() == 200 + 600);
	for (float t = 0.0f; t < Aparare::SECUNDE_LANT + 0.1f; t += DT) a.actualizeaza(DT, 1);
	VERIFICA(a.multiplicator() == 1 && a.lant() == 0.0f);
}

static void testPoarta() {
	Aparare a;
	a.incepe(1);
	VERIFICA(!a.lovestePoarta(60.0f) && a.poarta() == 40.0f);
	int fel[3] = {};
	treciValul(a, fel);
	VERIFICA(a.poarta() == 40.0f + Aparare::REPARATIE_VAL);
	VERIFICA(a.lovestePoarta(500.0f) && !a.activa() && a.poarta() == 0.0f);
	const int scor = a.scor();
	a.droidDoborat(FelSantinela::Grea, true, false);
	VERIFICA(!a.lovestePoarta(5.0f) && !a.folosesteForta() && a.scor() == scor);
}

static void testBonusuri() {
	Viata v(3.5f);
	v.loveste(50.0f);
	v.creste(20.0f);
	VERIFICA(v.maxim() == 120.0f && v.puncte() == 120.0f);
	for (int i = 0; i < 9; i++) v.creste(20.0f);
	VERIFICA(v.maxim() == 300.0f);
	v.loveste(30.0f);
	for (float t = 0.0f; t < 6.0f; t += DT) v.actualizeaza(DT);
	VERIFICA(v.puncte() == 300.0f);
	Arma arma;
	arma.raceste(0.8f);
	int focuri = 0;
	for (float t = 0.0f; t < 8.0f && !arma.blocata(); t += DT) { focuri += arma.trage(); arma.actualizeaza(DT); }
	VERIFICA(focuri == 18);
	for (int i = 0; i < 12; i++) arma.raceste(0.8f);
	VERIFICA(arma.incalzire() < 0.06f * Arma::CALDURA_PE_FOC);
}

struct Camp {
	Lume lume;
	Navigatie harta;
	Imprejurimi in;
	std::vector<EvenimentSantinela> evenimente;

	Camp() {
		for (const glm::vec3& p : { glm::vec3(-10, 0, -80), glm::vec3(120, 0, 80), glm::vec3(120, 0, -80), glm::vec3(-10, 0, -80), glm::vec3(-10, 0, 80), glm::vec3(120, 0, 80) }) lume.tri.push_back(p);
		lume.construieste();
		harta.construieste(lume, glm::vec2(-10.0f, -80.0f), glm::vec2(120.0f, 80.0f), 1.8f, 6.5f);
		harta.blocheaza(glm::vec2(-10.0f, -80.0f), glm::vec2(4.0f, 80.0f));
		in.harta = &harta;
		in.seVede = [](glm::vec3, glm::vec3) { return true; };
		in.poarta = glm::vec3(0.0f);
		in.latimePoarta = 30.0f;
	}

	int ruleaza(Santinela& s, float secunde, Semnal ce) {
		int nr = 0;
		for (float t = 0.0f; t < secunde; t += DT) {
			evenimente.clear();
			s.actualizeaza(DT, in, evenimente);
			for (const EvenimentSantinela& e : evenimente) nr += e.ce == ce;
		}
		return nr;
	}
};

static void testDroizi() {
	Camp c;
	c.in.jucator = glm::vec3(20.0f, 0.0f, 0.0f);
	Santinela s;
	s.incepeAsaltul(0, 7, FelSantinela::Rapida, glm::vec2(90.0f, 30.0f), c.in.poarta, c.harta);
	VERIFICA(s.viataPlina() == 40.0f && c.ruleaza(s, 12.0f, Semnal::Detoneaza) == 1 && s.cazuta());
	VERIFICA(glm::distance(s.poz(), c.in.jucator) < 7.0f);

	c.in.jucator = glm::vec3(-5.0f, 0.0f, 0.0f);
	c.in.jucatorAdapostit = true;
	s.incepeAsaltul(1, 8, FelSantinela::Rapida, glm::vec2(90.0f, -30.0f), c.in.poarta, c.harta);
	VERIFICA(c.ruleaza(s, 12.0f, Semnal::Detoneaza) == 1 && s.poz().x < 6.0f);
	s.incepeAsaltul(1, 9, FelSantinela::Obisnuita, glm::vec2(80.0f, -30.0f), c.in.poarta, c.harta);
	VERIFICA(c.ruleaza(s, 15.0f, Semnal::Trage) > 10 && s.poz().x > 4.0f);

	s.incepeAsaltul(2, 10, FelSantinela::Grea, glm::vec2(80.0f, 0.0f), c.in.poarta, c.harta);
	const int focuri = c.ruleaza(s, 25.0f, Semnal::Trage);
	VERIFICA(focuri >= 5 && focuri <= 10);
	int lovituri = 0;
	while (s.activa()) { s.loveste(Arma::PUTERE, glm::vec3(1.0f, 0.0f, 0.0f), c.in.jucator); lovituri++; }
	VERIFICA(lovituri == 12 && c.ruleaza(s, 5.0f, Semnal::Explodeaza) == 1);
	VERIFICA(!s.locLiber());
	c.ruleaza(s, Santinela::SECUNDE_EPAVA + 1.0f, Semnal::Explodeaza);
	VERIFICA(s.locLiber() && !s.seVede());
}

int main() {
	testValuri();
	testForta();
	testScor();
	testPoarta();
	testBonusuri();
	testDroizi();
	printf(picate ? "%d verificari picate\n" : "Toate testele au trecut\n", picate);
	return picate ? 1 : 0;
}
