#pragma once

#include <fstream>
#include <functional>

bool probaPornita = false;
std::string probaFolder;
int rezultatProba = 1;
float cadreProba = 60.0f;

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

bool intoarcePrivirea(glm::vec3 punct, float pas) {
	const glm::vec3 d = punct - ochiiJucatorului();
	const float unghi = fmodf(glm::degrees(atan2f(d.x, d.z)) - jucUnghi + 900.0f, 360.0f) - 180.0f;
	const float inclinare = glm::degrees(atan2f(d.y, glm::length(glm::vec2(d.x, d.z)))) - jucPitch;
	pas *= 60.0f / cadreProba;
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

const glm::vec2 DRUM_PROBA[] = {
	{ 392.0f, -330.0f }, { 404.0f, -342.0f }, { 422.0f, -359.0f }, { 472.0f, -351.0f }, { 477.0f, -410.0f }, { 489.0f, -468.0f },
	{ 489.0f, -528.0f }, { 492.0f, -588.0f }, { 560.0f, -603.0f }, { 600.0f, -596.0f },
};
const int NR_DRUM_PROBA = sizeof(DRUM_PROBA) / sizeof(DRUM_PROBA[0]);
const int USA_CANTINEI = NR_USI_SAT - 1;

void elibereazaTastele() {
	for (int cod : { GLFW_KEY_W, GLFW_KEY_A, GLFW_KEY_S, GLFW_KEY_D, GLFW_KEY_LEFT_SHIFT }) pressedKeys[cod] = false;
}

bool mergiPeDrum(glm::vec2 tinta, bool alearga, float raza, bool cuPrivirea = true) {
	static std::vector<glm::vec2> drum;
	static size_t pas = 0;
	static glm::vec2 tintaVeche(0.0f), locVechi(0.0f);
	static float laLoc = 0.0f, ocolire = 0.0f;
	static bool inDreapta = false;
	const glm::vec2 aici(jucPoz.x, jucPoz.z);
	if (timpPasProba == 0.0f) { laLoc = ocolire = 0.0f; locVechi = aici; }
	laLoc += (float)frameTime;
	if (glm::distance(aici, locVechi) > 2.0f) { laLoc = 0.0f; locVechi = aici; }
	if (laLoc > 0.8f) { laLoc = 0.0f; ocolire = 0.5f; inDreapta = !inDreapta; }
	const bool ocoleste = ocolire > 0.0f;
	ocolire -= (float)frameTime;
	if (timpPasProba == 0.0f || ocoleste || glm::distance(tinta, tintaVeche) > 6.0f) { drum = hartaPietei.drum(aici, tinta); pas = 0; tintaVeche = tinta; }
	pressedKeys[GLFW_KEY_S] = ocoleste;
	pressedKeys[GLFW_KEY_A] = ocoleste && !inDreapta;
	pressedKeys[GLFW_KEY_D] = ocoleste && inDreapta;
	if (ocoleste) { pressedKeys[GLFW_KEY_W] = pressedKeys[GLFW_KEY_LEFT_SHIFT] = false; return false; }
	while (pas < drum.size() && glm::distance(aici, drum[pas]) < (pas + 1 < drum.size() ? 3.0f : raza)) pas++;
	const bool ajuns = pas >= drum.size() || glm::distance(aici, tinta) < raza;
	if (!ajuns && cuPrivirea) intoarcePrivirea(glm::vec3(drum[pas].x, ochiiJucatorului().y, drum[pas].y), 10.0f);
	pressedKeys[GLFW_KEY_W] = !ajuns;
	pressedKeys[GLFW_KEY_LEFT_SHIFT] = !ajuns && alearga;
	return ajuns;
}

void mergiLa(const std::string& nume, glm::vec2 tinta, bool alearga, float raza = 1.5f) {
	adaugaPas(nume, [=]() { return mergiPeDrum(tinta, alearga, raza); }, 60.0f);
}

int droidulApropiat(float departe, bool vizibil) {
	int cel = -1;
	for (int i = 0; i < (int)santinele.size(); i++) {
		const float d = glm::distance(santinele[i].poz(), ochiiJucatorului());
		if (!santinele[i].activa() || d > departe || (vizibil && !vedereLibera(ochiiJucatorului(), santinele[i].poz()))) continue;
		departe = d;
		cel = i;
	}
	return cel;
}

bool trageIn(int i) {
	const Santinela& s = santinele[i];
	const float d = glm::distance(s.poz(), ochiiJucatorului());
	intoarcePrivirea(s.poz() + s.viteza() * (d / VITEZA_TRASOR), 7.0f);
	const bool pe = glm::dot(directiaPrivirii(), glm::normalize(s.poz() - ochiiJucatorului())) > cosf(atanf(0.9f / d));
	if (pe && arma.poateTrage() && arma.caldura() < 0.85f) butonMouse(glWindow, GLFW_MOUSE_BUTTON_LEFT, GLFW_PRESS, 0);
	const bool stanga = fmodf(timpPasProba, 1.6f) < 0.8f;
	pressedKeys[GLFW_KEY_W] = pressedKeys[GLFW_KEY_LEFT_SHIFT] = false;
	pressedKeys[GLFW_KEY_A] = stanga;
	pressedKeys[GLFW_KEY_D] = !stanga;
	return pe;
}

void rundaIncepe(const std::string& r) {
	verifica(r + ": runda porneste de la zero", []() {
		if (stareJoc != IN_JOC || !modMisiune || dialog || progresReleu != 0.0f || peSpeeder || !trasoare.empty() || !proiectile.empty()) return false;
		if (santinele.size() != 3 || santineleActive() != 3 || viata.puncte() != Viata::PLINA || arma.caldura() != 0.0f || valVanatori != 0) return false;
		return misiune.etapa() == Etapa::Curier && misiune.timp() < 0.2 && misiune.focuri() == 0 && !misiune.alarma() && !misiune.areCodul() && !misiune.reteaOprita() &&
			glm::distance(speedere[0], SPEEDERE_START[0]) < 0.01f && glm::distance(glm::vec2(jucPoz.x, jucPoz.z), glm::vec2(START_JUCATOR.x, START_JUCATOR.z)) < 0.01f;
	});
	mergi(360.0f, -331.0f, false, 1.5f);
	adaugaPas(r + ": curierul ajunge la poarta", []() { return cetateni[0].stare == LA_POARTA && cetateni[0].mainiSus > 0.95f; }, 15.0f);
	priveste(r + ": privirea spre curier", []() { return cetateni[0].poz + glm::vec3(0.0f, 4.2f, 0.0f); });
	verifica(r + ": E arata curierul", []() { return tinta.tip == TINTA_CURIER; });
	if (r == "furis") poza("curier");
	tasta(r + ": E", GLFW_KEY_E);
	verifica(r + ": dialogul s-a deschis", []() { return dialog == &dialogCurier; });
	for (int i = 0; i < dialogCurier.nr; i++) {
		adaugaPas(r + ": replica apare", []() { return dialog && litereAfisate >= (float)strlen(tx(dialog->replici[replica].text)); });
		if (r == "furis") poza("dialog" + std::to_string(i + 1));
		tasta(r + ": E mai departe", GLFW_KEY_E);
	}
	verifica(r + ": obiectivul e releul", []() { return !dialog && misiune.etapa() == Etapa::Releu && !misiune.releulELiber(); });
	if (r == "furis") poza("obiectiv_releu");
}

void iaCodul(const std::string& r) {
	mergi(490.0f, -337.0f, true, 1.5f);
	priveste(r + ": privirea spre usa cantinei", []() { return glm::vec3(489.94f, 6.0f, -348.6f); });
	if (r == "furis") verifica("usa inchisa opreste focul", []() {
		const Lovitura l = trageRaza(ochiiJucatorului(), glm::vec3(0.0f, 0.0f, -1.0f), 30.0f, 0);
		return usaSatDeschidere[USA_CANTINEI] == 0.0f && l.ce == L_USA && !vedereLibera(ochiiJucatorului(), glm::vec3(490.0f, 6.0f, -362.0f));
	});
	adaugaPas(r + ": deschide usa", []() {
		if (timpPasProba == 0.0f && !usaSatDeschisa[USA_CANTINEI]) apasaTasta(GLFW_KEY_E, GLFW_PRESS);
		if (timpPasProba > 0.1f) apasaTasta(GLFW_KEY_E, GLFW_RELEASE);
		return usaSatDeschidere[USA_CANTINEI] == 1.0f;
	}, 3.0f);
	if (r == "furis") verifica("prin usa deschisa focul trece", []() {
		return trageRaza(ochiiJucatorului(), glm::vec3(0.0f, 0.0f, -1.0f), 25.0f, 0).ce == L_NIMIC && vedereLibera(ochiiJucatorului(), glm::vec3(490.0f, 6.0f, -362.0f));
	});
	mergi(490.0f, -353.0f, false, 1.5f);
	mergi(490.0f, -366.0f, false, 1.5f);
	mergi(519.5f, -366.0f, false, 1.5f);
	adaugaPas(r + ": niciun droid pe urme", []() { return !esteAtacat(); }, 40.0f);
	priveste(r + ": privirea spre barman", []() { return BARMAN_CAP; });
	verifica(r + ": E arata barmanul", []() { return tinta.tip == TINTA_BARMAN; });
	if (r == "furis") poza("barman");
	tasta(r + ": E", GLFW_KEY_E);
	verifica(r + ": barmanul vorbeste", []() { return dialog == &dialogBarman; });
	for (int i = 0; i < dialogBarman.nr; i++) {
		adaugaPas(r + ": replica apare", []() { return dialog && litereAfisate >= (float)strlen(tx(dialog->replici[replica].text)); });
		if (r == "furis") poza("barman_dialog" + std::to_string(i + 1));
		tasta(r + ": E mai departe", GLFW_KEY_E);
	}
	verifica(r + ": am codul", []() { return !dialog && misiune.areCodul() && !misiune.reteaOprita(); });
	mergi(490.0f, -366.0f, false, 1.5f);
	mergi(490.0f, -353.0f, false, 1.5f);
	mergi(490.0f, -338.0f, false, 1.5f);
	mergi(472.0f, -345.0f);
}

const std::vector<glm::vec2> OCOLUL_PANOULUI = { { 480.0f, -640.0f }, { 500.0f, -725.0f }, { 575.0f, -725.0f }, { 613.0f, -712.0f }, { 613.0f, -689.5f } };

bool ocolulELiber(float asteptare) {
	std::vector<glm::vec2> drum = { glm::vec2(jucPoz.x, jucPoz.z) };
	for (const glm::vec2& p : OCOLUL_PANOULUI)
		for (const glm::vec2& q : hartaPietei.drum(drum.back(), p)) drum.push_back(q);
	std::vector<Santinela> viitor = santinele;
	std::vector<EvenimentSantinela> evenimente;
	Imprejurimi lumea;
	lumea.harta = &hartaPietei;
	lumea.seVede = vedereLibera;
	lumea.jucator = jucPoz;
	const float dt = 1.0f / 30.0f;
	size_t pas = 0;
	for (float t = 0.0f, laPanou = 0.0f; laPanou < 3.0f; t += dt) {
		glm::vec2 aici(lumea.jucator.x, lumea.jucator.z);
		float rest = t < asteptare ? 0.0f : JUC_VITEZA * dt;
		while (rest > 0.0f && pas < drum.size()) {
			const float d = glm::distance(aici, drum[pas]);
			if (d > rest) { aici += (drum[pas] - aici) * (rest / d); break; }
			rest -= d;
			aici = drum[pas++];
		}
		if (pas >= drum.size()) laPanou += dt;
		lumea.jucator = glm::vec3(aici.x, hartaPietei.sol(aici), aici.y);
		for (Santinela& s : viitor) {
			s.actualizeaza(dt, lumea, evenimente);
			if (s.stare() != StareSantinela::Patrula) return false;
		}
	}
	return true;
}

void oprestePanoul(const std::string& r) {
	const bool furis = r == "furis";
	for (const glm::vec2& p : { glm::vec2(477.0f, -410.0f), glm::vec2(489.0f, -468.0f), glm::vec2(489.0f, -528.0f) }) mergi(p.x, p.y);
	if (furis) adaugaPas(r + ": astept sa treaca patrula", []() {
		static float urmatoarea;
		if (timpPasProba == 0.0f) urmatoarea = 0.0f;
		if (timpPasProba < urmatoarea) return false;
		urmatoarea = timpPasProba + 0.5f;
		return ocolulELiber(0.0f) && ocolulELiber(1.0f) && ocolulELiber(2.0f);
	}, 120.0f);
	for (const glm::vec2& p : OCOLUL_PANOULUI) mergiLa(r + ": pe ocolite spre panou", p, !furis);
	priveste(r + ": privirea spre panou", []() { return ECRANUL_PANOULUI; });
	verifica(r + ": E arata panoul", []() { return tinta.tip == TINTA_PANOU; });
	if (furis) poza("panou");
	adaugaPas(r + ": E tinut la panou", [furis]() {
		if (timpPasProba == 0.0f) apasaTasta(GLFW_KEY_E, GLFW_PRESS);
		if (furis && progresPanou > 0.6f && progresPanou < 0.62f) pozaCeruta = "panou_progres";
		if (timpPasProba < 1.8f) return false;
		apasaTasta(GLFW_KEY_E, GLFW_RELEASE);
		return true;
	});
	verifica(r + ": reteaua e oprita", []() { return misiune.reteaOprita() && santineleActive() == 0; });
	if (furis) poza("retea_oprita");
}

void iaMemoria(const std::string& r) {
	const glm::vec3 fata = glm::vec3(matriceReleu() * glm::vec4(0.0f, 0.0f, 6.5f, 1.0f));
	mergiLa(r + ": spre releu", glm::vec2(fata.x, fata.z), true, 3.0f);
	mergi(fata.x, fata.z, false, 1.0f);
	priveste(r + ": privirea spre releu", []() { return glm::vec3(matriceReleu() * glm::vec4(0.0f, 3.4f, 1.6f, 1.0f)); });
	verifica(r + ": E arata releul", []() { return tinta.tip == TINTA_RELEU && misiune.releulELiber(); });
	if (r == "furis") {
		tasta(r + ": E apasat prea scurt", GLFW_KEY_E, 0.4f);
		verifica(r + ": memoria e inca in releu", []() { return misiune.etapa() == Etapa::Releu && progresReleu == 0.0f; });
	}
	adaugaPas(r + ": E tinut apasat", [r]() {
		if (timpPasProba == 0.0f) apasaTasta(GLFW_KEY_E, GLFW_PRESS);
		if (r == "furis" && progresReleu > 0.6f && progresReleu < 0.62f) pozaCeruta = "releu";
		if (timpPasProba < 1.4f) return false;
		apasaTasta(GLFW_KEY_E, GLFW_RELEASE);
		return true;
	});
	verifica(r + ": obiectivul e predarea", []() { return misiune.etapa() == Etapa::Predare && progresReleu == 0.0f; });
}

void preda(const std::string& r) {
	mergi(362.0f, -329.0f, false, 1.5f);
	adaugaPas(r + ": niciun droid la poarta", []() { return !esteAtacat(); }, 25.0f);
	priveste(r + ": privirea spre ofiter", []() { return OFITER_POZ + glm::vec3(0.0f, 4.6f, 0.0f); });
	verifica(r + ": E arata ofiterul", []() { return tinta.tip == TINTA_OFITER; });
	if (r == "furis") poza("ofiter");
	tasta(r + ": E", GLFW_KEY_E);
	for (int i = 0; i < 2; i++) {
		tasta(r + ": E arata tot textul", GLFW_KEY_E);
		tasta(r + ": E mai departe", GLFW_KEY_E);
	}
	verifica(r + ": misiune indeplinita", []() { return stareJoc == VICTORIE && misiune.terminata() && misiune.timp() > 5.0; });
	adaugaPas(r + ": ecranul de rezultat", []() {
		if (timpEcran < 0.5f) return false;
		printf("   timp %s, %s, focuri %d, nimerite %d, droizi %d, alarma %d, viata %.0f\n", scrieTimp(misiune.timp()).c_str(),
			misiune.cuSpeeder() ? "cu speederul" : "pe jos", misiune.focuri(), misiune.nimerite(), misiune.doborate(), misiune.alarma(), viata.puncte());
		return true;
	});
}

void probaFuris() {
	const std::string r = "furis";
	rundaIncepe(r);
	verifica("usa glisanta opreste focul doar inchisa", []() {
		for (int i = 0; i < NR_USI_IMPERIALE; i++) {
			if (!usiImperiale[i].seDeschide) continue;
			const glm::mat4 m = matriceUsa(i);
			const glm::vec3 fata = glm::normalize(glm::vec3(m[2])), o = glm::vec3(m * glm::vec4(0.02f, 0.5f, 0.0f, 1.0f)) + fata * 4.0f;
			const float veche = usaDeschidere[i];
			glm::vec3 n;
			float t = 8.0f;
			usaDeschidere[i] = 0.0f;
			const bool inchisa = razaUsi(o, -fata, t, n);
			usaDeschidere[i] = 1.0f;
			t = 8.0f;
			const bool deschisa = razaUsi(o, -fata, t, n);
			usaDeschidere[i] = veche;
			if (!inchisa || deschisa) { printf("   usa %d: inchisa %d, deschisa %d\n", i, inchisa, deschisa); return false; }
		}
		return true;
	});
	for (int i = 0; i < 3; i++) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
	iaCodul(r);
	oprestePanoul(r);
	verifica("furis: fara alarma, fara rani", []() { return !misiune.alarma() && viata.puncte() == Viata::PLINA && misiune.focuri() == 0; });
	iaMemoria(r);
	poza("memorie_luata");
	for (int i = NR_DRUM_PROBA - 1; i >= 0; i--) {
		mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
		if (i % 3 == 0) poza("furtuna" + std::to_string(i));
	}
	verifica("furis: furtuna e in toi", []() { return furtuna.tarie() == 1.0f; });
	verifica("furis: niciun vanator cu reteaua oprita", []() { return santinele.size() == 3 && valVanatori == 0; });
	preda(r);
	verifica("furis: rezultat curat", []() { return misiune.focuri() == 0 && !misiune.alarma() && misiune.doborate() == 0; });
	poza("rezultat_furis");
}

void probaLupta() {
	const std::string r = "lupta";
	rundaIncepe(r);
	for (int i = 0; i < 8; i++) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
	adaugaPas("lupta: spre piata, pana vad un droid", []() { return droidulApropiat(75.0f, true) >= 0 || mergiPeDrum(glm::vec2(585.0f, -600.0f), false, 3.0f); }, 30.0f);
	adaugaPas("lupta: privirea spre droid", []() {
		elibereazaTastele();
		const int i = droidulApropiat(140.0f, false);
		return i < 0 || intoarcePrivirea(santinele[i].poz(), 6.0f);
	});
	poza("droid_in_piata");
	adaugaPas("lupta: dobor cei trei droizi", []() {
		static float ultimaPoza;
		if (timpPasProba == 0.0f) ultimaPoza = -10.0f;
		static int poze = 0;
		if (misiune.doborate() == 3) { elibereazaTastele(); return true; }
		int i = droidulApropiat(80.0f, true);
		if (i >= 0) trageIn(i);
		else {
			pressedKeys[GLFW_KEY_A] = pressedKeys[GLFW_KEY_D] = false;
			i = droidulApropiat(1e9f, false);
			if (i >= 0) mergiPeDrum(glm::vec2(santinele[i].poz().x, santinele[i].poz().z), false, 3.0f);
		}
		if ((esteAtacat() || !trasoare.empty()) && timpPasProba - ultimaPoza > 1.1f && poze < 9) { ultimaPoza = timpPasProba; pozaCeruta = "lupta" + std::to_string(++poze); }
		return false;
	}, 120.0f);
	verifica("patru lovituri doboara un droid", []() { return misiune.nimerite() == 12 && viata.inViata(); });
	adaugaPas("lupta: explozia", []() { return timpPasProba > 0.55f; });
	poza("droid_doborat");
	iaMemoria(r);
	adaugaPas("lupta: fuga spre poarta, cu vanatori", []() {
		static int poze = 0;
		static float ultimaPoza = -10.0f;
		const int i = droidulApropiat(70.0f, true);
		if ((valVanatori == 1 || viata.puncte() < 75.0f) && i >= 0) {
			trageIn(i);
			if (timpPasProba - ultimaPoza > 0.9f && poze < 6) { ultimaPoza = timpPasProba; pozaCeruta = "vanatori" + std::to_string(++poze); }
			return false;
		}
		pressedKeys[GLFW_KEY_A] = pressedKeys[GLFW_KEY_D] = false;
		return mergiPeDrum(glm::vec2(378.0f, -331.0f), true, 4.0f);
	}, 120.0f);
	verifica("lupta: au venit ambele valuri", []() { return valVanatori == 2 && santinele.size() == 7 && viata.inViata(); });
	adaugaPas("lupta: garzile de la poarta doboara vanatorii", []() {
		static bool pozaFacuta = false;
		if (garziLupta >= 0.95f && !proiectile.empty() && !pozaFacuta && intoarcePrivirea(glm::vec3(358.0f, 5.0f, -330.0f), 6.0f)) { pozaFacuta = true; pozaCeruta = "garzi"; }
		const int ranit = viata.puncte() < 70.0f ? droidulApropiat(70.0f, true) : -1;
		if (ranit >= 0) {
			trageIn(ranit);
			return false;
		}
		if (pozaFacuta || garziLupta < 0.95f) {
			const int i = droidulApropiat(300.0f, false);
			if (i >= 0) intoarcePrivirea(santinele[i].poz(), 5.0f);
		}
		const bool stanga = fmodf(timpPasProba, 1.4f) < 0.7f;
		pressedKeys[GLFW_KEY_A] = stanga;
		pressedKeys[GLFW_KEY_D] = !stanga;
		return santineleActive() == 0;
	}, 30.0f);
	verifica("lupta: garzile au ajutat", []() { return misiune.doborate() >= 3 && viata.inViata(); });
	preda(r);
	poza("rezultat_lupta");
}

void probaCodDupaAlarma() {
	const std::string r = "cod dupa alarma";
	rundaIncepe(r);
	for (int i = 0; i < 8; i++) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
	adaugaPas(r + ": ma arat droizilor pana dau alarma", []() {
		if (misiune.alarma()) { elibereazaTastele(); return true; }
		const int i = droidulApropiat(62.0f, true);
		if (i >= 0) { elibereazaTastele(); intoarcePrivirea(santinele[i].poz(), 6.0f); if (santinele[i].apel() > 0.55f && santinele[i].apel() < 0.6f) pozaCeruta = "apel"; }
		else mergiPeDrum(glm::vec2(600.0f, -596.0f), false, 3.0f);
		return false;
	}, 60.0f);
	poza("alarma");
	mergiLa(r + ": fuga spre cantina", glm::vec2(472.0f, -345.0f), true, 3.0f);
	iaCodul(r);
	oprestePanoul(r);
	verifica(r + ": codul merge si dupa alarma", []() { return misiune.alarma() && misiune.releulELiber() && misiune.doborate() == 0; });
	iaMemoria(r);
	adaugaPas(r + ": cad in furtuna", []() {
		if (stareJoc == INFRANGERE) return true;
		if (furtuna.tarie() > 0.5f && viata.inViata()) ranesteJucatorul(1000.0f, jucPoz + glm::vec3(5.0f, 0.0f, 0.0f));
		return false;
	}, 20.0f);
	tasta("Enter: reia de la ultimul punct", GLFW_KEY_ENTER);
	verifica(r + ": punctul tine memoria releului", []() {
		return stareJoc == IN_JOC && misiune.areMemoria() && misiune.reteaOprita() && misiune.alarma() && misiune.reluari() == 1 && viata.inViata() &&
			furtuna.tarie() < 0.01f && santineleActive() == 0 && glm::distance(jucPoz, RELEU_POZ) < 12.0f;
	});
	tasta("Esc: pauza", GLFW_KEY_ESCAPE);
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: reia misiunea", GLFW_KEY_ENTER);
}

void probaInfrangere() {
	const std::string r = "infrangere";
	rundaIncepe(r);
	for (int i = 0; i < 4; i++) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
	for (int cod : { GLFW_KEY_Q, GLFW_KEY_C, GLFW_KEY_TAB, GLFW_KEY_2, GLFW_KEY_F, GLFW_KEY_G, GLFW_KEY_H, GLFW_KEY_I })
		tasta("tasta de explorare in misiune", cod);
	verifica("tastele de explorare nu fac nimic in misiune", []() {
		return modJucator && !turOn && iluminareOn && !ceataOn && !furtunaOn && stralucireOn && modPoligon == GL_FILL && misiune.etapa() == Etapa::Releu;
	});
	tasta("Esc: pauza", GLFW_KEY_ESCAPE);
	static double timpInainte;
	static glm::vec3 pozInainte, cetateanInainte, droidInainte;
	adaugaPas("pauza opreste lumea", []() {
		if (timpPasProba == 0.0f) { timpInainte = misiune.timp(); pozInainte = jucPoz; cetateanInainte = cetateni[5].poz; droidInainte = santinele[0].poz(); }
		if (timpPasProba < 2.0f) return false;
		if (stareJoc != PAUZA || misiune.timp() != timpInainte || jucPoz != pozInainte || cetateni[5].poz != cetateanInainte || santinele[0].poz() != droidInainte) probaPicata = true;
		return true;
	});
	poza("pauza");
	tasta("Enter: continua", GLFW_KEY_ENTER);
	verifica("jocul continua dupa pauza", []() { return stareJoc == IN_JOC && misiune.etapa() == Etapa::Releu; });
	adaugaPas("supraincalzirea opreste focul", []() {
		if (!arma.blocata()) { butonMouse(glWindow, GLFW_MOUSE_BUTTON_LEFT, GLFW_PRESS, 0); return false; }
		pozaCeruta = "supraincalzit";
		return true;
	}, 6.0f);
	verifica("blasterul e blocat dupa 15 focuri", []() { return misiune.focuri() == 15 && !arma.poateTrage(); });
	for (int i = 4; i < 8; i++) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y);
	adaugaPas("infrangere: stau in piata fara sa trag", []() {
		static bool pozaFacuta = false, pozaCadere = false;
		if (!viata.inViata()) {
			elibereazaTastele();
			if (!pozaCadere && timpMoarte > 1.0f) { pozaCadere = true; pozaCeruta = "cadere"; }
			return stareJoc == INFRANGERE;
		}
		if (viata.puncte() < 60.0f && !pozaFacuta && !raniri.empty()) { pozaFacuta = true; pozaCeruta = "ranit"; }
		mergiPeDrum(glm::vec2(600.0f, -606.0f), false, 3.0f);
		return false;
	}, 90.0f);
	verifica("infrangere: misiunea e pierduta", []() { return misiune.etapa() == Etapa::Esuata && !misiune.primeste(Eveniment::MemoriePredata); });
	adaugaPas("infrangere: ecranul", []() { return timpEcran > 0.6f; });
	poza("rezultat_infrangere");
	tasta("Enter: reia de la ultimul punct", GLFW_KEY_ENTER);
	verifica("punct: misiunea continua de la curier", []() {
		return stareJoc == IN_JOC && modMisiune && misiune.etapa() == Etapa::Releu && misiune.reluari() == 1 && misiune.focuri() == 0 && !misiune.alarma() &&
			viata.puncte() == Viata::PLINA && santineleActive() == 3 && glm::distance(glm::vec2(jucPoz.x, jucPoz.z), glm::vec2(360.0f, -331.0f)) < 4.0f;
	});
	tasta("Esc: pauza", GLFW_KEY_ESCAPE);
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: reia misiunea", GLFW_KEY_ENTER);
}

void probaSpeeder() {
	const std::string r = "speeder";
	rundaIncepe(r);
	mergi(350.0f, -331.0f, false, 1.5f);
	mergi(348.0f, -304.0f, false, 1.5f);
	tasta("B: urca pe speeder", GLFW_KEY_B);
	verifica("jucatorul e pe speeder", []() { return peSpeeder; });
	mergi(352.0f, -331.0f, false, 6.0f);
	for (int i = 0; i < 6; i++) mergi(DRUM_PROBA[i].x, DRUM_PROBA[i].y, false, 9.0f);
	adaugaPas("praful speederului", []() { pressedKeys[GLFW_KEY_W] = pressedKeys[GLFW_KEY_LEFT_SHIFT] = true; return timpPasProba > 0.5f; });
	poza("speeder");
	adaugaPas("speederul se opreste", []() { return fabsf(speederViteza) < 1.0f; }, 10.0f);
	tasta("B: coboara", GLFW_KEY_B);
	verifica("misiunea tine minte speederul", []() { return !peSpeeder && misiune.cuSpeeder(); });
	tasta("Esc: pauza", GLFW_KEY_ESCAPE);
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: meniul principal", GLFW_KEY_ENTER);
}

int reparariProba = 0;
std::string parteProba;

bool ruleazaPartea(const char* nume) { return parteProba.empty() || parteProba == nume; }

bool felPozat[3];

bool asteaptaPoza(const Santinela& s) { return s.fel() != FelSantinela::Obisnuita && !felPozat[(int)s.fel()] && timpPasProba < 40.0f; }

bool pozeazaDroidulNou() {
	for (const Santinela& s : santinele) {
		if (!s.activa() || !asteaptaPoza(s) || glm::distance(s.poz(), jucPoz) > (s.fel() == FelSantinela::Rapida ? 26.0f : 62.0f) || !vedereLibera(ochiiJucatorului(), s.poz())) continue;
		if (!intoarcePrivirea(s.poz() + s.viteza() * 0.05f, 9.0f)) return true;
		felPozat[(int)s.fel()] = true;
		pozaCeruta = s.fel() == FelSantinela::Rapida ? "rapid" : "greu";
		return true;
	}
	return false;
}

int celMaiPericulos() {
	int cel = -1;
	float cat = 1e9f;
	for (int i = 0; i < (int)santinele.size(); i++) {
		const Santinela& s = santinele[i];
		if (!s.activa() || asteaptaPoza(s) || !vedereLibera(ochiiJucatorului(), s.poz())) continue;
		const float d = glm::distance(s.poz(), jucPoz) - (s.fel() == FelSantinela::Rapida ? 60.0f : 0.0f);
		if (d < cat) { cat = d; cel = i; }
	}
	return cel;
}

void luptaLaPoarta() {
	if (viata.puncte() < 35.0f) { viata.creste(0.0f); reparariProba++; }
	if (pozeazaDroidulNou()) { elibereazaTastele(); return; }
	const int i = celMaiPericulos();
	if (i < 0) { elibereazaTastele(); return; }
	trageIn(i);
	const float inapoi = jucPoz.x > 392.0f ? -1.0f : jucPoz.x < 377.0f ? 1.0f : 0.0f;
	pressedKeys[GLFW_KEY_W] = inapoi > 0.0f;
	pressedKeys[GLFW_KEY_S] = inapoi < 0.0f;
	if (fabsf(jucPoz.z - MIJLOC_SCUT.z) > 13.0f) {
		const bool stanga = (jucPoz.z > MIJLOC_SCUT.z) == (sinf(glm::radians(jucUnghi)) > 0.0f);
		pressedKeys[GLFW_KEY_A] = stanga;
		pressedKeys[GLFW_KEY_D] = !stanga;
	}
}

void respingeValul(int val, const std::string& nume, int poze) {
	adaugaPas("aparare: resping valul " + std::to_string(val), [=]() {
		static float ultimaPoza;
		static int facute;
		if (timpPasProba == 0.0f && val == 1) felPozat[1] = felPozat[2] = false;
		if (timpPasProba == 0.0f) { ultimaPoza = 0.0f; facute = 0; }
		if (aparare.faza() == FazaAparare::Alegere) { elibereazaTastele(); return true; }
		luptaLaPoarta();
		if (aparare.faza() == FazaAparare::Val && timpPasProba - ultimaPoza > 3.0f && facute < poze && !proiectile.empty()) { ultimaPoza = timpPasProba; pozaCeruta = nume + std::to_string(++facute); }
		return false;
	}, 150.0f);
}

void probaAparare() {
	verifica("prima optiune e apararea", []() { return optiuni()[0] == T_M_APARARE && optiuni()[1] == T_M_MISIUNE; });
	tasta("Enter: apara poarta", GLFW_KEY_ENTER);
	verifica("aparare: porneste direct in lupta", []() {
		return stareJoc == IN_JOC && modAparare && !modMisiune && inLupta() && aparare.val() == 1 && aparare.poarta() == Aparare::POARTA_PLINA && aparare.scor() == 0 &&
			santinele.empty() && !laAdapost(jucPoz) && !vaderSeVede() && viata.puncte() == Viata::PLINA;
	});
	adaugaPas("aparare: titlul valului", []() { return timpPasProba > 1.2f; });
	poza("aparare_start");
	priveste("aparare: privirea spre poarta", []() { return MIJLOC_SCUT + glm::vec3(0.0f, 8.0f, 0.0f); });
	poza("aparare_scut");
	respingeValul(1, "val1_", 3);
	verifica("aparare: valul 1 a adus doar droizi obisnuiti", []() {
		for (const Santinela& s : santinele) if (s.fel() != FelSantinela::Obisnuita) return false;
		return aparare.scor() > 0 && misiune.nimerite() > 0;
	});
	poza("alegere");
	tasta("3: un soldat", GLFW_KEY_3);
	verifica("aparare: soldatul e chemat, vine valul 2", []() { return aparare.soldati() == 1 && aparare.val() == 2 && aparare.faza() == FazaAparare::Pregatire; });
	adaugaPas("aparare: soldatul iese pe poarta", []() { luptaLaPoarta(); return glm::distance(glm::vec2(soldatiPoarta[0].poz.x, soldatiPoarta[0].poz.z), soldatiPoarta[0].post) < 0.5f; }, 12.0f);
	respingeValul(2, "val2_", 3);
	verifica("aparare: valul 2 a adus droizi rapizi", []() { return aparare.val() == 2 && aparare.poarta() > 0.0f; });
	tasta("2: racire", GLFW_KEY_2);
	verifica("aparare: blasterul se raceste mai bine", []() { return fabsf(arma.incalzire() - 0.8f * Arma::CALDURA_PE_FOC) < 0.001f && aparare.val() == 3; });
	respingeValul(3, "val3_", 1);
	tasta("1: viata", GLFW_KEY_1);
	verifica("aparare: viata maxima a crescut", []() { return viata.maxim() == 120.0f && viata.puncte() > 118.0f && aparare.val() == 4 && aparare.furtuna(); });
	adaugaPas("aparare: Vader vine dupa 10 droizi", []() {
		luptaLaPoarta();
		return aparare.forte() > 0 && vaderPoarta.sabie >= 1.0f;
	}, 120.0f);
	priveste("aparare: privirea spre Vader", []() { return pozitieVader() + glm::vec3(0.0f, 5.0f, 0.0f); });
	poza("vader");
	adaugaPas("aparare: astept droizii aproape", []() {
		if (viata.puncte() < 60.0f) { luptaLaPoarta(); return false; }
		elibereazaTastele();
		int aproape = 0;
		for (const Santinela& s : santinele) aproape += s.activa() && glm::distance(s.poz(), jucPoz) < 44.0f;
		if (aproape < 2) return false;
		const int i = celMaiPericulos();
		return i < 0 || intoarcePrivirea(santinele[i].poz(), 7.0f) || timpPasProba > 40.0f;
	}, 100.0f);
	static int forteInainte, doboratiInainte;
	adaugaPas("aparare: F arunca droizii", []() {
		if (timpPasProba == 0.0f) { forteInainte = aparare.forte(); doboratiInainte = aparare.doborati(); apasaTasta(GLFW_KEY_F, GLFW_PRESS); }
		static bool facuta = false;
		if (varstaForta > 0.16f && !facuta) { facuta = true; pozaCeruta = "forta1"; }
		if (timpPasProba < 0.45f) return false;
		apasaTasta(GLFW_KEY_F, GLFW_RELEASE);
		pozaCeruta = "forta2";
		return true;
	});
	verifica("aparare: Forta a doborat droizi si s-a consumat", []() { return aparare.forte() <= forteInainte && aparare.doborati() >= doboratiInainte + 1; });
	adaugaPas("aparare: droidul greu in furtuna", []() {
		luptaLaPoarta();
		return felPozat[(int)FelSantinela::Grea] || aparare.faza() == FazaAparare::Alegere;
	}, 120.0f);
	adaugaPas("aparare: slabesc scutul", []() { loveasteScutul(MIJLOC_SCUT + glm::vec3(0.0f, 6.0f, 2.0f), 45.0f, 1.0f); return true; });
	respingeValul(4, "val4_", 3);
	verifica("aparare: valul 4 trecut", []() { printf("   scor %d, droizi %d, precizie %d%%, poarta %.0f, vieti puse la loc %d\n", aparare.scor(), aparare.doborati(), misiune.precizie(), aparare.poarta(), reparariProba); return aparare.scor() > 2000; });
	verifica("aparare: scut slabit, apare si reparatia", []() { return aparare.variante().size() == 4; });
	poza("alegere4");
	adaugaPas("aparare: bonusul se alege singur", []() { return aparare.val() == 5; }, Aparare::SECUNDE_ALEGERE + 2.0f);
	adaugaPas("aparare: ma uit la scut", []() { return intoarcePrivirea(MIJLOC_SCUT + glm::vec3(0.0f, 7.0f, 0.0f), 6.0f); });
	adaugaPas("aparare: 13 soldati la posturi", []() {
		if (timpPasProba == 0.0f) while (aparare.soldati() < 13) {
			aparare.adaugaSoldat();
			if (aparare.soldati() > (int)soldatiPoarta.size()) pregatesteSoldatul(aparare.soldati() - 1);
		}
		luptaLaPoarta();
		for (const SoldatPoarta& s : soldatiPoarta) if (glm::distance(glm::vec2(s.poz.x, s.poz.z), s.post) > 0.5f) return false;
		return true;
	}, 40.0f);
	priveste("aparare: privirea spre soldati", []() { return glm::vec3(378.0f, 5.0f, -350.0f); });
	poza("soldati");
	adaugaPas("aparare: ma uit la scut din nou", []() { return intoarcePrivirea(MIJLOC_SCUT + glm::vec3(0.0f, 7.0f, 0.0f), 6.0f); });
	verifica("aparare: soldatii noi au posturi libere", []() {
		for (size_t i = GARZI_LA_POARTA; i < soldatiPoarta.size(); i++) {
			if (!hartaPortii.liber(soldatiPoarta[i].post)) return false;
			for (size_t j = 0; j < i; j++) if (glm::distance(soldatiPoarta[i].post, soldatiPoarta[j].post) < 2.5f) return false;
		}
		return soldatiPoarta.size() == 13;
	});
	adaugaPas("aparare: scutul cade", []() {
		if (timpPasProba == 0.0f) loveasteScutul(MIJLOC_SCUT + glm::vec3(0.0f, 6.0f, 2.0f), 1000.0f, 1.0f);
		if (timpPasProba > 0.3f && timpPasProba < 0.32f) pozaCeruta = "scut_cade";
		return stareJoc == INFRANGERE;
	}, 6.0f);
	verifica("aparare: recordul e notat", []() { return recordScor && celMaiBunScor == aparare.scor() && celMaiBunVal == 5 && viata.inViata(); });
	adaugaPas("aparare: ecranul final", []() { return timpEcran > 0.6f; });
	poza("aparare_final");
	tasta("Enter: inca o data", GLFW_KEY_ENTER);
	verifica("aparare: totul de la zero", []() {
		return stareJoc == IN_JOC && modAparare && aparare.val() == 1 && aparare.scor() == 0 && aparare.soldati() == 0 && aparare.poarta() == Aparare::POARTA_PLINA && viata.maxim() == Viata::PLINA &&
			arma.incalzire() == Arma::CALDURA_PE_FOC && santinele.empty() && soldatiPoarta[0].poz.x < SCUT_X && !vaderSeVede() && !recordScor;
	});
	tasta("Esc: pauza", GLFW_KEY_ESCAPE);
	poza("aparare_pauza");
	tasta("Enter: continua", GLFW_KEY_ENTER);
	mergi(360.0f, -330.0f, true, 2.0f);
	priveste("aparare: privirea din spatele scutului", []() { return glm::vec3(420.0f, 7.0f, -330.0f); });
	adaugaPas("aparare: din spatele scutului, droizii lovesc scutul", []() {
		static bool facuta = false;
		if (aparare.poarta() < 97.0f && !facuta) { facuta = true; pozaCeruta = "din_spatele_scutului"; }
		return aparare.poarta() < 94.0f;
	}, 40.0f);
	verifica("aparare: scutul m-a aparat", []() { return viata.puncte() == Viata::PLINA && laAdapost(jucPoz); });
	adaugaPas("aparare: sunt doborat", []() {
		if (timpPasProba == 0.0f) ranesteJucatorul(1000.0f, jucPoz + glm::vec3(5.0f, 0.0f, 0.0f));
		return stareJoc == INFRANGERE;
	}, 5.0f);
	verifica("aparare: scorul mic nu schimba recordul", []() { return !recordScor && celMaiBunScor > aparare.scor(); });
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: meniul principal", GLFW_KEY_ENTER);
	verifica("inapoi in meniu", []() { return stareJoc == MENIU && !modAparare && santinele.empty() && garziTintesc == 0.0f; });
	poza("meniu_record");
}

void scrieProba() {
	adaugaPas("meniul de start", []() { return stareJoc == MENIU && timpEcran > 1.0f; });
	verifica("jocul porneste in engleza", []() { return limba == 1; });
	poza("meniu");
	if (ruleazaPartea("aparare")) probaAparare();
	if (ruleazaPartea("misiune")) {
		tasta("Jos", GLFW_KEY_DOWN);
		poza("meniu_tutorial");
		tasta("Enter: tutorialul", GLFW_KEY_ENTER);
		probaFuris();
		tasta("Enter: joaca din nou", GLFW_KEY_ENTER);
		probaLupta();
		tasta("Enter: joaca din nou", GLFW_KEY_ENTER);
		probaCodDupaAlarma();
		probaInfrangere();
		probaSpeeder();
	}
	if (!ruleazaPartea("meniu")) return;

	verifica("inapoi in meniu", []() { return stareJoc == MENIU && !modJucator && santinele.empty(); });
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Jos", GLFW_KEY_DOWN);
	poza("meniu_explorare");
	tasta("Enter: explorare libera", GLFW_KEY_ENTER);
	verifica("explorarea nu are misiune", []() { return stareJoc == IN_JOC && !modMisiune && santinele.empty(); });
	adaugaPas("explorare", []() { return timpEcran > 1.0f; });
	poza("explorare");
	tasta("G: furtuna in explorare", GLFW_KEY_G);
	adaugaPas("furtuna creste", []() { return furtuna.tarie() > 0.6f; }, 20.0f);
	tasta("H: fara stralucire", GLFW_KEY_H);
	verifica("furtuna si stralucirea se schimba din taste", []() { return furtunaOn && !stralucireOn; });
	tasta("H: cu stralucire", GLFW_KEY_H);
	poza("explorare_furtuna");
	tasta("Esc: pauza", GLFW_KEY_ESCAPE);
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: meniul principal", GLFW_KEY_ENTER);
	verifica("inapoi in meniu", []() { return stareJoc == MENIU && !modJucator; });
	for (int i = 0; i < 3; i++) tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: limba", GLFW_KEY_ENTER);
	verifica("textele sunt in romana", []() { return limba == 0; });
	tasta("Jos", GLFW_KEY_DOWN);
	tasta("Enter: sunet", GLFW_KEY_ENTER);
	verifica("sunetul e oprit", []() { return !sunetPornit; });
	adaugaPas("meniul in romana", []() { return timpEcran > 1.0f; });
	poza("meniu_ro");
}

void pasProba() {
	if (pasiProba.empty()) scrieProba();
	if (pasulProbei >= pasiProba.size()) return;
	PasProba& p = pasiProba[pasulProbei];
	const bool gata = p.face();
	if (gata && p.nume.rfind("drum", 0) != 0) elibereazaTastele();
	timpPasProba += (float)frameTime;
	if (!probaPicata && !gata && timpPasProba <= p.limita) return;
	if (!gata) probaPicata = true;
	if (probaPicata) {
		printf("PROBA PICATA la: %s (jucator %.1f %.1f %.1f, viata %.0f, etapa %d, ecran %d, tinta %d)\n", p.nume.c_str(), jucPoz.x, jucPoz.y, jucPoz.z, viata.puncte(), (int)misiune.etapa(), (int)stareJoc, (int)tinta.tip);
		for (const Santinela& s : santinele) printf("   droid: stare %d, loc %.0f %.0f %.0f, viata %.0f\n", (int)s.stare(), s.poz().x, s.poz().y, s.poz().z, s.viata());
		pozaCeruta = "picat";
	}
	else printf("ok   %s [%.1f s, viata %.0f]\n", p.nume.c_str(), timpPasProba, viata.puncte());
	fflush(stdout);
	timpPasProba = 0.0f;
	pasulProbei++;
	if (!probaPicata && pasulProbei < pasiProba.size()) return;
	if (!probaPicata) { printf("PROBA A MERS: %d pasi\n", (int)pasiProba.size()); rezultatProba = 0; }
	glfwSetWindowShouldClose(glWindow, GLFW_TRUE);
	pasulProbei = pasiProba.size();
}

void pozaProbei() {
	if (pozaCeruta.empty()) return;
	if (!probaFolder.empty()) {
		std::filesystem::create_directories(probaFolder);
		salveazaCadrul(probaFolder + "/" + pozaCeruta + ".png", retina_width, retina_height);
	}
	pozaCeruta.clear();
}

std::ofstream fisierSunet;
uint32_t cadreSunet = 0;

void scrieAntetul() {
	struct Antet {
		char riff[4] = { 'R', 'I', 'F', 'F' };
		uint32_t rest;
		char fel[8] = { 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ' };
		uint32_t bucata = 16;
		uint16_t pcm = 1, canale = 2;
		uint32_t frecventa = 44100, octeti = 44100 * 4;
		uint16_t bloc = 4, biti = 16;
		char date[4] = { 'd', 'a', 't', 'a' };
		uint32_t marime;
	} a;
	a.marime = cadreSunet * 4;
	a.rest = a.marime + 36;
	fisierSunet.seekp(0);
	fisierSunet.write((const char*)&a, sizeof(a));
}

void incepeInregistrarea() {
	if (!sunet.porneste("sunete", true)) { printf("sunetul nu porneste\n"); probaPicata = true; }
	if (probaFolder.empty()) return;
	std::filesystem::create_directories(probaFolder);
	fisierSunet.open(probaFolder + "/proba.wav", std::ios::binary);
	if (fisierSunet.is_open()) scrieAntetul();
}

void inregistreazaSunetul() {
	static double secunde = 0.0;
	static uint32_t cerute = 0;
	secunde += frameTime;
	const int cadre = (int)((uint32_t)(secunde * 44100.0) - cerute);
	cerute += cadre;
	std::vector<float> f(cadre * 2, 0.0f);
	sunet.amesteca(f.data(), cadre);
	if (!fisierSunet.is_open()) return;
	std::vector<int16_t> intregi(f.size());
	for (size_t i = 0; i < f.size(); i++) intregi[i] = (int16_t)(glm::clamp(f[i], -1.0f, 1.0f) * 32767.0f);
	fisierSunet.write((const char*)intregi.data(), cadre * 4);
	cadreSunet += cadre;
}

void incheieInregistrarea() {
	if (fisierSunet.is_open()) { scrieAntetul(); fisierSunet.close(); }
	sunet.opreste();
	printf("placa de sunet: %s\n", sunet.porneste("sunete") ? "porneste" : "lipseste");
	sunet.volum(0.0f);
}
