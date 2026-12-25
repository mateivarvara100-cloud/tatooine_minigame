#pragma once

// TARABA este copertina, iar CORT este masa de sub ea.
// Indicii vin din cladiriSat si locuitoriSat. Folosim 28 de locuitori
// din cele cinci piete si inca 4 copii pentru cele 16 perechi.
struct Negociere {
	int copertina, vanzator, client;
	float yVanzator, yMasa, yClient;  // inaltimi masurate separat pe pavajul inclinat
};

const Negociere negocieri[] = {
	{  4, 37, 24,  4.301f,  4.051f,  4.170f },
	{  5, 36, 52,  2.881f,  2.796f,  2.993f },
	{  8,  0, 38,  3.968f,  3.813f,  3.907f },
	{  9, 32,  1,  4.732f,  4.511f,  4.536f },
	{ 13,  4, 53,  2.522f,  2.453f,  2.504f },
	{ 14, 39, 25,  2.500f,  2.460f,  2.500f },
	{ 17, 20,  5,  2.227f,  2.208f,  2.295f },
	{ 19, 54, 26,  5.712f,  5.586f,  5.783f },
	{ 20, 10, 40,  6.781f,  6.593f,  6.688f },
	{ 23,  9, 52,  5.209f,  5.195f,  5.418f },
	{ 25, 41, 12, 12.098f, 11.930f, 12.108f },
	{ 26, 13, 55, 12.858f, 12.705f, 12.758f },
	{ 29, 44, 27, 11.162f, 11.054f, 11.354f },
	{ 31, 42, 28, 10.508f, 10.263f, 10.413f },
	{ 32, 56,  0, 11.465f, 11.202f, 11.205f },
	{ 35, 27,  1,  9.017f,  8.945f,  9.314f }
};
const int NR_NEGOCIERI = sizeof(negocieri) / sizeof(negocieri[0]);
const int corturiMutate[6] = { 6, 10, 15, 21, 27, 33 };   // mesele vechi din cladiriSat (inlocuite de cele din piete)

// Omit pozitiile vechi inclusiv la construirea coliziunilor.
bool mutatLaPiata(const Plasare& p) {
	if (p.tip == CORT) {
		for (int i = 0; i < 6; i++)
			if (&p == &cladiriSat[corturiMutate[i]]) return true;
	}
	if (p.tip == RODIAN || p.tip == TWILEK_F || p.tip == TWILEK_M || p.tip == JAWA) {
		for (int i = 0; i < NR_NEGOCIERI; i++)
			if (&p == &locuitoriSat[negocieri[i].vanzator] || &p == &locuitoriSat[negocieri[i].client]) return true;
	}
	return false;
}

void deseneazaPiete() {
	float t = (float)glfwGetTime();
	for (int i = 0; i < NR_NEGOCIERI; i++) {
		const Negociere& n = negocieri[i];
		const Plasare& a = cladiriSat[n.copertina];
		// Lucram in sistemul copertinei. Axa +Z arata spre centrul pietei.
		glm::mat4 baza = glm::translate(glm::mat4(1.0f), glm::vec3(a.x, 0.0f, a.z));
		baza = glm::rotate(baza, glm::radians(a.unghi), glm::vec3(0, 1, 0));
		int vanzator = locuitoriSat[n.vanzator].tip, client = locuitoriSat[n.client].tip;
		float scaraY = (vanzator == JAWA || client == JAWA) ? 0.61f : 0.80f;
		glm::mat4 masa = glm::translate(baza, glm::vec3(0, n.yMasa, 0));
		deseneaza(cort, glm::scale(masa, glm::vec3(0.90f, scaraY, 0.58f)), true);

		// Vasul de pe masa este marfa pe care o negociaza.
		if (!colectezLume && !pasUmbraActiv) {
			glm::mat4 vas = glm::translate(masa, glm::vec3(0, 3.37f * scaraY, 0));
			deseneaza(paharCantina, glm::scale(vas, glm::vec3(1.8f)));
		}

		// Partenerii stau usor in diagonala si se privesc peste masa.
		float lateral = n.copertina % 2 ? 0.42f : -0.42f;
		float faza = t * (0.85f + 0.07f * (n.copertina % 5)) + n.copertina * 2.3f;
		for (int parte = -1; parte <= 1; parte += 2) {   // -1 = vanzatorul, 1 = clientul
			int tip = parte < 0 ? vanzator : client;
			float y = parte < 0 ? n.yVanzator : n.yClient;
			glm::mat4 m = glm::translate(baza, glm::vec3(parte * lateral, y, parte * 2.25f));
			float unghi = atan2f(lateral, 2.25f) + (parte > 0 ? PI_F : 0.0f);
			m = glm::rotate(m, unghi, glm::vec3(0, 1, 0));
			gps::Model3D& om = *modeleTatooine[tip];
			if (colectezLume) { adaugaCilindruPersonaj(om, m); continue; }
			if (!vizibil(om, m)) continue;  // evitam calculul oaselor in afara imaginii

			// Pe o jumatate de ciclu vorbeste vanzatorul, pe cealalta raspunde clientul.
			float rand = parte * sinf(faza);
			float gest = std::max(0.0f, rand);
			float asculta = std::max(0.0f, -rand);
			Poza p;
			int brat = parte < 0 ? OS_BRAT_DR : OS_BRAT_ST;
			p.rot[brat].x = -32.0f * gest;
			p.rot[brat + 1].x = -(56.0f + 12.0f * sinf(5.0f * faza)) * gest;
			p.rot[brat + 1].y = -parte * 22.0f * gest;
			p.rot[OS_CORP].y = -parte * 7.0f * gest;
			p.rot[OS_CAP].x = 7.0f * asculta * sinf(4.0f * faza);
			if (vanzator == JAWA || client == JAWA)
				p.rot[OS_CAP].x += tip == JAWA ? -20.0f : 20.0f;
			p.rot[OS_CAP].y = parte > 0 ? 10.0f * asculta * sinf(6.0f * faza) : 0.0f;
			glm::mat4 oase[NR_OASE];
			calculeazaOase(om, p, oase);
			deseneazaPersonaj(om, m, oase, true);
		}
	}
}
