#pragma once
// patrule.h - stormtrooperii care patruleaza prin baza (se include in main.cpp, dupa cetateni.h)
// Fiecare patrula are 2 soldati care merg unul dupa altul, dus-intors, pe un traseu din tatooine.h.

const int SOLDATI_PE_PATRULA = 2;
const float VITEZA_PATRULA = 5.0f;
const float DISTANTA_INTRE_SOLDATI = 6.0f;

float drumPatrula[NR_PATRULE];                          // cat a mers primul soldat (creste mereu)
float lungimePatrula[NR_PATRULE];
float unghiSoldat[NR_PATRULE][SOLDATI_PE_PATRULA];      // directia in care priveste fiecare soldat
float ySoldat[NR_PATRULE][SOLDATI_PE_PATRULA];          // inaltimea solului sub fiecare soldat (urmarita cadru cu cadru)

// inaltimea solului sub un personaj care merge: cautam solul cel mult "urcare" deasupra inaltimii de la cadrul trecut,
// ca sa urce pe dune (traseul are puncte rare, linia dreapta dintre ele trece prin nisip), dar sa nu sara pe acoperisuri
float urmaresteSol(float x, float z, float yVechi, float urcare) {
	float y = lume.inaltimeSol(x, z, yVechi + urcare, -1e9f);
	if (y < -1e8f) return yVechi;       // nu e sol sub el: ramane la inaltimea veche
	return y;
}
glm::vec3 pozitieSoldat(int i, int k, glm::vec2& directie);

void initPatrule() {
	for (int i = 0; i < NR_PATRULE; i++) {
		lungimePatrula[i] = lungimeLinie(&punctePatrule[patrule[i].inceput], patrule[i].nrPuncte);
		drumPatrula[i] = patrule[i].circuit ? 29.0f : lungimePatrula[i] * 0.3f * i;   // patrulele nu pornesc toate din capat
		for (int k = 0; k < SOLDATI_PE_PATRULA; k++) {
			unghiSoldat[i][k] = 0.0f;
			glm::vec2 dir;
			glm::vec3 p = pozitieSoldat(i, k, dir);
			// la pornire: afara cautam solul pana la 15 m deasupra traseului; patrula 4 e in coridorul dormitoarelor (are tavan)
			ySoldat[i][k] = urmaresteSol(p.x, p.z, p.y, (i == 4) ? 2.0f : 15.0f);
		}
	}
}

// pozitia soldatului k din patrula i: dus-intors pe traseu; "inapoi" spune daca merge spre inceput
glm::vec3 pozitieSoldat(int i, int k, glm::vec2& directie) {
	float L = lungimePatrula[i];
	// Pe circuit inchis se continua din primul punct, fara intoarcere pe loc.
	float perioada = patrule[i].circuit ? L : 2.0f * L;
	float s = fmodf(std::max(0.0f, drumPatrula[i] - k * DISTANTA_INTRE_SOLDATI), perioada);
	bool inapoi = s > L;
	if (inapoi) s = 2.0f * L - s;                       // la capat se intoarce
	glm::vec3 p = punctPeLinie(&punctePatrule[patrule[i].inceput], patrule[i].nrPuncte, s, directie);
	if (inapoi) directie = -directie;
	return p;
}

void actualizeazaPatrule(float dt) {
	for (int i = 0; i < NR_PATRULE; i++) {
		drumPatrula[i] += VITEZA_PATRULA * dt;
		for (int k = 0; k < SOLDATI_PE_PATRULA; k++) {
			glm::vec2 dir(0.0f, 1.0f);
			pozitieSoldat(i, k, dir);
			// se roteste lin spre directia de mers (la capatul traseului face stanga-imprejur)
			float tinta = glm::degrees(atan2f(dir.x, dir.y));
			float dif = fmodf(tinta - unghiSoldat[i][k] + 540.0f, 360.0f) - 180.0f;
			unghiSoldat[i][k] += glm::clamp(dif, -240.0f * dt, 240.0f * dt);
			// solul de sub el (urca / coboara dunele fara sa intre in nisip)
			glm::vec3 p = pozitieSoldat(i, k, dir);
			ySoldat[i][k] = urmaresteSol(p.x, p.z, ySoldat[i][k], 3.0f);
		}
	}
}

void deseneazaPatrule() {
	if (colectezLume) return;           // se misca, deci nu intra in lumea pentru coliziuni
	for (int i = 0; i < NR_PATRULE; i++) {
		for (int k = 0; k < SOLDATI_PE_PATRULA; k++) {
			glm::vec2 dir;
			glm::vec3 p = pozitieSoldat(i, k, dir);
			p.y = ySoldat[i][k];
			float faza = (drumPatrula[i] - k * DISTANTA_INTRE_SOLDATI) / 6.5f * 2.0f * PI_F;
			Poza poza;
			aplicaMers(poza, faza, 1.0f, 24.0f, 0.0f, 0.35f);   // bratele tin arma, nu se balanseaza
			glm::mat4 oase[NR_OASE];
			calculeazaOase(trooper, poza, oase);
			glm::mat4 model = pozitie(p.x, p.y, p.z, unghiSoldat[i][k]);
			model = glm::scale(model, glm::vec3(0.39f));
			deseneazaPersonaj(trooper, model, oase, false);
		}
	}
}

// ---- AT-ST-urile care merg prin baza (tot dus-intors, mai incet si cu pasi mari) ----
const float VITEZA_ATST = 4.0f, PAS_ATST = 22.0f;
float drumATST[NR_ATST_MERGATOARE], lungimeATST[NR_ATST_MERGATOARE], unghiATST[NR_ATST_MERGATOARE];
float yATST[NR_ATST_MERGATOARE];        // inaltimea solului sub fiecare AT-ST
glm::vec3 pozitieATST(int i, glm::vec2& directie);

void initATST() {
	for (int i = 0; i < NR_ATST_MERGATOARE; i++) {
		lungimeATST[i] = lungimeLinie(&puncteATST[traseeATST[i].inceput], traseeATST[i].nrPuncte);
		drumATST[i] = 0.0f;
		unghiATST[i] = 0.0f;
		glm::vec2 dir;
		glm::vec3 p = pozitieATST(i, dir);
		yATST[i] = urmaresteSol(p.x, p.z, p.y, 15.0f);
	}
}

// pozitia AT-ST-ului i pe traseul lui, dus-intors
glm::vec3 pozitieATST(int i, glm::vec2& directie) {
	float L = lungimeATST[i];
	float s = fmodf(drumATST[i], 2.0f * L);
	bool inapoi = s > L;
	if (inapoi) s = 2.0f * L - s;
	glm::vec3 p = punctPeLinie(&puncteATST[traseeATST[i].inceput], traseeATST[i].nrPuncte, s, directie);
	if (inapoi) directie = -directie;
	return p;
}

void actualizeazaATST(float dt) {
	for (int i = 0; i < NR_ATST_MERGATOARE; i++) {
		glm::vec2 dir(0.0f, 1.0f);
		pozitieATST(i, dir);
		float tinta = glm::degrees(atan2f(dir.x, dir.y));
		float dif = fmodf(tinta - unghiATST[i] + 540.0f, 360.0f) - 180.0f;
		if (fabsf(dif) > 5.0f) unghiATST[i] += glm::clamp(dif, -40.0f * dt, 40.0f * dt);   // la capat se intoarce pe loc
		else { unghiATST[i] += dif; drumATST[i] += VITEZA_ATST * dt; }
		glm::vec3 p = pozitieATST(i, dir);
		yATST[i] = urmaresteSol(p.x, p.z, yATST[i], 3.0f);
	}
}

void deseneazaATST() {
	if (colectezLume) return;
	gps::Model3D& m = *modeleTatooine[ATST];
	for (int i = 0; i < NR_ATST_MERGATOARE; i++) {
		glm::vec2 dir;
		glm::vec3 p = pozitieATST(i, dir);
		p.y = yATST[i];
		Poza poza;
		aplicaMersATST(poza, drumATST[i] / PAS_ATST * 2.0f * PI_F, 14.0f);
		glm::mat4 oase[NR_OASE];
		calculeazaOase(m, poza, oase);
		glm::mat4 model = pozitie(p.x, p.y, p.z, unghiATST[i]);
		deseneazaPersonaj(m, model, oase, false);
	}
}
