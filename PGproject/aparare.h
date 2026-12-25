#pragma once

const glm::vec2 COLT_PORTII_0(376.0f, -440.0f), COLT_PORTII_1(520.0f, -226.0f);
const glm::vec3 START_APARARE(384.0f, 0.0f, -330.0f);
const glm::vec3 VADER_INAUNTRU(338.0f, 0.0f, -330.0f), VADER_LA_POARTA(365.5f, 0.0f, -330.0f);
const int GARZI_LA_POARTA = 4, SOLDATI_PE_RAND = 32;
const float RAZA_FORTA = 120.0f, VITEZA_UNDEI = 150.0f, SECUNDE_CADERE = 3.0f;
const float RAZA_EXPLOZIE = 10.0f, PUTERE_EXPLOZIE = 24.0f;

struct SoldatPoarta { glm::vec2 post; glm::vec3 poz; float unghi, faza, mers, tinteste, pauza; glm::vec3 tinta; };
const float BONUS_VIATA = 20.0f;
std::vector<SoldatPoarta> soldatiPoarta;

struct VaderLaPoarta { float drum = 0.0f, faza = 0.0f, mers = 0.0f, gest = 100.0f, sabie = 0.0f; };
VaderLaPoarta vaderPoarta;

struct UndaFortei { bool activa = false; glm::vec3 centru = glm::vec3(0.0f); float raza = 0.0f; std::vector<char> atinsi; };
UndaFortei unda;

unsigned saminta = 1;
float varstaVal = 100.0f, pauzaPermise = 0.0f, pauzaBip = 0.0f, varstaForta = 100.0f;
int celMaiBunScor = 0, celMaiBunVal = 0;
bool recordScor = false;
void noteazaScorul();

glm::vec3 pozitieVader() {
	const float lungime = glm::distance(VADER_INAUNTRU, VADER_LA_POARTA);
	glm::vec3 p = glm::mix(VADER_INAUNTRU, VADER_LA_POARTA, glm::clamp(vaderPoarta.drum / lungime, 0.0f, 1.0f));
	p.y = lume.inaltimeSol(p.x, p.z, 4.0f, 0.0f);
	return p;
}

bool vaderSeVede() { return modAparare && vaderPoarta.drum > 0.1f; }

void pregatesteSoldatul(int i) {
	const int rand = i / SOLDATI_PE_RAND, k = i % SOLDATI_PE_RAND / 2;
	const float parte = i % 2 ? 1.0f : -1.0f;
	SoldatPoarta s = {};
	s.post = glm::vec2((k % 2 ? 382.0f : 377.5f) + 9.0f * rand, MIJLOC_SCUT.z + parte * (11.0f + 5.0f * k));
	s.pauza = 1.0f;
	if (i < GARZI_LA_POARTA) {
		s.poz = glm::vec3(garziBaza[i].x, garziBaza[i].y, garziBaza[i].z);
		s.unghi = garziBaza[i].unghi;
	}
	else {
		s.post = hartaPortii.loculLiber(s.post, 8.0f);
		s.poz = glm::vec3(345.0f, 0.0f, MIJLOC_SCUT.z + parte * 8.0f);
		s.poz.y = lume.inaltimeSol(s.poz.x, s.poz.z, 4.0f, 0.0f);
		s.unghi = 90.0f;
	}
	soldatiPoarta.push_back(s);
}

std::vector<glm::vec3> aparatoriiMobili() {
	std::vector<glm::vec3> l;
	if (vaderSeVede()) l.push_back(pozitieVader());
	if (modAparare) for (int i = GARZI_LA_POARTA; i < (int)soldatiPoarta.size(); i++) l.push_back(soldatiPoarta[i].poz);
	return l;
}

int cilindrulGarzii(int i) {
	static int care[GARZI_LA_POARTA] = { -1, -1, -1, -1 };
	if (i >= GARZI_LA_POARTA) return -1;
	if (care[i] >= 0) return care[i];
	float aproape = 1.5f;
	for (int k = 0; k < (int)lume.cilindri.size(); k++) {
		const float d = glm::distance(glm::vec2(lume.cilindri[k].x, lume.cilindri[k].z), glm::vec2(garziBaza[i].x, garziBaza[i].z));
		if (d < aproape) { aproape = d; care[i] = k; }
	}
	return care[i];
}

void adunaAparatorii() {
	for (const glm::vec3& p : aparatoriiMobili()) oameni.push_back({ p.x, p.z, 1.4f, p.y, p.y + 7.8f });
}

void impingeDinAparatori(glm::vec3& p, float raza) {
	for (const glm::vec3& v : aparatoriiMobili()) {
		const glm::vec2 d(p.x - v.x, p.z - v.z);
		const float l = glm::length(d), r = raza + 1.4f;
		if (l >= r || l < 0.001f) continue;
		p.x = v.x + d.x / l * r;
		p.z = v.z + d.y / l * r;
	}
}

void alegeBonusul(int care);

void incepeApararea() {
	soldatiPoarta.clear();
	for (int i = 0; i < GARZI_LA_POARTA; i++) {
		pregatesteSoldatul(i);
		const int k = cilindrulGarzii(i);
		if (k >= 0) { lume.cilindri[k].x = garziBaza[i].x; lume.cilindri[k].z = garziBaza[i].z; }
	}
	vaderPoarta = VaderLaPoarta();
	unda = UndaFortei();
	varstaVal = 0.0f;
	pauzaPermise = pauzaBip = 0.0f;
	varstaForta = 100.0f;
	recordScor = false;
	scut.incepe();
	aparare.incepe(saminta++);
}

void loveasteScutul(glm::vec3 loc, float putere, float tarie) {
	scut.lovitura(loc, tarie);
	efecte.fulger(loc, 1.0f + 3.0f * tarie, glm::vec3(0.4f, 0.75f, 1.0f), 0.12f);
	luminaScurta(loc + glm::vec3(1.5f, 0.0f, 0.0f), glm::vec3(0.4f, 0.8f, 1.6f) * (0.5f + tarie), 9.0f + 10.0f * tarie, 0.12f);
	sunet.redaLa(Z_SCUT, loc, 0.45f + 0.55f * tarie, laIntamplare(0.9f, 1.1f));
	if (!aparare.lovestePoarta(putere)) return;
	sunet.reda(Z_SCUT_CADE);
	zguduire = 1.0f;
	for (int i = 0; i < 5; i++) efecte.fulger(MIJLOC_SCUT + glm::vec3(0.0f, laIntamplare(2.0f, 18.0f), laIntamplare(-13.0f, 13.0f)), 9.0f, glm::vec3(0.5f, 0.8f, 1.0f), 0.3f);
}

void droidDoborat(int cine, bool deJucator, bool cuForta) {
	const Santinela& s = santinele[cine];
	const int fortaInainte = aparare.forte();
	aparare.droidDoborat(s.fel(), deJucator, cuForta);
	if (deJucator) {
		misiune.santinelaDoborata();
		if (!cuForta) { marcajDoborat = true; marcajLovitura = 0.28f; }
		sunet.reda(Z_DOBORAT, 1.0f, 1.0f + 0.12f * (aparare.multiplicator() - 1));
	}
	if (aparare.forte() > fortaInainte) {
		sunet.reda(Z_FORTA_GATA);
		arataMesaj(T_S_VADER);
	}
	if (s.fel() == FelSantinela::Rapida) explodeazaRapida(cine, deJucator);
}

void explodeazaRapida(int cine, bool deJucator) {
	const glm::vec3 loc = santinele[cine].poz();
	efecte.explozie(loc);
	luminaScurta(loc, glm::vec3(2.4f, 1.3f, 0.4f), 30.0f, 0.35f);
	sunet.redaLa(Z_EXPLOZIE, loc, 0.85f, laIntamplare(1.15f, 1.3f));
	const float departe = glm::distance(loc, jucPoz + glm::vec3(0.0f, 3.6f, 0.0f));
	zguduire = std::max(zguduire, glm::clamp(1.1f - departe / 40.0f, 0.0f, 0.7f));
	if (loc.x < SCUT_X + 6.0f && loc.z > SCUT_Z0 && loc.z < SCUT_Z1) loveasteScutul(glm::vec3(SCUT_X, loc.y, loc.z), SCUT_EXPLOZIE, 1.0f);
	if (departe < RAZA_EXPLOZIE && !laAdapost(jucPoz)) ranesteJucatorul(PUTERE_EXPLOZIE * aparare.asprime() * glm::clamp(1.4f - departe / RAZA_EXPLOZIE, 0.0f, 1.0f), loc);
	for (int i = 0; i < (int)santinele.size(); i++) {
		Santinela& s = santinele[i];
		const float d = glm::distance(s.poz(), loc);
		if (i == cine || !s.activa() || d > RAZA_EXPLOZIE + 2.0f) continue;
		if (s.loveste(70.0f, glm::normalize(s.poz() - loc + glm::vec3(0.0f, 0.01f, 0.0f)), jucPoz)) droidDoborat(i, deJucator, false);
	}
}

void folosesteForta() {
	if (!modAparare || !viata.inViata() || unda.activa) return;
	if (!aparare.folosesteForta()) { sunet.reda(Z_MENIU, 0.7f, 0.6f); return; }
	unda = { true, jucPoz + glm::vec3(0.0f, 3.4f, 0.0f), 2.0f, std::vector<char>(santinele.size(), 0) };
	vaderPoarta.gest = 0.0f;
	varstaForta = 0.0f;
	zguduire = 1.0f;
	sunet.reda(Z_FORTA);
	for (int i = 0; i < 44; i++) {
		const float u = 6.2832f * i / 44.0f, v = laIntamplare(26.0f, 40.0f);
		const glm::vec3 d(sinf(u), 0.0f, cosf(u));
		efecte.praf(jucPoz + d * 3.0f + glm::vec3(0.0f, 0.5f, 0.0f), d * v + glm::vec3(0.0f, laIntamplare(1.0f, 4.0f), 0.0f), 1.5f, laIntamplare(0.9f, 1.5f), 0.42f);
	}
	luminaScurta(unda.centru, glm::vec3(0.9f, 1.3f, 2.2f), 46.0f, 0.4f);
}

void actualizeazaUnda(float dt) {
	varstaForta += dt;
	if (!unda.activa) return;
	unda.raza += VITEZA_UNDEI * dt;
	for (int i = 0; i < (int)santinele.size() && i < (int)unda.atinsi.size(); i++) {
		Santinela& s = santinele[i];
		const glm::vec3 d = s.poz() - unda.centru;
		const float l = std::max(glm::length(d), 0.1f);
		if (unda.atinsi[i] || !s.activa() || l > unda.raza) continue;
		unda.atinsi[i] = 1;
		const glm::vec3 directie = d / l;
		const bool cade = s.loveste(s.fel() == FelSantinela::Grea ? 170.0f : 1000.0f, directie, jucPoz);
		s.arunca(glm::vec3(directie.x, 0.0f, directie.z) * laIntamplare(26.0f, 36.0f) + glm::vec3(0.0f, laIntamplare(14.0f, 22.0f), 0.0f));
		efecte.scantei(s.poz(), directie, 26, glm::vec3(0.7f, 0.85f, 1.0f), 26.0f);
		if (cade) droidDoborat(i, true, true);
	}
	for (size_t i = 0; i < proiectile.size();) {
		if (proiectile[i].imperial || glm::distance(proiectile[i].poz, unda.centru) > unda.raza) { i++; continue; }
		efecte.fulger(proiectile[i].poz, 1.4f, VERDE_LASER, 0.1f);
		proiectile.erase(proiectile.begin() + i);
	}
	if (unda.raza > RAZA_FORTA) unda.activa = false;
}

bool locDeCoborare(FelSantinela fel, glm::vec2& loc) {
	for (int k = 0; k < 24; k++) {
		const float u = glm::radians(laIntamplare(-68.0f, 68.0f)), l = fel == FelSantinela::Rapida ? laIntamplare(78.0f, 108.0f) : laIntamplare(58.0f, 92.0f);
		loc = hartaPortii.loculLiber(glm::vec2(SCUT_X + cosf(u) * l, MIJLOC_SCUT.z + sinf(u) * l), 8.0f);
		if (!hartaPortii.liber(loc) || glm::distance(loc, glm::vec2(jucPoz.x, jucPoz.z)) < 26.0f) continue;
		float t;
		if (lume.raza(glm::vec3(loc.x, hartaPortii.sol(loc) + 2.0f, loc.y), glm::vec3(0.0f, 1.0f, 0.0f), 70.0f, t)) continue;
		bool ocupat = false;
		for (const Santinela& s : santinele) ocupat = ocupat || (s.activa() && glm::distance(glm::vec2(s.poz().x, s.poz().z), loc) < 7.0f);
		if (ocupat || hartaPortii.drum(loc, glm::vec2(SCUT_X + 16.0f, MIJLOC_SCUT.z)).empty()) continue;
		return true;
	}
	return false;
}

void trimiteDroizii() {
	FelSantinela fel;
	if (!aparare.cereDroid(fel, santineleActive())) return;
	glm::vec2 loc;
	if (!locDeCoborare(fel, loc)) loc = hartaPortii.loculLiber(glm::vec2(SCUT_X + 62.0f, MIJLOC_SCUT.z));
	int slot = -1;
	for (int i = 0; i < (int)santinele.size() && slot < 0; i++) if (santinele[i].locLiber()) slot = i;
	if (slot < 0) { slot = (int)santinele.size(); santinele.push_back(Santinela()); }
	santinele[slot].incepeAsaltul(slot, (unsigned)zarLupta(), fel, loc, MIJLOC_SCUT, hartaPortii);
	if (slot < (int)droidVazut.size()) { droidVazut[slot] = 0.0f; droidLaVedere[slot] = 0; }
}

void imparteTragatorii(float dt) {
	if ((pauzaPermise -= dt) > 0.0f) return;
	pauzaPermise = 0.4f;
	std::vector<std::pair<float, int>> aproape;
	for (int i = 0; i < (int)santinele.size(); i++)
		if (santinele[i].activa() && santinele[i].fel() == FelSantinela::Obisnuita) aproape.push_back({ glm::distance(santinele[i].poz(), jucPoz) - (santinele[i].peJucator() ? 8.0f : 0.0f), i });
	std::sort(aproape.begin(), aproape.end());
	for (int k = 0; k < (int)aproape.size(); k++) santinele[aproape[k].second].lasaLaJucator(k < aparare.tragatoriPeJucator());
}

void actualizeazaSoldatii(float dt) {
	for (int i = 0; i < aparare.soldati(); i++) {
		SoldatPoarta& s = soldatiPoarta[i];
		glm::vec2 aici(s.poz.x, s.poz.z), tinta = s.post;
		if (aici.x < SCUT_X + 3.0f) tinta = glm::vec2(SCUT_X + 4.0f, glm::clamp(tinta.y, -340.0f, -320.0f));
		const glm::vec2 d = tinta - aici;
		const float l = glm::length(d);
		const bool merge = l > 0.3f;
		float spre = 90.0f;
		if (merge) {
			const float pas = std::min(l, 9.0f * dt);
			aici += d / l * pas;
			s.faza += pas / 6.5f * 2.0f * PI_F;
			spre = glm::degrees(atan2f(d.x, d.y));
		}
		s.mers += glm::clamp((merge ? 1.0f : 0.0f) - s.mers, -6.0f * dt, 6.0f * dt);
		s.poz = glm::vec3(aici.x, lume.inaltimeSol(aici.x, aici.y, s.poz.y + 1.6f, s.poz.y), aici.y);
		const int k = cilindrulGarzii(i);
		if (k >= 0) { lume.cilindri[k].x = aici.x; lume.cilindri[k].z = aici.y; }

		const glm::vec3 umar = s.poz + glm::vec3(0.0f, 5.0f, 0.0f);
		int cel = -1;
		float aproape = 90.0f;
		for (int j = 0; j < (int)santinele.size() && !merge; j++) {
			const float dist = glm::distance(santinele[j].poz(), umar);
			if (santinele[j].ataca() && dist < aproape && santinele[j].poz().x > s.poz.x) { aproape = dist; cel = j; }
		}
		s.tinteste = glm::clamp(s.tinteste + (cel >= 0 ? 3.0f : -1.5f) * dt, 0.0f, 1.0f);
		s.pauza -= dt;
		if (cel >= 0) {
			s.tinta = santinele[cel].poz() + santinele[cel].viteza() * (aproape / Santinela::VITEZA_FOC);
			spre = glm::degrees(atan2f(s.tinta.x - s.poz.x, s.tinta.z - s.poz.z));
		}
		const float dif = fmodf(spre - s.unghi + 900.0f, 360.0f) - 180.0f;
		s.unghi += glm::clamp(dif, -320.0f * dt, 320.0f * dt);
		if (cel < 0 || s.tinteste < 0.95f || s.pauza > 0.0f || fabsf(dif) > 10.0f) continue;
		s.pauza = laIntamplare(1.1f, 1.9f);
		glm::vec3 dir = glm::normalize(s.tinta - umar);
		const glm::vec3 gura = umar + dir * 2.6f;
		if (!vedereLibera(gura, s.tinta)) continue;
		dir = glm::normalize(dir + glm::vec3(laIntamplare(-0.022f, 0.022f), laIntamplare(-0.022f, 0.022f), laIntamplare(-0.022f, 0.022f)));
		proiectile.push_back({ gura, dir, 0.0f, true, false });
		efecte.fulger(gura, 0.9f, ROSU_LASER, 0.05f);
		sunet.redaLa(Z_FOC, gura, 0.8f);
	}
}

void actualizeazaVader(float dt) {
	VaderLaPoarta& v = vaderPoarta;
	const float lungime = glm::distance(VADER_INAUNTRU, VADER_LA_POARTA);
	v.gest += dt;
	const bool chemat = aparare.activa() && (aparare.forte() > 0 || v.gest < 2.5f);
	const float inainte = v.drum;
	v.drum = glm::clamp(v.drum + (chemat ? 9.0f : v.gest < 2.5f ? 0.0f : -7.0f) * dt, 0.0f, lungime);
	const float pas = fabsf(v.drum - inainte);
	v.faza += pas / 7.2f * 2.0f * PI_F;
	v.mers += glm::clamp((pas > 0.0f ? 1.0f : 0.0f) - v.mers, -4.0f * dt, 4.0f * dt);
	const float sabieVeche = v.sabie;
	v.sabie = glm::clamp(v.sabie + (chemat && v.drum > 0.55f * lungime ? 3.0f : -3.0f) * dt, 0.0f, 1.0f);
	if (sabieVeche == 0.0f && v.sabie > 0.0f) sunet.redaLa(Z_SABIE, pozitieVader() + glm::vec3(0.0f, 5.0f, 0.0f));
}

void bipurileRapizilor(float dt) {
	float aproape = 60.0f;
	int cel = -1;
	for (int i = 0; i < (int)santinele.size(); i++) {
		if (!santinele[i].activa() || santinele[i].fel() != FelSantinela::Rapida || !santinele[i].ataca()) continue;
		const float d = glm::distance(santinele[i].poz(), jucPoz);
		if (d < aproape) { aproape = d; cel = i; }
	}
	pauzaBip -= dt;
	if (cel < 0 || pauzaBip > 0.0f) return;
	pauzaBip = glm::clamp(aproape / 90.0f, 0.09f, 0.6f);
	sunet.redaLa(Z_BIP, santinele[cel].poz(), 1.0f, 1.0f + 0.35f * (1.0f - aproape / 60.0f));
}

void actualizeazaApararea(float dt) {
	const FazaAparare inainte = aparare.faza();
	const int valVechi = aparare.val();
	misiune.actualizeaza(dt);
	aparare.actualizeaza(dt, santineleActive());
	scut.actualizeaza(dt);
	varstaVal += dt;
	trimiteDroizii();
	imparteTragatorii(dt);
	actualizeazaSoldatii(dt);
	actualizeazaVader(dt);
	bipurileRapizilor(dt);
	actualizeazaUnda(dt);
	if (inainte == FazaAparare::Pregatire && aparare.faza() == FazaAparare::Val) sunet.reda(Z_VAL);
	if (inainte == FazaAparare::Val && aparare.faza() == FazaAparare::Alegere) sunet.reda(Z_OBIECTIV);
	if (aparare.faza() == FazaAparare::Alegere && aparare.asteptare() <= 0.0f) alegeBonusul(0);
	if (aparare.val() != valVechi) varstaVal = 0.0f;
	if (aparare.faza() == FazaAparare::Cazuta && viata.inViata() && aparare.timpInFaza() > SECUNDE_CADERE && stareJoc == IN_JOC) { noteazaScorul(); schimbaStarea(INFRANGERE); }
}

void alegeBonusul(int care) {
	Bonus ales;
	if (!viata.inViata() || !aparare.alege(care, ales)) return;
	sunet.reda(Z_COD);
	varstaVal = 0.0f;
	if (ales == Bonus::Viata) viata.creste(BONUS_VIATA);
	if (ales == Bonus::Racire) arma.raceste(0.8f);
	if (ales != Bonus::Soldat) return;
	if (aparare.soldati() > (int)soldatiPoarta.size()) pregatesteSoldatul(aparare.soldati() - 1);
	arataMesaj(T_S_SOLDAT);
}

void tastaInAparare(int tasta) {
	if (tasta == GLFW_KEY_F) folosesteForta();
	if (tasta >= GLFW_KEY_1 && tasta <= GLFW_KEY_4) alegeBonusul(tasta - GLFW_KEY_1);
}

void luminileApararii(std::vector<LuminaDinamica>& l) {
	if (aparare.activa()) {
		const float intreg = aparare.poarta() / Aparare::POARTA_PLINA;
		l.push_back({ MIJLOC_SCUT + glm::vec3(2.0f, 7.0f, 0.0f), glm::mix(glm::vec3(1.0f, 0.25f, 0.1f), glm::vec3(0.2f, 0.5f, 1.0f), glm::smoothstep(0.15f, 0.65f, intreg)) * (0.55f + 0.5f * scut.palpaire()), 22.0f });
	}
	if (vaderSeVede() && vaderPoarta.sabie > 0.0f) l.push_back({ pozitieVader() + glm::vec3(2.4f, 6.0f, 0.0f), glm::vec3(1.0f, 0.1f, 0.08f) * vaderPoarta.sabie, 12.0f });
}

void deseneazaEfecteleApararii(const glm::mat4& vedere) {
	const float cazut = aparare.faza() == FazaAparare::Cazuta && aparare.poarta() <= 0.0f ? std::min(1.0f, aparare.timpInFaza() / 1.3f + 0.001f) : 0.0f;
	scut.deseneaza(vedere, projection, camJucPoz, glm::vec3(SCUT_X, SCUT_Y0, SCUT_Z0), glm::vec3(SCUT_X, SCUT_Y1, SCUT_Z1), aparare.poarta() / Aparare::POARTA_PLINA, cazut, (float)timpJoc);
	if (!unda.activa) return;
	const float f = unda.raza / RAZA_FORTA;
	for (int i = 0; i < 80; i++) {
		const float u = 6.2832f * i / 80.0f;
		const glm::vec3 p = unda.centru + glm::vec3(sinf(u), 0.0f, cosf(u)) * unda.raza + glm::vec3(0.0f, -2.6f, 0.0f);
		efecte.lumina(p, 4.0f + 5.0f * f, glm::vec3(0.55f, 0.75f, 1.0f), 0.17f * (1.0f - f));
	}
}
