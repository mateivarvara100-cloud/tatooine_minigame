#pragma once

struct AnimalMergator { int index; float unghiDrum, lungime; };
const AnimalMergator animaleMergatoare[] = {
	{ 58,  105.0f,  40.0f },
	{ 59,    0.0f,  40.0f },
	{ 60,    0.0f,  40.0f },
	{ 61,   15.0f,  40.0f },
	{ 62,   60.0f,  40.0f },
	{ 63,   15.0f,  40.0f },
	{ 64,   15.0f,  40.0f },
	{ 65,   15.0f,  40.0f },
	{ 66,    0.0f,  40.0f },
	{ 67,   60.0f,  40.0f },
	{ 68,   30.0f,  40.0f },
	{ 69,   15.0f,  40.0f },
	{ 70,   15.0f,  40.0f },
	{ 71,    0.0f,  40.0f },
	{ 72,    0.0f,  40.0f },
};
const int NR_ANIMALE_MERGATOARE = sizeof(animaleMergatoare) / sizeof(animaleMergatoare[0]);
const float VITEZA_EOPIE = 2.5f, PAS_EOPIE = 4.0f;
const float VITEZA_DEWBACK = 2.0f, PAS_DEWBACK = 5.0f;

float drumAnimal[NR_ANIMALE_MERGATOARE];
float unghiAnimal[NR_ANIMALE_MERGATOARE];
float yAnimal[NR_ANIMALE_MERGATOARE];

bool animalMergator(const Plasare& p) {
	for (int i = 0; i < NR_ANIMALE_MERGATOARE; i++)
		if (&p == &locuitoriSat[animaleMergatoare[i].index]) return true;
	return false;
}

glm::vec3 pozitieAnimal(int i, glm::vec2& directie) {
	const AnimalMergator& a = animaleMergatoare[i];
	const Plasare& p = locuitoriSat[a.index];
	float s = fmodf(drumAnimal[i], 2.0f * a.lungime);
	glm::vec2 dus(sinf(glm::radians(a.unghiDrum)), cosf(glm::radians(a.unghiDrum)));
	directie = dus;
	if (s > a.lungime) { s = 2.0f * a.lungime - s; directie = -dus; }
	return glm::vec3(p.x + dus.x * s, p.y, p.z + dus.y * s);
}

void initAnimale() {
	for (int i = 0; i < NR_ANIMALE_MERGATOARE; i++) {
		const Plasare& p = locuitoriSat[animaleMergatoare[i].index];
		drumAnimal[i] = animaleMergatoare[i].lungime * 0.37f * i;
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
		float tinta = glm::degrees(atan2f(dir.x, dir.y));
		float dif = fmodf(tinta - unghiAnimal[i] + 540.0f, 360.0f) - 180.0f;
		if (fabsf(dif) > 3.0f) unghiAnimal[i] += glm::clamp(dif, -45.0f * dt, 45.0f * dt);
		else { unghiAnimal[i] += dif; drumAnimal[i] += (eopie ? VITEZA_EOPIE : VITEZA_DEWBACK) * dt; }
		glm::vec3 p = pozitieAnimal(i, dir);
		yAnimal[i] = urmaresteSol(p.x, p.z, yAnimal[i], 2.0f);
	}
}

void deseneazaAnimale() {
	if (colectezLume) return;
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
