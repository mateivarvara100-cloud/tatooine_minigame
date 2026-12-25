#pragma once

#include "Aparare.hpp"
#include "Arma.hpp"
#include "Efecte.hpp"
#include "Furtuna.hpp"
#include "Misiune.hpp"
#include "Navigatie.hpp"
#include "Nisip.hpp"
#include "Postprocesare.hpp"
#include "Santinela.hpp"
#include "Scut.hpp"
#include "Sunet.hpp"
#include "texte.h"

enum StareJoc { MENIU, IN_JOC, PAUZA, VICTORIE, INFRANGERE };
StareJoc stareJoc = MENIU;
enum ModJoc { M_EXPLORARE, M_TUTORIAL, M_APARARE };
bool modMisiune = false, modAparare = false;
Misiune misiune;
Aparare aparare;
Scut scut;
Viata viata;
Arma arma;
Efecte efecte;
Furtuna furtuna;
Nisip nisip;
Postprocesare postprocesare;
bool furtunaOn = false, stralucireOn = true;
const glm::vec3 CULOARE_FURTUNA(0.44f, 0.335f, 0.21f);
Sunet sunet;
bool sunetPornit = true;

const glm::vec3 START_JUCATOR(345.0f, 0.0f, -330.0f);
const glm::vec3 OFITER_POZ(354.0f, 0.0f, -326.0f);
const float OFITER_UNGHI = 90.0f;
const glm::vec3 RELEU_POZ(628.0f, 2.32f, -599.0f);
const float RELEU_UNGHI = -44.0f;
const glm::vec3 PANOU_POZ(613.0f, 1.86f, -682.8f);
const float PANOU_UNGHI = 180.0f, PANOU_SCALA = 1.15f;

gps::Model3D releu, releuAntena, releuMemorie, releuRosu, releuAlbastru;
gps::Model3D rucsacCurier;
gps::Model3D panouRetea, panouRosu, panouAlbastru;

struct Replica { Text vorbitor, text; };
struct Dialog { const Replica* replici; int nr; Eveniment laFinal; };
const Replica repliciCurier[] = { { T_CURIER, T_D_CURIER_1 }, { T_CURIER, T_D_CURIER_2 }, { T_OFITER, T_D_OFITER_1 }, { T_OFITER, T_D_OFITER_4 } };
const Replica repliciBarman[] = { { T_BARMAN, T_D_BARMAN_1 }, { T_BARMAN, T_D_BARMAN_2 } };
const Replica repliciPredare[] = { { T_OFITER, T_D_OFITER_2 }, { T_OFITER, T_D_OFITER_3 } };
const Dialog dialogCurier = { repliciCurier, 4, Eveniment::CurierAscultat };
const Dialog dialogBarman = { repliciBarman, 2, Eveniment::CodPrimit };
const Dialog dialogPredare = { repliciPredare, 2, Eveniment::MemoriePredata };

const Dialog* dialog = nullptr;
int replica = 0;
float litereAfisate = 0.0f;

enum TipTinta { FARA_TINTA, TINTA_CURIER, TINTA_BARMAN, TINTA_PANOU, TINTA_RELEU, TINTA_OFITER, TINTA_USA };
struct Tinta { TipTinta tip; int usa; bool inFata; };
Tinta tinta = { FARA_TINTA, -1, false };
TipTinta eTinutLa = FARA_TINTA;
float progresReleu = 0.0f, progresPanou = 0.0f;
const float SECUNDE_LA_RELEU = 1.0f, SECUNDE_LA_PANOU = 1.5f;

float timpObiectiv = 0.0f;

bool inLupta() { return modMisiune || modAparare; }
bool controlJucator() { return modJucator && !dialog && viata.inViata(); }

void apasaE();
void avanseazaDialogul();
void tastaInMeniu(int tasta);
void clickInMeniu();
void mouseInMeniu();
void schimbaStarea(StareJoc s);
void salveazaPunctul();
void tastaInAparare(int tasta);

glm::mat4 matriceReleu() {
	glm::mat4 m = glm::translate(glm::mat4(1.0f), RELEU_POZ);
	return glm::rotate(m, glm::radians(RELEU_UNGHI), glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 matricePanou() {
	glm::mat4 m = glm::translate(glm::mat4(1.0f), PANOU_POZ);
	m = glm::rotate(m, glm::radians(PANOU_UNGHI), glm::vec3(0.0f, 1.0f, 0.0f));
	return glm::scale(m, glm::vec3(PANOU_SCALA));
}

bool releulEActiv() { return modMisiune && !misiune.areMemoria() && !misiune.terminata(); }

glm::vec3 luminaReleu() {
	float puls = releulEActiv() ? 0.75f + 0.25f * sinf((float)timpJoc * 4.0f) : 0.45f;
	return (releulEActiv() ? glm::vec3(1.0f, 0.16f, 0.10f) : glm::vec3(0.25f, 0.55f, 1.0f)) * puls;
}

bool panoulEActiv() { return modMisiune && !misiune.reteaOprita(); }
