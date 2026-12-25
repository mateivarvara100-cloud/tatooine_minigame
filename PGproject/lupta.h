#pragma once

#include <random>
#include "Raze.hpp"

const glm::vec3 ROSU_LASER(1.0f, 0.13f, 0.06f), VERDE_LASER(0.22f, 1.0f, 0.28f);
const glm::vec2 COLT_HARTA_0(340.0f, -750.0f), COLT_HARTA_1(780.0f, -290.0f);
const glm::vec2 POARTA_BAZEI(372.0f, -330.0f);

const float SCUT_X = 371.0f, SCUT_Z0 = -345.5f, SCUT_Z1 = -314.5f, SCUT_Y0 = -0.5f, SCUT_Y1 = 20.6f;
const glm::vec3 MIJLOC_SCUT(SCUT_X, 0.0f, (SCUT_Z0 + SCUT_Z1) * 0.5f);

Navigatie hartaPietei, hartaPortii;
const Navigatie& harta() { return modAparare ? hartaPortii : hartaPietei; }
bool laAdapost(glm::vec3 p) { return modAparare && p.x < SCUT_X; }
std::vector<Santinela> santinele;
const std::vector<glm::vec2> traseeSantinele[Misiune::SANTINELE] = {
	{ { 610.0f, -590.0f }, { 650.0f, -582.0f }, { 676.0f, -602.0f }, { 668.0f, -640.0f }, { 642.0f, -656.0f }, { 606.0f, -642.0f } },
	{ { 592.0f, -655.0f }, { 598.0f, -606.0f }, { 572.0f, -602.0f }, { 560.0f, -575.0f } },
	{ { 640.0f, -530.0f }, { 640.0f, -575.0f }, { 676.0f, -616.0f }, { 704.0f, -618.0f }, { 720.0f, -600.0f } },
};

gps::Model3D santinela, ochiAlbastru, ochiGalben, ochiRosu;
gps::Model3D droidRapid, ochiRapid, droidGreu, ochiGreu;

glm::vec3 ochiiJucatorului() {
	const float u = glm::radians(jucUnghi);
	glm::vec3 ochi = jucPoz + glm::vec3(0.0f, ochiCurent + pozaJucator().deplasare.y * JUC_SCALA, 0.0f);
	if (!inCantina(jucPoz)) ochi += glm::vec3(sinf(u), 0.0f, cosf(u)) * 0.35f;
	return ochi;
}

glm::vec3 directiaPrivirii() {
	const float u = glm::radians(jucUnghi), p = glm::radians(jucPitch);
	return glm::vec3(sinf(u) * cosf(p), sinf(p), cosf(u) * cosf(p));
}

glm::vec3 guraTevii() {
	const float aspect = (float)retina_width / std::max(1, retina_height);
	return glm::vec3(0.305f * glm::clamp(aspect / 1.65f, 0.6f, 1.0f), -0.32f, -1.65f);
}

enum FelLovitura { L_NIMIC, L_PERETE, L_USA, L_OM, L_SANTINELA, L_JUCATOR, L_SCUT };
struct Lovitura { FelLovitura ce; float t; glm::vec3 normala; int cine; };
enum { CU_OAMENI = 1, CU_SANTINELE = 2, CU_JUCATOR = 4, CU_SCUT = 8 };

std::vector<Lume::Cilindru> oameni;
bool oameniVechi = true;
void adunaAparatorii();

void adunaOamenii() {
	if (!oameniVechi) return;
	oameniVechi = false;
	oameni.clear();
	for (const Cetatean& c : cetateni)
		if (c.stare != INAUNTRU) oameni.push_back({ c.poz.x, c.poz.z, 1.0f, c.poz.y, c.poz.y + (c.tip == JAWA ? 3.3f : 5.7f) });
	glm::vec2 directie;
	for (int i = 0; i < NR_PATRULE; i++)
		for (int k = 0; k < SOLDATI_PE_PATRULA; k++) {
			const glm::vec3 p = pozitieSoldat(i, k, directie);
			oameni.push_back({ p.x, p.z, 1.1f, ySoldat[i][k], ySoldat[i][k] + 7.0f });
		}
	for (int i = 0; i < NR_ATST_MERGATOARE; i++) {
		const glm::vec3 p = pozitieATST(i, directie);
		oameni.push_back({ p.x, p.z, 2.6f, yATST[i], yATST[i] + 16.0f });
		oameni.push_back({ p.x, p.z, 4.5f, yATST[i] + 16.0f, yATST[i] + 29.0f });
	}
	for (int i = 0; i < NR_ANIMALE_MERGATOARE; i++) {
		const glm::vec3 p = pozitieAnimal(i, directie);
		oameni.push_back({ p.x, p.z, 1.8f, yAnimal[i], yAnimal[i] + 6.0f });
	}
	if (modAparare) adunaAparatorii();
}

bool raspundeUsa(glm::vec3 o, glm::vec3 d, float departe, glm::vec3 usa, float latime, float inaltime) {
	const glm::vec3 spre = usa + glm::vec3(0.0f, inaltime * 0.5f, 0.0f) - o;
	const glm::vec3 lateral = spre - d * glm::clamp(glm::dot(spre, d), 0.0f, departe);
	const float raza = (latime + inaltime) * 0.5f + 2.0f;
	return glm::dot(lateral, lateral) < raza * raza;
}

bool razaUsi(glm::vec3 o, glm::vec3 d, float& t, glm::vec3& normala) {
	bool lovit = false;
	glm::vec3 n;
	auto incearca = [&](float dist) { if (dist >= 0.0f && dist < t) { t = dist; normala = n; lovit = true; } };
	for (int i = 0; i < NR_USI_IMPERIALE; i++) {
		const UsaImperiala& u = usiImperiale[i];
		if (raspundeUsa(o, d, t, glm::vec3(u.x, u.y, u.z), u.latime, u.inaltime)) incearca(razaUsaGlisanta(o, d, matriceUsa(i), usaDeschidere[i], n));
	}
	const glm::vec3 mic(-0.5f, 0.0f, -0.5f), mare(0.5f, 1.0f, 0.5f);
	for (int i = 0; i < NR_USI_SAT; i++) {
		const UsaSat& u = usiSat[i];
		if (!raspundeUsa(o, d, t, glm::vec3(u.x, u.y, u.z), u.latime, u.inaltime)) continue;
		incearca(razaCutie(o, d, matriceCanat(i, false), mic, mare, n));
		incearca(razaCutie(o, d, matriceCanat(i, true), mic, mare, n));
	}
	return lovit;
}

bool vedereLibera(glm::vec3 a, glm::vec3 b) {
	const glm::vec3 d = b - a;
	const float l = glm::length(d);
	if (l < 0.5f) return true;
	float t;
	glm::vec3 n;
	if (lume.raza(a, d / l, l - 0.3f, t)) return false;
	t = l - 0.3f;
	return !razaUsi(a, d / l, t, n);
}

Lovitura trageRaza(glm::vec3 o, glm::vec3 d, float departe, int cu) {
	Lovitura l = { L_NIMIC, departe, -d, -1 };
	int triunghi = -1;
	if (lume.raza(o, d, l.t, l.t, &triunghi)) {
		l.ce = L_PERETE;
		l.normala = lume.normala[triunghi];
		if (glm::dot(l.normala, d) > 0.0f) l.normala = -l.normala;
	}
	if (razaUsi(o, d, l.t, l.normala)) l.ce = L_USA;

	glm::vec3 n;
	auto incearca = [&](FelLovitura ce, float t, int cine) { if (t >= 0.0f && t < l.t) l = { ce, t, n, cine }; };
	for (int i = 0; i < NR_SPEEDERE; i++) {
		if (peSpeeder && i == speederAles) continue;
		const glm::mat4 m = pozitie(speedere[i].x, speedere[i].y, speedere[i].z, unghiSpeedere[i]);
		incearca(L_USA, razaCutie(o, d, m, speederBike.minim, speederBike.maxim, n), -1);
	}
	if (cu & CU_OAMENI) {
		adunaOamenii();
		for (const Lume::Cilindru& c : lume.cilindri) incearca(L_OM, razaCilindru(o, d, c.x, c.z, c.raza, c.y0, c.y1, n), -1);
		for (const Lume::Cilindru& c : oameni) incearca(L_OM, razaCilindru(o, d, c.x, c.z, c.raza, c.y0, c.y1, n), -1);
	}
	if (cu & CU_SANTINELE)
		for (int i = 0; i < (int)santinele.size(); i++)
			if (!santinele[i].cazuta()) incearca(L_SANTINELA, razaSfera(o, d, santinele[i].poz(), santinele[i].raza(), n), i);
	if ((cu & CU_JUCATOR) && viata.inViata())
		incearca(L_JUCATOR, razaCilindru(o, d, jucPoz.x, jucPoz.z, peSpeeder ? 2.0f : 1.15f, jucPoz.y, jucPoz.y + 6.1f, n), -1);
	if ((cu & CU_SCUT) && d.x < 0.0f && o.x >= SCUT_X) {
		const float t = (SCUT_X - o.x) / d.x;
		const glm::vec3 p = o + d * t;
		n = glm::vec3(1.0f, 0.0f, 0.0f);
		if (p.z > SCUT_Z0 && p.z < SCUT_Z1 && p.y < SCUT_Y1) incearca(L_SCUT, t, -1);
	}
	return l;
}

struct Trasor { glm::vec3 origine, directie; float varsta; Lovitura lovitura; };
struct Proiectil { glm::vec3 poz, directie; float varsta; bool imperial, greu; };
struct Ranire { glm::vec3 deUnde; float varsta; };
struct LuminaScurta { glm::vec3 poz, culoare; float raza, varsta, durata; };

const float VITEZA_TRASOR = 520.0f, BATAIE = 380.0f;
const glm::vec3 GALBEN_LASER(1.0f, 0.55f, 0.10f);
const float PUTERE_DROID = 8.0f, PUTERE_GARDA = 25.0f, PUTERE_GREA = 26.0f;
const float SCUT_LOVIT = 0.35f, SCUT_LOVIT_GREU = 5.0f, SCUT_EXPLOZIE = 10.0f;
const float ZGOMOT_FOC = 80.0f, ZGOMOT_IMPACT = 35.0f, ZGOMOT_ALERGARE = 22.0f, ZGOMOT_SPEEDER = 60.0f;
const float SECUNDE_MOARTE = 2.0f;

std::vector<Trasor> trasoare;
std::vector<Proiectil> proiectile;
std::vector<Ranire> raniri;
std::vector<LuminaScurta> luminiScurte;
std::mt19937 zarLupta(11);

float afisare = 0.0f, ridicata = 0.0f, coborata = 0.0f;
std::vector<float> droidVazut;
std::vector<char> droidLaVedere;
float marcajLovitura = 0.0f, zguduire = 0.0f, timpMoarte = 0.0f, impuls = 0.0f;
bool marcajDoborat = false;
int valVanatori = 0;
float garziLupta = 0.0f, pauzaGarzi[4] = {};
glm::vec3 tintaGarzilor(0.0f), jucPozTrecuta(0.0f);
float pauzaZgomotSpeeder = 0.0f, pauzaFumEpave = 0.0f, pauzaPraf = 0.0f;
float vantInauntru = 0.0f, pauzaVant = 0.0f;
bool subAcoperis = false;

Text mesaj = T_S_ALARMA;
float varstaMesaj = 1e9f;
const float SECUNDE_MESAJ = 4.0f;

float laIntamplare(float a, float b) { return std::uniform_real_distribution<float>(a, b)(zarLupta); }
void arataMesaj(Text t) { mesaj = t; varstaMesaj = 0.0f; }

void luminaScurta(glm::vec3 poz, glm::vec3 culoare, float raza, float durata) { luminiScurte.push_back({ poz, culoare, raza, 0.0f, durata }); }

bool esteAtacat() {
	for (const Santinela& s : santinele)
		if (s.ataca() && glm::distance(s.poz(), jucPoz) < 60.0f) return true;
	return false;
}

int santineleActive() {
	int nr = 0;
	for (const Santinela& s : santinele) nr += s.activa();
	return nr;
}

void zgomotLa(glm::vec3 loc, float raza) { for (Santinela& s : santinele) s.aude(loc, raza); }

void impingeDinSantinele(glm::vec3& p, float raza) {
	for (const Santinela& s : santinele) {
		if (!s.activa() || fabsf(s.poz().y - p.y - s.plutire()) > 2.2f || s.fel() == FelSantinela::Rapida) continue;
		const glm::vec2 d(p.x - s.poz().x, p.z - s.poz().z);
		const float l = glm::length(d), r = raza + s.raza() - 0.4f;
		if (l >= r || l < 0.001f) continue;
		p.x += d.x / l * (r - l);
		p.z += d.y / l * (r - l);
	}
}

void noteazaScorul();

void ranesteJucatorul(float putere, glm::vec3 deUnde) {
	if (!viata.inViata() || misiune.terminata() || (modAparare && !aparare.activa())) return;
	raniri.push_back({ deUnde, 0.0f });
	zguduire = std::min(1.0f, zguduire + 0.6f);
	sunet.reda(Z_RANIT);
	if (dialog) { dialog = nullptr; arataMesaj(T_S_SUB_ATAC); }
	if (!viata.loveste(putere)) return;
	misiune.primeste(Eveniment::JucatorDoborat);
	timpMoarte = 0.0f;
	eTinutLa = FARA_TINTA;
	focCerut = false;
	if (peSpeeder) coboaraDePeSpeeder();
}

void explodeazaRapida(int cine, bool deJucator);
void droidDoborat(int cine, bool deJucator, bool cuForta);
void santinelaCazuta(int cine, bool deJucator) {
	if (modAparare) { droidDoborat(cine, deJucator, false); return; }
	if (deJucator || !santinele[cine].vaneaza()) misiune.santinelaDoborata();
	if (deJucator) {
		marcajDoborat = true;
		sunet.reda(Z_DOBORAT);
	}
	if (misiune.etapa() == Etapa::Releu && !misiune.reteaOprita() && misiune.doborate() == Misiune::SANTINELE) {
		arataMesaj(T_S_RELEU_LIBER);
		timpObiectiv = 0.0f;
		salveazaPunctul();
	}
	for (int i = 0; deJucator && i < (int)santinele.size(); i++)
		if (i != cine) santinele[i].aude(jucPoz, ZGOMOT_FOC);
}

void aplicaLovitura(glm::vec3 loc, glm::vec3 directie, const Lovitura& l, glm::vec3 culoare, bool aJucatorului) {
	if (l.ce == L_NIMIC) return;
	efecte.fulger(loc + l.normala * 0.1f, 1.3f, culoare, 0.09f);
	luminaScurta(loc + l.normala * 0.6f, culoare * 1.2f, 7.0f, 0.10f);
	if (l.ce == L_SANTINELA) {
		Santinela& s = santinele[l.cine];
		efecte.scantei(loc, l.normala, aJucatorului ? 34 : 18, glm::vec3(1.0f, 0.75f, 0.35f), aJucatorului ? 27.0f : 20.0f);
		sunet.redaLa(Z_LOVIT, loc);
		if (!s.activa()) return;
		const bool cade = s.loveste(aJucatorului ? Arma::PUTERE : PUTERE_GARDA, directie, aJucatorului ? jucPoz : s.poz() + directie * 30.0f);
		if (aJucatorului) {
			misiune.focNimerit();
			marcajLovitura = 0.28f;
			marcajDoborat = false;
			impuls = std::min(1.0f, impuls + (cade ? 0.9f : 0.45f));
			sunet.reda(Z_IZBITURA, cade ? 1.0f : 0.7f, laIntamplare(0.94f, 1.06f));
			if (!cade) sunet.reda(Z_MARCAJ);
		}
		if (cade) santinelaCazuta(l.cine, aJucatorului);
		return;
	}
	efecte.scantei(loc, l.normala, 9, culoare * 0.5f + glm::vec3(0.5f, 0.35f, 0.15f), 13.0f);
	sunet.redaLa(Z_PERETE, loc);
	if (l.ce == L_PERETE) {
		efecte.urma(loc, l.normala, laIntamplare(0.28f, 0.42f));
		efecte.fum(loc + l.normala * 0.2f, l.normala * 1.5f, 0.35f, 0.7f, 0.3f);
	}
	if (aJucatorului)
		for (Santinela& s : santinele)
			if (glm::distance(s.poz(), jucPoz) > ZGOMOT_FOC) s.aude(loc, ZGOMOT_IMPACT);
}

void trageJucatorul() {
	const glm::vec3 d = directiaPrivirii(), ochi = ochiiJucatorului();
	const glm::vec3 dreapta = glm::normalize(glm::cross(d, glm::vec3(0.0f, 1.0f, 0.0f))), sus = glm::cross(dreapta, d);
	const glm::vec3 teava = guraTevii(), spreGura = dreapta * teava.x + sus * teava.y - d * teava.z;
	const int tot = CU_OAMENI | CU_SANTINELE;

	Lovitura l = trageRaza(ochi, d, BATAIE, tot);
	const glm::vec3 tinta = ochi + d * l.t;
	glm::vec3 origine = ochi + spreGura;
	const float lungime = glm::length(spreGura);
	if (l.t < 2.5f || trageRaza(ochi, spreGura / lungime, lungime, 0).ce != L_NIMIC) origine = ochi + sus * -0.25f;
	const float drum = std::max(glm::distance(origine, tinta), 0.05f);
	const glm::vec3 directie = (tinta - origine) / drum;
	const Lovitura inCale = trageRaza(origine, directie, drum - 0.15f, tot);
	if (inCale.ce != L_NIMIC) l = inCale;
	else l.t = drum;

	trasoare.push_back({ origine, directie, 0.0f, l });
	efecte.fulger(origine + directie * 0.3f, 0.38f, ROSU_LASER * 0.55f, 0.05f);
	luminaScurta(origine, glm::vec3(1.3f, 0.35f, 0.18f), 9.0f, 0.07f);
	sunet.reda(Z_FOC, 1.0f, laIntamplare(0.96f, 1.05f));
	zguduire = std::max(zguduire, 0.12f);
	misiune.focTras();
	zgomotLa(jucPoz, ZGOMOT_FOC);
	if (arma.blocata()) sunet.reda(Z_SUPRAINCALZIRE);
}

void actualizeazaBlaster(float dt) {
	const bool eraBlocata = arma.blocata();
	arma.actualizeaza(dt);
	if (eraBlocata && !arma.blocata()) sunet.reda(Z_ARMA_RACITA);
	afisare = std::max(0.0f, afisare - dt);
	for (size_t i = 0; i < trasoare.size();) {
		Trasor& t = trasoare[i];
		t.varsta += dt;
		if (t.varsta * VITEZA_TRASOR < t.lovitura.t) { i++; continue; }
		const Trasor gata = t;
		trasoare.erase(trasoare.begin() + i);
		aplicaLovitura(gata.origine + gata.directie * gata.lovitura.t, gata.directie, gata.lovitura, ROSU_LASER, true);
	}
	const bool activ = poateTrage();
	const bool apasat = focCerut || glfwGetMouseButton(glWindow, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
	focCerut = false;
	if (!activ) afisare = 0.0f;
	if (activ && apasat && arma.trage()) {
		afisare = 2.2f;
		trageJucatorul();
	}
	const bool sus = activ && (inLupta() || afisare > 0.0f);
	ridicata = glm::clamp(ridicata + (sus ? dt : -dt) / 0.25f, 0.0f, 1.0f);
	const bool alearga = jucAlearga && jucMers > 0.5f && afisare < 1.9f;
	coborata = glm::clamp(coborata + (alearga ? dt : -dt) / 0.2f, 0.0f, 1.0f);
}

void loveasteScutul(glm::vec3 loc, float putere, float tarie);

void actualizeazaProiectilele(float dt) {
	for (size_t i = 0; i < proiectile.size();) {
		Proiectil& p = proiectile[i];
		p.varsta += dt;
		const float pas = Santinela::VITEZA_FOC * dt;
		const Lovitura l = trageRaza(p.poz, p.directie, pas, p.imperial ? CU_SANTINELE : CU_OAMENI | CU_JUCATOR | (modAparare ? CU_SCUT : 0));
		const glm::vec3 inceput = p.poz;
		p.poz += p.directie * l.t;
		if (l.ce == L_NIMIC && p.varsta < 2.5f) { i++; continue; }
		const Proiectil gata = p;
		proiectile.erase(proiectile.begin() + i);
		if (l.ce == L_JUCATOR) ranesteJucatorul(gata.greu ? PUTERE_GREA * aparare.asprime() : modAparare ? aparare.putereDroid() : PUTERE_DROID, inceput - gata.directie * 30.0f);
		else if (l.ce == L_SCUT) loveasteScutul(gata.poz, gata.greu ? SCUT_LOVIT_GREU : SCUT_LOVIT, gata.greu ? 1.0f : 0.35f);
		else {
			aplicaLovitura(gata.poz, gata.directie, l, gata.imperial ? ROSU_LASER : gata.greu ? GALBEN_LASER : VERDE_LASER, false);
			if (gata.greu) efecte.fulger(gata.poz, 5.0f, GALBEN_LASER, 0.14f);
		}
	}
}

void evenimentSantinela(const EvenimentSantinela& e) {
	switch (e.ce) {
	case Semnal::Banuieste: sunet.redaLa(Z_BANUIESTE, e.poz); break;
	case Semnal::Avertizeaza: sunet.redaLa(Z_AVERTIZARE, e.poz); break;
	case Semnal::PierdeUrma: sunet.redaLa(Z_PIERDE_URMA, e.poz); break;
	case Semnal::Trage: {
		const bool greu = santinele[e.cine].fel() == FelSantinela::Grea;
		const glm::vec3 culoare = greu ? GALBEN_LASER : VERDE_LASER;
		proiectile.push_back({ e.poz, e.directie, 0.0f, false, greu });
		efecte.fulger(e.poz, greu ? 2.8f : 1.1f, culoare, greu ? 0.12f : 0.06f);
		luminaScurta(e.poz + e.directie, culoare * 1.2f, greu ? 18.0f : 10.0f, 0.08f);
		sunet.redaLa(greu ? Z_FOC_GREU : Z_FOC_SANTINELA, e.poz, 1.0f, laIntamplare(0.95f, 1.06f));
		break;
	}
	case Semnal::Detoneaza: explodeazaRapida(e.cine, false); break;
	case Semnal::Alarma:
		if (!misiune.daAlarma()) break;
		sunet.reda(Z_ALARMA);
		arataMesaj(T_S_ALARMA);
		for (Santinela& s : santinele) s.cheama(e.directie);
		break;
	case Semnal::Explodeaza:
		efecte.explozie(e.poz);
		if (santinele[e.cine].fel() == FelSantinela::Grea)
			for (int i = 0; i < 3; i++) efecte.explozie(e.poz + glm::vec3(laIntamplare(-3.0f, 3.0f), laIntamplare(0.5f, 3.5f), laIntamplare(-3.0f, 3.0f)));
		efecte.urma(e.poz - glm::vec3(0.0f, 1.05f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), 2.6f);
		luminaScurta(e.poz + glm::vec3(0.0f, 2.0f, 0.0f), glm::vec3(2.4f, 1.2f, 0.45f), 34.0f, 0.45f);
		sunet.redaLa(Z_EXPLOZIE, e.poz);
		zguduire = std::max(zguduire, glm::clamp(1.2f - glm::distance(e.poz, jucPoz) / 45.0f, 0.0f, 0.8f));
		zgomotLa(e.poz, ZGOMOT_FOC);
		break;
	}
}

void actualizeazaSantinelele(float dt) {
	static std::vector<EvenimentSantinela> evenimente;
	evenimente.clear();
	Imprejurimi in;
	in.harta = &harta();
	in.seVede = vedereLibera;
	in.jucatorAdapostit = laAdapost(jucPoz);
	in.poarta = MIJLOC_SCUT;
	in.latimePoarta = SCUT_Z1 - SCUT_Z0;
	in.jucator = jucPoz;
	in.vitezaJucator = (jucPoz - jucPozTrecuta) / dt;
	in.jucatorInViata = viata.inViata() && !misiune.terminata();
	in.alarmaData = misiune.alarma();
	in.vedere = furtuna.vedereaDroizilor();
	in.vant = furtuna.suflu();
	for (Santinela& s : santinele) s.actualizeaza(dt, in, evenimente);
	for (const EvenimentSantinela& e : evenimente) evenimentSantinela(e);

	for (size_t i = 0; i < santinele.size(); i++)
		for (size_t j = i + 1; j < santinele.size(); j++) {
			if (!santinele[i].activa() || !santinele[j].activa()) continue;
			const glm::vec3 a = santinele[i].poz(), b = santinele[j].poz();
			const glm::vec2 d(a.x - b.x, a.z - b.z);
			const float l = glm::length(d);
			const float r = santinele[i].raza() + santinele[j].raza() + 2.0f;
			if (l >= r || l < 0.01f) continue;
			santinele[i].impinge(d / l * (r - l) * 2.0f * dt, harta());
			santinele[j].impinge(-d / l * (r - l) * 2.0f * dt, harta());
		}
	for (const Santinela& s : santinele)
		for (int u = 0; u < NR_USI_SAT; u++)
			if (s.activa() && !usiSat[u].gol && glm::distance(s.poz(), glm::vec3(usiSat[u].x, usiSat[u].y + 5.0f, usiSat[u].z)) < 11.0f) usaSatCeruta[u] = true;

	pauzaFumEpave -= dt;
	if (pauzaFumEpave <= 0.0f) {
		pauzaFumEpave = 0.14f;
		for (const Santinela& s : santinele)
			if (s.stare() == StareSantinela::Cade || (s.stare() == StareSantinela::Distrusa && s.timpInStare() < 30.0f && (!modAparare || s.seVede())))
				efecte.fum(s.poz() + glm::vec3(0.0f, 0.6f, 0.0f), glm::vec3(laIntamplare(-0.4f, 0.8f), 3.0f, laIntamplare(-0.4f, 0.4f)), 0.8f, 2.6f, 0.35f);
	}
	if (peSpeeder && fabsf(speederViteza) > 20.0f && (pauzaZgomotSpeeder -= dt) <= 0.0f) {
		pauzaZgomotSpeeder = 0.4f;
		zgomotLa(jucPoz, ZGOMOT_SPEEDER);
	}
}

void trimiteVanatorii() {
	const glm::vec2 aici(jucPoz.x, jucPoz.z);
	const std::vector<glm::vec2> drum = hartaPietei.drum(hartaPietei.loculLiber(aici), POARTA_BAZEI);
	float ramas = 42.0f + (peSpeeder ? 0.9f * fabsf(speederViteza) : 0.0f);
	glm::vec2 loc = aici, directie = glm::normalize(POARTA_BAZEI - aici);
	for (const glm::vec2& p : drum) {
		const float l = glm::distance(loc, p);
		if (l < 0.01f) continue;
		directie = (p - loc) / l;
		if (l >= ramas) { loc += directie * ramas; ramas = 0.0f; break; }
		loc = p;
		ramas -= l;
	}
	if (ramas > 0.0f && drum.empty()) loc = aici + directie * ramas;
	const glm::vec2 lateral(-directie.y, directie.x);
	for (float parte : { -7.0f, 7.0f }) {
		glm::vec2 coborare = hartaPietei.loculLiber(loc + lateral * parte);
		if (hartaPietei.drum(coborare, aici).empty()) coborare = hartaPietei.loculLiber(loc);
		santinele.push_back(Santinela());
		santinele.back().incepeVanatoarea((int)santinele.size() - 1, coborare, jucPoz, hartaPietei);
	}
}

void actualizeazaVanatoarea() {
	if (!misiune.vanatoare() || valVanatori >= 2 || !viata.inViata()) return;
	const glm::vec2 aici(jucPoz.x, jucPoz.z);
	const float deLaReleu = glm::distance(aici, glm::vec2(RELEU_POZ.x, RELEU_POZ.z)), panaLaPoarta = glm::distance(aici, POARTA_BAZEI);
	if (!(valVanatori == 0 ? deLaReleu > 90.0f : panaLaPoarta < 135.0f)) return;
	if (valVanatori == 0) { sunet.reda(Z_ALARMA); arataMesaj(T_S_VANATORI); }
	valVanatori++;
	trimiteVanatorii();
}

void actualizeazaGarzile(float dt) {
	int tinta = -1;
	float aproape = 78.0f;
	const glm::vec3 poarta(358.0f, 5.0f, -330.0f);
	for (int i = 0; i < (int)santinele.size(); i++) {
		const float d = glm::distance(santinele[i].poz(), poarta);
		if (santinele[i].ataca() && d < aproape) { aproape = d; tinta = i; }
	}
	garziLupta = glm::clamp(garziLupta + (tinta >= 0 ? 2.5f : -1.2f) * dt, 0.0f, 1.0f);
	if (tinta < 0) return;
	tintaGarzilor = santinele[tinta].poz() + santinele[tinta].viteza() * (aproape / Santinela::VITEZA_FOC);
	if (garziLupta < 0.95f) return;
	for (int i = 0; i < 4; i++) {
		pauzaGarzi[i] -= dt;
		if (pauzaGarzi[i] > 0.0f) continue;
		pauzaGarzi[i] = laIntamplare(0.6f, 1.3f);
		const glm::vec3 umar = glm::vec3(garziBaza[i].x, garziBaza[i].y + 5.0f, garziBaza[i].z);
		glm::vec3 d = glm::normalize(tintaGarzilor - umar);
		const glm::vec3 gura = umar + d * 2.6f;
		if (!vedereLibera(gura, tintaGarzilor)) continue;
		d = glm::normalize(d + glm::vec3(laIntamplare(-0.02f, 0.02f), laIntamplare(-0.02f, 0.02f), laIntamplare(-0.02f, 0.02f)));
		proiectile.push_back({ gura, d, 0.0f, true, false });
		efecte.fulger(gura, 0.9f, ROSU_LASER, 0.05f);
		sunet.redaLa(Z_FOC, gura);
	}
}

void actualizeazaDroiziiVazuti(float dt) {
	static size_t rand = 0;
	const size_t RANDURI = 12;
	rand = (rand + 1) % RANDURI;
	droidVazut.resize(santinele.size(), 0.0f);
	droidLaVedere.resize(santinele.size(), 0);
	const glm::vec3 ochi = ochiiJucatorului();
	const float departe = std::min(150.0f, furtuna.bataieVedere());
	for (size_t i = 0; i < santinele.size(); i++) {
		const glm::vec3 loc = santinele[i].poz();
		if (i % RANDURI == rand) droidLaVedere[i] = santinele[i].activa() && glm::distance(loc, ochi) < departe && vedereLibera(ochi, loc);
		droidVazut[i] = glm::clamp(droidVazut[i] + (droidLaVedere[i] ? 6.0f : -2.5f) * dt, 0.0f, 1.0f);
	}
}

void ridicaPraful(float dt) {
	static bool inAer = false;
	const bool sare = jucVy != 0.0f;
	if (inAer && !sare && !peSpeeder && !subAcoperis)
		for (int i = 0; i < 6; i++) {
			const float u = 1.0472f * i;
			efecte.praf(jucPoz + glm::vec3(sinf(u), 0.2f, cosf(u)) * 0.7f, glm::vec3(sinf(u) * 2.6f, 0.7f, cosf(u) * 2.6f), 0.5f, 0.9f, 0.22f);
		}
	inAer = sare;
	if ((pauzaPraf -= dt) > 0.0f) return;
	pauzaPraf = 0.035f;
	if (peSpeeder && fabsf(speederViteza) > 14.0f) {
		const float u = glm::radians(unghiSpeedere[speederAles]), iute = glm::clamp(fabsf(speederViteza) / SPEEDER_TURBO, 0.0f, 1.0f);
		const glm::vec3 fata(sinf(u), 0.0f, cosf(u)), lat(fata.z, 0.0f, -fata.x);
		const float parte = laIntamplare(-1.2f, 1.2f);
		efecte.praf(speedere[speederAles] - fata * 5.5f + lat * parte - glm::vec3(0.0f, 0.7f, 0.0f), fata * speederViteza * 0.25f + lat * parte * 3.5f + glm::vec3(0.0f, laIntamplare(1.5f, 4.0f), 0.0f), 0.9f + 0.9f * iute, 0.9f + 0.7f * iute, 0.16f + 0.18f * iute);
	}
	for (const Santinela& s : santinele) {
		if (s.stare() != StareSantinela::Coboara) continue;
		const float sol = harta().sol(glm::vec2(s.poz().x, s.poz().z)), sus = s.poz().y - sol;
		if (sus > 26.0f) continue;
		const float u = laIntamplare(0.0f, 6.2832f);
		efecte.praf(glm::vec3(s.poz().x + sinf(u), sol + 0.4f, s.poz().z + cosf(u)), glm::vec3(sinf(u) * 13.0f, 1.2f, cosf(u) * 13.0f), 1.2f, 1.1f, 0.32f);
	}
}

void actualizeazaFurtuna(float dt) {
	const bool activa = modAparare ? aparare.furtuna() : !modMisiune ? furtunaOn : misiune.areMemoria() || (misiune.terminata() && furtuna.tarie() > 0.0f);
	furtuna.actualizeaza(dt, activa);
}

void actualizeazaApararea(float dt);

void actualizeazaLupta(float dt) {
	actualizeazaFurtuna(dt);
	ridicaPraful(dt);
	if (viata.inViata()) viata.actualizeaza(dt);
	efecte.actualizeaza(dt);
	varstaMesaj += dt;
	marcajLovitura = std::max(0.0f, marcajLovitura - dt);
	zguduire = std::max(0.0f, zguduire - 2.6f * dt);
	impuls = std::max(0.0f, impuls - 6.0f * dt);
	for (Ranire& r : raniri) r.varsta += dt;
	raniri.erase(std::remove_if(raniri.begin(), raniri.end(), [](const Ranire& r) { return r.varsta > 1.4f; }), raniri.end());
	for (LuminaScurta& l : luminiScurte) l.varsta += dt;
	luminiScurte.erase(std::remove_if(luminiScurte.begin(), luminiScurte.end(), [](const LuminaScurta& l) { return l.varsta > l.durata; }), luminiScurte.end());

	oameniVechi = true;
	if (modMisiune) {
		actualizeazaSantinelele(dt);
		actualizeazaVanatoarea();
		actualizeazaGarzile(dt);
		actualizeazaDroiziiVazuti(dt);
	}
	if (modAparare) {
		actualizeazaSantinelele(dt);
		actualizeazaApararea(dt);
		actualizeazaDroiziiVazuti(dt);
	}
	actualizeazaBlaster(dt);
	actualizeazaProiectilele(dt);
	jucPozTrecuta = jucPoz;
	if (viata.inViata()) return;
	timpMoarte += dt;
	if (modAparare) aparare.incheie();
	if (timpMoarte > SECUNDE_MOARTE && stareJoc == IN_JOC) {
		if (modAparare) noteazaScorul();
		schimbaStarea(INFRANGERE);
	}
}

void incepeLupta(bool cuMisiune) {
	viata = modAparare ? Viata(3.5f) : Viata();
	arma = Arma();
	efecte.sterge();
	trasoare.clear();
	proiectile.clear();
	raniri.clear();
	luminiScurte.clear();
	zarLupta.seed(11);
	droidVazut.clear();
	droidLaVedere.clear();
	afisare = ridicata = coborata = marcajLovitura = zguduire = impuls = timpMoarte = garziLupta = 0.0f;
	pauzaZgomotSpeeder = pauzaFumEpave = pauzaPraf = 0.0f;
	for (float& p : pauzaGarzi) p = 0.0f;
	focCerut = false;
	valVanatori = 0;
	varstaMesaj = 1e9f;
	jucPozTrecuta = jucPoz;
	santinele.clear();
	if (!cuMisiune) return;
	santinele.resize(Misiune::SANTINELE);
	for (int i = 0; i < Misiune::SANTINELE; i++) santinele[i].incepePatrula(i, traseeSantinele[i], i == 0, hartaPietei);
}

float parteaCadrului() { return glm::clamp(1.0f - intarziereCadru / (float)PAS_SIMULARE, 0.0f, 1.0f); }

glm::vec3 pozitieSantinela(int i, float f) {
	glm::vec3 p = santinele[i].poz(f);
	if (santinele[i].activa()) p.y += 0.28f * sinf((float)timpJoc * 1.9f + i * 2.1f);
	return p;
}

glm::mat4 matriceSantinela(int i, float f) {
	const Santinela& s = santinele[i];
	const glm::vec3 soc = s.soc(), p = pozitieSantinela(i, f) + soc * 0.45f;
	const glm::vec3 axa(soc.z, 0.0f, -soc.x);
	const float tarie = glm::length(axa);
	glm::mat4 m = glm::translate(glm::mat4(1.0f), p);
	if (tarie > 0.001f) m = glm::rotate(m, 0.42f * tarie, axa / tarie);
	m = glm::rotate(m, glm::radians(s.unghi(f)), glm::vec3(0.0f, 1.0f, 0.0f));
	m = glm::rotate(m, glm::radians(-s.privire(f)), glm::vec3(1.0f, 0.0f, 0.0f));
	return glm::rotate(m, glm::radians(s.ruliu(f)), glm::vec3(0.0f, 0.0f, 1.0f));
}

glm::vec3 culoareSantinela(const Santinela& s) {
	if (s.stare() == StareSantinela::Ataca || s.stare() == StareSantinela::Coboara) return glm::vec3(1.0f, 0.12f, 0.06f);
	if (s.stare() == StareSantinela::Cauta) return glm::vec3(1.0f, 0.62f, 0.12f);
	return glm::vec3(0.25f, 0.6f, 1.0f);
}

void deseneazaSantinele(bool normal) {
	if (colectezLume) return;
	const float f = parteaCadrului();
	for (int i = 0; i < (int)santinele.size(); i++) {
		const Santinela& s = santinele[i];
		if (modAparare && !s.seVede()) continue;
		glm::mat4 m = matriceSantinela(i, f);
		if (modAparare && s.stare() == StareSantinela::Distrusa) m = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -1.4f * s.raza() * glm::smoothstep(Santinela::SECUNDE_EPAVA - 2.0f, Santinela::SECUNDE_EPAVA, s.timpInStare()), 0.0f)) * m;
		if (s.fel() != FelSantinela::Obisnuita) {
			const bool rapid = s.fel() == FelSantinela::Rapida;
			deseneaza(rapid ? droidRapid : droidGreu, m);
			if (normal && s.activa()) deseneazaLuminos(rapid ? ochiRapid : ochiGreu, m, 1.4f);
			continue;
		}
		deseneaza(santinela, m);
		if (!normal || s.cazuta()) continue;
		const bool rosu = s.stare() == StareSantinela::Ataca || s.stare() == StareSantinela::Coboara;
		if (s.activa()) deseneazaLuminos(rosu ? ochiRosu : s.stare() == StareSantinela::Cauta ? ochiGalben : ochiAlbastru, m);
		else deseneaza(ochiAlbastru, m);
	}
}

struct LuminaDinamica { glm::vec3 poz, culoare; float raza; };

void luminileApararii(std::vector<LuminaDinamica>& l);

std::vector<LuminaDinamica> luminiDinamice(glm::vec3 centru) {
	std::vector<LuminaDinamica> l;
	for (const LuminaScurta& s : luminiScurte) l.push_back({ s.poz, s.culoare * (1.0f - s.varsta / s.durata), s.raza });
	const float f = parteaCadrului();
	for (int i = 0; i < (int)santinele.size(); i++) {
		const Santinela& s = santinele[i];
		if (!s.activa()) continue;
		l.push_back({ pozitieSantinela(i, f) + s.directie() * 4.0f, culoareSantinela(s) * (s.ataca() ? 1.5f : 1.0f), 15.0f });
	}
	l.push_back({ glm::vec3(matriceReleu() * glm::vec4(0.0f, 5.0f, 2.6f, 1.0f)), luminaReleu(), 14.0f });
	if (modMisiune) {
		const float puls = panoulEActiv() ? 0.8f + 0.2f * sinf((float)timpJoc * 5.0f) : 0.7f;
		l.push_back({ glm::vec3(matricePanou() * glm::vec4(0.0f, 4.2f, 2.4f, 1.0f)), (panoulEActiv() ? glm::vec3(1.0f, 0.2f, 0.12f) : glm::vec3(0.25f, 0.55f, 1.0f)) * puls, 9.0f });
	}
	if (modAparare) luminileApararii(l);
	l.erase(std::remove_if(l.begin(), l.end(), [&](const LuminaDinamica& a) { return glm::distance(a.poz, centru) > 160.0f; }), l.end());
	std::stable_sort(l.begin(), l.end(), [&](const LuminaDinamica& a, const LuminaDinamica& b) {
		return glm::distance(a.poz, centru) - a.raza < glm::distance(b.poz, centru) - b.raza;
	});
	if (l.size() > 6) l.resize(6);
	return l;
}

void deseneazaEfecteleApararii(const glm::mat4& vedere);

void deseneazaEfectele(const glm::mat4& vedere) {
	const float f = parteaCadrului();
	for (int i = 0; i < (int)santinele.size(); i++) {
		const Santinela& s = santinele[i];
		if (!s.activa()) continue;
		const glm::vec3 ochi = pozitieSantinela(i, f) + s.directie() * (s.raza() * 0.85f), culoare = culoareSantinela(s);
		if (s.fel() != FelSantinela::Rapida) efecte.con(ochi, s.directie(), 19.0f, 7.5f, culoare, s.ataca() ? 0.20f : 0.16f);
		efecte.lumina(ochi, s.ataca() ? 1.9f : 1.4f, culoare, 0.55f);
		if (s.clipire() > 0.0f) efecte.lumina(pozitieSantinela(i, f), 2.2f * s.raza(), glm::vec3(1.0f, 0.85f, 0.7f), s.clipire() * 5.0f);
		if (s.transmite()) {
			const glm::vec3 antena = pozitieSantinela(i, f) + glm::vec3(0.0f, 2.2f, 0.0f);
			const float puls = fmodf((float)timpJoc * 2.5f, 1.0f);
			efecte.lumina(antena, 0.8f + 3.0f * puls, glm::vec3(1.0f, 0.2f, 0.1f), 0.9f * (1.0f - puls));
		}
	}
	for (const Trasor& t : trasoare) {
		const float varf = std::min(t.lovitura.t, std::max(0.0f, t.varsta - intarziereCadru) * VITEZA_TRASOR + 2.0f);
		efecte.laser(t.origine + t.directie * std::max(0.0f, varf - 9.0f), t.origine + t.directie * varf, 0.055f, ROSU_LASER);
	}
	for (const Proiectil& p : proiectile) {
		const glm::vec3 varf = p.poz - p.directie * (Santinela::VITEZA_FOC * intarziereCadru), culoare = p.imperial ? ROSU_LASER : p.greu ? GALBEN_LASER : VERDE_LASER;
		const float gros = p.greu ? 2.6f : 1.0f;
		efecte.laser(varf - p.directie * std::min(4.0f, Santinela::VITEZA_FOC * p.varsta), varf, 0.085f * gros, culoare);
		efecte.lumina(varf - p.directie, 0.9f * gros, culoare, 0.45f);
	}
	if (modAparare) deseneazaEfecteleApararii(vedere);
	efecte.deseneaza(vedere, projection, camJucPoz, intarziereCadru, furtuna.densitate());
	nisip.deseneaza(vedere, projection, camJucPoz, furtuna.drum() - furtuna.viteza() * intarziereCadru, furtuna.viteza(), CULOARE_FURTUNA, furtuna.tarie() * (1.0f - vantInauntru), (float)timpJoc);
	myCustomShader.useShaderProgram();
}
