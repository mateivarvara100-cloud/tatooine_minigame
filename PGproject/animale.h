#pragma once
// animale.h - eopie si dewback care merg prin sat (se include in main.cpp, dupa patrule.h)
// Fiecare animal merge dus-intors pe o linie dreapta: pleaca de unde e pus in locuitoriSat, merge "lungime" unitati
// in directia "unghiDrum" si se intoarce. Liniile au fost alese pe zone libere din sat, departe de baza imperiala
// (animalul care statea langa poarta bazei a fost scos din sat).

struct AnimalMergator { int index; float unghiDrum, lungime; };   // index = randul din locuitoriSat
const AnimalMergator animaleMergatoare[] = {
	{ 58,  105.0f,  40.0f },   // eopie 580 -328
	{ 59,    0.0f,  40.0f },   // eopie 1061 -350
	{ 60,    0.0f,  40.0f },   // eopie 1060 -446
	{ 61,   15.0f,  40.0f },   // eopie 843 -175
	{ 62,   60.0f,  40.0f },   // eopie 847 -461
	{ 63,   15.0f,  40.0f },   // eopie 814 -825
	{ 64,   15.0f,  40.0f },   // eopie 639 -576
	{ 65,   15.0f,  40.0f },   // eopie 841 -64
	{ 66,    0.0f,  40.0f },   // dewback 1055 -216
	{ 67,   60.0f,  40.0f },   // dewback 860 -240
	{ 68,   30.0f,  40.0f },   // dewback 846 -716
	{ 69,   15.0f,  40.0f },   // dewback 841 -535
	{ 70,   15.0f,  40.0f },   // dewback 518 -615
	{ 71,    0.0f,  40.0f },   // dewback 860 -222
	{ 72,    0.0f,  40.0f },   // dewback 848 -682
};
const int NR_ANIMALE_MERGATOARE = sizeof(animaleMergatoare) / sizeof(animaleMergatoare[0]);
const float VITEZA_EOPIE = 2.5f, PAS_EOPIE = 4.0f;       // unitati pe secunda, lungimea unui pas complet
const float VITEZA_DEWBACK = 2.0f, PAS_DEWBACK = 5.0f;

float drumAnimal[NR_ANIMALE_MERGATOARE];     // cat a mers (creste mereu)
float unghiAnimal[NR_ANIMALE_MERGATOARE];    // directia in care priveste
float yAnimal[NR_ANIMALE_MERGATOARE];        // inaltimea solului sub el

// animalul din locuitoriSat merge? (atunci nu il mai desenam ca plasare fixa)
bool animalMergator(const Plasare& p) {
	for (int i = 0; i < NR_ANIMALE_MERGATOARE; i++)
		if (&p == &locuitoriSat[animaleMergatoare[i].index]) return true;
	return false;
}

// pozitia animalului i: dus-intors intre locul lui si capatul liniei
glm::vec3 pozitieAnimal(int i, glm::vec2& directie) {
	const AnimalMergator& a = animaleMergatoare[i];
	const Plasare& p = locuitoriSat[a.index];
	float s = fmodf(drumAnimal[i], 2.0f * a.lungime);
	glm::vec2 dus(sinf(glm::radians(a.unghiDrum)), cosf(glm::radians(a.unghiDrum)));
	directie = dus;
	if (s > a.lungime) { s = 2.0f * a.lungime - s; directie = -dus; }   // drumul inapoi
	return glm::vec3(p.x + dus.x * s, p.y, p.z + dus.y * s);
}

void initAnimale() {
	for (int i = 0; i < NR_ANIMALE_MERGATOARE; i++) {
		const Plasare& p = locuitoriSat[animaleMergatoare[i].index];
		drumAnimal[i] = animaleMergatoare[i].lungime * 0.37f * i;    // nu pornesc toate din acelasi loc
		glm::vec2 dir;
		glm::vec3 poz = pozitieAnimal(i, dir);
		unghiAnimal[i] = glm::degrees(atan2f(dir.x, dir.y));
		yAnimal[i] = urmaresteSol(poz.x, poz.z, p.y, 5.0f);
	}
}

void actualizeazaAnimale(float dt) {
	for (int i = 0; i < NR_ANIMALE_MERGATOARE; i++) {
		bool eopie = locuitoriSat[animaleMergatoare[i].index].tip == EOPIE;
		glm::vec2 dir;
		pozitieAnimal(i, dir);
		// la capatul drumului se intoarce pe loc (ca AT-ST-ul), apoi merge mai departe
		float tinta = glm::degrees(atan2f(dir.x, dir.y));
		float dif = fmodf(tinta - unghiAnimal[i] + 540.0f, 360.0f) - 180.0f;
		if (fabsf(dif) > 3.0f) unghiAnimal[i] += glm::clamp(dif, -45.0f * dt, 45.0f * dt);
		else { unghiAnimal[i] += dif; drumAnimal[i] += (eopie ? VITEZA_EOPIE : VITEZA_DEWBACK) * dt; }
		glm::vec3 p = pozitieAnimal(i, dir);
		yAnimal[i] = urmaresteSol(p.x, p.z, yAnimal[i], 2.0f);
	}
}

void deseneazaAnimale() {
	if (colectezLume) return;       // se misca, deci nu intra in lumea pentru coliziuni
	for (int i = 0; i < NR_ANIMALE_MERGATOARE; i++) {
		int tip = locuitoriSat[animaleMergatoare[i].index].tip;
		gps::Model3D& m = *modeleTatooine[tip];
		glm::vec2 dir;
		glm::vec3 p = pozitieAnimal(i, dir);
		p.y = yAnimal[i];
		float pas = (tip == EOPIE) ? PAS_EOPIE : PAS_DEWBACK;
		Poza poza;
		aplicaMersPatruped(poza, drumAnimal[i] / pas * 2.0f * PI_F, (tip == EOPIE) ? 22.0f : 18.0f);
		glm::mat4 oase[NR_OASE];
		calculeazaOase(m, poza, oase);
		glm::mat4 model = pozitie(p.x, p.y, p.z, unghiAnimal[i]);
		deseneazaPersonaj(m, model, oase, false);
	}
}
