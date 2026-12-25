#pragma once
// animatie.h - scheletul personajelor: oase, poze si ciclul de mers
// Fiecare personaj animat are un fisier .skin langa .obj: pentru fiecare os, articulatia (pivotul) si parintele,
// iar pentru fiecare varf, cele 2 oase care il misca si greutatea. Pe CPU calculam matricea fiecarui os
// (transformari ierarhice: corp -> coapsa -> gamba etc.), iar vertex shader-ul misca varfurile (skinning).

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include "Model3D.hpp"

#define NR_OASE 10
enum Os {
	OS_CORP, OS_COAPSA_ST, OS_GAMBA_ST, OS_COAPSA_DR, OS_GAMBA_DR,
	OS_BRAT_ST, OS_ANTEBRAT_ST, OS_BRAT_DR, OS_ANTEBRAT_DR, OS_CAP
};
// stanga/dreapta = ale personajului (el priveste spre +Z, deci stanga lui e spre +X)

struct Poza {
	glm::vec3 rot[NR_OASE];    // rotatia fiecarui os in jurul articulatiei lui, in grade (x, y, z)
	glm::vec3 deplasare;       // deplasarea intregului corp (ex: legana sus-jos la mers)
	glm::mat4 brate;           // rotatie comuna pentru ambele brate (arma tinuta cu doua maini se misca rigid)
	Poza() {
		for (int i = 0; i < NR_OASE; i++) rot[i] = glm::vec3(0.0f);
		deplasare = glm::vec3(0.0f);
		brate = glm::mat4(1.0f);
	}
};

const float PI_F = 3.14159265f;
#ifndef UNGHI_TINTIRE
#define UNGHI_TINTIRE 31.4f        // inclinatia initiala a tevii fata de orizontala
#endif
#ifndef UNGHI_BRAT_SUS
#define UNGHI_BRAT_SUS 80.0f      // bratele ies lateral, cu coatele putin sub umeri (umerii nu se mai ridica spre cap)
#define UNGHI_ANTEBRAT_SUS 100.0f // antebratele drepte in sus
#endif

// rotatie de "grade" in jurul punctului "pivot", pe axa "axa"
inline glm::mat4 rotatieInJur(glm::vec3 pivot, float grade, glm::vec3 axa) {
	return glm::translate(glm::mat4(1.0f), pivot) * glm::rotate(glm::mat4(1.0f), glm::radians(grade), axa) * glm::translate(glm::mat4(1.0f), -pivot);
}

// matricile oaselor (in coordonatele modelului) pentru poza data
inline void calculeazaOase(const gps::Model3D& m, const Poza& p, glm::mat4 out[NR_OASE]) {
	int n = (int)m.osPivot.size();
	if (n > NR_OASE) n = NR_OASE;
	for (int i = 0; i < NR_OASE; i++) out[i] = glm::mat4(1.0f);
	for (int i = 0; i < n; i++) {
		glm::vec3 c = m.osPivot[i];
		glm::mat4 r = glm::rotate(glm::mat4(1.0f), glm::radians(p.rot[i].y), glm::vec3(0, 1, 0));
		r = glm::rotate(r, glm::radians(p.rot[i].x), glm::vec3(1, 0, 0));
		r = glm::rotate(r, glm::radians(p.rot[i].z), glm::vec3(0, 0, 1));
		glm::mat4 local = glm::translate(glm::mat4(1.0f), c) * r * glm::translate(glm::mat4(1.0f), -c);
		int par = m.osParinte[i];
		if (par < 0) out[i] = glm::translate(glm::mat4(1.0f), p.deplasare) * local;
		else {
			glm::mat4 baza = out[par];
			if (i == OS_BRAT_ST || i == OS_BRAT_DR) baza = baza * p.brate;
			out[i] = baza * local;
		}
	}
}

// ciclul de mers: faza (radiani) avanseaza cu distanta parcursa; intensitate 0 = sta, 1 = merge
// amplPicioare = cat se balanseaza coapsele (grade), amplBrate = cat se balanseaza bratele (0 = tine arma)
inline void aplicaMers(Poza& p, float faza, float intensitate, float amplPicioare, float amplBrate, float legananare) {
	float s = sinf(faza), c = cosf(faza);
	float a = amplPicioare * intensitate;
	p.rot[OS_COAPSA_ST].x += -a * s;                         // unghi negativ = piciorul merge in fata
	p.rot[OS_COAPSA_DR].x += a * s;
	p.rot[OS_GAMBA_ST].x += 1.5f * a * std::max(0.0f, c);   // genunchiul se indoaie cand piciorul trece pe sub corp
	p.rot[OS_GAMBA_DR].x += 1.5f * a * std::max(0.0f, -c);
	p.rot[OS_COAPSA_ST].x -= 0.3f * a * std::max(0.0f, c);  // si coapsa se ridica putin atunci
	p.rot[OS_COAPSA_DR].x -= 0.3f * a * std::max(0.0f, -c);
	p.rot[OS_BRAT_ST].x += amplBrate * intensitate * s;     // bratele invers fata de picioare
	p.rot[OS_BRAT_DR].x += -amplBrate * intensitate * s;
	p.deplasare.y += -legananare * intensitate * fabsf(s);   // corpul coboara cand picioarele sunt departate
}

// cetatean cu mainile sus (se preda): bratele ies lateral, antebratele se ridica; t = 0..1
inline void aplicaMainiSus(Poza& p, float t) {
	p.rot[OS_BRAT_ST].z += UNGHI_BRAT_SUS * t;
	p.rot[OS_ANTEBRAT_ST].z += UNGHI_ANTEBRAT_SUS * t;
	p.rot[OS_BRAT_DR].z -= UNGHI_BRAT_SUS * t;
	p.rot[OS_ANTEBRAT_DR].z -= UNGHI_ANTEBRAT_SUS * t;
}

// stormtrooper care tinteste: ambele brate impreuna cu arma se ridica in jurul mijlocului umerilor; t = 0..1
inline void aplicaTintire(Poza& p, const gps::Model3D& m, float t) {
	if ((int)m.osPivot.size() < NR_OASE || t <= 0.0f) return;
	glm::vec3 umeri = 0.5f * (m.osPivot[OS_BRAT_ST] + m.osPivot[OS_BRAT_DR]);
	// In OBJ, arma este tinuta oblic peste piept. Indreptam intai teava spre +Z.
	p.brate = rotatieInJur(umeri, -43.f * t, glm::vec3(0,1,0)) * p.brate;
	p.brate = rotatieInJur(umeri, (7.f - UNGHI_TINTIRE) * t, glm::vec3(1,0,0)) * p.brate;
	p.rot[OS_CAP].x += 6.0f * t;
}

// client din cantina care bea; f = 0..1 (0 = mana cu cana sprijinita pe coapsa/genunchi, 1 = cana la gura)
// sorb = 0..1, cat isi lasa capul pe spate cand soarbe; cealalta mana sta relaxata pe celalalt picior
// bratJos = unghiul X al bratului cand mana sta pe picior (twilek_f are mainile putin mai sus in poza de baza)
inline float amesteca(float a, float b, float f) { return a + (b - a) * f; }   // f = 0 -> a, f = 1 -> b
inline void aplicaBaut(Poza& p, float f, float sorb, bool dreapta, float bratJos) {
	int brat = dreapta ? OS_BRAT_DR : OS_BRAT_ST;
	int liber = dreapta ? OS_BRAT_ST : OS_BRAT_DR;
	float semn = dreapta ? 1.0f : -1.0f;       // bratul stang e in oglinda: unghiurile Y si Z isi schimba semnul
	// mana cu cana: pleaca de pe genunchi (f = 0) si urca la gura (f = 1)
	p.rot[brat].x += amesteca(bratJos, 10.0f, f);
	p.rot[brat].y += semn * amesteca(16.0f, 46.0f, f);
	p.rot[brat].z += semn * amesteca(6.0f, -28.0f, f);
	p.rot[brat + 1].x += amesteca(-8.0f, -110.0f, f);    // antebratul = osul de dupa brat
	p.rot[brat + 1].y += semn * amesteca(8.0f, -15.0f, f);
	// mana libera: sta relaxata pe celalalt picior
	p.rot[liber].x += bratJos + 4.0f;
	p.rot[liber].y += -semn * 18.0f;
	p.rot[liber].z += -semn * 6.0f;
	p.rot[liber + 1].x += -10.0f;
	p.rot[liber + 1].y += -semn * 10.0f;
	p.rot[OS_CAP].x -= 10.0f * sorb;           // capul se lasa putin pe spate cand soarbe
}

// Cele doua palme au inaltimi usor diferite in model. Ambele se sprijina pe blat.
inline void aplicaMainiPeTejghea(Poza& p, float t, float faza) {
	p.rot[OS_BRAT_DR].x = -102.0f;
	p.rot[OS_BRAT_ST].x = -99.0f;
	p.rot[OS_CAP].y += 30.0f * sinf(t * 0.4f + faza);   // se uita incet stanga-dreapta
}

// barmanul: sta aplecat usor peste bar, cu picioarele pe podea si ambele palme lipite orizontal pe tejghea
inline void aplicaBarman(Poza& p) {
	p.deplasare.z += 0.35f;                                      // aproape de marginea interioara a barului
	p.rot[OS_CORP].x += 25.0f;                                   // trunchiul usor aplecat spre tejghea
	p.rot[OS_COAPSA_ST].x -= 25.0f;                              // picioarele raman drepte pe podea
	p.rot[OS_COAPSA_DR].x -= 25.0f;
	p.rot[OS_CAP].x -= 20.0f;                                    // priveste inainte, peste bar
	p.rot[OS_BRAT_DR] += glm::vec3(-20.0f, 45.0f, 0.0f);         // palma dreapta intoarsa cu fata in jos, pe blat
	p.rot[OS_ANTEBRAT_DR] += glm::vec3(15.0f, 65.0f, -70.0f);
	p.rot[OS_BRAT_ST] += glm::vec3(-20.0f, -45.0f, 0.0f);        // palma stanga simetric, in oglinda
	p.rot[OS_ANTEBRAT_ST] += glm::vec3(15.0f, -65.0f, 70.0f);
}

// om care sta pe loc si vorbeste: se uita in jur, da din cap, din cand in cand gesticuleaza cu o mana
// t = timpul (secunde), faza = diferita pentru fiecare om, ca sa nu se miste toti la fel
inline void aplicaVorbit(Poza& p, float t, float faza) {
	p.rot[OS_CAP].y += 25.0f * sinf(t * 0.35f + faza);              // intoarce capul incet stanga-dreapta
	p.rot[OS_CAP].x += 5.0f * sinf(t * 2.1f + faza * 1.3f);         // da din cap cand vorbeste
	p.rot[OS_CORP].y += 5.0f * sinf(t * 0.23f + faza * 0.7f);       // isi muta greutatea, se roteste putin
	// gestul: o data la cateva secunde ridica antebratul (mana dreapta sau stanga, dupa faza)
	float g = std::max(0.0f, sinf(t * 0.6f + faza * 1.9f));
	g = g * g;
	bool dreapta = sinf(faza * 3.1f) > 0.0f;
	int brat = dreapta ? OS_BRAT_DR : OS_BRAT_ST;
	float semn = dreapta ? 1.0f : -1.0f;
	p.rot[brat].x -= 15.0f * g;
	p.rot[brat + 1].x -= (45.0f + 10.0f * sinf(t * 3.0f + faza)) * g;   // mana se misca in timp ce explica
	p.rot[brat + 1].y += semn * 15.0f * g;
	// bratele se leagana foarte putin (respira)
	p.rot[OS_BRAT_ST].x += 2.0f * sinf(t * 1.1f + faza);
	p.rot[OS_BRAT_DR].x += 2.0f * sinf(t * 1.1f + faza + 1.0f);
}

// tehnician care tasteaza: antebratele urca si coboara putin, pe rand; t = timpul (secunde)
inline void aplicaTastare(Poza& p, float t) {
	p.rot[OS_ANTEBRAT_ST].x -= 5.0f * std::max(0.0f, sinf(t * 14.0f));
	p.rot[OS_ANTEBRAT_DR].x -= 5.0f * std::max(0.0f, sinf(t * 14.0f + 2.1f));
}

// AT-ST: picioarele au genunchiul spre spate, deci gamba se indoaie invers decat la om
// animal cu 4 picioare care merge (eopie, dewback): picioarele merg in perechi pe diagonala
// (stanga-spate impreuna cu dreapta-fata, apoi dreapta-spate cu stanga-fata), ca la cai.
// Oasele: coapsa/gamba = picioarele din spate, brat/antebrat = picioarele din fata.
inline void aplicaMersPatruped(Poza& p, float faza, float ampl) {
	float s = sinf(faza), c = cosf(faza);
	// prima diagonala: stanga-spate + dreapta-fata
	p.rot[OS_COAPSA_ST].x += -ampl * s;
	p.rot[OS_BRAT_DR].x += -ampl * s;
	// a doua diagonala, in sens invers
	p.rot[OS_COAPSA_DR].x += ampl * s;
	p.rot[OS_BRAT_ST].x += ampl * s;
	// partea de jos a piciorului se indoaie cand piciorul e ridicat si trece in fata
	p.rot[OS_GAMBA_ST].x += 1.2f * ampl * std::max(0.0f, c);
	p.rot[OS_ANTEBRAT_DR].x += 1.2f * ampl * std::max(0.0f, c);
	p.rot[OS_GAMBA_DR].x += 1.2f * ampl * std::max(0.0f, -c);
	p.rot[OS_ANTEBRAT_ST].x += 1.2f * ampl * std::max(0.0f, -c);
	// capul da usor din cap la fiecare pas, corpul se leagana putin
	p.rot[OS_CAP].x += 4.0f * sinf(2.0f * faza);
	p.deplasare.y += -0.08f * fabsf(s);
}

inline void aplicaMersATST(Poza& p, float faza, float ampl) {
	float s = sinf(faza), c = cosf(faza);
	p.rot[OS_COAPSA_ST].x += -ampl * s;
	p.rot[OS_COAPSA_DR].x += ampl * s;
	p.rot[OS_GAMBA_ST].x += -1.2f * ampl * std::max(0.0f, c);
	p.rot[OS_GAMBA_DR].x += -1.2f * ampl * std::max(0.0f, -c);
	p.deplasare.y += -0.4f * fabsf(s);           // corpul coboara putin la fiecare pas
}
