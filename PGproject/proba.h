#pragma once
// proba.h - misiunea jucata automat, de trei ori la rand: PGproject --proba [folder pentru poze]
// Proba apasa aceleasi taste ca un jucator si intoarce privirea ca mouse-ul; nu muta personajul si nu schimba misiunea direct.
// Se opreste la primul lucru care nu merge si spune care e.

#include <functional>

bool probaPornita = false;
std::string probaFolder;                      // gol = fara poze
int rezultatProba = 1;                        // 0 = totul a mers

// face() se cheama la fiecare cadru si intoarce true cand pasul e gata
struct PasProba { std::string nume; std::function<bool()> face; float limita; };
std::vector<PasProba> pasiProba;
size_t pasulProbei = 0;
float timpPasProba = 0.0f;
bool probaPicata = false;
std::string pozaCeruta;

void adaugaPas(const std::string& nume, std::function<bool()> face, float limita = 5.0f) { pasiProba.push_back({ nume, face, limita }); }

void apasaTasta(int tasta, int actiune) { keyboardCallback(glWindow, tasta, 0, actiune, 0); }

void tasta(const std::string& nume, int cod, float secunde = 0.05f) {
	adaugaPas(nume, [cod, secunde]() {
		if (timpPasProba == 0.0f) apasaTasta(cod, GLFW_PRESS);
		if (timpPasProba < secunde) return false;
		apasaTasta(cod, GLFW_RELEASE);
		return true;
	}, secunde + 1.0f);
}

void verifica(const std::string& nume, std::function<bool()> conditie) {
	adaugaPas(nume, [conditie]() { if (!conditie()) probaPicata = true; return true; });
}

void poza(const std::string& nume) { adaugaPas("poza " + nume, [nume]() { pozaCeruta = nume; return true; }); }

// roteste privirea spre punct cu cel mult atatea grade pe cadru; true = a ajuns
bool intoarcePrivirea(glm::vec3 punct, float pas) {
	const glm::vec3 d = punct - ochiiJucatorului();
	const float unghi = fmodf(glm::degrees(atan2f(d.x, d.z)) - jucUnghi + 900.0f, 360.0f) - 180.0f;
	const float inclinare = glm::degrees(atan2f(d.y, glm::length(glm::vec2(d.x, d.z)))) - jucPitch;
	jucUnghi += glm::clamp(unghi, -pas, pas);
	jucPitch += glm::clamp(inclinare, -pas, pas);
	return fabsf(unghi) < 1.0f && fabsf(inclinare) < 1.0f;
}

void priveste(const std::string& nume, std::function<glm::vec3()> punct) {
	adaugaPas(nume, [punct]() { return intoarcePrivirea(punct(), 4.0f); });
}

void mergi(float x, float z, bool alearga = true, float raza = 2.5f) {
	char nume[64];
	snprintf(nume, sizeof(nume), "drum spre (%.0f, %.0f)", x, z);
	adaugaPas(nume, [=]() {
		glm::vec3 punct(x, ochiiJucatorului().y, z);
		const bool ajuns = glm::length(glm::vec2(x - jucPoz.x, z - jucPoz.z)) < raza;
		intoarcePrivirea(punct, 8.0f);
		pressedKeys[GLFW_KEY_W] = !ajuns;
		pressedKeys[GLFW_KEY_LEFT_SHIFT] = !ajuns && alearga;
		return ajuns;
	}, 25.0f);
}

const glm::vec2 DRUM_PROBA[] = {   // poarta -> piata, pe drumurile satului
	{ 392.0f, -330.0f }, { 404.0f, -342.0f }, { 422.0f, -359.0f }, { 472.0f, -351.0f }, { 477.0f, -410.0f }, { 489.0f, -468.0f },
	{ 489.0f, -528.0f }, { 492.0f, -588.0f }, { 560.0f, -603.0f }, { 600.0f, -596.0f },
};
const int NR_DRUM_PROBA = sizeof(DRUM_PROBA) / sizeof(DRUM_PROBA[0]);

void rundaIncepe(const std::string& r) {
	verifica(r + ": runda porneste de la zero", []() {
		return stareJoc == IN_JOC && modMisiune && misiune.etapa() == Etapa::Curier && misiune.timp() < 0.2 && misiune.focuri() == 0 &&
			!dialog && progresReleu == 0.0f && !peSpeeder && focuri.empty() && glm::distance(speedere[0], SPEEDERE_START[0]) < 0.01f &&
			glm::distance(glm::vec2(jucPoz.x, jucPoz.z), glm::vec2(START_JUCATOR.x, START_JUCATOR.z)) < 0.01f;
	});
	mergi(360.0f, -331.0f, false, 1.5f);
	adaugaPas(r + ": curierul ajunge la poarta", []() { return cetateni[0].stare == LA_POARTA && cetateni[0].mainiSus > 0.95f; }, 15.0f);
	priveste(r + ": privirea spre curier", []() { return cetateni[0].poz + glm::vec3(0.0f, 4.2f, 0.0f); });
	verifica(r + ": E arata curierul", []() { return tinta.tip == TINTA_CURIER; });
	if (r == "runda 1") poza("curier");
	tasta(r + ": E", GLFW_KEY_E);
	verifica(r + ": dialogul s-a deschis", []() { return dialog == &dialogCurier; });
	for (int i = 0; i < 3; i++) {
		adaugaPas(r + ": replica apare", []() { return dialog && litereAfisate >= (float)strlen(tx(dialog->replici[replica].text)); });
		if (r == "runda 1") poza("dialog" + std::to_string(i + 1));
		tasta(r + ": E mai departe", GLFW_KEY_E);
	}
	verifica(r + ": obiectivul e releul", []() { return !dialog && misiune.etapa() == Etapa::Releu; });
	if (r == "runda 1") poza("obiectiv_releu");
}

void iaMemoria(const std::string& r) {
	const glm::vec3 fata = glm::vec3(matriceReleu() * glm::vec4(0.0f, 0.0f, 6.5f, 1.0f));
	mergi(fata.x, fata.z, false, 1.0f);
	priveste(r + ": privirea spre releu", []() { return glm::vec3(matriceReleu() * glm::vec4(0.0f, 3.4f, 1.6f, 1.0f)); });
	verifica(r + ": E arata releul", []() { return tinta.tip == TINTA_RELEU; });
	if (r == "runda 1") {
		tasta(r + ": E apasat prea scurt", GLFW_KEY_E, 0.4f);
		verifica(r + ": memoria e inca in releu", []() { return misiune.etapa() == Etapa::Releu && progresReleu == 0.0f; });
	}
	adaugaPas(r + ": E tinut apasat", [r]() {
		if (timpPasProba == 0.0f) apasaTasta(GLFW_KEY_E, GLFW_PRESS);
		if (r == "runda 1" && progresReleu > 0.6f && progresReleu < 0.62f) pozaCeruta = "releu";
		if (timpPasProba < 2.5f) return false;           // mai mult decat trebuie: memoria se ia o singura data
		apasaTasta(GLFW_KEY_E, GLFW_RELEASE);
		return true;
	});
	verifica(r + ": obiectivul e predarea", []() { return misiune.etapa() == Etapa::Predare && progresReleu == 0.0f; });
	if (r == "runda 1") poza("memorie_luata");
}

void preda(const std::string& r) {
	mergi(362.0f, -329.0f, false, 1.5f);
	priveste(r + ": privirea spre ofiter", []() { return OFITER_POZ + glm::vec3(0.0f, 4.6f, 0.0f); });
	verifica(r + ": E arata ofiterul", []() { return tinta.tip == TINTA_OFITER; });
	if (r == "runda 1") poza("ofiter");
	tasta(r + ": E", GLFW_KEY_E);
	for (int i = 0; i < 2; i++) {
		tasta(r + ": E arata tot textul", GLFW_KEY_E);
		tasta(r + ": E mai departe", GLFW_KEY_E);
	}
	verifica(r + ": misiune indeplinita", []() { return stareJoc == VICTORIE && misiune.terminata() && misiune.timp() > 5.0; });
	adaugaPas(r + ": ecranul de rezultat", []() {
		if (timpEcran < 0.5f) return false;
		printf("   timp %s, %s\n", scrieTimp(misiune.timp()).c_str(), misiune.cuSpeeder() ? "cu speederul" : "pe jos");
		return true;
	});
}

void scrieProba() {
	adaugaPas("meniul de start", []() { return stareJoc == MENIU && timpEcran > 1.0f; });
	verifica("jocul porneste in engleza", []() { return limba == 1; });
	poza("meniu");
	tasta("Enter: incepe misiunea", GLFW_KEY_ENTER);

	// runda 1: pe jos, dus-intors
	rundaIncepe("runda 1");
	for (int i = 0; i < NR_DRUM_PROBA; i++) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
	poza("spre_piata");
	iaMemoria("runda 1");
	for (int i = NR_DRUM_PROBA - 1; i >= 0; i--) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
	poza("spre_poarta");
	preda("runda 1");
	poza("rezultat");
	tasta("Enter: joaca din nou", GLFW_KEY_ENTER);

	// runda 2: pauza pe drum si tastele care nu au voie sa strice misiunea
	rundaIncepe("runda 2");
	for (int i = 0; i < 4; i++) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
	for (int cod : { GLFW_KEY_Q, GLFW_KEY_C, GLFW_KEY_TAB, GLFW_KEY_2, GLFW_KEY_F, GLFW_KEY_I })
		tasta("tasta de explorare in misiune", cod);
	verifica("tastele de explorare nu fac nimic in misiune", []() {
		return modJucator && !turOn && iluminareOn && !ceataOn && modPoligon == GL_FILL && misiune.etapa() == Etapa::Releu;
	});
	tasta("Esc: pauza", GLFW_KEY_ESCAPE);
	static double timpInainte;
	static glm::vec3 pozInainte, cetateanInainte;
	adaugaPas("pauza opreste lumea", []() {
		if (timpPasProba == 0.0f) { timpInainte = misiune.timp(); pozInainte = jucPoz; cetateanInainte = cetateni[5].poz; }
		if (timpPasProba < 2.0f) return false;
		if (stareJoc != PAUZA || misiune.timp() != timpInainte || jucPoz != pozInainte || cetateni[5].poz != cetateanInainte) probaPicata = true;
		return true;
	});
	poza("pauza");
	tasta("Enter: continua", GLFW_KEY_ENTER);
	verifica("jocul continua dupa pauza", []() { return stareJoc == IN_JOC && misiune.etapa() == Etapa::Releu; });
	for (int i = 4; i < NR_DRUM_PROBA; i++) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
	iaMemoria("runda 2");

	// restart la jumatatea misiunii, apoi runda 3 cu speederul
	tasta("Esc: pauza", GLFW_KEY_ESCAPE);
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: reia misiunea", GLFW_KEY_ENTER);
	rundaIncepe("runda 3");
	mergi(350.0f, -331.0f, false, 1.5f);
	mergi(348.0f, -304.0f, false, 1.5f);
	tasta("B: urca pe speeder", GLFW_KEY_B);
	verifica("jucatorul e pe speeder", []() { return peSpeeder; });
	mergi(352.0f, -331.0f, false, 6.0f);
	for (int i = 0; i < NR_DRUM_PROBA; i++) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y, false, 9.0f);
	poza("speeder");
	adaugaPas("speederul se opreste", []() { return fabsf(speederViteza) < 1.0f; }, 10.0f);
	tasta("B: coboara", GLFW_KEY_B);
	iaMemoria("runda 3");
	for (int i = NR_DRUM_PROBA - 1; i >= 0; i--) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
	preda("runda 3");
	verifica("rezultatul tine minte speederul", []() { return misiune.cuSpeeder(); });

	// limba, explorare, inapoi la meniu
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: explorare libera", GLFW_KEY_ENTER);
	verifica("explorarea nu are misiune", []() { return stareJoc == IN_JOC && !modMisiune; });
	adaugaPas("explorare", []() { return timpEcran > 1.0f; });
	poza("explorare");
	tasta("Esc: pauza", GLFW_KEY_ESCAPE);
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: meniul principal", GLFW_KEY_ENTER);
	verifica("inapoi in meniu", []() { return stareJoc == MENIU && !modJucator; });
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: limba", GLFW_KEY_ENTER);
	verifica("textele sunt in romana", []() { return limba == 0; });
	adaugaPas("meniul in romana", []() { return timpEcran > 1.0f; });
	poza("meniu_ro");
}

// inainte de fiecare cadru
void pasProba() {
	if (pasiProba.empty()) scrieProba();
	if (pasulProbei >= pasiProba.size()) return;
	PasProba& p = pasiProba[pasulProbei];
	const bool gata = p.face();
	timpPasProba += (float)frameTime;
	if (!probaPicata && !gata && timpPasProba <= p.limita) return;
	if (!gata) probaPicata = true;                   // a depasit timpul
	if (probaPicata) {
		printf("PROBA PICATA la: %s (jucator %.1f %.1f %.1f, etapa %d, ecran %d)\n", p.nume.c_str(), jucPoz.x, jucPoz.y, jucPoz.z, (int)misiune.etapa(), (int)stareJoc);
		pozaCeruta = "picat";
	}
	else printf("ok   %s\n", p.nume.c_str());
	timpPasProba = 0.0f;
	pasulProbei++;
	if (!probaPicata && pasulProbei < pasiProba.size()) return;
	if (!probaPicata) { printf("PROBA A MERS: %d pasi\n", (int)pasiProba.size()); rezultatProba = 0; }
	glfwSetWindowShouldClose(glWindow, GLFW_TRUE);
	pasulProbei = pasiProba.size();
}

// dupa ce cadrul e desenat
void pozaProbei() {
	if (pozaCeruta.empty()) return;
	if (!probaFolder.empty()) {
		std::filesystem::create_directories(probaFolder);
		salveazaCadrul(probaFolder + "/" + pozaCeruta + ".png", retina_width, retina_height);
	}
	pozaCeruta.clear();
}
