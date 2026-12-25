#pragma once
// joc.h - starea jocului si misiunea "Semnal pierdut": in ce ecran suntem, dialogul curent si releul din piata.
// Se include in main.cpp inaintea functiilor de taste. Regulile (E, meniuri, HUD) sunt in interfata.h.

#include "Misiune.hpp"
#include "texte.h"

enum StareJoc { MENIU, IN_JOC, PAUZA, VICTORIE, INFRANGERE };
StareJoc stareJoc = MENIU;
bool modMisiune = false;                      // false = explorare libera
Misiune misiune;

// ---- locurile din misiune ----
const glm::vec3 START_JUCATOR(345.0f, 0.0f, -330.0f);
const glm::vec3 OFITER_POZ(354.0f, 0.0f, -326.0f);
const float OFITER_UNGHI = 90.0f;             // spre sat, ca garzile
const glm::vec3 RELEU_POZ(628.0f, 2.32f, -599.0f);   // la intrarea in piata dinspre poarta
const float RELEU_UNGHI = -44.0f;             // consola spre drumul care vine de la poarta

gps::Model3D releu, releuAntena, releuMemorie, releuRosu, releuAlbastru;   // releul: corp, antena rotativa, memoria, lumini
gps::Model3D rucsacCurier;                    // rucsacul cu statie radio al curierului (cetateanul 0)

// ---- dialoguri ----
struct Replica { Text vorbitor, text; };
struct Dialog { const Replica* replici; int nr; Eveniment laFinal; };
const Replica repliciCurier[] = { { T_CURIER, T_D_CURIER_1 }, { T_CURIER, T_D_CURIER_2 }, { T_OFITER, T_D_OFITER_1 } };
const Replica repliciPredare[] = { { T_OFITER, T_D_OFITER_2 }, { T_OFITER, T_D_OFITER_3 } };
const Dialog dialogCurier = { repliciCurier, 3, Eveniment::CurierAscultat };
const Dialog dialogPredare = { repliciPredare, 2, Eveniment::MemoriePredata };

const Dialog* dialog = nullptr;               // dialogul deschis; cat dureaza, jucatorul sta pe loc
int replica = 0;                              // replica afisata
float litereAfisate = 0.0f;                   // textul apare litera cu litera

// ---- tasta E ----
enum TipTinta { FARA_TINTA, TINTA_CURIER, TINTA_RELEU, TINTA_OFITER, TINTA_USA };
struct Tinta { TipTinta tip; int usa; bool inFata; };   // usa = indicele din usaApropiata()
Tinta tinta = { FARA_TINTA, -1, false };      // singurul obiect pe care il foloseste E acum
bool eTinutLaReleu = false;                   // E a fost apasat pe releu si nu s-a ridicat inca
float progresReleu = 0.0f;                    // 0..1, cat s-a scos din memorie
const float SECUNDE_LA_RELEU = 1.0f;

float timpObiectiv = 0.0f;                    // de cate secunde e afisat obiectivul curent

bool controlJucator() { return modJucator && !dialog; }   // WASD si arma asculta de jucator

// definite in interfata.h
void apasaE();
void avanseazaDialogul();
void tastaInMeniu(int tasta);
void clickInMeniu();
void mouseInMeniu();
void schimbaStarea(StareJoc s);

glm::mat4 matriceReleu() {
	glm::mat4 m = glm::translate(glm::mat4(1.0f), RELEU_POZ);
	return glm::rotate(m, glm::radians(RELEU_UNGHI), glm::vec3(0.0f, 1.0f, 0.0f));
}

// cat timp are memoria, releul comanda droizii si lumineaza rosu
bool releulEActiv() { return modMisiune && !misiune.areMemoria() && !misiune.terminata(); }

// lumina data de releu in jurul lui (intra in lista din trimiteLumini)
glm::vec3 luminaReleu() {
	float puls = releulEActiv() ? 0.75f + 0.25f * sinf((float)timpJoc * 4.0f) : 0.45f;
	return (releulEActiv() ? glm::vec3(1.0f, 0.16f, 0.10f) : glm::vec3(0.25f, 0.55f, 1.0f)) * puls;
}
