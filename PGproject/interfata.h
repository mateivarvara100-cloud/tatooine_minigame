#pragma once

#include <fstream>

Hud hud;
glm::mat4 vedereCadru(1.0f);

const glm::vec4 ALB(0.93f, 0.95f, 0.98f, 1.0f), GRI(0.66f, 0.70f, 0.76f, 1.0f);
const glm::vec4 PORTOCALIU(1.0f, 0.66f, 0.24f, 1.0f), NEGRU(0.02f, 0.03f, 0.05f, 1.0f);
const glm::vec4 ROSU(1.0f, 0.26f, 0.20f, 1.0f), ALBASTRU(0.45f, 0.76f, 1.0f, 1.0f);
const float METRI_PE_UNITATE = 0.3f;

glm::vec4 cuAlfa(glm::vec4 c, float a) { c.a *= a; return c; }

const glm::vec3 BARMAN_CAP(barman.x, barman.y + 4.6f, barman.z);
const glm::vec3 ECRANUL_PANOULUI = glm::vec3(matricePanou() * glm::vec4(0.0f, 3.7f, 0.9f, 1.0f));

float unghiSpre(glm::vec3 punct, float razaMaxima) {
	glm::vec3 d = punct - ochiiJucatorului();
	float l = glm::length(d);
	if (l > razaMaxima || l < 0.01f) return -1.0f;
	d /= l;
	float unghi = glm::degrees(acosf(glm::clamp(glm::dot(d, directiaPrivirii()), -1.0f, 1.0f)));
	if (unghi > 35.0f || !vedereLibera(ochiiJucatorului(), punct - d * 0.3f)) return -1.0f;
	return unghi;
}

Tinta cautaTinta() {
	Tinta t = { FARA_TINTA, -1, false };
	if (!modJucator || peSpeeder || turOn || !viata.inViata()) return t;
	float unghi = 1e9f;
	auto incearca = [&](TipTinta tip, glm::vec3 punct, float raza) {
		const float u = unghiSpre(punct, raza);
		if (u >= 0.0f && u < unghi) { unghi = u; t = { tip, -1, true }; }
	};
	if (modMisiune) {
		if (misiune.etapa() == Etapa::Curier && cetateni[0].stare == LA_POARTA)
			incearca(TINTA_CURIER, cetateni[0].poz + glm::vec3(0.0f, 4.2f, 0.0f), 11.0f);
		if (misiune.etapa() == Etapa::Releu) {
			incearca(TINTA_RELEU, glm::vec3(matriceReleu() * glm::vec4(0.0f, 3.4f, 2.0f, 1.0f)), 8.0f);
			if (!misiune.areCodul()) incearca(TINTA_BARMAN, BARMAN_CAP, 13.0f);
			if (!misiune.reteaOprita()) incearca(TINTA_PANOU, ECRANUL_PANOULUI, 8.5f);
		}
		if (misiune.etapa() == Etapa::Predare)
			incearca(TINTA_OFITER, OFITER_POZ + glm::vec3(0.0f, 4.6f, 0.0f), 11.0f);
	}
	bool usaInFata = false;
	int usa = usaApropiata(&usaInFata);
	if (usa >= 0 && (t.tip == FARA_TINTA || (usaInFata && unghi > 12.0f))) t = { TINTA_USA, usa, usaInFata };
	return t;
}

const char* const FISIER_REZULTATE = "rezultate.txt";
double celMaiBunTimp = 0.0;
bool recordNou = false;

void scrieRezultatele() {
	if (!faraFereastra) std::ofstream(FISIER_REZULTATE) << celMaiBunTimp << " " << celMaiBunScor << " " << celMaiBunVal << "\n";
}

void citesteRezultatele() {
	std::ifstream f(FISIER_REZULTATE);
	if (!(f >> celMaiBunTimp) || celMaiBunTimp < 0.0) celMaiBunTimp = 0.0;
	if (!(f >> celMaiBunScor >> celMaiBunVal) || celMaiBunScor < 0) celMaiBunScor = celMaiBunVal = 0;
}

void noteazaTimpul() {
	recordNou = celMaiBunTimp > 0.0 && misiune.timp() < celMaiBunTimp;
	if (celMaiBunTimp > 0.0 && !recordNou) return;
	celMaiBunTimp = misiune.timp();
	scrieRezultatele();
}

void noteazaScorul() {
	recordScor = aparare.scor() > celMaiBunScor;
	if (!recordScor) return;
	celMaiBunScor = aparare.scor();
	celMaiBunVal = aparare.val();
	scrieRezultatele();
}

void pornesteDialogul(const Dialog& d) {
	if (esteAtacat()) { arataMesaj(T_S_SUB_ATAC); return; }
	dialog = &d;
	replica = 0;
	litereAfisate = 0.0f;
	focCerut = false;
}

struct PunctSalvat {
	bool exista = false;
	Misiune misiune;
	glm::vec3 jucPoz = glm::vec3(0.0f), speedere[NR_SPEEDERE] = {};
	float jucUnghi = 0.0f, jucPitch = 0.0f, unghiSpeedere[NR_SPEEDERE] = {};
	std::vector<Santinela> santinele;
};
PunctSalvat punct;
float varstaSalvare = 1e9f;

void salveazaPunctul() {
	if (!modMisiune || !viata.inViata() || misiune.terminata()) return;
	punct.exista = true;
	punct.misiune = misiune;
	punct.jucPoz = jucPoz;
	punct.jucUnghi = jucUnghi;
	punct.jucPitch = jucPitch;
	punct.santinele = santinele;
	for (int i = 0; i < NR_SPEEDERE; i++) { punct.speedere[i] = speedere[i]; punct.unghiSpeedere[i] = unghiSpeedere[i]; }
	varstaSalvare = 0.0f;
}

void reiaPunctul() {
	misiune.reiaDin(punct.misiune);
	dialog = nullptr;
	eTinutLa = FARA_TINTA;
	progresReleu = progresPanou = timpObiectiv = 0.0f;
	jucPoz = punct.jucPoz;
	jucPoz.y = lume.inaltimeSol(jucPoz.x, jucPoz.z, jucPoz.y + 1.6f, jucPoz.y);
	jucUnghi = punct.jucUnghi;
	jucPitch = punct.jucPitch;
	jucMers = jucVy = 0.0f;
	lanternaOn = peSpeeder = false;
	speederViteza = rotireTaste = 0.0f;
	for (int i = 0; i < NR_SPEEDERE; i++) { speedere[i] = punct.speedere[i]; unghiSpeedere[i] = punct.unghiSpeedere[i]; }
	sunet.tacere();
	furtuna.incepe();
	incepeLupta(false);
	santinele = punct.santinele;
	stareVeche = stareaCurenta();
}

void etapaNoua() { timpObiectiv = 0.0f; sunet.reda(Z_OBIECTIV); }

void avanseazaDialogul() {
	if (!dialog) return;
	const std::string text = tx(dialog->replici[replica].text);
	if (litereAfisate < (float)text.size()) { litereAfisate = (float)text.size(); return; }
	litereAfisate = 0.0f;
	if (++replica < dialog->nr) return;
	const Eveniment e = dialog->laFinal;
	dialog = nullptr;
	if (!misiune.primeste(e)) return;
	etapaNoua();
	if (e == Eveniment::CodPrimit) { sunet.reda(Z_COD); arataMesaj(T_S_COD); }
	if (e == Eveniment::CurierAscultat) { curierAsteapta = false; cetateni[0].timp = 0.8f; }
	if (e == Eveniment::MemoriePredata) { noteazaTimpul(); schimbaStarea(VICTORIE); }
	else salveazaPunctul();
}

void apasaE() {
	tinta = cautaTinta();
	switch (tinta.tip) {
	case TINTA_CURIER: pornesteDialogul(dialogCurier); break;
	case TINTA_OFITER: pornesteDialogul(dialogPredare); break;
	case TINTA_BARMAN: pornesteDialogul(dialogBarman); break;
	case TINTA_RELEU:  if (misiune.releulELiber()) eTinutLa = TINTA_RELEU; break;
	case TINTA_PANOU:  if (misiune.areCodul()) eTinutLa = TINTA_PANOU; break;
	case TINTA_USA: {
		bool& deschisa = tinta.usa < NR_USI_IMPERIALE ? usaDeschisa[tinta.usa] : usaSatDeschisa[tinta.usa - NR_USI_IMPERIALE];
		deschisa = !deschisa;
		break;
	}
	case FARA_TINTA: break;
	}
}

void actualizeazaMisiune(float dt) {
	timpObiectiv += dt;
	varstaSalvare += dt;
	if (dialog) litereAfisate += 55.0f * dt;
	tinta = cautaTinta();
	if (!modMisiune) return;
	misiune.actualizeaza(dt);
	if (peSpeeder) misiune.folosesteSpeeder();

	if (!pressedKeys[GLFW_KEY_E] || tinta.tip != eTinutLa) eTinutLa = FARA_TINTA;
	progresReleu = eTinutLa == TINTA_RELEU ? progresReleu + dt / SECUNDE_LA_RELEU : 0.0f;
	progresPanou = eTinutLa == TINTA_PANOU ? progresPanou + dt / SECUNDE_LA_PANOU : 0.0f;
	if (progresReleu >= 1.0f) {
		eTinutLa = FARA_TINTA;
		progresReleu = 0.0f;
		if (misiune.primeste(Eveniment::MemorieLuata)) {
			etapaNoua();
			sunet.reda(Z_MEMORIE);
			arataMesaj(T_S_FURTUNA);
			salveazaPunctul();
		}
	}
	if (progresPanou >= 1.0f) {
		eTinutLa = FARA_TINTA;
		progresPanou = 0.0f;
		if (misiune.primeste(Eveniment::ReteaOprita)) {
			etapaNoua();
			sunet.reda(Z_RETEA_OPRITA);
			arataMesaj(T_S_RETEA);
			for (Santinela& s : santinele) s.opreste();
			salveazaPunctul();
		}
	}
}

void incepeRunda(ModJoc mod) {
	const bool cuMisiune = mod == M_TUTORIAL, inLume = mod == M_EXPLORARE;
	modMisiune = cuMisiune;
	modAparare = mod == M_APARARE;
	misiune.incepe();
	dialog = nullptr;
	replica = 0;
	tinta = { FARA_TINTA, -1, false };
	eTinutLa = FARA_TINTA;
	progresReleu = progresPanou = 0.0f;
	timpObiectiv = 0.0f;
	punct = PunctSalvat();
	varstaSalvare = 1e9f;
	recordNou = furtunaOn = false;
	furtuna.incepe();
	timpJoc = 0.0;
	timpDuel = 0.0f;

	modJucator = true;
	turOn = false;
	jucPoz = modAparare ? START_APARARE : START_JUCATOR;
	jucPoz.y = lume.inaltimeSol(jucPoz.x, jucPoz.z, 1000.0f, 0.0f);
	jucUnghi = inLume ? -90.0f : 90.0f;
	jucPitch = inLume ? -12.0f : modAparare ? 2.0f : -3.0f;
	jucFaza = jucMers = jucVy = 0.0f;
	ochiCurent = JUC_OCHI;
	lanternaOn = false;
	peSpeeder = false;
	speederViteza = rotireTaste = 0.0f;
	for (int i = 0; i < NR_SPEEDERE; i++) { speedere[i] = SPEEDERE_START[i]; unghiSpeedere[i] = 90.0f; }
	sunet.tacere();

	for (int i = 0; i < NR_USI_IMPERIALE; i++) { usaDeschidere[i] = 0.0f; usaDeschisa[i] = false; }
	for (int i = 0; i < NR_USI_SAT; i++) { usaSatDeschidere[i] = 0.0f; usaSatDeschisa[i] = false; usaSatCeruta[i] = false; }
	if (!inLume) {
		iluminareOn = umbreOn = sabiiOn = stralucireOn = true;
		ceataOn = flatOn = false;
		modPoligon = GL_FILL;
	}

	curierAsteapta = curierulMisiunii = cuMisiune;
	initCetateni();
	initPatrule();
	initATST();
	initAnimale();
	if (cuMisiune) cetateni[0].distanta = std::max(0.0f, lungimeTraseu[cetateni[0].traseu] - 24.0f);
	if (modAparare)
		for (Cetatean& c : cetateni) c.stare = INAUNTRU;
	garziTintesc = 0.0f;
	incepeApararea();
	incepeLupta(cuMisiune);
	stareVeche = stareaCurenta();
}

int optiuneAleasa = 0;
float timpEcran = 0.0f;

std::vector<Text> optiuni() {
	const Text sonor = sunetPornit ? T_M_SUNET_DA : T_M_SUNET_NU;
	switch (stareJoc) {
	case MENIU: return { T_M_APARARE, T_M_MISIUNE, T_M_EXPLORARE, T_M_LIMBA, sonor, T_M_IESIRE };
	case PAUZA:
		if (modAparare) return { T_M_CONTINUA, T_M_REIA_APARAREA, T_M_MENIU, sonor, T_M_IESIRE };
		if (modMisiune) return { T_M_CONTINUA, T_M_REIA, T_M_MENIU, sonor, T_M_IESIRE };
		return { T_M_CONTINUA, T_M_MENIU, sonor, T_M_IESIRE };
	case INFRANGERE:
		if (modAparare) return { T_M_DIN_NOU, T_M_MENIU };
		if (punct.exista) return { T_M_PUNCT, T_M_REIA, T_M_EXPLORARE, T_M_MENIU };
		return { T_M_REIA, T_M_EXPLORARE, T_M_MENIU };
	case VICTORIE: return { T_M_DIN_NOU, T_M_EXPLORARE, T_M_MENIU };
	case IN_JOC: break;
	}
	return {};
}

glm::vec4 zonaOptiunii(int i) {
	float y = stareJoc == MENIU ? 470.0f : stareJoc == PAUZA ? 400.0f : 726.0f;
	return glm::vec4(120.0f, y + 66.0f * i, 520.0f, 58.0f);
}

void schimbaStarea(StareJoc s) {
	stareJoc = s;
	optiuneAleasa = 0;
	timpEcran = 0.0f;
	focCerut = false;
	eTinutLa = FARA_TINTA;
	firstMouse = true;
	if (s != IN_JOC) sunet.tacere();
	if (s == VICTORIE) sunet.reda(Z_VICTORIE);
	if (s == INFRANGERE) sunet.reda(Z_INFRANGERE);
	if (!faraFereastra) glfwSetInputMode(glWindow, GLFW_CURSOR, s == IN_JOC ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
	if (s == MENIU) { incepeRunda(M_EXPLORARE); modJucator = false; }
}

void alegeOptiunea() {
	const std::vector<Text> o = optiuni();
	if (optiuneAleasa < 0 || optiuneAleasa >= (int)o.size()) return;
	sunet.reda(Z_MENIU);
	switch (o[optiuneAleasa]) {
	case T_M_CONTINUA:  schimbaStarea(IN_JOC); break;
	case T_M_DIN_NOU: incepeRunda(modAparare ? M_APARARE : M_TUTORIAL); schimbaStarea(IN_JOC); break;
	case T_M_APARARE: case T_M_REIA_APARAREA: incepeRunda(M_APARARE); schimbaStarea(IN_JOC); break;
	case T_M_MISIUNE: case T_M_REIA: incepeRunda(M_TUTORIAL); schimbaStarea(IN_JOC); break;
	case T_M_PUNCT:     reiaPunctul(); schimbaStarea(IN_JOC); break;
	case T_M_EXPLORARE: incepeRunda(M_EXPLORARE); schimbaStarea(IN_JOC); break;
	case T_M_MENIU:     schimbaStarea(MENIU); break;
	case T_M_LIMBA:     limba = 1 - limba; break;
	case T_M_SUNET_DA: case T_M_SUNET_NU: sunetPornit = !sunetPornit; break;
	case T_M_IESIRE:    glfwSetWindowShouldClose(glWindow, GL_TRUE); break;
	default: break;
	}
}

void tastaInMeniu(int tasta) {
	const int nr = (int)optiuni().size();
	if (nr == 0) return;
	if (tasta == GLFW_KEY_DOWN || tasta == GLFW_KEY_S) optiuneAleasa = (optiuneAleasa + 1) % nr;
	else if (tasta == GLFW_KEY_UP || tasta == GLFW_KEY_W) optiuneAleasa = (optiuneAleasa + nr - 1) % nr;
	else if (tasta == GLFW_KEY_ENTER || tasta == GLFW_KEY_KP_ENTER) alegeOptiunea();
	else if (tasta == GLFW_KEY_ESCAPE && stareJoc == PAUZA) schimbaStarea(IN_JOC);
}

int optiuneaDeSubMouse() {
	double x, y;
	int w, h;
	glfwGetCursorPos(glWindow, &x, &y);
	glfwGetWindowSize(glWindow, &w, &h);
	if (h == 0) return -1;
	const float k = 1080.0f / h;
	const int nr = (int)optiuni().size();
	for (int i = 0; i < nr; i++) {
		glm::vec4 z = zonaOptiunii(i);
		if (x * k >= z.x && x * k < z.x + z.z && y * k >= z.y && y * k < z.y + z.w) return i;
	}
	return -1;
}

void mouseInMeniu() {
	int i = optiuneaDeSubMouse();
	if (i >= 0 && i != optiuneAleasa) { optiuneAleasa = i; sunet.reda(Z_MENIU, 0.5f); }
}

void clickInMeniu() {
	int i = optiuneaDeSubMouse();
	if (i >= 0) { optiuneAleasa = i; alegeOptiunea(); }
}

void focusFereastra(GLFWwindow*, int are) {
	if (!are && stareJoc == IN_JOC) schimbaStarea(PAUZA);
}

void cameraMeniului() {
	float t = timpEcran * 0.10f;
	glm::vec3 poz(334.0f + 2.0f * cosf(t), 6.2f + 0.5f * sinf(t * 0.7f), -337.0f + 3.0f * sinf(t));
	myCamera = gps::Camera(poz, glm::vec3(420.0f, 11.0f, -300.0f), glm::vec3(0.0f, 1.0f, 0.0f));
}

void deseneazaOptiunile() {
	const std::vector<Text> o = optiuni();
	for (int i = 0; i < (int)o.size(); i++) {
		glm::vec4 z = zonaOptiunii(i);
		const bool ales = i == optiuneAleasa;
		if (ales) {
			hud.degrade(z.x, z.y, z.z, z.w, cuAlfa(PORTOCALIU, 0.26f), cuAlfa(PORTOCALIU, 0.0f));
			hud.dreptunghi(z.x, z.y, 5.0f, z.w, PORTOCALIU);
		}
		hud.text(z.x + 26.0f, z.y + 40.0f, 38.0f, tx(o[i]), ales ? ALB : GRI, Hud::STANGA, ales ? Hud::GROS : Hud::NORMAL);
	}
}

void deseneazaComenzile(float x, float y) {
	struct Rand { const char* tasta; Text ce; };
	const Rand mers = { "W A S D", T_C_MERS }, alergare = { "Shift", T_C_ALERGARE }, salt = { tx(T_TASTA_SPATIU), T_C_SALT }, foc = { tx(T_TASTA_CLICK), T_C_FOC };
	const Rand forta = { "F", T_C_FORTA }, alege = { "1, 2, 3, 4", T_C_ALEGE }, foloseste = { "E", T_C_FOLOSESTE }, speeder = { "B", T_C_SPEEDER };
	const Rand lanterna = { "T", T_C_LANTERNA }, pauza = { "Esc", T_C_PAUZA }, ecran = { "F11", T_C_ECRAN }, camera = { "Q, C", T_C_CAMERA }, efecte = { "F, H", T_C_EFECTE }, vant = { "G", T_C_FURTUNA };
	std::vector<Rand> randuri = { mers, alergare, salt, foc };
	const Text ales = stareJoc == MENIU ? optiuni()[optiuneAleasa] : NR_TEXTE;
	if (modAparare || (stareJoc == MENIU && ales != T_M_MISIUNE && ales != T_M_EXPLORARE)) randuri.insert(randuri.end(), { forta, alege, lanterna, pauza, ecran });
	else if (modMisiune || ales == T_M_MISIUNE) randuri.insert(randuri.end(), { foloseste, speeder, lanterna, pauza, ecran });
	else randuri.insert(randuri.end(), { vant, foloseste, speeder, lanterna, pauza, ecran, camera, efecte });
	const int nr = (int)randuri.size();
	hud.dreptunghi(x - 32.0f, y - 50.0f, 534.0f, 104.0f + 38.0f * nr, cuAlfa(NEGRU, 0.82f));
	hud.text(x, y, 26.0f, tx(T_COMENZI), PORTOCALIU, Hud::STANGA, Hud::GROS, 3.0f);
	hud.dreptunghi(x, y + 14.0f, 470.0f, 2.0f, cuAlfa(ALB, 0.25f));
	for (int i = 0; i < nr; i++) {
		hud.text(x, y + 54.0f + 38.0f * i, 28.0f, randuri[i].tasta, ALB, Hud::STANGA, Hud::GROS);
		hud.text(x + 140.0f, y + 54.0f + 38.0f * i, 28.0f, tx(randuri[i].ce), GRI);
	}
}

std::string scrieTimp(double secunde) {
	char t[16];
	snprintf(t, sizeof(t), "%02d:%02d", (int)secunde / 60, (int)secunde % 60);
	return t;
}

void deseneazaMeniul() {
	const float w = hud.latime(), h = hud.inaltime();
	const float vis = glm::smoothstep(0.0f, 0.25f, timpEcran);
	if (stareJoc != MENIU) hud.dreptunghi(0, 0, w, h, cuAlfa(NEGRU, 0.45f * vis));
	hud.degrade(0, 0, 0.72f * w, h, cuAlfa(NEGRU, 0.88f * vis), cuAlfa(NEGRU, 0.0f));

	if (stareJoc == MENIU) {
		hud.dreptunghi(120.0f, 214.0f, 90.0f, 6.0f, PORTOCALIU);
		hud.text(114.0f, 330.0f, 128.0f, tx(T_TITLU), ALB, Hud::STANGA, Hud::GROS, 2.0f);
		hud.text(120.0f, 386.0f, 34.0f, tx(T_SUBTITLU), GRI);
		const Text ales = optiuni()[optiuneAleasa];
		const Text descriere = ales == T_M_MISIUNE ? T_M_DESCRIERE_TUT : ales == T_M_EXPLORARE ? T_M_DESCRIERE_EXP : T_M_DESCRIERE_AP;
		const float y = zonaOptiunii((int)optiuni().size()).y + 46.0f;
		hud.text(120.0f, y, 30.0f, tx(descriere), GRI);
		if (celMaiBunScor > 0 && ales != T_M_MISIUNE && ales != T_M_EXPLORARE) hud.text(120.0f, y + 46.0f, 34.0f, std::string(tx(T_M_RECORD)) + ": " + std::to_string(celMaiBunScor) + "  ·  " + tx(T_R_VAL) + " " + std::to_string(celMaiBunVal), PORTOCALIU, Hud::STANGA, Hud::GROS);
		if (w > 1300.0f) deseneazaComenzile(w - 590.0f, 540.0f);
	}
	else if (stareJoc == PAUZA) {
		hud.dreptunghi(120.0f, 214.0f, 90.0f, 6.0f, PORTOCALIU);
		hud.text(116.0f, 310.0f, 100.0f, tx(T_PAUZA_TITLU), ALB, Hud::STANGA, Hud::GROS, 2.0f);
		if (w > 1300.0f) deseneazaComenzile(w - 590.0f, 300.0f);
	}
	else {
		hud.dreptunghi(120.0f, 194.0f, 90.0f, 6.0f, PORTOCALIU);
		hud.text(116.0f, 290.0f, 96.0f, tx(modAparare ? (aparare.poarta() <= 0.0f ? T_POARTA_TITLU : T_DOBORAT_TITLU) : stareJoc == VICTORIE ? T_GATA_TITLU : T_PIERDUT_TITLU), ALB, Hud::STANGA, Hud::GROS, 1.0f);
		struct Rand { Text ce; std::string cat; };
		const std::string precizie = misiune.focuri() ? std::to_string(misiune.precizie()) + "%" : "-";
		const Rand aparat[] = {
			{ T_R_SCOR, std::to_string(aparare.scor()) },
			{ T_R_VAL, std::to_string(aparare.val()) },
			{ T_R_DROIZI, std::to_string(aparare.doborati()) },
			{ T_R_PRECIZIE, precizie },
			{ T_R_TIMP, scrieTimp(aparare.timp()) },
			{ T_M_RECORD, std::to_string(celMaiBunScor) },
		};
		const Rand randuri[] = {
			{ T_R_TIMP, scrieTimp(misiune.timp()) },
			{ T_R_DRUM, tx(misiune.cuSpeeder() ? T_R_CU_SPEEDER : T_R_PE_JOS) },
			{ T_R_DROIZI, std::to_string(misiune.doborate()) },
			{ T_R_FOCURI, std::to_string(misiune.focuri()) },
			{ T_R_PRECIZIE, precizie },
			{ T_R_RELUARI, std::to_string(misiune.reluari()) },
		};
		if (stareJoc == VICTORIE && celMaiBunTimp > 0.0 && !recordNou)
			hud.text(560.0f, 366.0f, 30.0f, std::string(tx(T_R_CEL_MAI_BUN)) + " " + scrieTimp(celMaiBunTimp), GRI);
		for (int i = 0; i < 6; i++) {
			hud.text(120.0f, 366.0f + 48.0f * i, 34.0f, tx(modAparare ? aparat[i].ce : randuri[i].ce), GRI);
			hud.text(440.0f, 366.0f + 48.0f * i, 36.0f, modAparare ? aparat[i].cat : randuri[i].cat, ALB, Hud::STANGA, Hud::GROS);
		}
		float x = 120.0f;
		auto insigna = [&](Text t) {
			const float l = hud.latimeText(28.0f, tx(t), Hud::GROS, 2.0f);
			hud.dreptunghi(x, 640.0f, l + 36.0f, 46.0f, PORTOCALIU);
			hud.dreptunghi(x + 2.0f, 642.0f, l + 32.0f, 42.0f, NEGRU);
			hud.text(x + 18.0f, 673.0f, 28.0f, tx(t), PORTOCALIU, Hud::STANGA, Hud::GROS, 2.0f);
			x += l + 56.0f;
		};
		if (stareJoc == VICTORIE && !misiune.alarma()) insigna(T_R_FARA_ALARMA);
		if (stareJoc == VICTORIE && misiune.focuri() == 0) insigna(T_R_FARA_FOCURI);
		if (recordNou) insigna(T_R_RECORD);
		if (modAparare && recordScor) insigna(T_R_RECORD_SCOR);
	}
	deseneazaOptiunile();
}

void deseneazaTasta(float x, float y, const char* tasta, const char* text) {
	const float lt = std::max(40.0f, hud.latimeText(30.0f, tasta, Hud::GROS) + 20.0f), l = hud.latimeText(32.0f, text);
	x -= (lt + 16.0f + l) * 0.5f;
	hud.dreptunghi(x - 2.0f, y - 2.0f, lt + 4.0f, 44.0f, ALB);
	hud.dreptunghi(x, y, lt, 40.0f, NEGRU);
	hud.text(x + lt * 0.5f, y + 30.0f, 30.0f, tasta, ALB, Hud::CENTRU, Hud::GROS);
	hud.text(x + lt + 16.0f, y + 31.0f, 32.0f, text, ALB);
}

void deseneazaIndicatia(float x, float y, const char* text) {
	const float l = hud.latimeText(32.0f, text) + 48.0f;
	hud.dreptunghi(x - l * 0.5f, y, l, 44.0f, cuAlfa(NEGRU, 0.62f));
	hud.text(x, y + 32.0f, 32.0f, text, PORTOCALIU, Hud::CENTRU);
}

void deseneazaProgresul(float cat) {
	if (cat <= 0.0f) return;
	const glm::vec2 c(hud.latime() * 0.5f, hud.inaltime() * 0.5f);
	hud.arc(c, 46.0f, 8.0f, 1.0f, cuAlfa(NEGRU, 0.55f));
	hud.arc(c, 46.0f, 8.0f, cat, PORTOCALIU);
}

glm::vec3 loculObiectivului() {
	if (misiune.etapa() == Etapa::Curier) return cetateni[0].poz + glm::vec3(0.0f, 7.4f, 0.0f);
	if (misiune.etapa() == Etapa::Releu) return RELEU_POZ + glm::vec3(0.0f, 12.0f, 0.0f);
	return OFITER_POZ + glm::vec3(0.0f, 7.6f, 0.0f);
}

void deseneazaMarcajul(glm::vec3 loc, glm::vec4 culoare) {
	const float distanta = glm::length(glm::vec2(loc.x - jucPoz.x, loc.z - jucPoz.z));
	const glm::vec2 centru(hud.latime() * 0.5f, hud.inaltime() * 0.5f);
	const glm::vec2 limita = centru - glm::vec2(90.0f, 110.0f);
	const glm::vec4 c = projection * vedereCadru * glm::vec4(loc, 1.0f);
	glm::vec2 d = glm::vec2(c.x, -c.y) / std::max(fabsf(c.w), 0.001f) * centru;
	if (c.w < 0.0f) d = -d;
	const bool afara = c.w <= 0.0f || fabsf(d.x) > limita.x || fabsf(d.y) > limita.y;
	if (afara) {
		if (c.w <= 0.0f) d.y = std::max(d.y, 0.0f) + 0.001f;
		d *= std::min(limita.x / std::max(fabsf(d.x), 0.001f), limita.y / std::max(fabsf(d.y), 0.001f));
	}
	const glm::vec2 p = centru + d;
	const float r = 11.0f + 5.0f * std::max(0.0f, 1.0f - timpObiectiv);
	hud.patrulater(p + glm::vec2(0, -r - 4), p + glm::vec2(r + 4, 0), p + glm::vec2(0, r + 4), p + glm::vec2(-r - 4, 0), cuAlfa(NEGRU, 0.55f));
	hud.patrulater(p + glm::vec2(0, -r), p + glm::vec2(r, 0), p + glm::vec2(0, r), p + glm::vec2(-r, 0), culoare);
	if (afara) {
		glm::vec2 s = glm::normalize(d), n(-s.y, s.x);
		hud.patrulater(p + s * 40.0f, p + s * 22.0f + n * 13.0f, p + s * 26.0f, p + s * 22.0f - n * 13.0f, culoare);
	}
	char t[24];
	snprintf(t, sizeof(t), "%d m", (int)roundf(distanta * METRI_PE_UNITATE));
	hud.text(p.x, p.y + 44.0f, 28.0f, t, ALB, Hud::CENTRU, Hud::GROS);
}

void deseneazaMarcajele() {
	if (tinta.tip != FARA_TINTA && tinta.tip != TINTA_USA) return;
	deseneazaMarcajul(loculObiectivului(), PORTOCALIU);
	if (misiune.etapa() != Etapa::Releu || misiune.releulELiber()) return;
	deseneazaMarcajul(misiune.areCodul() ? PANOU_POZ + glm::vec3(0.0f, 8.5f, 0.0f) : BARMAN_CAP + glm::vec3(0.0f, 3.2f, 0.0f), ALBASTRU);
}

void deseneazaMarcajScut() {
	if (scut.palpaire() < 0.12f || aparare.poarta() > 60.0f) return;
	const glm::vec3 spre = MIJLOC_SCUT - jucPoz;
	if (glm::dot(glm::vec2(spre.x, spre.z), glm::vec2(directiaPrivirii().x, directiaPrivirii().z)) > 0.0f) return;
	deseneazaMarcajul(MIJLOC_SCUT + glm::vec3(0.0f, 8.0f, 0.0f), ROSU);
}

void deseneazaDroizii() {
	const glm::vec2 centru(hud.latime() * 0.5f, hud.inaltime() * 0.5f);
	for (size_t i = 0; i < santinele.size() && i < droidVazut.size(); i++) {
		const Santinela& s = santinele[i];
		const float a = droidVazut[i];
		if (!s.activa() || a <= 0.0f) continue;
		const glm::vec4 c = projection * vedereCadru * glm::vec4(pozitieSantinela((int)i, parteaCadrului()) + glm::vec3(0.0f, s.raza() + 0.8f, 0.0f), 1.0f);
		if (c.w <= 0.5f) continue;
		const glm::vec2 p = centru + glm::vec2(c.x, -c.y) / c.w * centru + glm::vec2(0.0f, -10.0f);
		const bool dusman = s.ataca() || s.stare() == StareSantinela::Coboara;
		const glm::vec4 culoare = cuAlfa(dusman ? ROSU : s.stare() == StareSantinela::Cauta ? PORTOCALIU : ALBASTRU, a);
		const float r = dusman ? 11.0f : 8.0f;
		hud.patrulater(p + glm::vec2(-r - 4, -r - 3), p + glm::vec2(r + 4, -r - 3), p + glm::vec2(0, 5), p + glm::vec2(0, 5), cuAlfa(NEGRU, 0.55f * a));
		hud.patrulater(p + glm::vec2(-r, -r), p + glm::vec2(r, -r), p, p, culoare);
		if (s.viata() >= s.viataPlina()) continue;
		const float l = s.fel() == FelSantinela::Grea ? 96.0f : 54.0f, x = p.x - l * 0.5f, y = p.y - r - 18.0f;
		hud.dreptunghi(x - 2.0f, y - 2.0f, l + 4.0f, 11.0f, cuAlfa(NEGRU, 0.6f * a));
		hud.dreptunghi(x, y, l * s.viata() / s.viataPlina(), 7.0f, culoare);
	}
}

void deseneazaObiectivul() {
	const bool lupta = misiune.etapa() == Etapa::Releu && !misiune.releulELiber();
	const Text t = misiune.etapa() == Etapa::Curier ? T_O_CURIER : lupta ? T_O_DROIZI : misiune.etapa() == Etapa::Releu ? T_O_RELEU : T_O_PREDARE;
	const Text optional = misiune.areCodul() ? T_O_PANOU : T_O_BARMAN;
	const float nou = 1.0f - glm::smoothstep(2.5f, 3.5f, timpObiectiv);
	const float l = std::max(hud.latimeText(34.0f, tx(t)), lupta ? hud.latimeText(28.0f, tx(optional)) + 30.0f : 0.0f) + 90.0f, h = lupta ? 176.0f : 92.0f;
	hud.degrade(48.0f, 44.0f, l, h, cuAlfa(NEGRU, 0.62f), cuAlfa(NEGRU, 0.0f));
	hud.degrade(48.0f, 44.0f, l, 92.0f, cuAlfa(PORTOCALIU, 0.45f * nou), cuAlfa(PORTOCALIU, 0.0f));
	hud.dreptunghi(48.0f, 44.0f, 5.0f, h, PORTOCALIU);
	hud.text(72.0f, 78.0f, 24.0f, tx(nou > 0.5f ? T_OBIECTIV_NOU : T_OBIECTIV), PORTOCALIU, Hud::STANGA, Hud::GROS, 3.0f);
	hud.text(72.0f, 118.0f, 34.0f, tx(t), ALB);
	if (lupta) {
		const glm::vec2 p(82.0f, 145.0f);
		hud.patrulater(p + glm::vec2(0, -9), p + glm::vec2(9, 0), p + glm::vec2(0, 9), p + glm::vec2(-9, 0), ALBASTRU);
		hud.text(102.0f, 154.0f, 28.0f, tx(optional), ALBASTRU);
		float x = hud.text(72.0f, 198.0f, 28.0f, tx(T_V_DROIZI), GRI, Hud::STANGA, Hud::GROS, 2.0f) + 14.0f;
		for (int i = 0; i < Misiune::SANTINELE; i++, x += 30.0f) {
			const bool jos = i < misiune.doborate();
			hud.dreptunghi(x, 178.0f, 22.0f, 22.0f, jos ? PORTOCALIU : cuAlfa(ALB, 0.25f));
			if (!jos) hud.dreptunghi(x + 2.0f, 180.0f, 18.0f, 18.0f, NEGRU);
		}
	}
	hud.text(hud.latime() - 56.0f, 86.0f, 34.0f, scrieTimp(misiune.timp()), GRI, Hud::DREAPTA, Hud::GROS);
	const float salvat = std::min(varstaSalvare * 5.0f, 1.0f) * (1.0f - glm::smoothstep(2.4f, 3.2f, varstaSalvare));
	if (salvat > 0.0f) hud.text(hud.latime() - 56.0f, 124.0f, 28.0f, tx(T_V_SALVAT), cuAlfa(PORTOCALIU, salvat), Hud::DREAPTA, Hud::GROS, 2.0f);
}

void deseneazaBara(float x, float y, float l, Text nume, const std::string& valoare, float plin, glm::vec4 culoare) {
	hud.dreptunghi(x - 16.0f, y - 40.0f, l + 32.0f, 70.0f, cuAlfa(NEGRU, 0.50f));
	hud.text(x, y - 10.0f, 24.0f, tx(nume), GRI, Hud::STANGA, Hud::GROS, 2.0f);
	hud.text(x + l, y - 10.0f, 30.0f, valoare, culoare, Hud::DREAPTA, Hud::GROS);
	const int bucati = 20;
	const float pas = l / bucati;
	for (int i = 0; i < bucati; i++) {
		const float f = glm::clamp(plin * bucati - i, 0.0f, 1.0f);
		hud.dreptunghi(x + pas * i, y, pas - 3.0f, 16.0f, cuAlfa(ALB, 0.14f));
		if (f > 0.0f) hud.dreptunghi(x + pas * i, y, (pas - 3.0f) * f, 16.0f, culoare);
	}
}

void deseneazaStarea() {
	const float y = hud.inaltime() - 78.0f, palpaie = 0.65f + 0.35f * sinf(timpEcran * 14.0f);
	const float hp = viata.puncte();
	deseneazaBara(64.0f, y, 320.0f, T_V_VIATA, std::to_string((int)ceilf(hp)), hp / viata.maxim(), hp > 60.0f ? ALB : hp > 30.0f ? PORTOCALIU : cuAlfa(ROSU, palpaie));
	if (peSpeeder) return;
	const bool blocata = arma.blocata();
	const float cald = arma.caldura();
	deseneazaBara(hud.latime() - 384.0f, y, 320.0f, blocata ? T_V_SUPRAINCALZIT : T_V_BLASTER, "", cald, blocata ? cuAlfa(ROSU, palpaie) : cald > 0.7f ? PORTOCALIU : ALB);
}

float unghiPeEcran(glm::vec3 loc) {
	const float spre = glm::degrees(atan2f(loc.x - jucPoz.x, loc.z - jucPoz.z));
	return glm::radians(jucUnghi - spre);
}

void deseneazaArc(float mijloc, float deschidere, float raza, float grosime, glm::vec4 culoare) {
	const glm::vec2 c(hud.latime() * 0.5f, hud.inaltime() * 0.5f);
	const int bucati = 14;
	for (int i = 0; i < bucati; i++) {
		const float u0 = mijloc - deschidere + 2.0f * deschidere * i / bucati, u1 = mijloc - deschidere + 2.0f * deschidere * (i + 1) / bucati;
		const float g0 = grosime * sinf(PI_F * i / bucati), g1 = grosime * sinf(PI_F * (i + 1) / bucati);
		const glm::vec2 d0(sinf(u0), -cosf(u0)), d1(sinf(u1), -cosf(u1));
		hud.patrulater(c + d0 * raza, c + d1 * raza, c + d1 * (raza + g1), c + d0 * (raza + g0), culoare);
	}
}

void deseneazaPericolul() {
	const float w = hud.latime(), h = hud.inaltime();
	const float ranit = glm::clamp((45.0f - viata.puncte()) / 45.0f, 0.0f, 1.0f) * 0.35f;
	float lovit = 0.0f;
	for (const Ranire& r : raniri) lovit = std::max(lovit, 0.45f * (1.0f - r.varsta / 0.5f));
	const float rosu = std::max(ranit, lovit), lat = 0.16f * w;
	if (rosu > 0.0f) {
		hud.degrade(0, 0, lat, h, cuAlfa(ROSU, rosu), cuAlfa(ROSU, 0.0f));
		hud.degrade(w - lat, 0, lat, h, cuAlfa(ROSU, 0.0f), cuAlfa(ROSU, rosu));
	}
	for (const Ranire& r : raniri) deseneazaArc(unghiPeEcran(r.deUnde), 0.42f, 190.0f, 22.0f, cuAlfa(ROSU, 1.0f - r.varsta / 1.4f));
	for (const Santinela& s : santinele) {
		if (!s.activa() || s.atentie() < 0.06f || (modAparare && s.fel() != FelSantinela::Rapida && !s.peJucator()) || glm::distance(s.poz(), jucPoz) > 110.0f) continue;
		const float u = unghiPeEcran(s.poz());
		if (s.ataca()) { deseneazaArc(u, 0.10f, 150.0f, 14.0f, ROSU); continue; }
		deseneazaArc(u, 0.17f, 146.0f, 16.0f, cuAlfa(NEGRU, 0.5f));
		deseneazaArc(u, 0.17f * s.atentie(), 148.0f, 13.0f, s.atentie() > 0.4f ? PORTOCALIU : ALB);
	}
	float apel = 0.0f;
	for (const Santinela& s : santinele) if (s.transmite()) apel = std::max(apel, s.apel());
	if (apel > 0.0f) {
		const float x = w * 0.5f, l = 420.0f;
		hud.dreptunghi(x - l * 0.5f - 16.0f, 196.0f, l + 32.0f, 72.0f, cuAlfa(NEGRU, 0.6f));
		hud.text(x, 228.0f, 28.0f, tx(T_V_APEL), ROSU, Hud::CENTRU, Hud::GROS, 2.0f);
		hud.dreptunghi(x - l * 0.5f, 244.0f, l, 10.0f, cuAlfa(ALB, 0.2f));
		hud.dreptunghi(x - l * 0.5f, 244.0f, l * apel, 10.0f, ROSU);
	}
}

void deseneazaMesajul() {
	if (varstaMesaj >= SECUNDE_MESAJ) return;
	const float a = std::min(glm::smoothstep(0.0f, 0.2f, varstaMesaj), 1.0f - glm::smoothstep(SECUNDE_MESAJ - 0.6f, SECUNDE_MESAJ, varstaMesaj));
	const float x = hud.latime() * 0.5f, l = hud.latimeText(36.0f, tx(mesaj), Hud::GROS) + 80.0f, y = modAparare ? 390.0f : 290.0f;
	hud.degrade(x - l * 0.5f, y, l * 0.5f, 60.0f, cuAlfa(NEGRU, 0.0f), cuAlfa(NEGRU, 0.7f * a));
	hud.degrade(x, y, l * 0.5f, 60.0f, cuAlfa(NEGRU, 0.7f * a), cuAlfa(NEGRU, 0.0f));
	hud.text(x, y + 42.0f, 36.0f, tx(mesaj), cuAlfa(ALB, a), Hud::CENTRU, Hud::GROS);
}

void deseneazaTintaArmei() {
	const glm::vec2 c(hud.latime() * 0.5f, hud.inaltime() * 0.5f);
	const float d = 9.0f + 9.0f * glm::clamp(arma.pauza() / Arma::PAUZA, 0.0f, 1.0f);
	for (int trecere = 0; trecere < 2; trecere++) {
		const float g = trecere == 0 ? 5.0f : 2.5f, m = trecere == 0 ? 1.5f : 0.0f;
		const glm::vec4 cul = trecere == 0 ? cuAlfa(NEGRU, 0.45f) : cuAlfa(ALB, 0.9f);
		hud.linie(c + glm::vec2(d - m, 0), c + glm::vec2(d + 10 + m, 0), g, cul);
		hud.linie(c - glm::vec2(d - m, 0), c - glm::vec2(d + 10 + m, 0), g, cul);
		hud.linie(c + glm::vec2(0, d - m), c + glm::vec2(0, d + 10 + m), g, cul);
		hud.linie(c - glm::vec2(0, d - m), c - glm::vec2(0, d + 10 + m), g, cul);
	}
	if (marcajLovitura <= 0.0f) return;
	const float m = marcajLovitura / 0.28f, r0 = 16.0f + 10.0f * (1.0f - m), r1 = r0 + (marcajDoborat ? 20.0f : 12.0f);
	for (const glm::vec2& s : { glm::vec2(1, 1), glm::vec2(1, -1), glm::vec2(-1, 1), glm::vec2(-1, -1) })
		hud.linie(c + s * r0 * 0.71f, c + s * r1 * 0.71f, marcajDoborat ? 5.0f : 3.5f, cuAlfa(marcajDoborat ? ROSU : ALB, m));
}

void deseneazaDialogul() {
	const Replica& r = dialog->replici[replica];
	const std::string text = tx(r.text);
	const float l = std::min(1180.0f, hud.latime() - 120.0f), x = (hud.latime() - l) * 0.5f, y = 800.0f;
	hud.dreptunghi(x, y, l, 200.0f, cuAlfa(NEGRU, 0.80f));
	hud.dreptunghi(x, y, l, 3.0f, PORTOCALIU);
	hud.text(x + 36.0f, y + 48.0f, 28.0f, tx(r.vorbitor), PORTOCALIU, Hud::STANGA, Hud::GROS, 3.0f);
	size_t ramase = (size_t)litereAfisate;
	const std::vector<std::string> randuri = hud.randuri(38.0f, text, l - 72.0f);
	for (size_t i = 0; i < randuri.size() && ramase > 0; i++) {
		size_t n = 0;
		while (n < randuri[i].size() && n < ramase) urmatorulCaracter(randuri[i], n);
		hud.text(x + 36.0f, y + 98.0f + 44.0f * i, 38.0f, randuri[i].substr(0, n), ALB);
		ramase -= std::min(ramase, randuri[i].size() + 1);
	}
	if (litereAfisate >= (float)text.size())
		deseneazaTasta(x + l - 36.0f - (56.0f + hud.latimeText(32.0f, tx(T_A_MAI_DEPARTE))) * 0.5f, y + 148.0f, "E", tx(T_A_MAI_DEPARTE));
}

void deseneazaApararea() {
	const float w = hud.latime(), x = w * 0.5f, palpaie = 0.65f + 0.35f * sinf(timpEcran * 14.0f);
	const float plin = aparare.poarta() / Aparare::POARTA_PLINA;
	const glm::vec4 culoareScut = plin > 0.5f ? ALBASTRU : plin > 0.25f ? PORTOCALIU : cuAlfa(ROSU, palpaie);
	deseneazaBara(x - 260.0f, 84.0f, 520.0f, T_V_POARTA, std::to_string((int)ceilf(aparare.poarta())) + "%", plin, culoareScut);

	const std::string val = std::string(tx(T_V_VAL)) + " " + std::to_string(aparare.val());
	hud.degrade(48.0f, 44.0f, 330.0f, 96.0f, cuAlfa(NEGRU, 0.62f), cuAlfa(NEGRU, 0.0f));
	hud.dreptunghi(48.0f, 44.0f, 5.0f, 96.0f, PORTOCALIU);
	hud.text(72.0f, 88.0f, 44.0f, val, ALB, Hud::STANGA, Hud::GROS, 2.0f);
	hud.text(72.0f, 124.0f, 28.0f, std::string(tx(T_V_RAMASI)) + ": " + std::to_string(aparare.ramasi(santineleActive())), GRI);

	hud.text(w - 56.0f, 78.0f, 24.0f, tx(T_V_SCOR), GRI, Hud::DREAPTA, Hud::GROS, 2.0f);
	hud.text(w - 56.0f, 122.0f, 50.0f, std::to_string(aparare.scor()), ALB, Hud::DREAPTA, Hud::GROS);
	if (aparare.multiplicator() > 1 && aparare.lant() > 0.0f) {
		hud.text(w - 56.0f, 164.0f, 38.0f, "x" + std::to_string(aparare.multiplicator()), PORTOCALIU, Hud::DREAPTA, Hud::GROS);
		hud.dreptunghi(w - 56.0f - 120.0f * aparare.lant(), 174.0f, 120.0f * aparare.lant(), 5.0f, PORTOCALIU);
	}

	const float y = hud.inaltime() - 78.0f;
	const int forte = aparare.forte();
	const float pas = 24.0f, l = pas * Aparare::DROIZI_PENTRU_FORTA;
	hud.dreptunghi(x - l * 0.5f - 16.0f, y - 40.0f, l + 32.0f, 70.0f, cuAlfa(NEGRU, 0.5f));
	hud.text(x - l * 0.5f, y - 10.0f, 24.0f, tx(T_V_FORTA), forte > 0 ? ALB : GRI, Hud::STANGA, Hud::GROS, 2.0f);
	hud.text(x + l * 0.5f, y - 10.0f, 28.0f, forte > 0 ? "x" + std::to_string(forte) : std::to_string(aparare.spreForta()) + "/" + std::to_string(Aparare::DROIZI_PENTRU_FORTA), forte > 0 ? ROSU : GRI, Hud::DREAPTA, Hud::GROS);
	for (int i = 0; i < Aparare::DROIZI_PENTRU_FORTA; i++) {
		const bool are = i < aparare.spreForta();
		hud.dreptunghi(x - l * 0.5f + pas * i, y, pas - 4.0f, 16.0f, are ? ROSU : cuAlfa(ALB, 0.14f));
	}
	if (forte > 0 && aparare.activa()) deseneazaTasta(x, y - 100.0f, "F", tx(T_V_FORTA));

	const FazaAparare faza = aparare.faza();
	if (faza == FazaAparare::Pregatire && varstaVal < 4.0f) {
		const float a = std::min(glm::smoothstep(0.0f, 0.3f, varstaVal), 1.0f - glm::smoothstep(3.2f, 4.0f, varstaVal));
		hud.text(x, 280.0f, 110.0f, val, cuAlfa(ALB, a), Hud::CENTRU, Hud::GROS, 6.0f);
		const Text ce = aparare.val() == 1 ? T_S_VAL_1 : aparare.val() == 2 ? T_S_VAL_2 : aparare.val() == 4 ? T_S_VAL_4 : aparare.furtuna() ? T_S_VAL_FURTUNA : NR_TEXTE;
		if (ce != NR_TEXTE) hud.text(x, 334.0f, 36.0f, tx(ce), cuAlfa(PORTOCALIU, a), Hud::CENTRU);
	}
	if (faza != FazaAparare::Alegere) return;
	hud.text(x, 280.0f, 60.0f, tx(T_V_VAL_TRECUT), ALB, Hud::CENTRU, Hud::GROS, 4.0f);
	hud.text(x, 326.0f, 32.0f, std::string(tx(T_V_ALEGE)) + "  ·  " + std::to_string((int)ceilf(aparare.asteptare())), PORTOCALIU, Hud::CENTRU, Hud::GROS, 2.0f);
	const int carti = (int)aparare.variante().size();
	const float spatiu = 24.0f, sus = 600.0f, lat = std::min(380.0f, (w - 80.0f - spatiu * (carti - 1)) / carti);
	const Text nume[] = { T_B_VIATA, T_B_RACIRE, T_B_SOLDAT, T_B_REPARATIE }, ce[] = { T_B_VIATA_D, T_B_RACIRE_D, T_B_SOLDAT_D, T_B_REPARATIE_D };
	for (int i = 0; i < carti; i++) {
		const float cx = x + (i - 0.5f * (carti - 1)) * (lat + spatiu) - lat * 0.5f;
		const int b = (int)aparare.variante()[i];
		hud.dreptunghi(cx, sus, lat, 190.0f, cuAlfa(NEGRU, 0.78f));
		hud.dreptunghi(cx, sus, lat, 4.0f, PORTOCALIU);
		hud.dreptunghi(cx + 24.0f, sus + 28.0f, 46.0f, 46.0f, ALB);
		hud.dreptunghi(cx + 26.0f, sus + 30.0f, 42.0f, 42.0f, NEGRU);
		hud.text(cx + 47.0f, sus + 62.0f, 32.0f, std::to_string(i + 1), ALB, Hud::CENTRU, Hud::GROS);
		hud.text(cx + 88.0f, sus + 64.0f, 40.0f, tx(nume[b]), ALB, Hud::STANGA, Hud::GROS);
		std::string descriere = tx(ce[b]);
		if (nume[b] == T_B_VIATA) descriere += " " + std::to_string((int)(viata.maxim() + BONUS_VIATA));
		const std::vector<std::string> randuri = hud.randuri(28.0f, descriere, lat - 48.0f);
		for (size_t k = 0; k < randuri.size(); k++) hud.text(cx + 24.0f, sus + 116.0f + 34.0f * k, 28.0f, randuri[k], GRI);
	}
}

void deseneazaHudJoc() {
	if (dialog) { deseneazaDialogul(); return; }
	if (!viata.inViata()) {
		hud.dreptunghi(0, 0, hud.latime(), hud.inaltime(), cuAlfa(glm::vec4(0.25f, 0.0f, 0.0f, 1.0f), 0.55f * glm::smoothstep(0.0f, SECUNDE_MOARTE, timpMoarte)));
		return;
	}
	if (modMisiune) {
		deseneazaPericolul();
		deseneazaDroizii();
		deseneazaMarcajele();
		deseneazaObiectivul();
		deseneazaStarea();
		deseneazaMesajul();
	}
	if (modAparare) {
		deseneazaPericolul();
		deseneazaDroizii();
		if (aparare.activa()) deseneazaMarcajScut();
		deseneazaApararea();
		deseneazaStarea();
		deseneazaMesajul();
	}
	if (!modJucator) return;

	const float x = hud.latime() * 0.5f, y = 660.0f;
	if (peSpeeder) {
		if (modMisiune && glm::distance(glm::vec2(jucPoz.x, jucPoz.z), glm::vec2(loculObiectivului().x, loculObiectivului().z)) < 40.0f)
			deseneazaTasta(x, y, "B", tx(T_A_COBOARA));
		return;
	}
	deseneazaTintaArmei();
	switch (tinta.tip) {
	case TINTA_CURIER: deseneazaTasta(x, y, "E", tx(T_A_CURIER)); return;
	case TINTA_OFITER: deseneazaTasta(x, y, "E", tx(T_A_OFITER)); return;
	case TINTA_BARMAN: deseneazaTasta(x, y, "E", tx(T_A_BARMAN)); return;
	case TINTA_PANOU:
		if (!misiune.areCodul()) { deseneazaIndicatia(x, y, tx(T_A_PANOU_COD)); return; }
		deseneazaTasta(x, y, "E", tx(T_A_PANOU));
		deseneazaProgresul(progresPanou);
		return;
	case TINTA_RELEU:
		if (!misiune.releulELiber()) { deseneazaIndicatia(x, y, tx(T_A_RELEU_BLOCAT)); return; }
		deseneazaTasta(x, y, "E", tx(T_A_RELEU));
		deseneazaProgresul(progresReleu);
		return;
	case TINTA_USA:
		if (!tinta.inFata) break;
		deseneazaTasta(x, y, "E", tx((tinta.usa < NR_USI_IMPERIALE ? usaDeschisa[tinta.usa] : usaSatDeschisa[tinta.usa - NR_USI_IMPERIALE]) ? T_A_INCHIDE : T_A_DESCHIDE));
		return;
	case FARA_TINTA: break;
	}
	if (speederApropiat() >= 0) deseneazaTasta(x, y, "B", tx(T_A_URCA));
}

void deseneazaInterfata() {
	hud.incepe(retina_width, retina_height);
	if (stareJoc == IN_JOC) deseneazaHudJoc();
	else deseneazaMeniul();
	hud.termina();
}
