#pragma once
// interfata.h - regulile misiunii (E, dialog, releu), inceputul unei runde, meniurile si HUD-ul.
// Se include in main.cpp dupa functiile jucatorului si ale armei.

Hud hud;
glm::mat4 vedereCadru(1.0f);                  // view-ul ultimului cadru desenat, pentru marcajul obiectivului

const glm::vec4 ALB(0.93f, 0.95f, 0.98f, 1.0f), GRI(0.66f, 0.70f, 0.76f, 1.0f);
const glm::vec4 PORTOCALIU(1.0f, 0.66f, 0.24f, 1.0f), NEGRU(0.02f, 0.03f, 0.05f, 1.0f);
const float METRI_PE_UNITATE = 0.3f;          // un om are ~6 unitati inaltime

glm::vec4 cuAlfa(glm::vec4 c, float a) { c.a *= a; return c; }

// ---------------------------------------------------------------------------------------------------
// CE SE POATE FOLOSI CU E

glm::vec3 ochiiJucatorului() { return jucPoz + glm::vec3(0.0f, ochiCurent, 0.0f); }

glm::vec3 directiaPrivirii() {
	float u = glm::radians(jucUnghi), p = glm::radians(jucPitch);
	return glm::vec3(sinf(u) * cosf(p), sinf(p), cosf(u) * cosf(p));
}

// unghiul (grade) dintre privire si punct, sau -1 daca punctul e prea departe, in lateral ori dupa un perete
float unghiSpre(glm::vec3 punct, float razaMaxima) {
	glm::vec3 d = punct - ochiiJucatorului();
	float l = glm::length(d);
	if (l > razaMaxima || l < 0.01f) return -1.0f;
	d /= l;
	float unghi = glm::degrees(acosf(glm::clamp(glm::dot(d, directiaPrivirii()), -1.0f, 1.0f)));
	float t;
	if (unghi > 35.0f || lume.raza(ochiiJucatorului(), d, l - 0.5f, t)) return -1.0f;
	return unghi;
}

// un singur obiect: cel mai aproape de centrul ecranului
Tinta cautaTinta() {
	Tinta t = { FARA_TINTA, -1, false };
	if (!modJucator || peSpeeder || turOn) return t;
	float unghi = 1e9f;
	if (modMisiune) {
		float u = -1.0f;
		TipTinta tip = FARA_TINTA;
		if (misiune.etapa() == Etapa::Curier && cetateni[0].stare == LA_POARTA) {
			tip = TINTA_CURIER; u = unghiSpre(cetateni[0].poz + glm::vec3(0.0f, 4.2f, 0.0f), 11.0f);
		}
		else if (misiune.etapa() == Etapa::Releu) {
			tip = TINTA_RELEU; u = unghiSpre(glm::vec3(matriceReleu() * glm::vec4(0.0f, 3.4f, 2.0f, 1.0f)), 8.0f);
		}
		else if (misiune.etapa() == Etapa::Predare) {
			tip = TINTA_OFITER; u = unghiSpre(OFITER_POZ + glm::vec3(0.0f, 4.6f, 0.0f), 11.0f);
		}
		if (u >= 0.0f) { t.tip = tip; t.inFata = true; unghi = u; }
	}
	// o usa trece in fata doar daca privim spre ea, iar obiectul misiunii e mai la margine
	bool usaInFata = false;
	int usa = usaApropiata(&usaInFata);
	if (usa >= 0 && (t.tip == FARA_TINTA || (usaInFata && unghi > 12.0f))) t = { TINTA_USA, usa, usaInFata };
	return t;
}

void pornesteDialogul(const Dialog& d) {
	dialog = &d;
	replica = 0;
	litereAfisate = 0.0f;
	focCerut = false;
}

void etapaNoua() { timpObiectiv = 0.0f; }

void avanseazaDialogul() {
	if (!dialog) return;
	const std::string text = tx(dialog->replici[replica].text);
	if (litereAfisate < (float)text.size()) { litereAfisate = (float)text.size(); return; }   // intai se arata tot textul
	litereAfisate = 0.0f;
	if (++replica < dialog->nr) return;
	const Eveniment e = dialog->laFinal;
	dialog = nullptr;
	if (!misiune.primeste(e)) return;
	etapaNoua();
	if (e == Eveniment::CurierAscultat) { curierAsteapta = false; cetateni[0].timp = 0.8f; }   // lasa mainile jos si pleaca
	if (e == Eveniment::MemoriePredata) schimbaStarea(VICTORIE);
}

void apasaE() {
	tinta = cautaTinta();
	switch (tinta.tip) {
	case TINTA_CURIER: pornesteDialogul(dialogCurier); break;
	case TINTA_OFITER: pornesteDialogul(dialogPredare); break;
	case TINTA_RELEU:  eTinutLaReleu = true; break;
	case TINTA_USA: {
		bool& deschisa = tinta.usa < NR_USI_IMPERIALE ? usaDeschisa[tinta.usa] : usaSatDeschisa[tinta.usa - NR_USI_IMPERIALE];
		deschisa = !deschisa;
		break;
	}
	case FARA_TINTA: break;
	}
}

// partea din misiune care curge cu timpul; un pas al simularii
void actualizeazaMisiune(float dt) {
	timpObiectiv += dt;
	if (dialog) litereAfisate += 55.0f * dt;
	tinta = cautaTinta();
	if (!modMisiune) return;
	misiune.actualizeaza(dt);
	if (peSpeeder) misiune.folosesteSpeeder();

	// memoria iese doar daca E ramane apasat; dupa ce a iesit, E trebuie ridicat inainte de alta actiune
	eTinutLaReleu = eTinutLaReleu && pressedKeys[GLFW_KEY_E] && tinta.tip == TINTA_RELEU;
	progresReleu = eTinutLaReleu ? progresReleu + dt / SECUNDE_LA_RELEU : 0.0f;
	if (progresReleu >= 1.0f) {
		eTinutLaReleu = false;
		progresReleu = 0.0f;
		if (misiune.primeste(Eveniment::MemorieLuata)) etapaNoua();
	}
}

// ---------------------------------------------------------------------------------------------------
// INCEPUTUL UNEI RUNDE: totul revine la pozitiile de start, deci nimic nu ramane din runda trecuta

void incepeRunda(bool cuMisiune) {
	modMisiune = cuMisiune;
	misiune.incepe();
	dialog = nullptr;
	replica = 0;
	tinta = { FARA_TINTA, -1, false };
	eTinutLaReleu = false;
	progresReleu = 0.0f;
	timpObiectiv = 0.0f;
	timpJoc = 0.0;
	timpDuel = 0.0f;

	modJucator = true;
	turOn = false;
	jucPoz = START_JUCATOR;
	jucPoz.y = lume.inaltimeSol(jucPoz.x, jucPoz.z, 1000.0f, 0.0f);
	jucUnghi = cuMisiune ? 90.0f : -90.0f;    // misiunea incepe cu fata spre curier
	jucPitch = cuMisiune ? -3.0f : -12.0f;
	jucFaza = jucMers = jucVy = 0.0f;
	ochiCurent = JUC_OCHI;
	lanternaOn = false;
	peSpeeder = false;
	speederViteza = rotireTaste = 0.0f;
	for (int i = 0; i < NR_SPEEDERE; i++) { speedere[i] = SPEEDERE_START[i]; unghiSpeedere[i] = 90.0f; }
	focuri.clear();
	pauza = afisare = 0.0f;
	focNou = focCerut = false;

	for (int i = 0; i < NR_USI_IMPERIALE; i++) { usaDeschidere[i] = 0.0f; usaDeschisa[i] = false; }
	for (int i = 0; i < NR_USI_SAT; i++) { usaSatDeschidere[i] = 0.0f; usaSatDeschisa[i] = false; usaSatCeruta[i] = false; }
	if (cuMisiune) {                          // tastele grafice nu merg in misiune, deci pornim cu imaginea normala
		iluminareOn = umbreOn = sabiiOn = true;
		ceataOn = flatOn = false;
		modPoligon = GL_FILL;
	}

	curierAsteapta = curierulMisiunii = cuMisiune;
	initCetateni();
	initPatrule();
	initATST();
	initAnimale();
	if (cuMisiune) cetateni[0].distanta = std::max(0.0f, lungimeTraseu[cetateni[0].traseu] - 24.0f);   // ajunge la poarta in ~5 secunde
	stareVeche = stareaCurenta();
}

// ---------------------------------------------------------------------------------------------------
// MENIURI

int optiuneAleasa = 0;
float timpEcran = 0.0f;                       // de cate secunde e deschis ecranul curent (timp real, si in pauza)

std::vector<Text> optiuni() {
	switch (stareJoc) {
	case MENIU: return { T_M_MISIUNE, T_M_EXPLORARE, T_M_LIMBA, T_M_IESIRE };
	case PAUZA:
		if (modMisiune) return { T_M_CONTINUA, T_M_REIA, T_M_MENIU, T_M_IESIRE };
		return { T_M_CONTINUA, T_M_MENIU, T_M_IESIRE };
	case VICTORIE: case INFRANGERE: return { T_M_DIN_NOU, T_M_EXPLORARE, T_M_MENIU };
	case IN_JOC: break;
	}
	return {};
}

// locul optiunii i pe ecran: x, y, latime, inaltime
glm::vec4 zonaOptiunii(int i) {
	float y = stareJoc == MENIU ? 500.0f : stareJoc == PAUZA ? 400.0f : 640.0f;
	return glm::vec4(120.0f, y + 66.0f * i, 520.0f, 58.0f);
}

void schimbaStarea(StareJoc s) {
	stareJoc = s;
	optiuneAleasa = 0;
	timpEcran = 0.0f;
	focCerut = false;
	eTinutLaReleu = false;
	firstMouse = true;                        // fara saritura de camera cand mouse-ul revine in joc
	if (!faraFereastra) glfwSetInputMode(glWindow, GLFW_CURSOR, s == IN_JOC ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
	if (s == MENIU) { incepeRunda(false); modJucator = false; }   // in spatele meniului lumea merge mai departe
}

void alegeOptiunea() {
	const std::vector<Text> o = optiuni();
	if (optiuneAleasa < 0 || optiuneAleasa >= (int)o.size()) return;
	switch (o[optiuneAleasa]) {
	case T_M_CONTINUA:  schimbaStarea(IN_JOC); break;
	case T_M_MISIUNE: case T_M_REIA: case T_M_DIN_NOU: incepeRunda(true); schimbaStarea(IN_JOC); break;
	case T_M_EXPLORARE: incepeRunda(false); schimbaStarea(IN_JOC); break;
	case T_M_MENIU:     schimbaStarea(MENIU); break;
	case T_M_LIMBA:     limba = 1 - limba; break;
	case T_M_IESIRE:    glfwSetWindowShouldClose(glWindow, GL_TRUE); break;
	default: break;
	}
}

void tastaInMeniu(int tasta) {
	const int nr = (int)optiuni().size();
	if (tasta == GLFW_KEY_DOWN || tasta == GLFW_KEY_S) optiuneAleasa = (optiuneAleasa + 1) % nr;
	else if (tasta == GLFW_KEY_UP || tasta == GLFW_KEY_W) optiuneAleasa = (optiuneAleasa + nr - 1) % nr;
	else if (tasta == GLFW_KEY_ENTER || tasta == GLFW_KEY_KP_ENTER) alegeOptiunea();
	else if (tasta == GLFW_KEY_ESCAPE && stareJoc == PAUZA) schimbaStarea(IN_JOC);
}

// optiunea de sub cursor, sau -1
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
	if (i >= 0) optiuneAleasa = i;
}

void clickInMeniu() {
	int i = optiuneaDeSubMouse();
	if (i >= 0) { optiuneAleasa = i; alegeOptiunea(); }
}

// fereastra a pierdut focusul: jocul nu merge mai departe singur
void focusFereastra(GLFWwindow*, int are) {
	if (!are && stareJoc == IN_JOC) schimbaStarea(PAUZA);
}

// camera din spatele meniului se misca incet prin poarta bazei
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
	const Rand randuri[] = {
		{ "W A S D", T_C_MERS }, { "Shift", T_C_ALERGARE }, { tx(T_TASTA_SPATIU), T_C_SALT }, { tx(T_TASTA_CLICK), T_C_FOC },
		{ "E", T_C_FOLOSESTE }, { "B", T_C_SPEEDER }, { "T", T_C_LANTERNA }, { "Esc", T_C_PAUZA }, { "F11", T_C_ECRAN }, { "Q, C", T_C_CAMERA },
	};
	const int nr = (stareJoc == PAUZA && modMisiune) ? 9 : 10;   // Q si C merg doar in explorare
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
		if (w > 1300.0f) deseneazaComenzile(w - 590.0f, 540.0f);
	}
	else if (stareJoc == PAUZA) {
		hud.dreptunghi(120.0f, 214.0f, 90.0f, 6.0f, PORTOCALIU);
		hud.text(116.0f, 310.0f, 100.0f, tx(T_PAUZA_TITLU), ALB, Hud::STANGA, Hud::GROS, 2.0f);
		if (w > 1300.0f) deseneazaComenzile(w - 590.0f, 300.0f);
	}
	else {
		hud.dreptunghi(120.0f, 194.0f, 90.0f, 6.0f, PORTOCALIU);
		hud.text(116.0f, 290.0f, 96.0f, tx(stareJoc == VICTORIE ? T_GATA_TITLU : T_PIERDUT_TITLU), ALB, Hud::STANGA, Hud::GROS, 1.0f);
		struct Rand { Text ce; std::string cat; };
		const Rand randuri[] = {
			{ T_R_TIMP, scrieTimp(misiune.timp()) },
			{ T_R_DRUM, tx(misiune.cuSpeeder() ? T_R_CU_SPEEDER : T_R_PE_JOS) },
			{ T_R_FOCURI, std::to_string(misiune.focuri()) },
		};
		for (int i = 0; i < 3; i++) {
			hud.text(120.0f, 376.0f + 52.0f * i, 34.0f, tx(randuri[i].ce), GRI);
			hud.text(420.0f, 376.0f + 52.0f * i, 36.0f, randuri[i].cat, ALB, Hud::STANGA, Hud::GROS);
		}
		if (stareJoc == VICTORIE && misiune.focuri() == 0) {
			const float l = hud.latimeText(28.0f, tx(T_R_FARA_FOCURI), Hud::GROS, 2.0f);
			hud.dreptunghi(120.0f, 536.0f, l + 36.0f, 46.0f, PORTOCALIU);
			hud.dreptunghi(122.0f, 538.0f, l + 32.0f, 42.0f, NEGRU);
			hud.text(138.0f, 569.0f, 28.0f, tx(T_R_FARA_FOCURI), PORTOCALIU, Hud::STANGA, Hud::GROS, 2.0f);
		}
	}
	deseneazaOptiunile();
}

// ---------------------------------------------------------------------------------------------------
// HUD IN JOC

// o tasta intr-un patrat, apoi ce face; centrat la x
void deseneazaTasta(float x, float y, const char* tasta, const char* text) {
	const float lt = std::max(40.0f, hud.latimeText(30.0f, tasta, Hud::GROS) + 20.0f), l = hud.latimeText(32.0f, text);
	x -= (lt + 16.0f + l) * 0.5f;
	hud.dreptunghi(x - 2.0f, y - 2.0f, lt + 4.0f, 44.0f, ALB);
	hud.dreptunghi(x, y, lt, 40.0f, NEGRU);
	hud.text(x + lt * 0.5f, y + 30.0f, 30.0f, tasta, ALB, Hud::CENTRU, Hud::GROS);
	hud.text(x + lt + 16.0f, y + 31.0f, 32.0f, text, ALB);
}

glm::vec3 loculObiectivului() {
	if (misiune.etapa() == Etapa::Curier) return cetateni[0].poz + glm::vec3(0.0f, 7.4f, 0.0f);
	if (misiune.etapa() == Etapa::Releu) return RELEU_POZ + glm::vec3(0.0f, 12.0f, 0.0f);
	return OFITER_POZ + glm::vec3(0.0f, 7.6f, 0.0f);
}

// rombul de deasupra obiectivului; daca obiectivul nu e in imagine, ramane la margine cu o sageata spre el
void deseneazaMarcajul() {
	if (tinta.tip != FARA_TINTA && tinta.tip != TINTA_USA) return;   // am ajuns: ramane doar mesajul de la E
	const glm::vec3 loc = loculObiectivului();
	const float distanta = glm::length(glm::vec2(loc.x - jucPoz.x, loc.z - jucPoz.z));
	const glm::vec2 centru(hud.latime() * 0.5f, hud.inaltime() * 0.5f);
	const glm::vec2 limita = centru - glm::vec2(90.0f, 110.0f);
	const glm::vec4 c = projection * vedereCadru * glm::vec4(loc, 1.0f);
	glm::vec2 d = glm::vec2(c.x, -c.y) / std::max(fabsf(c.w), 0.001f) * centru;   // fata de centrul ecranului
	if (c.w < 0.0f) d = -d;                                                        // punct in spatele camerei: proiectia iese in oglinda
	const bool afara = c.w <= 0.0f || fabsf(d.x) > limita.x || fabsf(d.y) > limita.y;
	if (afara) {
		if (c.w <= 0.0f) d.y = std::max(d.y, 0.0f) + 0.001f;
		d *= std::min(limita.x / std::max(fabsf(d.x), 0.001f), limita.y / std::max(fabsf(d.y), 0.001f));
	}
	const glm::vec2 p = centru + d;
	const float r = 11.0f + 5.0f * std::max(0.0f, 1.0f - timpObiectiv);
	hud.patrulater(p + glm::vec2(0, -r - 4), p + glm::vec2(r + 4, 0), p + glm::vec2(0, r + 4), p + glm::vec2(-r - 4, 0), cuAlfa(NEGRU, 0.55f));
	hud.patrulater(p + glm::vec2(0, -r), p + glm::vec2(r, 0), p + glm::vec2(0, r), p + glm::vec2(-r, 0), PORTOCALIU);
	if (afara) {
		glm::vec2 s = glm::normalize(d), n(-s.y, s.x);
		hud.patrulater(p + s * 40.0f, p + s * 22.0f + n * 13.0f, p + s * 26.0f, p + s * 22.0f - n * 13.0f, PORTOCALIU);
	}
	char t[24];
	snprintf(t, sizeof(t), "%d m", (int)roundf(distanta * METRI_PE_UNITATE));
	hud.text(p.x, p.y + 44.0f, 28.0f, t, ALB, Hud::CENTRU, Hud::GROS);
}

void deseneazaObiectivul() {
	const Text t = misiune.etapa() == Etapa::Curier ? T_O_CURIER : misiune.etapa() == Etapa::Releu ? T_O_RELEU : T_O_PREDARE;
	const float nou = 1.0f - glm::smoothstep(2.5f, 3.5f, timpObiectiv);   // 1 cat timp obiectivul abia s-a schimbat
	const float l = hud.latimeText(34.0f, tx(t)) + 90.0f;
	hud.degrade(48.0f, 44.0f, l, 92.0f, cuAlfa(NEGRU, 0.62f), cuAlfa(NEGRU, 0.0f));
	hud.degrade(48.0f, 44.0f, l, 92.0f, cuAlfa(PORTOCALIU, 0.45f * nou), cuAlfa(PORTOCALIU, 0.0f));
	hud.dreptunghi(48.0f, 44.0f, 5.0f, 92.0f, PORTOCALIU);
	hud.text(72.0f, 78.0f, 24.0f, tx(nou > 0.5f ? T_OBIECTIV_NOU : T_OBIECTIV), PORTOCALIU, Hud::STANGA, Hud::GROS, 3.0f);
	hud.text(72.0f, 118.0f, 34.0f, tx(t), ALB);
	hud.text(hud.latime() - 56.0f, 86.0f, 34.0f, scrieTimp(misiune.timp()), GRI, Hud::DREAPTA, Hud::GROS);
}

void deseneazaTintaArmei() {
	const glm::vec2 c(hud.latime() * 0.5f, hud.inaltime() * 0.5f);
	const float d = 9.0f + 9.0f * glm::clamp(pauza / 0.18f, 0.0f, 1.0f);   // se deschide la fiecare foc
	for (int trecere = 0; trecere < 2; trecere++) {
		const float g = trecere == 0 ? 5.0f : 2.5f, m = trecere == 0 ? 1.5f : 0.0f;
		const glm::vec4 cul = trecere == 0 ? cuAlfa(NEGRU, 0.45f) : cuAlfa(ALB, 0.9f);
		hud.linie(c + glm::vec2(d - m, 0), c + glm::vec2(d + 10 + m, 0), g, cul);
		hud.linie(c - glm::vec2(d - m, 0), c - glm::vec2(d + 10 + m, 0), g, cul);
		hud.linie(c + glm::vec2(0, d - m), c + glm::vec2(0, d + 10 + m), g, cul);
		hud.linie(c - glm::vec2(0, d - m), c - glm::vec2(0, d + 10 + m), g, cul);
	}
}

void deseneazaDialogul() {
	const Replica& r = dialog->replici[replica];
	const std::string text = tx(r.text);
	const float l = std::min(1180.0f, hud.latime() - 120.0f), x = (hud.latime() - l) * 0.5f, y = 800.0f;
	hud.dreptunghi(x, y, l, 200.0f, cuAlfa(NEGRU, 0.80f));
	hud.dreptunghi(x, y, l, 3.0f, PORTOCALIU);
	hud.text(x + 36.0f, y + 48.0f, 28.0f, tx(r.vorbitor), PORTOCALIU, Hud::STANGA, Hud::GROS, 3.0f);
	// randurile se impart dupa textul intreg, ca un cuvant sa nu sara pe randul urmator in timp ce apare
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

void deseneazaHudJoc() {
	if (dialog) { deseneazaDialogul(); return; }
	if (modMisiune) { deseneazaMarcajul(); deseneazaObiectivul(); }
	if (!modJucator) return;

	const float x = hud.latime() * 0.5f, y = 660.0f;
	if (peSpeeder) {
		// langa obiectiv se coboara, pentru ca E merge doar pe jos
		if (modMisiune && glm::distance(glm::vec2(jucPoz.x, jucPoz.z), glm::vec2(loculObiectivului().x, loculObiectivului().z)) < 40.0f)
			deseneazaTasta(x, y, "B", tx(T_A_COBOARA));
		return;
	}
	deseneazaTintaArmei();
	switch (tinta.tip) {
	case TINTA_CURIER: deseneazaTasta(x, y, "E", tx(T_A_CURIER)); return;
	case TINTA_OFITER: deseneazaTasta(x, y, "E", tx(T_A_OFITER)); return;
	case TINTA_RELEU:
		deseneazaTasta(x, y, "E", tx(T_A_RELEU));
		if (progresReleu > 0.0f) {
			hud.arc(glm::vec2(x, 540.0f), 46.0f, 8.0f, 1.0f, cuAlfa(NEGRU, 0.55f));
			hud.arc(glm::vec2(x, 540.0f), 46.0f, 8.0f, progresReleu, PORTOCALIU);
		}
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
