#pragma once

const int SOLDATI_PE_PATRULA = 2;
const float VITEZA_PATRULA = 5.0f;
const float DISTANTA_INTRE_SOLDATI = 6.0f;

float drumPatrula[NR_PATRULE];
float lungimePatrula[NR_PATRULE];
float unghiSoldat[NR_PATRULE][SOLDATI_PE_PATRULA];
float ySoldat[NR_PATRULE][SOLDATI_PE_PATRULA];

float urmaresteSol(float x, float z, float yVechi, float urcare) {
	float y = lume.inaltimeSol(x, z, yVechi + urcare, -1e9f);
	if (y < -1e8f) return yVechi;
	return y;
}
glm::vec3 pozitieSoldat(int i, int k, glm::vec2& directie);

void initPatrule() {
	for (int i = 0; i < NR_PATRULE; i++) {
		lungimePatrula[i] = lungimeLinie(&punctePatrule[patrule[i].inceput], patrule[i].nrPuncte);
		drumPatrula[i] = patrule[i].circuit ? 29.0f : lungimePatrula[i] * 0.3f * i;
		for (int k = 0; k < SOLDATI_PE_PATRULA; k++) {
			unghiSoldat[i][k] = 0.0f;
			glm::vec2 dir;
			glm::vec3 p = pozitieSoldat(i, k, dir);
			ySoldat[i][k] = urmaresteSol(p.x, p.z, p.y, (i == 4) ? 2.0f : 15.0f);
		}
	}
}

glm::vec3 pozitieSoldat(int i, int k, glm::vec2& directie) {
	float L = lungimePatrula[i];
	float perioada = patrule[i].circuit ? L : 2.0f * L;
	float s = fmodf(std::max(0.0f, drumPatrula[i] - k * DISTANTA_INTRE_SOLDATI), perioada);
	bool inapoi = s > L;
	if (inapoi) s = 2.0f * L - s;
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
			float tinta = glm::degrees(atan2f(dir.x, dir.y));
			float dif = fmodf(tinta - unghiSoldat[i][k] + 540.0f, 360.0f) - 180.0f;
			unghiSoldat[i][k] += glm::clamp(dif, -240.0f * dt, 240.0f * dt);
			glm::vec3 p = pozitieSoldat(i, k, dir);
			ySoldat[i][k] = urmaresteSol(p.x, p.z, ySoldat[i][k], 3.0f);
		}
	}
}

void deseneazaPatrule() {
	if (colectezLume) return;
	for (int i = 0; i < NR_PATRULE; i++) {
		for (int k = 0; k < SOLDATI_PE_PATRULA; k++) {
			glm::vec2 dir;
			glm::vec3 p = pozitieSoldat(i, k, dir);
			p.y = ySoldat[i][k];
			float faza = (drumPatrula[i] - k * DISTANTA_INTRE_SOLDATI) / 6.5f * 2.0f * PI_F;
			Poza poza;
			aplicaMers(poza, faza, 1.0f, 24.0f, 0.0f, 0.35f);
			glm::mat4 oase[NR_OASE];
			calculeazaOase(trooper, poza, oase);
			glm::mat4 model = pozitie(p.x, p.y, p.z, unghiSoldat[i][k]);
			model = glm::scale(model, glm::vec3(0.39f));
			deseneazaPersonaj(trooper, model, oase, false);
		}
	}
}

const float VITEZA_ATST = 4.0f, PAS_ATST = 22.0f;
float drumATST[NR_ATST_MERGATOARE], lungimeATST[NR_ATST_MERGATOARE], unghiATST[NR_ATST_MERGATOARE];
float yATST[NR_ATST_MERGATOARE];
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
		if (fabsf(dif) > 5.0f) unghiATST[i] += glm::clamp(dif, -40.0f * dt, 40.0f * dt);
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
