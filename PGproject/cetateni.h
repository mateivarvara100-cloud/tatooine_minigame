#pragma once

enum StareCetatean { MERGE, INTRA, INAUNTRU, IN_CANTINA, IESE, LA_POARTA };

static const PunctTraseu drumCantina[] = {
	{ 489.94f, 2.58f, -353.03f },
	{ 490.00f, 2.58f, -366.00f },
	{ 515.00f, 2.58f, -366.00f },
	{ 540.00f, 2.58f, -366.00f },
	{ 540.00f, 2.58f, -385.00f },
	{ 508.00f, 2.58f, -385.00f },
};
const int NR_DRUM_CANTINA = sizeof(drumCantina) / sizeof(drumCantina[0]);

struct Cetatean {
	int tip;
	int stare;
	int traseu;
	float distanta;
	float tintaCantina;
	bool seIntoarce;
	int usa;
	float timp;
	float momentIntrare;
	float mainiSus;
	float mers;
	float faza;
	float unghi;
	glm::vec3 poz;
};

Cetatean cetateni[NR_CETATENI];
float lungimeTraseu[NR_TRASEE_SAT];
float lungimeCantina = 0.0f;
float timpSat = 0.0f;
float garziTintesc = 0.0f;

bool curierAsteapta = false;
bool curierulMisiunii = false;

const float VITEZA_CETATEAN = 4.5f, VITEZA_JAWA = 3.0f;
const float PAS_CETATEAN = 6.0f, PAS_JAWA = 2.4f;

glm::vec3 punctPeLinie(const PunctTraseu* puncte, int nr, float d, glm::vec2& directie) {
	for (int k = 0; k < nr - 1; k++) {
		const PunctTraseu& a = puncte[k];
		const PunctTraseu& b = puncte[k + 1];
		glm::vec3 pa(a.x, a.y, a.z), pb(b.x, b.y, b.z);
		float l = glm::length(glm::vec2(b.x - a.x, b.z - a.z));
		if (l > 0.001f) directie = glm::vec2(b.x - a.x, b.z - a.z) / l;
		if (d <= l || k == nr - 2) return pa + (pb - pa) * glm::clamp(d / std::max(l, 0.001f), 0.0f, 1.0f);
		d -= l;
	}
	return glm::vec3(puncte[0].x, puncte[0].y, puncte[0].z);
}

float lungimeLinie(const PunctTraseu* puncte, int nr) {
	float l = 0.0f;
	for (int k = 0; k < nr - 1; k++) l += glm::length(glm::vec2(puncte[k + 1].x - puncte[k].x, puncte[k + 1].z - puncte[k].z));
	return l;
}

glm::vec3 punctPeTraseu(int t, float d, glm::vec2& directie) {
	return punctPeLinie(&puncteTrasee[traseeSat[t].inceput], traseeSat[t].nrPuncte, d, directie);
}

glm::vec2 punctInauntru(int u) {
	float a = glm::radians(usiSat[u].unghi);
	float adancime = usiSat[u].gol ? 2.5f : 4.4f;
	return glm::vec2(usiSat[u].x, usiSat[u].z) - glm::vec2(sinf(a), cosf(a)) * adancime;
}

int alegeTraseu(int u, bool sprePoarta) {
	int posibile[32], n = 0;
	for (int t = 0; t < NR_TRASEE_SAT && n < 32; t++)
		if (traseeSat[t].deLa == u && (traseeSat[t].la == POARTA) == sprePoarta) posibile[n++] = t;
	if (n == 0) return alegeTraseu(u, !sprePoarta);
	return posibile[rand() % n];
}

void initCetateni() {
	srand(12345);
	timpSat = garziTintesc = 0.0f;
	for (int t = 0; t < NR_TRASEE_SAT; t++) lungimeTraseu[t] = lungimeLinie(&puncteTrasee[traseeSat[t].inceput], traseeSat[t].nrPuncte);
	lungimeCantina = lungimeLinie(drumCantina, NR_DRUM_CANTINA);
	for (int i = 0; i < NR_CETATENI; i++) {
		Cetatean& c = cetateni[i];
		c.tip = tipuriCetateni[i];
		c.stare = MERGE;
		do c.traseu = rand() % NR_TRASEE_SAT; while (traseeSat[c.traseu].deLa == POARTA || traseeSat[c.traseu].la == POARTA);
		c.distanta = lungimeTraseu[c.traseu] * (rand() % 100) / 100.0f;
		c.tintaCantina = lungimeCantina; c.seIntoarce = false;
		c.usa = -1; c.timp = 0.0f; c.momentIntrare = 0.0f;
		c.mainiSus = 0.0f; c.mers = 0.0f; c.faza = (float)(rand() % 628) / 100.0f; c.unghi = 0.0f;
		glm::vec2 dir(0.0f, 1.0f);
		c.poz = punctPeTraseu(c.traseu, c.distanta, dir);
	}
	for (int t = 0; t < NR_TRASEE_SAT; t++)
		if (traseeSat[t].la == POARTA) { cetateni[0].traseu = t; cetateni[0].distanta = 0.0f; }
}

void intraInCasa(int i) {
	Cetatean& c = cetateni[i];
	if (!usiSat[c.usa].gol) {
		c.stare = IN_CANTINA;
		c.distanta = 0.0f;
		c.seIntoarce = false;
		c.tintaCantina = lungimeCantina * (0.45f + 0.55f * (rand() % 100) / 100.0f);
		c.timp = 3.0f + (float)(rand() % 5);
		return;
	}
	int casa = usiSat[c.usa].cladire;
	int nr = 0, primul = -1;
	for (int k = 0; k < NR_CETATENI; k++) {
		if (cetateni[k].stare != INAUNTRU || usiSat[cetateni[k].usa].cladire != casa) continue;
		nr++;
		if (primul < 0 || cetateni[k].momentIntrare < cetateni[primul].momentIntrare) primul = k;
	}
	if (nr >= 2) cetateni[primul].timp = 0.0f;
	c.stare = INAUNTRU;
	c.momentIntrare = timpSat;
	c.timp = 10.0f + (float)(rand() % 15);
}

void actualizeazaCetateni(float dt) {
	timpSat += dt;
	for (int u = 0; u < NR_USI_SAT; u++) usaSatCeruta[u] = false;
	bool cinevaLaPoarta = false;

	for (int i = 0; i < NR_CETATENI; i++) {
		Cetatean& c = cetateni[i];
		float viteza = (c.tip == JAWA) ? VITEZA_JAWA : VITEZA_CETATEAN;
		glm::vec2 p(c.poz.x, c.poz.z), dir(0.0f);
		bool merge = false;
		float yRef = c.poz.y;

		if (c.stare == MERGE) {
			c.distanta += viteza * dt;
			glm::vec3 q = punctPeTraseu(c.traseu, c.distanta, dir);
			p = glm::vec2(q.x, q.z); yRef = q.y; merge = true;
			if (c.distanta >= lungimeTraseu[c.traseu]) {
				int la = traseeSat[c.traseu].la;
				if (la == POARTA) { c.stare = LA_POARTA; c.timp = 4.0f; }
				else { c.stare = INTRA; c.usa = la; }
			}
			if (traseeSat[c.traseu].la == POARTA && lungimeTraseu[c.traseu] - c.distanta < 40.0f) cinevaLaPoarta = true;
		}
		else if (c.stare == INTRA || c.stare == IESE) {
			glm::vec2 dir0;
			glm::vec3 inceputTraseu = punctPeTraseu(c.traseu, 0.0f, dir0);
			glm::vec2 tinta = (c.stare == INTRA) ? punctInauntru(c.usa) : glm::vec2(inceputTraseu.x, inceputTraseu.z);
			usaSatCeruta[c.usa] = true;
			glm::vec2 usa(usiSat[c.usa].x, usiSat[c.usa].z);
			bool asteapta = usaSatDeschidere[c.usa] < 0.9f && glm::length(p - usa) < 3.0f;
			glm::vec2 d = tinta - p;
			float l = glm::length(d);
			if (l > 0.001f) dir = d / l;
			if (!asteapta) {
				p += dir * std::min(l, viteza * dt);
				merge = true;
			}
			yRef = usiSat[c.usa].y;
			if (l < 0.1f) {
				if (c.stare == INTRA) intraInCasa(i);
				else { c.stare = MERGE; c.distanta = 0.0f; }
			}
		}
		else if (c.stare == INAUNTRU) {
			c.timp -= dt;
			if (c.timp <= 0.0f) {
				c.stare = IESE;
				c.traseu = alegeTraseu(c.usa, i == 0 && !curierulMisiunii);
			}
		}
		else if (c.stare == IN_CANTINA) {
			if (!c.seIntoarce) {
				c.distanta += viteza * dt;
				if (c.distanta >= c.tintaCantina) {
					c.distanta = c.tintaCantina;
					c.timp -= dt;
					if (c.timp <= 0.0f) c.seIntoarce = true;
				}
				else merge = true;
			}
			else {
				c.distanta -= viteza * dt;
				merge = true;
				if (c.distanta <= 0.0f) {
					c.distanta = 0.0f;
					c.stare = IESE;
					c.traseu = alegeTraseu(c.usa, i == 0 && !curierulMisiunii);
				}
			}
			glm::vec3 q = punctPeLinie(drumCantina, NR_DRUM_CANTINA, c.distanta, dir);
			if (c.seIntoarce) dir = -dir;
			p = glm::vec2(q.x, q.z);
			yRef = q.y;
		}
		else if (c.stare == LA_POARTA) {
			cinevaLaPoarta = true;
			if (!curierAsteapta) c.timp -= dt;
			if (c.timp <= 0.0f) {
				c.stare = MERGE;
				c.traseu = alegeTraseu(POARTA, false);
				c.distanta = 0.0f;
			}
		}

		float tintaMaini = (c.stare == LA_POARTA) ? 1.0f : 0.0f;
		c.mainiSus += glm::clamp(tintaMaini - c.mainiSus, -dt * 1.2f, dt * 2.5f);

		float sol = lume.inaltimeSol(p.x, p.y, yRef + 2.0f, -1e9f);
		if (sol < yRef - 4.0f) sol = yRef;
		if ((c.stare == INTRA || c.stare == IESE) && sol < yRef) sol = yRef;
		c.poz = glm::vec3(p.x, sol, p.y);
		if (merge && glm::length(dir) > 0.5f) {
			float tintaUnghi = glm::degrees(atan2f(dir.x, dir.y));
			float dif = fmodf(tintaUnghi - c.unghi + 540.0f, 360.0f) - 180.0f;
			c.unghi += glm::clamp(dif, -300.0f * dt, 300.0f * dt);
			c.faza += viteza * dt / ((c.tip == JAWA) ? PAS_JAWA : PAS_CETATEAN) * 2.0f * PI_F;
		}
		c.mers += glm::clamp((merge ? 1.0f : 0.0f) - c.mers, -dt * 6.0f, dt * 6.0f);
	}

	garziTintesc += glm::clamp((cinevaLaPoarta ? 1.0f : 0.0f) - garziTintesc, -dt * 1.5f, dt * 2.0f);
}

void deseneazaCetateni() {
	if (colectezLume) return;
	for (int i = 0; i < NR_CETATENI; i++) {
		const Cetatean& c = cetateni[i];
		if (c.stare == INAUNTRU) continue;
		gps::Model3D& m = *modeleTatooine[c.tip];
		Poza p;
		if (c.tip == JAWA) aplicaMers(p, c.faza, c.mers, 17.0f, 14.0f, 0.0f);
		else aplicaMers(p, c.faza, c.mers, 26.0f, 22.0f, 0.0f);
		float pas = sinf(c.faza) * c.mers;
		p.deplasare.y = (c.tip == JAWA) ? 0.045f * c.mers : 0.03f * c.mers - 0.12f * pas * pas * pas * pas;
		if (c.stare == IN_CANTINA && c.mers < 0.2f) aplicaVorbit(p, timpSat, i * 1.9f);
		aplicaMainiSus(p, c.mainiSus);
		glm::mat4 oase[NR_OASE];
		calculeazaOase(m, p, oase);
		glm::mat4 model = pozitie(c.poz.x, c.poz.y, c.poz.z, c.unghi);
		deseneazaPersonaj(m, model, oase, false);
		if (i == 0) {
			trimiteOase(oaseNeutre);
			deseneaza(rucsacCurier, model * oase[OS_CORP]);
		}
	}
}

void impingeDinCurier(glm::vec3& p, float raza) {
	if (cetateni[0].stare != LA_POARTA) return;
	glm::vec2 d(p.x - cetateni[0].poz.x, p.z - cetateni[0].poz.z);
	float l = glm::length(d), r = raza + 0.8f;
	if (l >= r) return;
	d = l > 0.001f ? d / l : glm::vec2(-1.0f, 0.0f);
	p.x = cetateni[0].poz.x + d.x * r;
	p.z = cetateni[0].poz.z + d.y * r;
}
