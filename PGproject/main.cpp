#if defined (__APPLE__)
#define GLFW_INCLUDE_GLCOREARB
#else
#ifndef GLEW_STATIC
#define GLEW_STATIC
#endif
#include <GL/glew.h>
#endif

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <cmath>                                   

#include "Shader.hpp"
#include "SkyBox.hpp"
#include "Camera.hpp"
#include "Model3D.hpp"
#include "tatooine.h"     // Tatooine: enum-ul cu tipurile de obiecte si tabelele cu pozitiile lor
#include "animatie.h"     // scheletul personajelor animate (oase, poze, mers)
#include "lume.h"         // coliziuni: solul, peretii, raze
#include "Resurse.hpp"    // gaseste folderele objects/ si shaders/ pornind de la exe
#include "Captura.hpp"    // salveaza cadrul desenat intr-un fisier .png
#include "Hud.hpp"        // text si forme 2D peste scena
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <filesystem>

// pe laptop cu doua placi video: cere driverului placa dedicata (NVIDIA RTX / AMD), nu Intel
#ifdef _WIN32
extern "C" {
	__declspec(dllexport) unsigned long NvOptimusEnablement = 0x00000001;
	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

int glWindowWidth = 1280;
int glWindowHeight = 720;
int retina_width, retina_height;
GLFWwindow* glWindow = NULL;

glm::mat4 model;
GLint modelLoc;

gps::Camera myCamera(glm::vec3(0.0f, 5.0f, 15.0f), glm::vec3(0.0f, 5.0f, -10.0f), glm::vec3(0.0f, 1.0f, 0.0f));
float cameraSpeed = 20.0f;                         

bool pressedKeys[1024];

gps::Shader myCustomShader;

gps::Model3D model1;
gps::Model3D model2;
gps::Model3D model3;
gps::Model3D decor;
gps::SkyBox mySkyBox;
gps::Shader skyboxShader;

// ---- Tatooine: cate un model pentru fiecare tip de obiect (desenat de mai multe ori, vezi tatooine.h) ----
gps::Model3D strazi;     // strazile pavate si pietele satului (coordonate in lume)
gps::Model3D fundal;     // fundalul desertului: mese stancoase si dune mari (coordonate in lume)
gps::Model3D duneMici;   // dune mici intre sat si dunele mari (coordonate in lume)
gps::Model3D arcada;              // arcada de la intrarile in sat
gps::Model3D casaCupola1;         // casa cu cupola (varianta 1)
gps::Model3D casaCupola2;         // casa cu cupola (varianta 2)
gps::Model3D casaDreptunghiulara; // casa dreptunghiulara cu terasa
gps::Model3D casaMare;            // casa mare cu doua cupole
gps::Model3D turnRotund;          // turn rotund
gps::Model3D coliba;              // coliba mica
gps::Model3D cort;                // cort de piata
gps::Model3D hala;                // hala / depozit
gps::Model3D lazi;                // gramada de lazi
gps::Model3D cladireMare;         // cladirea mare (hangar)
gps::Model3D rezervor;            // rezervor de apa
gps::Model3D taraba;              // taraba de piata
gps::Model3D turnPaza;            // turnul de paza
gps::Model3D vaporator;           // vaporator de umezeala
gps::Model3D casaFerma;           // casa de ferma (Tatooine house V2)
gps::Model3D cantina;             // cantina din Mos Eisley
gps::Model3D casaLars;            // casa familiei Lars
gps::Model3D sandcrawler;         // sandcrawler-ul jawa
gps::Model3D stalpElectric;       // stalp electric
gps::Model3D faleza;              // faleza de stanca
gps::Model3D piatraMare1;         // stanca mare 1
gps::Model3D piatraMare2;         // stanca mare 2
gps::Model3D piatraMare3;         // stanca mare 3
gps::Model3D piatraMedie1;        // piatra medie 1
gps::Model3D piatraMedie2;        // piatra medie 2
gps::Model3D piatraMedie3;        // piatra medie 3
gps::Model3D piatraMica1;         // piatra mica 1
gps::Model3D piatraMica2;         // piatra mica 2
gps::Model3D jawa;                // jawa
gps::Model3D tusken;              // tusken raider (ghemuit, cu pusca)
gps::Model3D rodian;              // rodian
gps::Model3D twilekFemeie;        // twi'lek femeie
gps::Model3D twilekBarbat;        // twi'lek barbat
gps::Model3D eopie;               // eopie (animal de povara)
gps::Model3D dewback;             // dewback (soparla de calarit)
gps::Model3D droid;               // droid de ferma
gps::Model3D landspeeder;         // landspeeder X-34
gps::Model3D speederBike;         // speeder bike imperial
gps::Model3D atst;                // AT-ST imperial
gps::Model3D transportTrupe;      // transport de trupe imperial
gps::Model3D rodianSezand;     // rodian asezat (cantina)
gps::Model3D twilekFemeieSezand; // twi'lek femeie asezata (cantina)
gps::Model3D twilekBarbatSezand; // twi'lek barbat asezat (cantina)
gps::Model3D paharCantina;       // vasul de pe mesele din piata (piete.h)
gps::Model3D canaCantina;        // cana luata din cantina.obj, in mana clientilor

// modelele in ordinea din enum TipObiect (tatooine.h), ca sa le gasim dupa tip
gps::Model3D* modeleTatooine[NR_TIPURI_OBIECTE] = {
	&arcada, &casaCupola1, &casaCupola2, &casaDreptunghiulara, &casaMare, &turnRotund,
	&coliba, &cort, &hala, &lazi, &cladireMare, &rezervor,
	&taraba, &turnPaza, &vaporator, &casaFerma, &cantina, &casaLars,
	&sandcrawler, &stalpElectric, &faleza, &piatraMare1, &piatraMare2, &piatraMare3,
	&piatraMedie1, &piatraMedie2, &piatraMedie3, &piatraMica1, &piatraMica2, &jawa,
	&tusken, &rodian, &twilekFemeie, &twilekBarbat, &eopie, &dewback,
	&droid, &landspeeder, &speederBike, &atst, &transportTrupe,
	&rodianSezand, &twilekFemeieSezand, &twilekBarbatSezand,
};

// ---- decorul interior al bazei (Death Star Assets Pack) ----
gps::Model3D lampaTavan;
gps::Model3D panouButoaneA;    // panou cu butoane, varianta A
gps::Model3D panouButoaneB;    // panou cu butoane, varianta B
// ---- mobilierul bazei ----
gps::Model3D patSupraetajat;   // pat supraetajat pentru stormtroopers
gps::Model3D rastelArme;       // rastel cu 5 blastere E-11
// ---- armuraria mare (camera din spatele usii de pe puntea de pe deal) ----
gps::Model3D panouPistoale;    // panou de perete cu 8 pistoale blaster
gps::Model3D rastelLansatoare; // rastel cu 3 lansatoare de rachete
gps::Model3D tunEWeb;          // tun greu E-Web pe trepied, cu generator
gps::Model3D laziMunitie;      // stiva de lazi cu munitie
gps::Model3D raftDetonatoare;  // raft cu detonatoare termice, incarcatoare si grenade
gps::Model3D masaArmurier;     // masa de lucru cu 2 blastere E-11
gps::Model3D generatorPutere;   // generatorul de putere si caldura (camera turbinelor din subsol)
gps::Model3D consolaGenerator;  // consola de control a generatorului
gps::Model3D tehnicianTastand;  // tehnician Death Star care tasteaza la consola
gps::Model3D tehnicianStand;    // tehnician Death Star care verifica turbina
gps::Model3D thrawn;            // Grand Admiral Thrawn, pe platforma din mijlocul main control
gps::Model3D droidMedical;      // droid medical 2-1B (sala de operatii C2)
gps::Model3D rezervorBacta;     // rezervor cu bacta
gps::Model3D patOperatie;       // masa de operatie
gps::Model3D masutaInstrumente; // masuta cu instrumente si trusa medicala
gps::Model3D trooper;   // stormtrooper (instantiat de multe ori)
gps::Model3D mainiFPS;            // mainile care tin arma la persoana intai (in reperul tevii)
gps::Model3D trooperFaraArma;   // acelasi stormtrooper fara pusca (jucatorul pe speeder)
gps::Model3D puscaSpate;        // pusca lui, asezata pe spate (pe diagonala)
gps::Model3D tie;       // TIE fighter
gps::Model3D starkiller; // Starkiller (Galen Marek) in armura Sith
gps::Model3D saberCore;  // lama sabiei laser (miezul alb-rosu)
gps::Model3D saberGlow;  // stralucirea rosie a lamei (desenata aditiv, transparenta)
gps::Model3D manerSaber;   // manerul lui Starkiller


glm::vec3 vaderPosition(0.0f, 0.0f, 0.0f);

float timpDuel = 0.0f;
double frameTime = 0.0;                       // cat a durat ultimul cadru desenat (secunde)


gps::Shader shaderUmbra;                    // shader-ul pentru harta de umbre (doar adancime)
gps::Shader* shaderCurent = &myCustomShader;  // shader-ul cu care se deseneaza acum (scena sau umbre)
gps::Model3D usaStanga, usaDreapta;         // cele doua jumatati ale usii imperiale animate

Lume lume;                                  // toate triunghiurile statice ale scenei (coliziuni, sol, raze)
bool colectezLume = false;                  // true = deseneazaScena nu deseneaza, doar aduna triunghiurile in lume

// LUMINA , UMBRE , CEATA . Cauta aceste etichete in renderScene().
bool iluminareOn = true;                    // I = lumini on/off
bool umbreOn = true;                        // U = umbre on/off
bool ceataOn = false;                       // F = ceata on/off
bool sincronizare = false;
bool sabiiOn = true;
bool lanternaOn = false;                    // T = lanterna de pe casca on/off
glm::vec3 dirLuna = glm::normalize(glm::vec3(0.45f, -0.78f, 0.45f));   // directia in care merge lumina lunii
glm::vec3 culoareLuna(0.62f, 0.68f, 0.85f);
glm::vec3 luminaAmbient(0.46f, 0.48f, 0.56f);
// doua harti de umbre ("cascade"): una mica si clara langa camera, una mare pentru restul
const int UMBRA_REZ[2] = { 2048, 4096 };    // rezolutia fiecarei harti (cea mare are nevoie de 4096, altfel umbrele ies in trepte)
const float UMBRA_RAZA[2] = { 60.0f, 420.0f };   // jumatatea laturii patratului acoperit (in jurul camerei)
// A treia textura contine umbrele statice ale celor 8 lampi din cantina.
GLuint umbraFBO[3] = {}, umbraTex[3] = {};
glm::mat4 vedereLampi[8];
glm::mat4 lightSpace[2] = { glm::mat4(1.0f), glm::mat4(1.0f) };

// ---- jucatorul: un stormtrooper controlat cu WASD + mouse, camera vine din spatele lui ----
bool modJucator = true;                     // Q = comuta intre jucator si camera libera
glm::vec3 jucPoz(345.0f, 0.0f, -330.0f);    // pozitia picioarelor
float jucUnghi = -90.0f;                    // incotro priveste (grade, 0 = spre +Z)
float jucPitch = -12.0f;                    // cat de sus / jos priveste camera
float jucFaza = 0.0f;                       // faza ciclului de mers (radiani)
float jucMers = 0.0f;                       // 0 = sta, 1 = merge (trece lin intre ele)
float jucVy = 0.0f;                         // viteza pe verticala (cadere)
bool jucAlearga = false;
const float JUC_SCALA = 0.33f;              // putin mai mic decat ceilalti stormtroopers, cat oamenii din sat (~6 unitati)
const float JUC_RAZA = 1.3f;                // raza cu care se ciocneste de pereti
const float JUC_OCHI = 5.4f;                // inaltimea ochilor (camera la persoana intai)
const float JUC_VITEZA = 10.0f, JUC_VITEZA_SHIFT = 55.0f;   // mers / alergare cu Shift (unitati pe secunda)
glm::vec3 camJucPoz(0.0f), camJucDir(0.0f, 0.0f, -1.0f);

// ---- speeder bike-urile de la poarta bazei, pe care le poate conduce jucatorul (B = urca / coboara, langa unul) ----
const int NR_SPEEDERE = 2;
const glm::vec3 SPEEDERE_START[NR_SPEEDERE] = { glm::vec3(345.0f, 1.10f, -300.0f), glm::vec3(345.0f, 1.10f, -362.0f) };
glm::vec3 speedere[NR_SPEEDERE] = { SPEEDERE_START[0], SPEEDERE_START[1] };   // originea modelului
float unghiSpeedere[NR_SPEEDERE] = { 90.0f, 90.0f };   // incotro e botul (grade, 0 = spre +Z, ca la jucator)
int speederAles = 0;                             // speeder-ul pe care sta (sau a stat ultima data) jucatorul
float speederViteza = 0.0f;                      // viteza inainte (unitati pe secunda; negativa = inapoi)
bool peSpeeder = false;                          // jucatorul sta pe speeder-ul ales
const float SPEEDER_PLUTIRE = 1.1f;              // cat pluteste deasupra solului
const float SPEEDER_VITEZA = 70.0f, SPEEDER_TURBO = 130.0f;   // W / W + Shift
const glm::vec3 SPEEDER_SA(0.0f, 2.25f, -2.3f);  // saua, in coordonatele modelului (botul e spre +Z)
const float JUC_SOLD = 3.04f;                    // inaltimea soldurilor stormtrooper-ului (9.2 * JUC_SCALA)

// ---- SIMULAREA merge cu pas fix, separat de desen: la 30 sau la 300 FPS jocul se comporta la fel ----
const double PAS_SIMULARE = 1.0 / 120.0;
double timpJoc = 0.0;                         // ceasul jocului; animatiile il folosesc pe acesta, nu glfwGetTime()
float ochiCurent = JUC_OCHI;                  // inaltimea camerei (coboara lin in cantina)
float rotireTaste = 0.0f;                     // cat a rotit A / D speeder-ul in ultimul pas (grade)
float intarziereCadru = 0.0f;                 // cu cat e cadrul desenat in urma ultimului pas (secunde)

// Ce se vede miscandu-se de aproape. Pastram starea dinaintea ultimului pas, ca desenul sa poata
// interpola intre cei doi pasi si miscarea sa fie lina la orice FPS.
struct StareMiscare {
	glm::vec3 jucPoz, speedere[NR_SPEEDERE];
	float unghiSpeedere[NR_SPEEDERE];
	float jucFaza, jucMers, ochi, timpDuel;
	double timpJoc;
};
StareMiscare stareVeche;

StareMiscare stareaCurenta() {
	StareMiscare s;
	s.jucPoz = jucPoz; s.jucFaza = jucFaza; s.jucMers = jucMers;
	s.ochi = ochiCurent; s.timpDuel = timpDuel; s.timpJoc = timpJoc;
	for (int i = 0; i < NR_SPEEDERE; i++) { s.speedere[i] = speedere[i]; s.unghiSpeedere[i] = unghiSpeedere[i]; }
	return s;
}

void puneStarea(const StareMiscare& s) {
	jucPoz = s.jucPoz; jucFaza = s.jucFaza; jucMers = s.jucMers;
	ochiCurent = s.ochi; timpDuel = s.timpDuel; timpJoc = s.timpJoc;
	for (int i = 0; i < NR_SPEEDERE; i++) { speedere[i] = s.speedere[i]; unghiSpeedere[i] = s.unghiSpeedere[i]; }
}

// f = 0 -> starea a, f = 1 -> starea b
StareMiscare amestecaStari(const StareMiscare& a, const StareMiscare& b, float f) {
	StareMiscare s;
	s.jucPoz = glm::mix(a.jucPoz, b.jucPoz, f);
	s.jucFaza = glm::mix(a.jucFaza, b.jucFaza, f);
	s.jucMers = glm::mix(a.jucMers, b.jucMers, f);
	s.ochi = glm::mix(a.ochi, b.ochi, f);
	s.timpDuel = glm::mix(a.timpDuel, b.timpDuel, f);
	s.timpJoc = a.timpJoc + (b.timpJoc - a.timpJoc) * f;
	for (int i = 0; i < NR_SPEEDERE; i++) {
		s.speedere[i] = glm::mix(a.speedere[i], b.speedere[i], f);
		s.unghiSpeedere[i] = glm::mix(a.unghiSpeedere[i], b.unghiSpeedere[i], f);
	}
	return s;
}

// ---- poze facute din linia de comanda: PGproject --captura poza.png [secunde] [x y z rotire inclinare] ----
std::string capturaFisier;                    // gol = jocul porneste normal
float capturaSecunde = 1.0f;                  // cat ruleaza jocul inainte de poza
bool capturaCamera = false;                   // poza se face dintr-un punct dat, nu din ochii jucatorului
bool faraFereastra = false;                   // pentru poze si pentru proba automata: fereastra ascunsa, timp fix pe cadru

#include "joc.h"          // starea jocului, misiunea, dialogurile

// ---- usile imperiale: cat de deschisa e fiecare (0 = inchisa, 1 = deschisa) ----
float usaDeschidere[NR_USI_IMPERIALE];
bool usaDeschisa[NR_USI_IMPERIALE];          // starea dorita a usii (o schimba jucatorul cu E)
gps::Model3D geam;                            // geamurile din baza (un patrat scalat)
gps::Model3D canatStanga, canatDreapta, golUsa;   // usa dubla din sat (2 canaturi) si golul negru din spatele ei
const float GROSIME_USA_SAT = 0.3f;
float usaSatDeschidere[NR_USI_SAT];          // 0 = inchisa, 1 = deschisa
bool usaSatDeschisa[NR_USI_SAT];             // jucatorul a deschis-o cu E
bool usaSatCeruta[NR_USI_SAT];               // un cetatean e langa ea si vrea sa treaca (se calculeaza in fiecare cadru)

glm::mat4 oaseNeutre[NR_OASE];
bool pasUmbraActiv = false;                 // acum desenam harta de umbre (vezi randeazaUmbre)
glm::mat4 projection(1.0f);
glm::vec4 plane[6];                         // limitele zonei vazute de camera sau de lumina

// moduri de desenare (tastele 1-4)
GLenum modPoligon = GL_FILL;     // 1 = solid, 2 = wireframe, 3 = puncte
bool flatOn = false;             // 4 = flat / smooth

// ---- transformari de obiect din taste pe Death Star (translatie, rotatie, scalare - barem 2p) ----
glm::vec3 dsPozitie(0.0f);       // sagetile muta pe X/Z, PageUp / PageDown muta pe Y
float dsUnghi = 0.0f;            // J / K rotesc in jurul lui Y
float dsScala = 1.0f;            // M / N maresc / micsoreaza; R reseteaza

// turul automat al camerei (tasta C): camera trece prin punctele de mai jos
struct PunctTur { glm::vec3 poz, tinta; };
const PunctTur turCamera[] = {
	{ glm::vec3( 900.0f,  80.0f, -100.0f), glm::vec3( 600.0f, 10.0f, -300.0f) },   // satul de sus
	{ glm::vec3( 650.0f,  30.0f, -260.0f), glm::vec3( 540.0f,  5.0f, -370.0f) },   // cantina
	{ glm::vec3( 450.0f,  40.0f, -280.0f), glm::vec3( 358.0f,  5.0f, -330.0f) },   // poarta bazei
	{ glm::vec3( 250.0f, 110.0f, -420.0f), glm::vec3(   0.0f, 20.0f, -680.0f) },   // baza vazuta de sus
	{ glm::vec3(   0.0f, 160.0f, -480.0f), glm::vec3(   0.0f, 30.0f, -720.0f) },   // curtea bazei
	{ glm::vec3(-250.0f, 150.0f, -500.0f), glm::vec3(-300.0f, 30.0f, -680.0f) },   // puntea cu stalpi
	{ glm::vec3( 900.0f,  80.0f, -100.0f), glm::vec3( 600.0f, 10.0f, -300.0f) },   // inapoi la inceput
};
const int NR_PUNCTE_TUR = sizeof(turCamera) / sizeof(turCamera[0]);
const float SECUNDE_PE_BUCATA = 8.0f;   // cat dureaza drumul intre 2 puncte
bool turOn = false;
float turTimp = 0.0f;

bool focCerut = false;
bool poateTrage() { return stareJoc == IN_JOC && controlJucator() && !peSpeeder && !turOn; }

void butonMouse(GLFWwindow*, int buton, int actiune, int) {
	if (buton != GLFW_MOUSE_BUTTON_LEFT || actiune != GLFW_PRESS) return;
	if (stareJoc != IN_JOC) clickInMeniu();
	else if (dialog) avanseazaDialogul();
	else if (poateTrage()) focCerut = true; // retinem si un click apasat si eliberat in acelasi cadru
}

float yaw = -90.0f;       // camera libera
float pitch = 0.0f;

void windowResizeCallback(GLFWwindow* window, int width, int height) {

	fprintf(stdout, "window resized to width: %d , and height: %d\n", width, height);

	glfwGetFramebufferSize(window, &retina_width, &retina_height);
	if (retina_width == 0 || retina_height == 0) return;   

	glViewport(0, 0, retina_width, retina_height);

	myCustomShader.useShaderProgram();
	projection = glm::perspective(glm::radians(55.0f), (float)retina_width / (float)retina_height, 0.5f, 6000.0f);
	GLint projLoc = glGetUniformLocation(myCustomShader.shaderProgram, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
}

int usaApropiata(bool* inFata = nullptr);   // mai jos, langa usile imperiale
int speederApropiat();

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {
	if (key >= 0 && key < 1024) {
		if (action == GLFW_PRESS) pressedKeys[key] = true;
		else if (action == GLFW_RELEASE) pressedKeys[key] = false;
	}
	if (action != GLFW_PRESS) return;   // mai jos raspundem doar cand tasta abia a fost apasata

	// ---- merg oriunde: ecran complet si VSync ----
	// F11 = comuta full screen <-> fereastra
	if (key == GLFW_KEY_F11) {
		static int winX = 100, winY = 100, winW = 800, winH = 600;
		if (glfwGetWindowMonitor(window) == NULL) {
			glfwGetWindowPos(window, &winX, &winY);
			glfwGetWindowSize(window, &winW, &winH);
			// Folosim monitorul pe care se afla centrul ferestrei.
			GLFWmonitor* monitor = glfwGetPrimaryMonitor();
			int nr, cx = winX + winW / 2, cy = winY + winH / 2;
			GLFWmonitor** monitoare = glfwGetMonitors(&nr);
			for (int i = 0; i < nr; i++) {
				int x, y;
				glfwGetMonitorPos(monitoare[i], &x, &y);
				const GLFWvidmode* m = glfwGetVideoMode(monitoare[i]);
				if (m && cx >= x && cx < x + m->width && cy >= y && cy < y + m->height)
					monitor = monitoare[i];
			}
			const GLFWvidmode* video = glfwGetVideoMode(monitor);
			if (video) glfwSetWindowMonitor(window, monitor, 0, 0, video->width, video->height, video->refreshRate);
		}
		else {
			glfwSetWindowMonitor(window, NULL, winX, winY, winW, winH, 0);
		}
		glfwSwapInterval(sincronizare ? 1 : 0);   // pastram optiunea si dupa F11
	}
	if (key == GLFW_KEY_V) {
		sincronizare = !sincronizare;
		glfwSwapInterval(sincronizare ? 1 : 0);
	}

	// ---- meniuri si pauza ----
	if (stareJoc != IN_JOC) { tastaInMeniu(key); return; }
	if (key == GLFW_KEY_ESCAPE) { schimbaStarea(PAUZA); return; }
	if (dialog) {                          // cat vorbeste cu cineva, jucatorul nu face altceva
		if (key == GLFW_KEY_E || key == GLFW_KEY_ENTER) avanseazaDialogul();
		return;
	}

	// ---- in joc, in ambele moduri ----
	if (key == GLFW_KEY_E) apasaE();       // un singur obiect: om, releu sau usa
	// B: urca pe speeder (daca e aproape) sau coboara de pe el, in dreapta lui
	if (key == GLFW_KEY_B && modJucator) {
		if (peSpeeder) {
			peSpeeder = false;
			speederViteza = 0.0f;
			float u = glm::radians(unghiSpeedere[speederAles]);
			jucPoz = speedere[speederAles] + glm::vec3(-cosf(u), 0.0f, sinf(u)) * 3.5f;   // directia "dreapta" a speeder-ului
			stareVeche = stareaCurenta();   // salt, nu miscare: desenul nu interpoleaza intre cele doua locuri
		}
		else {
			int i = speederApropiat();
			if (i >= 0) {
				speederAles = i;
				peSpeeder = true;
				lanternaOn = false;            // lanterna din casca se stinge cand urca pe speeder
				jucUnghi = unghiSpeedere[i];   // privim spre bot
				jucVy = 0.0f;
			}
		}
	}
	if (key == GLFW_KEY_SPACE && modJucator && !turOn && !peSpeeder && jucVy == 0.0f
		&& fabsf(jucPoz.y - lume.inaltimeSol(jucPoz.x, jucPoz.z, jucPoz.y + 0.1f, -1e9f)) < 0.1f) jucVy = 22.0f;
	if (key == GLFW_KEY_T && !peSpeeder) lanternaOn = !lanternaOn;   // pe speeder nu e lanterna

	// ---- doar in explorare: camera libera, turul si tastele grafice ar sari peste misiune ----
	if (modMisiune) return;

	// Q = iesi din stormtrooper in camera libera / intra inapoi in stormtrooper
	if (key == GLFW_KEY_Q) {
		modJucator = !modJucator;
		turOn = false;                    // Q opreste si turul automat
		if (!modJucator) {
			// camera libera porneste exact de unde era camera din spatele jucatorului
			myCamera = gps::Camera(camJucPoz, camJucPoz + camJucDir, glm::vec3(0.0f, 1.0f, 0.0f));
			yaw = glm::degrees(atan2f(camJucDir.z, camJucDir.x));
			pitch = glm::degrees(asinf(camJucDir.y));
		}
	}
	if (key == GLFW_KEY_U) umbreOn = !umbreOn;  // UMBRE: U comuta umbrele. Hartile lunii se refac doar cu iluminarea activa.
	// CEATA: F comuta amestecul din aplicaCeata() si fundalul din renderScene().
	if (key == GLFW_KEY_F) ceataOn = !ceataOn;
	if (key == GLFW_KEY_I) iluminareOn = !iluminareOn;
	if (key == GLFW_KEY_R) { dsPozitie = glm::vec3(0.0f); dsUnghi = 0.0f; dsScala = 1.0f; }

	// aici in renderScene() se foloseste glPolygonMode(GL_FRONT_AND_BACK, modPoligon) pentru a comuta intre cele 3 moduri de desenare
	// 1 = solid, 2 = wireframe (doar muchiile), 3 = doar varfurile (puncte)
	if (key == GLFW_KEY_1) modPoligon = GL_FILL;
	if (key == GLFW_KEY_2) modPoligon = GL_LINE;
	if (key == GLFW_KEY_3) modPoligon = GL_POINT;
	// 4 = comuta intre smooth (normale interpolate) si flat (o normala pe triunghi)
	if (key == GLFW_KEY_4) flatOn = !flatOn; // se trimite catre fragment shader prin uniforma flatShading (0 = smooth, 1 = flat)
	// C = porneste / opreste turul automat al camerei (trece in camera libera)
	if (key == GLFW_KEY_C) {
		turOn = !turOn;
		turTimp = 0.0f;
		modJucator = false;
	}

	// TAB = reia duelul de la inceput
	if (key == GLFW_KEY_TAB) { timpDuel = 0.0f; sabiiOn = true; stareVeche = stareaCurenta(); }
	if (key == GLFW_KEY_L) sabiiOn = !sabiiOn;  // vizibilitatea lamelor in timpul luptei
	// P = afiseaza pozitia camerei (in titlul ferestrei si in consola) - pentru raportat buguri din scena
	if (key == GLFW_KEY_P) {
		glm::vec3 dir = modJucator ? camJucDir : -glm::vec3(glm::inverse(myCamera.getViewMatrix())[2]);
		char titlu[180];
		snprintf(titlu, sizeof(titlu), "Jucator %.1f %.1f %.1f | Camera %.1f %.1f %.1f | Directie %.2f %.2f %.2f",
			jucPoz.x, jucPoz.y, jucPoz.z, camJucPoz.x, camJucPoz.y, camJucPoz.z, dir.x, dir.y, dir.z);
		glfwSetWindowTitle(window, titlu);
		printf("%s\n", titlu);
	}

}

double lastX = 0.0, lastY = 0.0;
bool firstMouse = true;
float mouseSensitivity = 0.1f;

void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}
	float xoffset = (float)(xpos - lastX) * mouseSensitivity;
	float yoffset = (float)(lastY - ypos) * mouseSensitivity; 
	lastX = xpos;
	lastY = ypos;

	if (stareJoc != IN_JOC) { mouseInMeniu(); return; }
	if (modJucator) {
		// mouse-ul roteste stormtrooperul (stanga / dreapta) si camera (sus / jos)
		jucUnghi -= xoffset;
		jucPitch = glm::clamp(jucPitch + yoffset, -85.0f, 85.0f);
		return;
	}

	yaw += xoffset;
	pitch += yoffset;
	if (pitch > 89.0f) pitch = 89.0f;
	if (pitch < -89.0f) pitch = -89.0f;

	myCamera.rotate(pitch, yaw);
}

void processMovement()
{
	float dt = (float)frameTime; // secunde de la ultimul cadru            
	if (stareJoc != IN_JOC) return;
	if (modJucator) return; // in modul jucator WASD misca stormtrooperul 

	// turul automat: mergem in linie dreapta de la punctul i la punctul i+1
	if (turOn) {
		turTimp += dt; //actualizarea timpului
		int i = (int)(turTimp / SECUNDE_PE_BUCATA); //segmentul curent
		
		// la final o luam de la capa
		if (i >= NR_PUNCTE_TUR - 1) { 
			turTimp = 0.0f; i = 0; 
		}    

		float f = turTimp / SECUNDE_PE_BUCATA - i; // calcularea progresului pe segmentul curent (de la 0 la 1)

		//interpolarea liniara intre pozitia si tinta punctului curent si a celui urmator
		glm::vec3 poz = glm::mix(turCamera[i].poz, turCamera[i + 1].poz, f);
		glm::vec3 tinta = glm::mix(turCamera[i].tinta, turCamera[i + 1].tinta, f);

		// construirea camerei cu poztia si tinta calculate, si directia verticala (0, 1, 0)
		myCamera = gps::Camera(poz, tinta, glm::vec3(0.0f, 1.0f, 0.0f));

		// tinem yaw/pitch la zi, ca mouse-ul sa continue lin cand oprim turul
		glm::vec3 dir = glm::normalize(tinta - poz);
		yaw = glm::degrees(atan2f(dir.z, dir.x));
		pitch = glm::degrees(asinf(dir.y));
		return;
	}

	// Shift tinut apasat = camera de 15 ori mai rapida
	float viteza = cameraSpeed * ((pressedKeys[GLFW_KEY_LEFT_SHIFT] || pressedKeys[GLFW_KEY_RIGHT_SHIFT]) ? 15.0f : 1.0f);

	if (pressedKeys[GLFW_KEY_W]) {
		myCamera.move(gps::MOVE_FORWARD, viteza * dt);
	}

	if (pressedKeys[GLFW_KEY_S]) {
		myCamera.move(gps::MOVE_BACKWARD, viteza * dt);
	}

	if (pressedKeys[GLFW_KEY_A]) {
		myCamera.move(gps::MOVE_LEFT, viteza * dt);
	}

	if (pressedKeys[GLFW_KEY_D]) {
		myCamera.move(gps::MOVE_RIGHT, viteza * dt);
	}
}

void focusFereastra(GLFWwindow*, int are);   // in interfata.h

bool initOpenGLWindow() {

	if (!glfwInit()) {
		fprintf(stderr, "ERROR: could not start GLFW3\n");
		return false;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);

	glfwWindowHint(GLFW_SAMPLES, 2);

	if (faraFereastra) {                   // pentru poze fereastra ramane ascunsa si are marime fixa
		glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
		glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_FALSE);
		glWindowWidth = 1600;
		glWindowHeight = 900;
	}

	glWindow = glfwCreateWindow(glWindowWidth, glWindowHeight, "Tatooine", NULL, NULL);

	if (!glWindow) {
		fprintf(stderr, "ERROR: could not open window with GLFW3\n");
		glfwTerminate();
		return false;
	}

	glfwSetFramebufferSizeCallback(glWindow, windowResizeCallback);
	glfwSetKeyCallback(glWindow, keyboardCallback);
	glfwSetCursorPosCallback(glWindow, mouseCallback);
	glfwSetMouseButtonCallback(glWindow, butonMouse);
	glfwSetWindowFocusCallback(glWindow, focusFereastra);

	glfwMakeContextCurrent(glWindow);

	glfwSwapInterval(0);   // 0 = VSync oprit (FPS nelimitat de rata monitorului / driverul NVIDIA)

#if not defined (__APPLE__)
	glewExperimental = GL_TRUE;
	glewInit();
#endif

	const GLubyte* renderer = glGetString(GL_RENDERER); 
	const GLubyte* version = glGetString(GL_VERSION); 
	printf("Renderer: %s\n", renderer);
	printf("OpenGL version supported %s\n", version);

	glfwGetFramebufferSize(glWindow, &retina_width, &retina_height);

	return true;
}

//  ANIMATIE, JUCATOR (stormtrooper), USI IMPERIALE, LUMINI SI UMBRE

void setInt(const char* nume, int v) { glUniform1i(glGetUniformLocation(shaderCurent->shaderProgram, nume), v); }

// matricea unui obiect asezat in (x, y, z) si rotit cu "unghi" grade in jurul axei Y (asa sunt date tabelele din tatooine.h)
glm::mat4 pozitie(float x, float y, float z, float unghi) {
	glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, z));
	return glm::rotate(m, glm::radians(unghi), glm::vec3(0.0f, 1.0f, 0.0f));
}

// in lume adaugam doar cutia obiectului (12 triunghiuri): pentru mobilier si obiecte mici cu multe poligoane
void adaugaCutie(gps::Model3D& obiect, const glm::mat4& m) {
	// determinarea limitelor obiectului
	glm::vec3 a = obiect.minim, b = obiect.maxim;
	glm::vec3 c[8];

	// toate combinatiile posibile dintre coordonatele minime si maxime ale cutiei, transformate cu matricea m
	for (int i = 0; i < 8; i++) 
		c[i] = glm::vec3(m * glm::vec4((i & 1) ? b.x : a.x, (i & 2) ? b.y : a.y, (i & 4) ? b.z : a.z, 1.0f));

	//construim cele 12 triunghiuri ale cutiei, adaugandu-le in lume.tri (fiecare triunghi are 3 varfuri)
	int f[12][3] = { {0,1,3},{0,3,2},{4,6,7},{4,7,5},{0,4,5},{0,5,1},{2,3,7},{2,7,6},{0,2,6},{0,6,4},{1,5,7},{1,7,3} };
	for (int i = 0; i < 12; i++) 
		for (int j = 0; j < 3; j++) 
			lume.tri.push_back(c[f[i][j]]);
}

// In coordonate de decupare, -w <= x,y,z <= w. Adunam si scadem randurile
// matricei ca sa obtinem cele 6 plane, apoi le normalizam o singura data pe pas
// pentru Frustum Culling
void calculeazaPlane(const glm::mat4& matrice) {
	glm::mat4 rand = glm::transpose(matrice);
	for (int i = 0; i < 3; i++) {
		plane[2*i] = rand[3] + rand[i];
		plane[2*i+1] = rand[3] - rand[i];
	}
	for (int i = 0; i < 6; i++) plane[i] /= glm::length(glm::vec3(plane[i]));
}

bool vizibil(const gps::Model3D& obiect, const glm::mat4& m) {
	// Terenul, baza si cerul sunt intotdeauna desenate.
	if (&obiect == &decor || &obiect == &strazi || &obiect == &fundal ||
		&obiect == &duneMici) return true;

	// Sfera care cuprinde cutia modelului, inclusiv la scalari diferite pe cele 3 axe.
	glm::vec3 mijloc = (obiect.minim + obiect.maxim) * 0.5f;
	glm::vec4 centru = m * glm::vec4(mijloc, 1.0f);
	glm::vec3 scala(glm::length(m[0]), glm::length(m[1]), glm::length(m[2]));
	float raza = glm::length(scala * (obiect.maxim - mijloc));
	// Pastram usile in golurile cladirilor si la distanta. (In harta de umbre desenam tot ce e in zona ei.)
	if (!pasUmbraActiv && raza < 15.0f && &obiect != &usaStanga && &obiect != &usaDreapta &&
		&obiect != &canatStanga && &obiect != &canatDreapta && &obiect != &golUsa && glm::distance(glm::vec3(centru), camJucPoz) > 400.0f + raza) {
		return false;
	}

	// Lasam loc pentru miscarea membrelor in afara pozitiei de repaus.
	if (obiect.areSchelet()) raza *= 1.4f;
	for (int i = 0; i < 6; i++)
		if (glm::dot(plane[i], centru) < -raza) return false;
	return true;
}

// deseneaza un obiect cu matricea m (sau, cand construim lumea, ii adauga triunghiurile in lume)
// doarCutie = in lume intra doar cutia obiectului (mobilier, decor cu multe poligoane)
void deseneaza(gps::Model3D& obiect, const glm::mat4& m, bool doarCutie = false) {
	if (colectezLume) { if (doarCutie) adaugaCutie(obiect, m); else obiect.adaugaTriunghiuri(m, lume.tri); return; }
	// Testul vine dupa colectarea coliziunilor, ca peretii sa existe si in spatele camerei.
	if (!vizibil(obiect, m)) return;
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(m));
	obiect.Draw(*shaderCurent, pasUmbraActiv);
}

// obiect care isi da singur lumina (Death Star, nava, lampi, sabie): fara lumina lunii si fara umbre
void deseneazaLuminos(gps::Model3D& obiect, const glm::mat4& m) {
	setInt("fixLumina", 1);
	deseneaza(obiect, m);
	setInt("fixLumina", 0);
}

// un personaj static intra in lume ca un cilindru vertical (din cutia modelului)
void adaugaCilindruPersonaj(gps::Model3D& obiect, const glm::mat4& m) {
	glm::vec3 c = glm::vec3(m * glm::vec4((obiect.minim + obiect.maxim) * 0.5f, 1.0f));
	float scala = glm::length(glm::vec3(m[0]));
	glm::vec3 d = (obiect.maxim - obiect.minim) * scala;
	float y0 = m[3][1] + obiect.minim.y * scala;
	lume.adaugaCilindru(c.x, c.z, 0.35f * std::max(d.x, d.z), y0, y0 + d.y);
}

// personaj fara schelet care sta pe loc
void deseneazaPersonajFix(gps::Model3D& obiect, const glm::mat4& m) {
	if (colectezLume) adaugaCilindruPersonaj(obiect, m);
	else deseneaza(obiect, m);
}

// matricile oaselor personajului desenat acum ajung in shader (skinning)
void trimiteOase(const glm::mat4* oase) {
	glUniformMatrix4fv(glGetUniformLocation(shaderCurent->shaderProgram, "oase"), NR_OASE, GL_FALSE, glm::value_ptr(oase[0]));
}

// personaj cu schelet: trimite matricile oaselor la shader, apoi il deseneaza
// staticInLume = personajul nu se misca, deci intra in coliziuni (ca un cilindru)
void deseneazaPersonaj(gps::Model3D& obiect, const glm::mat4& m, const glm::mat4* oase, bool staticInLume) {
	if (colectezLume) { if (staticInLume) adaugaCilindruPersonaj(obiect, m); return; }
	trimiteOase(oase);
	deseneaza(obiect, m);
}

// oamenii, droizii si animalele din sat (pentru coliziuni sunt cilindri)
bool estePersonaj(int tip) {
	return tip == JAWA || tip == TUSKEN || tip == RODIAN || tip == TWILEK_F || tip == TWILEK_M || tip == EOPIE || tip == DEWBACK ||
		tip == DROID || tip == RODIAN_SEZAND || tip == TWILEK_F_SEZAND || tip == TWILEK_M_SEZAND;
}

#include "piete.h"
bool animalMergator(const Plasare& p);   // in animale.h (mai jos)

// deseneaza fiecare plasare din tabel: modelul tipului ei, mutat la (x, y, z) si rotit cu unghi grade in jurul lui Y
void deseneazaPlasari(const Plasare* plasari, int numar)
{
	for (int i = 0; i < numar; i++) {
		if (mutatLaPiata(plasari[i])) continue;
		if (animalMergator(plasari[i])) continue;      // animalele care merg se deseneaza in animale.h
		glm::mat4 m = pozitie(plasari[i].x, plasari[i].y, plasari[i].z, plasari[i].unghi);
		int tip = plasari[i].tip;
		if (colectezLume && estePersonaj(tip)) { adaugaCilindruPersonaj(*modeleTatooine[tip], m); continue; }
		if (modeleTatooine[tip]->areSchelet() && !colectezLume) {
			if (tip == JAWA || tip == RODIAN || tip == TWILEK_F || tip == TWILEK_M) {
				// oamenii care stau pe loc in oras: vorbesc, gesticuleaza, se uita in jur (faza diferita pentru fiecare)
				Poza p;
				aplicaVorbit(p, (float)timpJoc, plasari[i].x * 0.37f + plasari[i].z * 0.61f);
				glm::mat4 oase[NR_OASE];
				calculeazaOase(*modeleTatooine[tip], p, oase);
				trimiteOase(oase);
			}
			else   // personaj cu schelet, nemiscat (droizi, animale): oasele in poza de baza
				trimiteOase(oaseNeutre);
		}
		bool cutie = tip == VAPORATOR || tip == LAZI || tip == STALP || tip == X34 || tip == SPEEDER || tip == ATST || tip == TRANSPORT || tip == REZERVOR;
		// Peretii subtiri ai cantinei se vad si de pe culoarul de intrare.
		bool ambeleFete = tip == CANTINA && !pasUmbraActiv && !colectezLume;
		if (ambeleFete) glDisable(GL_CULL_FACE);
		deseneaza(*modeleTatooine[tip], m, cutie);
		if (ambeleFete) glEnable(GL_CULL_FACE);
	}
	if (!colectezLume) trimiteOase(oaseNeutre);
}

#include "cetateni.h"     // cetatenii care se plimba prin sat (folosesc functiile de mai sus)
#include "patrule.h"      // stormtrooperii care patruleaza prin baza
#include "animale.h"      // eopie si dewback care merg prin sat

// unde e palma dreapta a fiecarui model asezat, in poza de baza (masurat pe varfurile modelului);
// palma stanga e in oglinda (x cu minus)
glm::vec3 palmaAsezat(int tip) {
	if (tip == TWILEK_F_SEZAND) return glm::vec3(-1.03f, 1.63f, 1.35f);
	if (tip == TWILEK_M_SEZAND) return glm::vec3(-1.08f, 1.45f, 1.38f);
	return glm::vec3(-1.07f, 1.42f, 1.38f);   // rodian
}

// clientii din cantina: fiecare tine un pahar in mana si, din cand in cand, il duce incet la gura, soarbe si il lasa jos;
// fiecare client are alt ritm (perioada si intarziere diferite), deci nu beau niciodata toti deodata
void deseneazaClientiCantina() {
	float timp = (float)timpJoc;
	for (int i = 0; i < NR_CLIENTI_CANTINA; i++) {
		const Plasare& c = clientiCantina[i];
		gps::Model3D& m = *modeleTatooine[c.tip];
		glm::mat4 model = pozitie(c.x, c.y, c.z, c.unghi);
		if (c.tip == JAWA) {
			// Pozitia e aceeasi la desenare si la calculul coliziunilor.
			model = glm::translate(model, glm::vec3(0, 0, -0.36f));
			model = glm::scale(model, glm::vec3(1.16f));
		}
		if (colectezLume) { adaugaCilindruPersonaj(m, model); continue; }
		Poza p;
		glm::mat4 oase[NR_OASE];
		if (c.tip == JAWA) {
			// jawa de la tejghea stau in picioare, cu mainile pe tejghea
			aplicaMainiPeTejghea(p, timp, i * 2.7f);
			calculeazaOase(m, p, oase);
			deseneazaPersonaj(m, model, oase, false);
			continue;
		}
		bool dreapta = (i % 3 != 1);                          // cei mai multi beau cu dreapta, unii cu stanga
		float perioada = 13.0f + 9.0f * fmodf(i * 0.618f, 1.0f);   // 13..22 secunde intre doua inghitituri
		float c0 = fmodf(timp + i * 3.7f, perioada);            // unde e clientul in ciclul lui
		// 2 s ridica paharul, 2.5 s soarbe, 2 s il lasa jos, restul timpului cana sta in palma pe genunchi
		float f = glm::clamp(std::min(c0 / 2.0f, (6.5f - c0) / 2.0f), 0.0f, 1.0f);
		f = f * f * (3.0f - 2.0f * f);                          // pornire si oprire lina (smoothstep)
		float sorb = (c0 > 2.0f && c0 < 4.5f) ? sinf((c0 - 2.0f) / 2.5f * PI_F) : 0.0f;
		float bratJos = (c.tip == TWILEK_F_SEZAND) ? 14.0f : 6.0f;   // twilek_f are mainile mai sus, deci coboara putin mai mult spre picior
		aplicaBaut(p, f, sorb, dreapta, bratJos);
		p.rot[OS_CAP].y += 12.0f * sinf(timp * 0.3f + i * 1.7f) * (1.0f - f);   // cand nu bea, se mai uita prin jur
		calculeazaOase(m, p, oase);
		deseneazaPersonaj(m, model, oase, false);
		// cana (cea din cantina): lipita direct in interiorul palmei (spre interiorul degetelor, nu in aer in fata lor)
		int antebrat = dreapta ? OS_ANTEBRAT_DR : OS_ANTEBRAT_ST;
		glm::vec3 inPalma = palmaAsezat(c.tip) + glm::vec3(0.09f, 0.13f, -0.04f);   // centrul canii in causul palmei drepte
		if (!dreapta) inPalma.x = -inPalma.x;                                       // palma stanga e in oglinda
		glm::vec3 palma = glm::vec3(model * oase[antebrat] * glm::vec4(inPalma, 1.0f));
		glm::mat4 cana = pozitie(palma.x, palma.y, palma.z, c.unghi);      // aceeasi directie ca omul
		cana = glm::rotate(cana, glm::radians(-35.0f * sorb), glm::vec3(1.0f, 0.0f, 0.0f)); // cand soarbe, inclina cana spre gura
		deseneaza(canaCantina, cana);
	}
}

// barmanul din spatele tejghelei: sta cu mainile sprijinite pe tejghea
void deseneazaBarman() {
	gps::Model3D& m = *modeleTatooine[barman.tip];
	glm::mat4 model = pozitie(barman.x, barman.y, barman.z, barman.unghi);
	if (colectezLume) { adaugaCilindruPersonaj(m, model); return; }
	Poza p;
	aplicaBarman(p);
	glm::mat4 oase[NR_OASE];
	calculeazaOase(m, p, oase);
	deseneazaPersonaj(m, model, oase, false);
}

// tehnicianul care tasteaza la consola (nr = ca sa nu tasteze toti la fel)
void deseneazaTehnicianTastand(const glm::mat4& model, int nr) {
	Poza p;
	aplicaTastare(p, (float)timpJoc + nr * 0.7f);
	glm::mat4 oase[NR_OASE];
	calculeazaOase(tehnicianTastand, p, oase);
	deseneazaPersonaj(tehnicianTastand, model, oase, false);
}

// matricea usii i (fara glisare): mijlocul de jos, rotita, scalata la latime x inaltime x grosime
glm::mat4 matriceUsa(int i) {
	const UsaImperiala& u = usiImperiale[i];
	glm::mat4 m = pozitie(u.x, u.y, u.z, u.unghi);
	return glm::scale(m, glm::vec3(u.latime, u.inaltime, u.grosime));
}

// usile imperiale: cele doua jumatati gliseaza in laterale si se taie la marginea tocului (discard in shader)
void deseneazaUsi() {
	if (colectezLume) return;               // usile nu sunt pereti ficsi (ciocnirea cu ele se face separat)
	for (int i = 0; i < NR_USI_IMPERIALE; i++) {
		glm::mat4 m = matriceUsa(i);
		float d = usaDeschidere[i] * 0.5f;  // fiecare jumatate iese din toc cu jumatate din latime
		setInt("usaClip", 1);
		glUniformMatrix4fv(glGetUniformLocation(shaderCurent->shaderProgram, "usaInv"), 1, GL_FALSE, glm::value_ptr(glm::inverse(m)));
		if (d < 0.5f) {
			deseneaza(usaStanga, m * glm::translate(glm::mat4(1.0f), glm::vec3(-d, 0.0f, 0.0f)));
			deseneaza(usaDreapta, m * glm::translate(glm::mat4(1.0f), glm::vec3(d, 0.0f, 0.0f)));
		}
		setInt("usaClip", 0);
	}
}

// pozitia usii i din sat (fara scalare): mijlocul de jos, rotita spre exterior, inclinata ca peretele
glm::mat4 pozitieUsaSat(int i) {
	const UsaSat& u = usiSat[i];
	glm::mat4 m = pozitie(u.x, u.y, u.z, u.unghi);
	return glm::rotate(m, glm::radians(u.inclinare), glm::vec3(1.0f, 0.0f, 0.0f));
}

// usile din sat sunt usi duble: doua canaturi prinse in balamale la marginile tocului,
// care se rotesc spre afara (ca o usa de hambar). In spatele usii e un gol negru (cladirile nu au interior),
// care e si perete pentru coliziuni.
const float UNGHI_CANAT_DESCHIS = 100.0f;   // cat de mult se rotesc canaturile cand usa e deschisa de tot

void deseneazaUsiSat() {
	for (int i = 0; i < NR_USI_SAT; i++) {
		const UsaSat& u = usiSat[i];
		glm::mat4 baza = pozitieUsaSat(i);
		glm::mat4 m = glm::scale(baza, glm::vec3(u.latime, u.inaltime, GROSIME_USA_SAT));   // toata usa
		if (u.gol) deseneaza(golUsa, m * glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -0.6f)));
		if (colectezLume) continue;

		float unghi = UNGHI_CANAT_DESCHIS * usaSatDeschidere[i];
		glm::vec3 marimeCanat(u.latime * 0.5f, u.inaltime, GROSIME_USA_SAT);   // fiecare canat = jumatate din usa

		// canatul stang: balamaua la marginea stanga (-latime/2); se roteste spre afara (+Z)
		glm::mat4 st = glm::translate(baza, glm::vec3(-u.latime * 0.5f, 0.0f, 0.0f));
		st = glm::rotate(st, glm::radians(-unghi), glm::vec3(0.0f, 1.0f, 0.0f));
		st = glm::translate(st, glm::vec3(u.latime * 0.25f, 0.0f, 0.0f));      // mijlocul canatului fata de balama
		deseneaza(canatStanga, glm::scale(st, marimeCanat));

		// canatul drept: oglinda celui stang
		glm::mat4 dr = glm::translate(baza, glm::vec3(u.latime * 0.5f, 0.0f, 0.0f));
		dr = glm::rotate(dr, glm::radians(unghi), glm::vec3(0.0f, 1.0f, 0.0f));
		dr = glm::translate(dr, glm::vec3(-u.latime * 0.25f, 0.0f, 0.0f));
		deseneaza(canatDreapta, glm::scale(dr, marimeCanat));
	}
}

// geamurile din baza: se deseneaza la final, cu amestecare (blending), ca sa se vada prin ele ce e in spate.
// Cand construim lumea fizica, intra si ele ca pereti (jucatorul nu trece prin geam).
void deseneazaGeamuri() {
	if (!colectezLume) {
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);   // culoare = geam * alfa + ce era in spate * (1 - alfa)
		glDepthMask(GL_FALSE);          // geamul nu ascunde ce se deseneaza dupa el
		glDisable(GL_CULL_FACE);        // se vede din ambele parti
		setInt("esteGeam", 1);
	}
	for (int i = 0; i < NR_GEAMURI; i++) {
		const Geam& g = geamuri[i];
		glm::mat4 m = pozitie(g.x, g.y, g.z, g.unghi);
		m = glm::scale(m, glm::vec3(g.latime, g.inaltime, 1.0f));
		deseneaza(geam, m);
	}
	if (!colectezLume) {
		setInt("esteGeam", 0);
		glEnable(GL_CULL_FACE);
		glDepthMask(GL_TRUE);
		glDisable(GL_BLEND);
	}
}

// poza jucatorului in cadrul curent (mers / alergare), animatie caracterul jucatorului (stormtrooper)
Poza pozaJucator() {
	Poza p;
	float ampl = jucAlearga ? 38.0f : 24.0f;
	aplicaMers(p, jucFaza, jucMers, ampl, 0.0f, 0.35f);
	// pusca tinuta cu ambele maini se leagana putin, rigid, odata cu pasii
	glm::vec3 umeri = (trooper.osPivot.size() > OS_BRAT_DR) ? (trooper.osPivot[OS_BRAT_ST] + trooper.osPivot[OS_BRAT_DR]) * 0.5f : glm::vec3(0.0f);
	p.brate = rotatieInJur(umeri, 2.5f * jucMers * sinf(2.0f * jucFaza), glm::vec3(1.0f, 0.0f, 0.0f));
	if (peSpeeder) {
		// asezat pe speeder: coapsele vin inainte, genunchii se indoaie si gambele coboara
		p.rot[OS_COAPSA_ST].x -= 80.0f;
		p.rot[OS_COAPSA_DR].x -= 80.0f;
		p.rot[OS_GAMBA_ST].x += 75.0f;
		p.rot[OS_GAMBA_DR].x += 75.0f;
		// mainile pe ghidon (unghiuri masurate pe model: palmele ajung pe manerele speeder-ului).
		// Bratul stang al modelului e oglinda celui drept, deci primeste aceleasi unghiuri cu Y si Z cu semn schimbat.
		p.rot[OS_BRAT_ST] += glm::vec3(-23.8f, 8.1f, 8.1f);
		p.rot[OS_ANTEBRAT_ST] += glm::vec3(-10.3f, 23.0f, 0.0f);
		p.rot[OS_BRAT_DR] += glm::vec3(-23.8f, -8.1f, -8.1f);
		p.rot[OS_ANTEBRAT_DR] += glm::vec3(-10.3f, -23.0f, 0.0f);
	}
	return p;
}

// Cei doi droizi isi misca pe rand bratele si urmaresc masa cu privirea.
void deseneazaMedic(const glm::mat4& model, int i) {
	if (colectezLume) { adaugaCilindruPersonaj(droidMedical, model); return; }
	if (!vizibil(droidMedical, model)) return;
	float t = (float)timpJoc * 1.4f + i * 1.7f;
	Poza p;
	p.rot[OS_CAP] = glm::vec3(16 + 8*sinf(t), 24*cosf(t), 0);
	p.rot[OS_BRAT_ST].x = -16 - 12*sinf(t);
	p.rot[OS_BRAT_DR].x = -14 + 11*sinf(t);
	p.rot[OS_ANTEBRAT_ST] = glm::vec3(32 + 14*cosf(t), -28 + 9*sinf(2*t), 0);
	p.rot[OS_ANTEBRAT_DR] = glm::vec3(22 - 11*cosf(t), 38 + 12*cosf(t), 0);
	glm::mat4 oase[NR_OASE];
	calculeazaOase(droidMedical, p, oase);
	deseneazaPersonaj(droidMedical, model, oase, false);
}

// Rotim vectorul a spre b. Ambele directii sunt date in acelasi sistem de coordonate.
glm::mat4 aliniaza(glm::vec3 a, glm::vec3 b) {
	a = glm::normalize(a);
	b = glm::normalize(b);
	glm::vec3 axa = glm::cross(a, b);
	if (glm::length(axa) < 0.0001f) return glm::mat4(1);
	float unghi = acosf(glm::clamp(glm::dot(a, b), -1.0f, 1.0f));
	return glm::rotate(glm::mat4(1), unghi, glm::normalize(axa));
}

// Tranzitie lina de la 0 la 1 intre doua momente ale scenei.
float etapa(float inceput, float sfarsit) {
	float u = glm::clamp((timpDuel - inceput) / (sfarsit - inceput), 0.f, 1.f);
	return u*u*(3.f - 2.f*u);
}

// Pozitii cheie. Unghiurile picioarelor sunt masurate fata de verticala.
// Inaltimea soldului si deplasarea sunt in unitatile scenei.
struct CadruDuel {
	float timp, distanta, sold, trunchi, cap, coapsaSt, gambaSt, coapsaDr, gambaDr;
};

// Pastram viteza intre doua pozitii consecutive si o anulam la schimbarea sensului.
float vitezaDuel(float a, float b) {
	if (a*b <= 0) return 0;
	return 2*a*b/(a+b);
}

CadruDuel miscareStarkiller() {
	// pe fiecare rand: timp, distanta, sold, trunchi, cap, coapsaSt, gambaSt, coapsaDr, gambaDr (ca in CadruDuel)
	static const float cadre[][9] = {
		{5.45f,0,3.55f,4,0, 0,0, 0,0},
		{5.60f,.42f,3.48f,-24,14, -12,12, -24,9},
		{5.88f,3.65f,3.82f,-51,20, -32,8, -61,-20},
		{6.12f,6.12f,2.81f,-63,24, -48,-20, -77,-33},
		{6.32f,7.36f,.56f,-81,22, -106,-76, -109,-76},
		{6.44f,7.64f,.60f,-92,10, -110,-69, -117,-86},
		{6.72f,7.91f,.57f,-89,5, -96,-81, -99,-79},
		{7.10f,7.91f,.57f,-89,5, -96,-81, -99,-79},
		// Se sprijina in spate, strange picioarele, apoi se ridica.
		{7.54f,7.75f,.63f,-37,28, -113,-46, -119,-31},
		{7.98f,7.34f,.78f,15,12, -118,-17, -121,-10},
		{8.38f,6.32f,1.98f,46,3, -82,22, -87,10},
		{8.78f,5.46f,3.24f,26,-6, -37,23, -35,12},
		{9.12f,5.07f,3.55f,3,0, 0,0, 0,0},
		{9.37f,5.07f,3.55f,3,0, 0,0, 0,0},
		// Un pas inapoi, genunchiul stang coboara, capul se pleaca la final.
		{9.74f,5.43f,3.31f,12,-5, 6,38, -27,12},
		{10.22f,6.21f,2.11f,18,0, 5,94, -79,3},
		{10.65f,6.21f,2.11f,22,28, 5,94, -79,3}
	};
	const int n = sizeof(cadre) / sizeof(cadre[0]);
	int i = 1;
	while (i+1 < n && timpDuel > cadre[i][0]) i++;
	// a si b = pozitiile intre care suntem acum; inainte si dupa = vecinii lor (pentru viteze)
	int a = i-1, b = i, inainte = i>1 ? i-2 : 0, dupa = i+1 < n ? i+1 : i;
	float dt = cadre[b][0]-cadre[a][0];
	float u = glm::clamp((timpDuel-cadre[a][0])/dt,0.f,1.f);
	// Interpolare cubica, inclusiv pentru centrul de greutate in zbor.
	float v[9];
	v[0] = timpDuel;
	for (int j = 1; j < 9; j++) {
		float x = cadre[a][j], y = cadre[b][j], viteza = (y-x)/dt;
		float intrare = cadre[inainte][0]<cadre[a][0] ? vitezaDuel((x-cadre[inainte][j])/(cadre[a][0]-cadre[inainte][0]),viteza) : 0;
		float iesire = cadre[dupa][0]>cadre[b][0] ? vitezaDuel(viteza,(cadre[dupa][j]-y)/(cadre[dupa][0]-cadre[b][0])) : 0;
		v[j] = glm::mix(x,y,u*u*(3-2*u)) + dt*u*(1-u)*((1-u)*intrare-u*iesire);
	}
	CadruDuel c = { v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8] };
	return c;
}

// Cei doi stau pe aceeasi linie, inclusiv in timpul impingerii si la ingenunchere.
constexpr float semiDistantaDuel = 4.05f;
glm::vec3 pozitieStarkiller() {
	return vaderPosition + glm::vec3(semiDistantaDuel + miscareStarkiller().distanta, 0, 0);
}

void deseneazaDuel(bool normal, glm::mat4& lamaVader, glm::mat4& lamaStarkiller) {
	float t = std::min(timpDuel,5.f) * 1.6f * PI_F;
	float oprire = etapa(5,5.32f);
	float pregatire = etapa(4.94f,5.30f) - etapa(5.30f,5.53f);
	float forta = etapa(5.28f,5.53f) - etapa(6.39f,7.24f);
	float pas = sinf(t), ridicare = cosf(t);
	glm::vec3 contact = vaderPosition + glm::vec3(0.55f*pas, 5.65f + 0.85f*ridicare, 0.45f*sinf(2*t));
	float retragere = std::max(0.0f, cosf(2*t));
	retragere *= retragere;
	for (int i = 0; i < 2; i++) {
		bool vader = i == 0;
		gps::Model3D& om = vader ? model1 : starkiller;
		float semn = vader ? -1.0f : 1.0f;
		glm::vec3 loc = vader ? vaderPosition - glm::vec3(semiDistantaDuel, 0, 0) : pozitieStarkiller();
		glm::mat4 m = glm::translate(glm::mat4(1), loc);
		// In OBJ, Vader priveste spre -Z, iar Starkiller spre +Z. In lume privesc spre +X si -X.
		m = glm::rotate(m, glm::radians(-90.0f), glm::vec3(0,1,0));
		if (vader) m = glm::scale(m, glm::vec3(2));
		if (colectezLume) {
			if (vader) lume.adaugaCilindru(loc.x, loc.z, 1.45f, loc.y, loc.y + 8.f);
			continue;
		}
		
		Poza p;
		p.rot[OS_CORP].x = semn * (4 + 3*pas);
		if (vader) {
			p.rot[OS_CAP].y = 17*forta; // compensam rasucirea trunchiului la impingere
			p.rot[OS_CAP].x = -10*etapa(9.42f,10.65f);
			p.rot[OS_BRAT_ST].x = 14 + 10*pas;
			p.rot[OS_ANTEBRAT_ST].x = 10 + 16*ridicare;
			p.rot[OS_BRAT_DR].x = -8*pas + 83*forta + 9*pregatire;
			p.rot[OS_ANTEBRAT_DR].x = -14*forta + 63*pregatire;
			p.rot[OS_CORP].x += 5*pregatire - 6*forta;
			p.rot[OS_CORP].y -= 17*forta;
			p.rot[OS_BRAT_DR].z = 10*forta;
			p.rot[OS_BRAT_ST].x -= 24*oprire;
		} else {
			// In modelul initial bratele sunt intinse lateral.
			p.rot[OS_BRAT_DR] = glm::vec3(0, 33 + 10*pas, 44 + 9*ridicare);
			p.rot[OS_ANTEBRAT_DR] = glm::vec3(0, 55 - 8*pas, -28 - 15*ridicare);
			p.rot[OS_BRAT_ST] = glm::vec3(0, -18, -67 + 7*pas);
			p.rot[OS_ANTEBRAT_ST].y = -32;
			CadruDuel c = miscareStarkiller();
			m = glm::translate(m,glm::vec3(0,c.sold-3.55f,0));
			p.rot[OS_COAPSA_ST].x = c.coapsaSt;
			p.rot[OS_GAMBA_ST].x = c.gambaSt-c.coapsaSt;
			p.rot[OS_COAPSA_DR].x = c.coapsaDr;
			p.rot[OS_GAMBA_DR].x = c.gambaDr-c.coapsaDr;
			p.rot[OS_CORP].x = glm::mix(4+3*pas,c.trunchi,oprire);
			p.rot[OS_CAP].x = c.cap;
			float zbor = etapa(5.46f,5.94f)-etapa(6.15f,6.75f);
			float sprijin = etapa(6.18f,6.62f)-etapa(7.5f,8.35f);
			float peSpate = etapa(6.14f,6.45f)-etapa(7.10f,7.58f);
			float plecare = etapa(9.42f,10.32f);
			p.rot[OS_CORP].z = 9*zbor - 8*sprijin;
			p.rot[OS_BRAT_DR] = glm::mix(p.rot[OS_BRAT_DR],glm::vec3(0,12-28*sprijin+37*peSpate+39*plecare,72-41*zbor-16*sprijin-28*peSpate-22*plecare),oprire);
			p.rot[OS_ANTEBRAT_DR] = glm::mix(p.rot[OS_ANTEBRAT_DR],glm::vec3(0,16+18*plecare,-7),oprire);
			p.rot[OS_BRAT_ST] = glm::mix(p.rot[OS_BRAT_ST],glm::vec3(0,-12+46*sprijin-47*peSpate,-74+54*zbor+25*sprijin+27*peSpate),oprire);
			p.rot[OS_ANTEBRAT_ST].y = -25+18*sprijin;
			p.rot[OS_ANTEBRAT_ST].x = -30*plecare;
		}
		glm::mat4 oase[NR_OASE];
		calculeazaOase(om, p, oase);
		int brat = vader ? OS_ANTEBRAT_ST : OS_ANTEBRAT_DR;
		glm::vec3 palma = vader ? glm::vec3(.967f,2.1f,-.516f) : glm::vec3(-3.21f,5.41f,.08f);
		glm::mat4 mana = m * oase[brat];
		glm::vec3 centru = glm::vec3(mana * glm::vec4(palma,1));
		glm::vec3 tinta = contact + glm::vec3(semn*2.7f,1.4f,semn*1.1f) * retragere;
		// La retragere, varful ramane in fata corpului.
		glm::vec3 directie = tinta - centru;
		directie.x = -semn * std::max(.45f,-semn*directie.x);
		directie = glm::mix(glm::normalize(directie), glm::vec3(-semn,.25f,.2f),oprire);
		directie = glm::normalize(directie);
		glm::vec3 axa = glm::normalize(glm::vec3(glm::inverse(mana)*glm::vec4(directie,0)));
		if (vader) {
			// Manerul lui Vader face parte din model. Un os liber roteste doar aceasta piesa.
			oase[OS_GAMBA_ST] = oase[brat] * glm::translate(glm::mat4(1), palma)
				* aliniaza(glm::vec3(-.03118f,.69708f,-.71632f), axa) * glm::translate(glm::mat4(1), -palma);
		} else {
			glm::mat4 maner = glm::translate(mana, palma) * aliniaza(glm::vec3(-.59821f,-1.71486f,.83749f), axa);
			deseneaza(manerSaber, glm::translate(maner, glm::vec3(1.305f,-3.372f,-.887f)));
		}
		deseneazaPersonaj(om, m, oase, false);
		if (normal && sabiiOn && timpDuel < 5.32f) {
			glm::mat4& lama = vader ? lamaVader : lamaStarkiller;
			lama = glm::translate(glm::mat4(1), centru + directie*(vader ? .57f : .8f));
			lama *= aliniaza(glm::vec3(0,1,0), directie);
			lama = glm::scale(lama, glm::vec3(2, 2*(1-oprire), 2));
			deseneazaLuminos(saberCore, lama);
		}
	}
}

// ofiterul de la poarta si releul din piata (exista si in explorare, doar ca acolo releul e linistit)
void deseneazaObiecteMisiune(bool normal) {
	deseneazaPersonajFix(tehnicianStand, pozitie(OFITER_POZ.x, OFITER_POZ.y, OFITER_POZ.z, OFITER_UNGHI));
	const glm::mat4 m = matriceReleu();
	deseneaza(releu, m);
	if (colectezLume) return;                  // antena se roteste, iar memoria se scoate: nu sunt pereti
	deseneaza(releuAntena, glm::rotate(m, 0.35f * (float)timpJoc, glm::vec3(0.0f, 1.0f, 0.0f)));
	if (!modMisiune || misiune.etapa() == Etapa::Curier || misiune.etapa() == Etapa::Releu)
		deseneaza(releuMemorie, m * glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.407f, 0.914f) * (0.35f * progresReleu)));   // iese pe normala consolei
	if (normal) deseneazaLuminos(releulEActiv() ? releuRosu : releuAlbastru, m);
}

// toata scena; pasUmbra = desenam in harta de umbre (fara cer, obiecte indepartate si lumini)
void deseneazaScena(bool pasUmbra)
{
	modelLoc = glGetUniformLocation(shaderCurent->shaderProgram, "model");
	bool normal = !pasUmbra && !colectezLume;
	trimiteOase(oaseNeutre);

	deseneaza(decor, glm::mat4(1.0f));

	// ---- Tatooine: strazile, fundalul si dunele mici sunt deja in coordonate de lume ----
	deseneaza(strazi, glm::mat4(1.0f));
	deseneaza(fundal, glm::mat4(1.0f));
	deseneaza(duneMici, glm::mat4(1.0f));
	// ---- toate obiectele Tatooine, fiecare copie cu pozitia ei din tatooine.h ----
	deseneazaPlasari(cladiriSat, NR_CLADIRI_SAT);             // satul si cantina
	deseneazaPlasari(locuitoriSat, NR_LOCUITORI_SAT);         // oamenii si animalele din sat
	deseneazaPlasari(catune, NR_CATUNE);                      // catunele din desert
	deseneazaPlasari(desert, NR_DESERT);                      // ferme, casa Lars, sandcrawler, faleze, pietre, stalpi
	deseneazaPlasari(locuitoriDesert, NR_LOCUITORI_DESERT);   // fermieri, droizi, landspeedere, tuskeni, jawa
	deseneazaPlasari(bazaImperiala, NR_BAZA_IMPERIALA);       // AT-ST, transporturi de trupe, speedere
	// speeder-ele jucatorului (se misca, deci nu intra in lumea pentru coliziuni)
	for (int i = 0; i < NR_SPEEDERE && !colectezLume; i++) {
		model = pozitie(speedere[i].x, speedere[i].y, speedere[i].z, unghiSpeedere[i]);
		deseneaza(speederBike, model);
	}
	deseneazaPiete();
	deseneazaObiecteMisiune(normal);
	deseneazaBarman();                                        // barmanul sta cu palmele pe tejghea
	deseneazaClientiCantina();                                // clientii din cantina (asezati la mese + jawa la tejghea) beau si mananca

	glm::mat4 lamaVader(1), lamaStarkiller(1);
	deseneazaDuel(normal, lamaVader, lamaStarkiller);

	if (normal) {
		// Death Star: suporta si translatie (sageti + PgUp/PgDn), rotatie (J/K) si scalare (M/N) din taste, reset cu R
		model = glm::translate(glm::mat4(1.0f), glm::vec3(-1700.0f, 3650.0f, -3300.0f) + dsPozitie);
		model = glm::rotate(model, glm::radians((float)timpJoc * 6.0f + dsUnghi), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(5.6f * dsScala));
		// Death Star e departe, pe cer: o desenam cu textura ei, fara lumina lunii (altfel o jumatate iese intunecata)
		deseneazaLuminos(model2, model);

		// ANIMATIE STAR DESTROYER: zbor circular in planul XZ, la inaltime constanta.
		float t = (float)timpJoc;
		float unghiZbor = t * 3.0f; // 3 grade pe secunda, deci un tur complet dureaza 120 de secunde.
		float rad = glm::radians(unghiZbor);
		glm::vec3 centruZbor(0.0f, 1850.0f, -1100.0f);
		float razaZbor = 650.0f;
		// Pozitia pe cerc: x = cx + r*cos(rad), z = cz + r*sin(rad). Y ramane la 1850.
		model = glm::translate(glm::mat4(1.0f), centruZbor + glm::vec3(razaZbor * cos(rad), 0.0f, razaZbor * sin(rad)));
		// Rotim nava in jurul axei Y. Tangenta la cerc face 90 de grade cu raza.
		model = glm::rotate(model, glm::radians(-(unghiZbor + 90.0f)), glm::vec3(0.0f, 1.0f, 0.0f));
		// Inclinarea de -8 grade pe X si scalarea de 14 ori sunt constante pe tot traseul.
		model = glm::rotate(model, glm::radians(-8.0f), glm::vec3(1.0f, 0.0f, 0.0f));
		model = glm::scale(model, glm::vec3(14.0f));
		// Nava e sus pe cer. Folosim direct textura ei, fara luminile si umbrele de la sol.
		deseneazaLuminos(model3, model);
	}

	// ---- garzile bazei (grupe de 2-4 stormtroopers), pozitiile sunt in tatooine.h ----
	for (int i = 0; i < NR_GARZI_BAZA; i++) {
		glm::vec3 poz(garziBaza[i].x, garziBaza[i].y, garziBaza[i].z);
		float unghi = garziBaza[i].unghi;
		Poza p;
		if (i < 4) {
			// cei 4 de la poarta: se intorc spre cetateanul care vine la poarta si tintesc cu arma
			glm::vec3 spre = cetateni[0].poz - poz;
			unghi = glm::mix(unghi, glm::degrees(atan2f(spre.x, spre.z)), garziTintesc);
			aplicaTintire(p, trooper, garziTintesc);
		}
		glm::mat4 oase[NR_OASE];
		calculeazaOase(trooper, p, oase);
		model = pozitie(poz.x, poz.y, poz.z, unghi);
		model = glm::scale(model, glm::vec3(0.39f));
		deseneazaPersonaj(trooper, model, oase, true);
	}

	// ---- cetatenii care se plimba prin sat si patrulele din baza ----
	deseneazaCetateni();
	deseneazaPatrule();
	deseneazaATST();
	deseneazaAnimale();

	// Lampile sunt lipite sub tavan. Textura ramane luminoasa si in umbra.
	if (normal) {
		for (int i = 0; i < 8; i++) {
			const LuminaPunct& l = luminiCantina[i];
			deseneazaLuminos(lampaTavan, glm::translate(glm::mat4(1.0f), glm::vec3(l.x, l.y + 0.65f, l.z)));
		}
		for (int i = 0; i < NR_LAMPI_TAVAN; i++) {
			const LampaTavan& l = lampiTavan[i];
			deseneazaLuminos(lampaTavan, glm::translate(glm::mat4(1.0f), glm::vec3(l.x, l.y, l.z)));
		}
	}

	// ---- decorul interior al bazei: panouri cu butoane, pozitiile sunt in tatooine.h ----
	for (int i = 0; i < NR_DECOR_BAZA; i++) {
		model = pozitie(decorBaza[i].x, decorBaza[i].y, decorBaza[i].z, decorBaza[i].unghi);
		model = glm::scale(model, glm::vec3(decorBaza[i].scala));
		if (decorBaza[i].tip == PANOU_BUTOANE_A) deseneaza(panouButoaneA, model, true);
		else deseneaza(panouButoaneB, model, true);
	}

	// ---- mobilierul bazei: paturi in dormitoare + rastele cu arme, pozitiile sunt in tatooine.h ----
	for (int i = 0; i < NR_MOBILIER_BAZA; i++) {
		model = pozitie(mobilierBaza[i].x, mobilierBaza[i].y, mobilierBaza[i].z, mobilierBaza[i].unghi);
		if (mobilierBaza[i].tip == PAT_SUPRAETAJAT) deseneaza(patSupraetajat, model, true);
		else deseneaza(rastelArme, model, true);
	}

	// ---- armuraria mare: rastele, pistoale, lansatoare, E-Web, lazi, detonatoare, masa; pozitiile sunt in tatooine.h ----
	for (int i = 0; i < NR_ARMURERIE; i++) {
		model = pozitie(armurerie[i].x, armurerie[i].y, armurerie[i].z, armurerie[i].unghi);
		model = glm::scale(model, glm::vec3(1.3f));   // putin mai mari, camera e inalta
		switch (armurerie[i].tip) {
		case ARM_RASTEL_E11:       deseneaza(rastelArme, model, true); break;
		case ARM_PANOU_PISTOALE:   deseneaza(panouPistoale, model, true); break;
		case ARM_LANSATOARE:       deseneaza(rastelLansatoare, model, true); break;
		case ARM_TUN_EWEB:         deseneaza(tunEWeb, model, true); break;
		case ARM_LAZI_MUNITIE:     deseneaza(laziMunitie, model, true); break;
		case ARM_RAFT_DETONATOARE: deseneaza(raftDetonatoare, model, true); break;
		case ARM_MASA_ARMURIER:    deseneaza(masaArmurier, model, true); break;
		}
	}

	// ---- camera generatorului de putere si caldura (subsolul din dreapta): generatoare, console, 2 tehnicieni; pozitiile sunt in tatooine.h ----
	for (int i = 0; i < NR_CAMERA_GENERATOR; i++) {
		model = pozitie(cameraGenerator[i].x, cameraGenerator[i].y, cameraGenerator[i].z, cameraGenerator[i].unghi);
		if (colectezLume && (cameraGenerator[i].tip == GEN_TEHNICIAN_TASTAND || cameraGenerator[i].tip == GEN_TEHNICIAN_STAND)) {
			adaugaCilindruPersonaj(cameraGenerator[i].tip == GEN_TEHNICIAN_STAND ? tehnicianStand : tehnicianTastand, model); continue;
		}
		switch (cameraGenerator[i].tip) {
		case GEN_GENERATOR:          deseneaza(generatorPutere, model, true); break;
		case GEN_CONSOLA:            deseneaza(consolaGenerator, model, true); break;
		case GEN_TEHNICIAN_TASTAND:  deseneazaTehnicianTastand(model, i); break;
		case GEN_TEHNICIAN_STAND:    deseneaza(tehnicianStand, model, true); break;
		}
	}

	// ---- main control: Grand Admiral Thrawn + tehnicieni la console; pozitiile sunt in tatooine.h ----
	for (int i = 0; i < NR_MAIN_CONTROL; i++) {
		model = pozitie(mainControl[i].x, mainControl[i].y, mainControl[i].z, mainControl[i].unghi);
		if (colectezLume) {
			adaugaCilindruPersonaj(mainControl[i].tip == MC_THRAWN ? thrawn : (mainControl[i].tip == MC_TEHNICIAN_STAND ? tehnicianStand : tehnicianTastand), model); continue;
		}
		switch (mainControl[i].tip) {
		case MC_THRAWN:             deseneaza(thrawn, model, true); break;
		case MC_TEHNICIAN_TASTAND:  deseneazaTehnicianTastand(model, i + 10); break;
		case MC_TEHNICIAN_STAND:    deseneaza(tehnicianStand, model, true); break;
		}
	}

	// ---- sala de operatii (camera C2 de pe puntea cu stalpi): masa, droizi medicali, rezervoare bacta, masuta cu instrumente ----
	for (int i = 0; i < NR_INFIRMERIE; i++) {
		model = pozitie(infirmerie[i].x, infirmerie[i].y, infirmerie[i].z, infirmerie[i].unghi);
		switch (infirmerie[i].tip) {
		case INF_PAT_OPERATIE:       deseneaza(patOperatie, model, true); break;
		case INF_DROID_MEDICAL:      deseneazaMedic(model, i); break;
		case INF_REZERVOR_BACTA:     deseneaza(rezervorBacta, model, true); break;
		case INF_MASUTA_INSTRUMENTE: deseneaza(masutaInstrumente, model, true); break;
		}
	}

	// ---- TIE fighters parcati pe cele 5 platforme hexagonale ale bazei (puntea e la y = 4.91) ----
	glm::vec2 hexuri[5] = { glm::vec2(0.0f, -86.0f), glm::vec2(-133.0f, -162.0f), glm::vec2(133.0f, -162.0f),
	                        glm::vec2(-133.0f, -318.0f), glm::vec2(133.0f, -318.0f) };
	for (int i = 0; i < 5; i++) {
		glm::vec2 dir = glm::normalize(hexuri[i] - glm::vec2(0.0f, -240.0f));   // botul spre exterior, dinspre centrul platformei
		float unghiTie = atan2(-dir.x, -dir.y);
		model = glm::translate(glm::mat4(1.0f), glm::vec3(hexuri[i].x, 4.91f + 1.65f * 9.0f, hexuri[i].y));
		model = glm::rotate(model, unghiTie, glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(9.0f));
		deseneaza(tie, model, true);
	}

	// ---- usile imperiale animate si usile din sat ----
	deseneazaUsi();
	deseneazaUsiSat();

	// ---- jucatorul (stormtrooper cu schelet animat) ----
	// la persoana intai corpul nu se vede (camera e in casca), dar umbra lui da
	// La comutarea cu Q camera libera porneste tot in casca.
	bool langaJucator = glm::distance(camJucPoz, jucPoz + glm::vec3(0, 4, 0)) < 2.4f;
	// pe speeder camera e in spate (persoana a treia), deci corpul se vede; pusca sta atunci pe spate
	if (!colectezLume && (pasUmbraActiv || peSpeeder || (!modJucator && !langaJucator))) {
		glm::mat4 oase[NR_OASE];
		gps::Model3D& corp = peSpeeder ? trooperFaraArma : trooper;
		calculeazaOase(corp, pozaJucator(), oase);
		model = pozitie(jucPoz.x, jucPoz.y, jucPoz.z, jucUnghi);
		model = glm::scale(model, glm::vec3(JUC_SCALA));
		deseneazaPersonaj(corp, model, oase, false);
		trimiteOase(oaseNeutre);
		if (peSpeeder) deseneaza(puscaSpate, model * oase[OS_CORP]);   // pusca se misca odata cu corpul
	}

	// ---- stralucirea sabiei: la final, aditiv (culoarea se aduna peste ce e in spate), fara scriere in depth ----
	if (normal && sabiiOn && timpDuel < 5.32f) {
		setInt("fixLumina", 1);
		glEnable(GL_BLEND);
		glBlendFunc(GL_ONE, GL_ONE);
		glDepthMask(GL_FALSE);
		deseneaza(saberGlow, lamaVader);
		deseneaza(saberGlow, lamaStarkiller);
		glDepthMask(GL_TRUE);
		glDisable(GL_BLEND);
		setInt("fixLumina", 0);
	}
}

// ---------------------------------------------------------------------------------------------------
// lumea fizica: adunam o singura data triunghiurile tuturor obiectelor statice si le punem in grila
void construiesteLumea() {
	double t0 = glfwGetTime();
	colectezLume = true;
	lume.tri.reserve(6000000);
	deseneazaScena(false);
	deseneazaGeamuri();   // geamurile sunt si ele pereti
	colectezLume = false;
	lume.construieste();
	printf("Lumea fizica: %d triunghiuri, grila %d x %d (%.1f s)\n", (int)lume.tri.size() / 3, lume.nx, lume.nz, glfwGetTime() - t0);
}

// ---------------------------------------------------------------------------------------------------
// UMBRE: pregatim doua texturi de adancime pentru luna si un atlas pentru cantina.
void initUmbre() {
	for (int k = 0; k < 3; k++) {
		glGenFramebuffers(1, &umbraFBO[k]);
		glGenTextures(1, &umbraTex[k]);
		glBindTexture(GL_TEXTURE_2D, umbraTex[k]);
		int latime = k == 2 ? 2048 : UMBRA_REZ[k];
		int inaltime = k == 2 ? 1024 : UMBRA_REZ[k];
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, latime, inaltime, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
		float margine[] = { 1.0f, 1.0f, 1.0f, 1.0f };
		glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, margine);
		glBindFramebuffer(GL_FRAMEBUFFER, umbraFBO[k]);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, umbraTex[k], 0);
		glDrawBuffer(GL_NONE);
		glReadBuffer(GL_NONE);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}
}

// vederea dinspre fiecare lampa. Peretii, mesele si barul sunt fixe,
// deci desenam adancimea o singura data. Fiecare lampa ocupa un patrat de 512 px.
void initUmbreCantina() {  // UMBRE: desenam o singura data geometria fixa a cantinei dinspre cele opt lampi.
	glBindFramebuffer(GL_FRAMEBUFFER, umbraFBO[2]);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);   // harta de umbre se face mereu cu triunghiuri pline
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(2.0f, 4.0f);
	glClear(GL_DEPTH_BUFFER_BIT);
	glDisable(GL_CULL_FACE);
	shaderUmbra.useShaderProgram();
	GLuint p = shaderUmbra.shaderProgram;
	glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(530.0f, -1.03f, -372.61f));
	glUniformMatrix4fv(glGetUniformLocation(p, "model"), 1, GL_FALSE, glm::value_ptr(m));
	glm::mat4 proiectie = glm::perspective(glm::radians(142.0f), 1.0f, 0.4f, 32.0f);
	for (int i = 0; i < 8; i++) {
		const LuminaPunct& l = luminiCantina[i];
		glm::vec3 poz(l.x, l.y, l.z);
		vedereLampi[i] = proiectie * glm::lookAt(poz, poz + glm::vec3(0,-1,0), glm::vec3(0,0,-1));
		glViewport((i % 4) * 512, (i / 4) * 512, 512, 512);
		glUniformMatrix4fv(glGetUniformLocation(p, "lightSpace"), 1, GL_FALSE, glm::value_ptr(vedereLampi[i]));
		cantina.Draw(shaderUmbra, true);
	}
	glDisable(GL_POLYGON_OFFSET_FILL);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, retina_width, retina_height);
	glEnable(GL_CULL_FACE);
	myCustomShader.useShaderProgram();
	p = myCustomShader.shaderProgram;
	glUniformMatrix4fv(glGetUniformLocation(p, "vedereLampi"), 8, GL_FALSE, glm::value_ptr(vedereLampi[0]));
	glUniform1i(glGetUniformLocation(p, "umbreCantina"), 7);
}

void randeazaUmbre(glm::vec3 centru, int k) {  // UMBRE: k alege zona apropiata (0) sau extinsa (1) a luminii directionale.
	// vederea lunii; centrul se aliniaza la un texel, ca umbrele sa nu tremure cand se misca camera
	glm::mat4 vedere = glm::lookAt(glm::vec3(0.0f), dirLuna, glm::vec3(0.0f, 1.0f, 0.0f));
	glm::vec3 c = glm::vec3(vedere * glm::vec4(centru, 1.0f));
	float texel = 2.0f * UMBRA_RAZA[k] / UMBRA_REZ[k];
	c.x = floorf(c.x / texel) * texel;
	c.y = floorf(c.y / texel) * texel;
	glm::mat4 proiectie = glm::ortho(c.x - UMBRA_RAZA[k], c.x + UMBRA_RAZA[k], c.y - UMBRA_RAZA[k], c.y + UMBRA_RAZA[k], -c.z - 700.0f, -c.z + 700.0f);
	lightSpace[k] = proiectie * vedere;

	glViewport(0, 0, UMBRA_REZ[k], UMBRA_REZ[k]);
	glBindFramebuffer(GL_FRAMEBUFFER, umbraFBO[k]);
	glClear(GL_DEPTH_BUFFER_BIT);
	glDisable(GL_CULL_FACE);                     // si peretii cu o singura fata arunca umbra
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);   // harta de umbre se face mereu cu triunghiuri pline
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(2.0f, 4.0f);                 // impinge adancimea putin in spate (fara "acnee" pe suprafete)
	shaderUmbra.useShaderProgram();
	glUniformMatrix4fv(glGetUniformLocation(shaderUmbra.shaderProgram, "lightSpace"), 1, GL_FALSE, glm::value_ptr(lightSpace[k]));
	shaderCurent = &shaderUmbra;
	pasUmbraActiv = true;
	calculeazaPlane(lightSpace[k]);
	deseneazaScena(true);
	pasUmbraActiv = false;
	shaderCurent = &myCustomShader;
	glDisable(GL_POLYGON_OFFSET_FILL);
	glEnable(GL_CULL_FACE);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

// LUMINA: selectam cel mult 8 surse sau cele 8 lampi fixe din cantina. Atenuarea se calculeaza in shaderStart.frag.
void trimiteLumini(glm::vec3 centru) {
	// In sala ordinea lampilor trebuie sa corespunda ordinii din harta de umbre.
	bool inSala = camJucPoz.x >= 484 && camJucPoz.x <= 576 && camJucPoz.z >= -400 &&
		camJucPoz.z <= -347 && camJucPoz.y > 1.0f && camJucPoz.y < 13.0f;
	setInt("inSala", inSala);
	static float dist[NR_LUMINI_PUNCT];
	int alese[8], n = 0;
	if (inSala) n = 8;
	else {
		for (int i = 0; i < NR_LUMINI_PUNCT; i++)
			dist[i] = glm::length(glm::vec3(luminiPunct[i].x, luminiPunct[i].y, luminiPunct[i].z) - centru) - luminiPunct[i].raza;
		// de cel mult 8 ori: luam cea mai apropiata lumina ramasa (sub 150 de unitati)
		for (n = 0; n < 8; n++) {
			int cea = -1;
			for (int i = 0; i < NR_LUMINI_PUNCT; i++)
				if (dist[i] < 150.0f && (cea < 0 || dist[i] < dist[cea])) cea = i;
			if (cea < 0) break;
			alese[n] = cea;
			dist[cea] = 1e9f;   // aleasa: nu o mai luam o data
		}
	}
	glm::vec3 poz[8], cul[8]; float raza[8];
	for (int k = 0; k < n; k++) {
		const LuminaPunct& l = inSala ? luminiCantina[k] : luminiPunct[alese[k]];
		poz[k] = glm::vec3(l.x, l.y, l.z); cul[k] = glm::vec3(l.r, l.g, l.b); raza[k] = l.raza;
	}
	if (!inSala && glm::distance(centru, RELEU_POZ) < 150.0f) {   // releul lumineaza si el; daca lista e plina, ia locul celei mai departate lampi
		const int k = n < 8 ? n++ : 7;
		poz[k] = glm::vec3(matriceReleu() * glm::vec4(0.0f, 5.0f, 2.6f, 1.0f)); cul[k] = luminaReleu(); raza[k] = 14.0f;
	}
	GLuint p = myCustomShader.shaderProgram;
	glUniform1i(glGetUniformLocation(p, "nrLumini"), n);
	if (n > 0) {
		glUniform3fv(glGetUniformLocation(p, "luminaPoz"), n, glm::value_ptr(poz[0]));
		glUniform3fv(glGetUniformLocation(p, "luminaCul"), n, glm::value_ptr(cul[0]));
		glUniform1fv(glGetUniformLocation(p, "luminaRaza"), n, raza);
	}
}

// E cauta mai intai usa spre care privim, apoi cea mai apropiata de pe acelasi nivel.
int usaApropiata(bool* privita) {
	// rezultat: i pentru usa imperiala i, NR_USI_IMPERIALE + j pentru usa j din sat
	// in modul jucator cautam langa stormtrooper; in camera libera, langa camera (picioarele = camera - inaltimea ochilor)
	glm::vec3 poz = jucPoz;
	glm::vec2 fata(sinf(glm::radians(jucUnghi)), cosf(glm::radians(jucUnghi)));
	if (!modJucator) {
		poz = camJucPoz - glm::vec3(0.0f, JUC_OCHI, 0.0f);
		glm::vec3 d = -glm::vec3(glm::inverse(myCamera.getViewMatrix())[2]);   // camera priveste pe -Z in coordonatele ei
		fata = glm::vec2(d.x, d.z);
		if (glm::length(fata) > 0.001f) fata = glm::normalize(fata);
	}
	int best = -1; float dmin = 1e9f;
	if (privita) *privita = false;
	for (int k = 0; k < NR_USI_IMPERIALE + NR_USI_SAT; k++) {
		float x, y, z, latime, inaltime, unghi;
		if (k < NR_USI_IMPERIALE) {
			const UsaImperiala& u = usiImperiale[k];
			if (!u.seDeschide) continue;
			x = u.x; y = u.y; z = u.z; latime = u.latime; inaltime = u.inaltime; unghi = glm::radians(u.unghi);
		}
		else {
			const UsaSat& u = usiSat[k - NR_USI_IMPERIALE];
			if (u.gol) continue;            // in sat jucatorul poate deschide doar usa cantinei (celelalte case n-au interior)
			x = u.x; y = u.y; z = u.z; latime = u.latime; inaltime = u.inaltime; unghi = glm::radians(u.unghi);
		}
		float yTest = modJucator ? poz.y : camJucPoz.y;
		if (yTest < y - 5.0f || yTest > y + inaltime + 6.0f) continue;
		glm::vec2 spreUsa(x - poz.x, z - poz.z);
		float d = glm::length(spreUsa);
		if (d > 18.0f + latime * 0.5f) continue;
		// Daca privirea intersecteaza tocul, usa are prioritate fata de una din lateral.
		glm::vec2 normala(sinf(unghi), cosf(unghi));
		float produs = glm::dot(fata, normala);
		bool inFata = false;
		if (fabsf(produs) > 0.001f) {
			float t = glm::dot(spreUsa, normala) / produs;
			inFata = t >= 0.0f && glm::length(spreUsa - fata * t) <= latime * 0.5f;
			if (inFata) d = t;
		}
		if (!inFata) d += glm::dot(spreUsa, fata) < 0.0f ? 100.0f : 50.0f;
		if (d < dmin) { dmin = d; best = k; if (privita) *privita = inFata; }
	}
	return best;
}

// valoarea se apropie de tinta cu cel mult "pas" (usile se deschid si se inchid lin), cand intra un caracter in cv deschide si inchide usa automat
float apropie(float valoare, float tinta, float pas) {
	if (valoare < tinta) return std::min(tinta, valoare + pas);
	if (valoare > tinta) return std::max(tinta, valoare - pas);
	return valoare;
}

void actualizeazaUsi(float dt) {
	for (int i = 0; i < NR_USI_IMPERIALE; i++) {
		float tinta = (usiImperiale[i].seDeschide && usaDeschisa[i]) ? 1.0f : 0.0f;
		usaDeschidere[i] = apropie(usaDeschidere[i], tinta, dt * 1.8f);   // se deschide complet in ~0.55 secunde
	}
	for (int i = 0; i < NR_USI_SAT; i++) {
		float tinta = (usaSatDeschisa[i] || usaSatCeruta[i]) ? 1.0f : 0.0f;
		usaSatDeschidere[i] = apropie(usaSatDeschidere[i], tinta, dt * 1.5f);
	}
}

// impinge punctul p afara din placa unei usi inchise (x, y, z = mijlocul de jos; unghi = rotatia in jurul lui Y)
void impingeDinUsa(glm::vec3& p, float raza, float x, float y, float z, float unghi, float latime, float inaltime, float grosime) {
	if (p.y < y - 1.0f || p.y > y + inaltime) return;
	float a = glm::radians(unghi);
	glm::vec3 ax(cosf(a), 0.0f, -sinf(a)), nr(sinf(a), 0.0f, cosf(a));   // de-a latul usii, normala usii
	glm::vec3 d = p - glm::vec3(x, y, z);
	float du = glm::dot(d, ax), dn = glm::dot(d, nr);
	float lim = raza + grosime * 0.5f;
	if (fabsf(du) < latime * 0.5f && fabsf(dn) < lim)
		p += nr * ((dn >= 0.0f ? 1.0f : -1.0f) * lim - dn);
}

// o usa care nu e (aproape) deschisa e un perete
void ciocnireUsi(glm::vec3& p, float raza) {
	// Coliziunea urmeaza personajul impins, inclusiv in timpul reluarii.
	glm::vec3 loc = pozitieStarkiller();
	float cazut = etapa(5.55f,6.32f) - etapa(7.15f,8.45f);
	glm::vec3 axa(1,0,0); // directia caderii este aceeasi cu axa duelului
	float lungime = 3.0f*cazut;
	glm::vec3 delta = p-loc;
	delta.y = 0;
	delta -= axa*glm::clamp(glm::dot(axa,delta),-lungime,lungime);
	float dist = glm::length(delta);
	if (p.y >= loc.y-1 && p.y < loc.y+6.9f-4.9f*cazut-1.6f*etapa(9.37f,10.22f) && dist < raza+1.4f)
		p += (dist>.001f ? delta/dist : glm::vec3(0,0,1))*(raza+1.4f-dist);

	for (int i = 0; i < NR_USI_IMPERIALE; i++) {
		const UsaImperiala& u = usiImperiale[i];
		if (usaDeschidere[i] < 0.75f) impingeDinUsa(p, raza, u.x, u.y, u.z, u.unghi, u.latime, u.inaltime, u.grosime);
	}
	for (int i = 0; i < NR_USI_SAT; i++) {
		const UsaSat& u = usiSat[i];
		if (usaSatDeschidere[i] < 0.75f) impingeDinUsa(p, raza, u.x, u.y, u.z, u.unghi, u.latime, u.inaltime, GROSIME_USA_SAT);
	}
}

// jucatorul e in cantina? (cutia cladirii, cu tot cu intrarea)
bool inCantina(const glm::vec3& p) {
	return p.x > 484.0f && p.x < 576.0f && p.z > -401.0f && (p.z < -345.0f ||
		(p.z < -341.0f && p.x > 485.0f && p.x < 495.0f)) && p.y < 8.0f;
}

// impinge jucatorul afara din pereti (doua sfere: la genunchi si la piept)
// In cantina folosim doua sfere mai mici. A doua tine camera departe de peretii inclinati.
void ciocnesteJucator(glm::vec3& p) {
	impingeDinCurier(p, JUC_RAZA);
	if (inCantina(p)) {
		for (int k = 0; k < 3; k++) {
			glm::vec3 mijloc = p + glm::vec3(0.0f, 1.7f, 0.0f);
			lume.impingeSfera(mijloc, 0.65f); ciocnireUsi(mijloc, 0.65f);
			mijloc.y = p.y + 3.9f;
			lume.impingeSfera(mijloc, 0.88f);
			ciocnireUsi(mijloc, 0.88f);
			p.x = mijloc.x; p.z = mijloc.z;
		}
		return;
	}
	for (int k = 0; k < 3; k++) {
		glm::vec3 jos = p + glm::vec3(0.0f, 2.3f, 0.0f), sus = p + glm::vec3(0.0f, 4.8f, 0.0f);
		lume.impingeSfera(jos, JUC_RAZA); ciocnireUsi(jos, JUC_RAZA);
		p.x = jos.x; p.z = jos.z; sus.x = p.x; sus.z = p.z;
		lume.impingeSfera(sus, JUC_RAZA); ciocnireUsi(sus, JUC_RAZA);
		p.x = sus.x; p.z = sus.z;
	}
}

// primul speeder aflat la mai putin de 8 unitati de jucator, sau -1
int speederApropiat() {
	for (int i = 0; i < NR_SPEEDERE; i++)
		if (glm::distance(glm::vec2(jucPoz.x, jucPoz.z), glm::vec2(speedere[i].x, speedere[i].z)) < 8.0f) return i;
	return -1;
}

// jucatorul sta pe sa: soldurile lui sunt pe sa
void aseazaPeSa() {
	glm::mat4 m = glm::translate(glm::mat4(1.0f), speedere[speederAles]);
	m = glm::rotate(m, glm::radians(unghiSpeedere[speederAles]), glm::vec3(0.0f, 1.0f, 0.0f));
	jucPoz = glm::vec3(m * glm::vec4(SPEEDER_SA, 1.0f)) - glm::vec3(0.0f, JUC_SOLD, 0.0f);
}

// jucatorul conduce speeder-ul: mouse-ul sau A / D il intorc, W accelereaza (Shift = turbo), S franeaza si merge inapoi
void conduceSpeeder(float dt) {
	glm::vec3& speederPoz = speedere[speederAles];   // speeder-ul condus (referinte: le modificam direct)
	float& speederUnghi = unghiSpeedere[speederAles];
	bool turbo = pressedKeys[GLFW_KEY_LEFT_SHIFT] || pressedKeys[GLFW_KEY_RIGHT_SHIFT];
	float tinta = 0.0f;                             // viteza spre care tinde; fara taste se opreste incet
	if (modJucator) {
		if (pressedKeys[GLFW_KEY_A]) rotireTaste += 80.0f * dt;
		if (pressedKeys[GLFW_KEY_D]) rotireTaste -= 80.0f * dt;
		jucUnghi += rotireTaste;
		if (pressedKeys[GLFW_KEY_W]) tinta = turbo ? SPEEDER_TURBO : SPEEDER_VITEZA;
		if (pressedKeys[GLFW_KEY_S]) tinta = -15.0f;
	}
	speederUnghi = jucUnghi;                        // speeder-ul merge incotro priveste jucatorul
	speederViteza += (tinta - speederViteza) * std::min(1.0f, dt * 1.5f);
	float u = glm::radians(speederUnghi);
	glm::vec3 fata(sinf(u), 0.0f, cosf(u));
	glm::vec3 pas = fata * speederViteza * dt;
	int pasi = (int)ceilf(glm::length(pas) / 0.5f);  // pasi mici, ca sa nu treaca prin pereti
	bool lovit = false;
	for (int k = 0; k < pasi; k++) {
		glm::vec3 vechi = speederPoz;
		speederPoz += pas / (float)pasi;
		// solul de sub el: urca imediat pe dambur (nu trece prin nisip); un perete de nisip prea abrupt il opreste
		float solPas = lume.inaltimeSol(speederPoz.x, speederPoz.z, speederPoz.y + 3.0f, -1e9f);
		if (solPas < -1e8f || solPas > vechi.y + 2.0f) { speederPoz = vechi; lovit = true; break; }
		if (solPas + SPEEDER_PLUTIRE > speederPoz.y) speederPoz.y = solPas + SPEEDER_PLUTIRE;
		// trei sfere de-a lungul speeder-ului (coada, mijloc, bot) sunt impinse afara din pereti
		for (int s = -1; s <= 1; s++) {
			glm::vec3 c = speederPoz + glm::vec3(0.0f, 2.0f, 0.0f) + fata * (5.0f * s);
			glm::vec3 inainte = c;
			lume.impingeSfera(c, 2.0f);
			ciocnireUsi(c, 2.0f);
			if (glm::length(c - inainte) > 0.001f) lovit = true;
			speederPoz.x += c.x - inainte.x;
			speederPoz.z += c.z - inainte.z;
		}
	}
	if (lovit) speederViteza *= powf(0.9f, dt * 60.0f);   // cand se freaca de un perete, incetineste (la fel la orice pas)
	// pluteste la aceeasi inaltime deasupra solului (urca si coboara lin)
	float sol = lume.inaltimeSol(speederPoz.x, speederPoz.z, speederPoz.y + 3.0f, -1e9f);
	if (sol > -1e8f) speederPoz.y += (sol + SPEEDER_PLUTIRE - speederPoz.y) * std::min(1.0f, dt * 6.0f);
	aseazaPeSa();
	jucMers = 0.0f;
	jucVy = 0.0f;
}

void actualizeazaJucator(float dt) {
	rotireTaste = 0.0f;
	if (peSpeeder) { conduceSpeeder(dt); return; }
	float u = glm::radians(jucUnghi);
	glm::vec3 fata(sinf(u), 0.0f, cosf(u));
	glm::vec3 dreapta = glm::cross(fata, glm::vec3(0.0f, 1.0f, 0.0f));
	glm::vec3 dir(0.0f);
	if (controlJucator()) {
		if (pressedKeys[GLFW_KEY_W]) dir += fata;
		if (pressedKeys[GLFW_KEY_S]) dir -= fata;
		if (pressedKeys[GLFW_KEY_D]) dir += dreapta;
		if (pressedKeys[GLFW_KEY_A]) dir -= dreapta;
	}
	jucAlearga = pressedKeys[GLFW_KEY_LEFT_SHIFT] || pressedKeys[GLFW_KEY_RIGHT_SHIFT];
	bool merge = glm::length(dir) > 0.01f;
	glm::vec3 inainte = jucPoz;
	if (merge) {
		dir = glm::normalize(dir) * (jucAlearga ? JUC_VITEZA_SHIFT : JUC_VITEZA) * dt;
		int pasi = (int)ceilf(glm::length(dir) / 0.4f);
		for (int k = 0; k < pasi; k++) {               // pasi mici, ca sa nu trecem prin pereti subtiri
			glm::vec3 vechi = jucPoz;
			jucPoz += dir / (float)pasi;
			float sol = lume.inaltimeSol(jucPoz.x, jucPoz.z, jucPoz.y + 1.6f, -1e9f);
			if (sol < jucPoz.y - 30.0f && sol > -1e8f) { jucPoz = vechi; break; }   // nu cadem in gol (pe marginea unei rampe)
			ciocnesteJucator(jucPoz);
		}
	}
	// solul: urcam treptele (pana la 1.6), coboram cu gravitatie
	float sol = lume.inaltimeSol(jucPoz.x, jucPoz.z, jucPoz.y + 1.6f, -1e9f);
	if (sol > -1e8f) {
		if (jucPoz.y <= sol + 0.6f && jucVy <= 0.0f) { jucPoz.y = sol; jucVy = 0.0f; }
		else {
			jucVy -= 60.0f * dt;
			jucPoz.y += jucVy * dt;
			if (jucPoz.y < sol) { jucPoz.y = sol; jucVy = 0.0f; }
		}
	}
	// animatia de mers urmeaza distanta parcusa efectiv
	float dist = glm::length(glm::vec2(jucPoz.x - inainte.x, jucPoz.z - inainte.z));
	float lungimePas = jucAlearga ? 15.0f : 6.5f;      // lungimea unui ciclu complet (2 pasi)
	jucFaza += dist / lungimePas * 2.0f * PI_F;
	float tintaMers = (merge && dist > 0.001f) ? 1.0f : 0.0f;
	jucMers += (tintaMers - jucMers) * std::min(1.0f, dt * 8.0f);
	// in cantina camera coboara lin (tavanul si arcadele sunt joase), afara revine la inaltimea normala
	float ochiTinta = inCantina(jucPoz) ? 3.9f : JUC_OCHI;
	ochiCurent += (ochiTinta - ochiCurent) * std::min(1.0f, dt * 4.0f);
}

// camera din spatele jucatorului; daca ar intra in perete, se apropie de el
glm::mat4 vedereJucator() {
	// persoana intai: camera sta in casca stormtrooper-ului si coboara/urca putin odata cu pasii
	float u = glm::radians(jucUnghi), pt = glm::radians(jucPitch);
	camJucDir = glm::vec3(sinf(u) * cosf(pt), sinf(pt), cosf(u) * cosf(pt));
	if (peSpeeder) {
		// pe speeder: camera la persoana a treia, in spatele si deasupra jucatorului; mouse-ul o roteste in jurul lui
		glm::vec3 tinta = jucPoz + glm::vec3(0.0f, 5.0f, 0.0f);
		glm::vec3 ochi = tinta - camJucDir * 16.0f + glm::vec3(0.0f, 3.0f, 0.0f);
		lume.impingeSfera(ochi, 1.0f);              // camera nu intra in pereti
		camJucPoz = ochi;
		return glm::lookAt(ochi, tinta, glm::vec3(0.0f, 1.0f, 0.0f));
	}
	float legananare = pozaJucator().deplasare.y * JUC_SCALA;
	glm::vec3 ochi = jucPoz + glm::vec3(0.0f, ochiCurent + legananare, 0.0f);
	if (!inCantina(jucPoz)) ochi += glm::vec3(sinf(u), 0.0f, cosf(u)) * 0.35f;
	camJucPoz = ochi;
	return glm::lookAt(ochi, ochi + camJucDir, glm::vec3(0.0f, 1.0f, 0.0f));
}

// ---------------------------------------------------------------------------------------------------
// Transformari din taste pe Death Star (translatie: sageti + PageUp/PageDown, rotatie: J/K, scalare: M/N, reset: R)
void actualizeazaTransformariObiect(float dt) {
	if (modMisiune) return;
	if (pressedKeys[GLFW_KEY_LEFT])      dsPozitie.x -= 600.0f * dt;
	if (pressedKeys[GLFW_KEY_RIGHT])     dsPozitie.x += 600.0f * dt;
	if (pressedKeys[GLFW_KEY_UP])        dsPozitie.z -= 600.0f * dt;
	if (pressedKeys[GLFW_KEY_DOWN])      dsPozitie.z += 600.0f * dt;
	if (pressedKeys[GLFW_KEY_PAGE_UP])   dsPozitie.y += 600.0f * dt;
	if (pressedKeys[GLFW_KEY_PAGE_DOWN]) dsPozitie.y -= 600.0f * dt;
	if (pressedKeys[GLFW_KEY_J])         dsUnghi -= 60.0f * dt;
	if (pressedKeys[GLFW_KEY_K])         dsUnghi += 60.0f * dt;
	if (pressedKeys[GLFW_KEY_M])         dsScala = glm::clamp(dsScala + 0.8f * dt, 0.2f, 4.0f);
	if (pressedKeys[GLFW_KEY_N])         dsScala = glm::clamp(dsScala - 0.8f * dt, 0.2f, 4.0f);
}

// Blasterul de la persoana intai foloseste cele doua materiale E-11 din modelul jucatorului.
// Punctul de impact se stabileste la apasare, inainte de a desena arma si efectele.
struct FocLaser {
	glm::vec3 origine, directie;
	float distanta, varsta;
	bool impact;
};

std::vector<FocLaser> focuri;
const float VITEZA_LASER = 235.f;
float pauza = 0, afisare = 0;   // timpul pana la urmatorul foc; cat mai ramane arma ridicata
bool focNou = false;            // s-a tras in acest pas; laserul porneste la desen, cand stim punctul tintit

float timpDupaImpact(const FocLaser& f, float varsta) { return varsta - f.distanta / VITEZA_LASER; }

void actualizeazaBlaster(float dt) {
	pauza = std::max(0.f, pauza - dt);
	afisare = std::max(0.f, afisare - dt);
	for (auto i = focuri.begin(); i != focuri.end();) {
		i->varsta += dt;
		float dupaImpact = timpDupaImpact(*i, i->varsta);
		if (dupaImpact >= .12f || (!i->impact && dupaImpact >= 0)) i = focuri.erase(i);
		else ++i;
	}
	const bool activ = poateTrage();
	const bool apasat = focCerut || glfwGetMouseButton(glWindow, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
	focCerut = false;
	if (!activ) afisare = 0;
	if (activ && apasat && pauza == 0) {
		focNou = true;
		if (modMisiune) misiune.focTras();
		pauza = 0.18f;
		afisare = 2.2f;
	}
}

void deseneazaBlaster(const glm::mat4& view) {
	if (focuri.empty() && afisare == 0) { focNou = false; return; }

	// Recul scurt, cu revenire lina. Teava si laserul folosesc acelasi reper.
	float t = std::max(0.f, 0.18f - pauza - intarziereCadru) / .16f;
	float recul = t < 1.f ? 6.75f * t * (1.f-t) * (1.f-t) : 0.f;
	float jos = 1.f - glm::smoothstep(0.f, .32f, afisare);
	glm::mat4 camera = glm::inverse(view);
	float aspect = (float)retina_width / retina_height;
	float lateral = .305f * glm::clamp(aspect / 1.65f, .6f, 1.f);
	glm::vec3 guraTevii(lateral, -.32f + .026f*recul - jos, -1.65f + .045f*recul);
	if (focNou) {
		float z = 1.f;
		glReadPixels(retina_width/2, retina_height/2, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &z);
		glm::vec4 punct = glm::inverse(projection) * glm::vec4(0,0,2*z-1,1);
		float distanta = -punct.z / punct.w;
		glm::vec3 tinta = camJucPoz + camJucDir * std::min(distanta, 380.f);
		glm::vec3 origine = glm::vec3(camera * glm::vec4(guraTevii,1));
		if (distanta < 2.f) origine = camJucPoz;
		glm::vec3 drum = tinta - origine;
		focuri.push_back({origine,glm::normalize(drum),glm::length(drum),0.f,distanta < 380.f});
		focNou = false;
	}
	trimiteOase(oaseNeutre);
	glDepthMask(GL_FALSE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_ONE, GL_ONE);
	setInt("fixLumina", 1);
	for (const FocLaser& f : focuri) {
		float varsta = std::max(0.f, f.varsta - intarziereCadru);
		float dupaImpact = timpDupaImpact(f, varsta);
		float capat = std::min(f.distanta, 1.1f + VITEZA_LASER * varsta);
		float lungime = std::min(capat, 4.f);
		float grosime = 1.f;
		if (dupaImpact >= 0) {
			// O scanteie scurta pe suprafata lovita.
			lungime = .25f;
			grosime = 5.f * (1.f - dupaImpact/.12f);
		}
		glm::mat4 m = glm::translate(glm::mat4(1), f.origine + (capat-lungime)*f.directie);
		m *= aliniaza(glm::vec3(0,1,0), f.directie);
		m = glm::scale(m, glm::vec3(grosime,lungime/1.83f,grosime));
		deseneaza(saberCore, m);
		deseneaza(saberGlow, m);
	}
	setInt("fixLumina", 0);
	glDisable(GL_BLEND);
	glDepthMask(GL_TRUE);
	if (afisare > 0) {
		// Reperul local al tevii in stormtrooper.obj, cu arma orientata spre -Z.
		const glm::vec3 teava(.892f,11.126f,4.102f);
		static const glm::mat4 aliniere = glm::lookAt(teava,teava+glm::vec3(.627f,-.467f,.624f),glm::vec3(0,1,0));
		glm::mat4 m = glm::translate(camera, guraTevii);
		m = glm::rotate(m, .125f, glm::vec3(0,1,0));
		m = glm::rotate(m, .10f + .025f*recul, glm::vec3(1,0,0));
		glm::mat4 suport = glm::scale(m, glm::vec3(.27f));
		m = suport * aliniere;

		// Pas separat pentru arma. Pastram unghiul de vedere al lumii si apropiem
		// planul de decupare, astfel incat luneta sa ramana intreaga la recul.
		GLint projLoc = glGetUniformLocation(shaderCurent->shaderProgram, "projection");
		glm::mat4 proiectieArma = glm::perspective(glm::radians(55.f), aspect, .025f, 5.f);
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(proiectieArma));
		glDepthRange(0, .05);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(m));
		trooper.DrawMaterialGroup(*shaderCurent, "e11_");
		// Mainile sunt deja in sistemul local al tevii.
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(suport));
		mainiFPS.Draw(*shaderCurent);
		glDepthRange(0, 1);
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
	}
}

#include "interfata.h"    // regulile misiunii, meniurile si HUD-ul

// Un pas al simularii. Aici se schimba lumea; renderScene() doar o deseneaza.
void actualizeazaJoc(float dt)
{
	stareVeche = stareaCurenta();
	timpJoc += dt;
	timpDuel = std::min(10.65f, timpDuel + dt);
	actualizeazaTransformariObiect(dt);
	actualizeazaJucator(dt);
	actualizeazaCetateni(dt);   // inainte de usi: cetatenii cer usilor sa se deschida
	actualizeazaPatrule(dt);
	actualizeazaATST(dt);
	actualizeazaAnimale(dt);
	actualizeazaUsi(dt);
	actualizeazaBlaster(dt);
	actualizeazaMisiune(dt);
}

void renderScene()
{
	glm::mat4 view;
	if (modJucator) view = vedereJucator();
	else {
		view = myCamera.getViewMatrix();
		camJucPoz = glm::vec3(glm::inverse(view)[3]);
	}
	vedereCadru = view;

	// ---- pasul 1: harta de umbre ----
	if (iluminareOn && umbreOn) {
		glm::vec3 centru = modJucator ? jucPoz : camJucPoz;
		randeazaUmbre(centru, 0);  // UMBRE: detalii aproape de centru.
		randeazaUmbre(centru, 1);  // UMBRE: acoperim o zona mai mare cu a doua harta.
	}

	// ---- pasul 2: scena ----
	glm::vec3 culoareCeata(0.20f, 0.19f, 0.20f);  // CEATA: aceeasi culoare pentru fundal si obiectele aflate foarte departe.
	if (ceataOn) glClearColor(culoareCeata.r, culoareCeata.g, culoareCeata.b, 1.0f);
	else glClearColor(0.02f, 0.03f, 0.06f, 1.0f);   // noapte
	glViewport(0, 0, retina_width, retina_height);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	myCustomShader.useShaderProgram();
	GLuint p = myCustomShader.shaderProgram;
	glUniformMatrix4fv(glGetUniformLocation(p, "view"), 1, GL_FALSE, glm::value_ptr(view));
	glUniformMatrix4fv(glGetUniformLocation(p, "lightSpace0"), 1, GL_FALSE, glm::value_ptr(lightSpace[0]));  // UMBRE: shaderStart.vert transforma pozitia din lume in spatiul luminii.
	glUniformMatrix4fv(glGetUniformLocation(p, "lightSpace1"), 1, GL_FALSE, glm::value_ptr(lightSpace[1]));
	glUniform3fv(glGetUniformLocation(p, "pozCamera"), 1, glm::value_ptr(camJucPoz));  // LUMINA si CEATA: folosim ochiul camerei pentru reflexii si distanta pana la fragment.
	glUniform3fv(glGetUniformLocation(p, "dirLuna"), 1, glm::value_ptr(dirLuna));  // LUMINA: directia razelor lunii. Fragment shaderul ia sensul opus pentru L.
	glUniform3fv(glGetUniformLocation(p, "culoareLuna"), 1, glm::value_ptr(culoareLuna));
	glUniform3fv(glGetUniformLocation(p, "ambient"), 1, glm::value_ptr(luminaAmbient));
	setInt("iluminare", iluminareOn);
	setInt("umbre", umbreOn);
	setInt("ceata", ceataOn);  // CEATA: trimitem starea tastei F catre shaderStart.frag.
	glUniform1f(glGetUniformLocation(p, "densitateCeata"), 0.003f);  // CEATA (Lab 12): f = exp(-(d * densitate)^2). f este proportia culorii obiectului.
	glUniform3fv(glGetUniformLocation(p, "culoareCeata"), 1, glm::value_ptr(culoareCeata));
	setInt("lanterna", lanternaOn);
	glm::vec3 directiePrivire = -glm::vec3(glm::inverse(view)[2]);   // camera priveste pe -Z in coordonatele ei
	glUniform3fv(glGetUniformLocation(p, "lanternaDir"), 1, glm::value_ptr(directiePrivire));
	setInt("fixLumina", 0);
	setInt("usaClip", 0);
	glActiveTexture(GL_TEXTURE7);  // UMBRE: unitatea 7 pentru cantina, 5 si 6 pentru cele doua harti ale lunii.
	glBindTexture(GL_TEXTURE_2D, umbraTex[2]);
	glActiveTexture(GL_TEXTURE5);
	glBindTexture(GL_TEXTURE_2D, umbraTex[0]);
	glActiveTexture(GL_TEXTURE6);
	glBindTexture(GL_TEXTURE_2D, umbraTex[1]);
	setInt("shadowMap0", 5);
	setInt("shadowMap1", 6);
	glActiveTexture(GL_TEXTURE0);
	trimiteLumini(modJucator ? jucPoz : camJucPoz);  // LUMINA: trimitem pozitiile, culorile si razele lampilor selectate.

	setInt("flatShading", flatOn);

	shaderCurent = &myCustomShader;
	calculeazaPlane(projection * view);
	// CEATA: sarim peste skybox ca orizontul sa aiba aceeasi culoare ca ceata.
	if (!ceataOn) {
		mySkyBox.Draw(skyboxShader, view, projection);
		myCustomShader.useShaderProgram();
	}
	glPolygonMode(GL_FRONT_AND_BACK, modPoligon);   // solid / wireframe / puncte (tastele 1-3)
	glPointSize(2.0f);
	deseneazaScena(false);
	deseneazaGeamuri();   // transparentele la final, dupa tot ce e opac
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	deseneazaBlaster(view);
}

// Deseneaza lumea intre ultimii doi pasi ai simularii: f = 0 -> pasul vechi, f = 1 -> pasul nou.
// Punem starea interpolata doar cat dureaza desenul, apoi revenim la cea reala.
void deseneazaCadru(float f)
{
	const StareMiscare acum = stareaCurenta();
	const float unghi = jucUnghi;
	puneStarea(amestecaStari(stareVeche, acum, f));
	intarziereCadru = (1.0f - f) * (float)PAS_SIMULARE;
	jucUnghi -= rotireTaste * (1.0f - f);
	if (peSpeeder) {                       // mouse-ul roteste camera la fiecare cadru, deci si speeder-ul
		unghiSpeedere[speederAles] = jucUnghi;
		aseazaPeSa();
	}
	renderScene();
	jucUnghi = unghi;
	puneStarea(acum);
}

void cleanup() {
	glDeleteFramebuffers(3, umbraFBO);
	glDeleteTextures(3, umbraTex);

	glfwDestroyWindow(glWindow);
	glfwTerminate();
}

// fiecare obiect are folderul lui: objects/<nume>/<nume>.obj (+ .mtl, texturi, .blend)
void incarca(gps::Model3D& obiect, std::string nume) {
	obiect.LoadModel("objects/" + nume + "/" + nume + ".obj", "objects/" + nume + "/");
}

#include "proba.h"        // misiunea jucata automat, pentru verificare

// --proba [folder]: misiunea jucata automat de trei ori (proba.h); codul de iesire e 0 daca a mers
// --captura poza.png [secunde] [x y z rotire inclinare]; fara x y z, poza e din ochii jucatorului
bool citesteArgumente(int argc, const char* argv[]) {
	if (argc < 2) return true;
	if (std::string(argv[1]) == "--proba" && argc <= 3) {
		faraFereastra = probaPornita = true;
		if (argc == 3) probaFolder = std::filesystem::absolute(argv[2]).string();
		return true;
	}
	bool pozitie = argc == 9;
	if (std::string(argv[1]) != "--captura" || (argc != 3 && argc != 4 && !pozitie)) {
		fprintf(stderr, "Folosire: PGproject [--captura poza.png [secunde] [x y z rotire inclinare]] [--proba [folder]]\n");
		return false;
	}
	faraFereastra = true;
	capturaFisier = std::filesystem::absolute(argv[2]).string();   // inainte sa schimbam folderul curent
	if (argc >= 4) capturaSecunde = (float)atof(argv[3]);
	if (pozitie) {
		capturaCamera = true;
		glm::vec3 poz((float)atof(argv[4]), (float)atof(argv[5]), (float)atof(argv[6]));
		yaw = (float)atof(argv[7]);
		pitch = (float)atof(argv[8]);
		myCamera = gps::Camera(poz, poz + glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		myCamera.rotate(pitch, yaw);
	}
	return true;
}

int main(int argc, const char* argv[]) {

	if (!citesteArgumente(argc, argv)) return 1;
	if (!gasesteResursele()) {
		fprintf(stderr, "ERROR: nu gasesc folderele objects/ si shaders/\n");
		return 1;
	}

	if (!initOpenGLWindow()) {
		glfwTerminate();
		return 1;
	}

	glEnable(GL_DEPTH_TEST); 
	glDepthFunc(GL_LESS); 
	glEnable(GL_CULL_FACE); 
	glCullFace(GL_BACK); 
	glFrontFace(GL_CCW); 

	myCustomShader.loadShader("shaders/shaderStart.vert", "shaders/shaderStart.frag");
	shaderUmbra.loadShader("shaders/umbra.vert", "shaders/umbra.frag");
	// Laboratorul 10. Ordinea fetelor este +X, -X, +Y, -Y, +Z, -Z.
	skyboxShader.loadShader("shaders/skyboxShader.vert", "shaders/skyboxShader.frag");
	std::vector<const GLchar*> fete;
	fete.push_back("objects/skybox/right.png");
	fete.push_back("objects/skybox/left.png");
	fete.push_back("objects/skybox/top.png");
	fete.push_back("objects/skybox/bottom.png");
	fete.push_back("objects/skybox/back.png");
	fete.push_back("objects/skybox/front.png");
	mySkyBox.Load(fete);
	myCustomShader.useShaderProgram();
	initUmbre();
	for (int i = 0; i < NR_OASE; i++) oaseNeutre[i] = glm::mat4(1.0f);
	if (!hud.incarca("objects/font_hud/Rajdhani-SemiBold.ttf", "objects/font_hud/Rajdhani-Bold.ttf")) { cleanup(); return 1; }

	projection = glm::perspective(glm::radians(55.0f), (float)retina_width / (float)retina_height, 0.5f, 6000.0f);

	GLint projLoc = glGetUniformLocation(myCustomShader.shaderProgram, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));


	incarca(model1, "vader");
	incarca(model2, "death_star");
	incarca(model3, "star_destroyer");
	incarca(decor, "baza");   // baza imperiala (teren, ziduri, cladiri)
	// decorul interior al bazei
	incarca(lampaTavan, "lampa_tavan");
	incarca(panouButoaneA, "ds_buttonpanel_001_a");
	incarca(panouButoaneB, "ds_buttonpanel_001_b");
	// mobilierul bazei
	incarca(patSupraetajat, "pat_supraetajat");
	incarca(rastelArme, "rastel_e11");
	// armuraria mare
	incarca(panouPistoale, "panou_pistoale");
	incarca(rastelLansatoare, "rastel_lansatoare");
	incarca(tunEWeb, "tun_eweb");
	incarca(laziMunitie, "lazi_munitie");
	incarca(raftDetonatoare, "raft_detonatoare");
	incarca(masaArmurier, "masa_armurier");
	incarca(generatorPutere, "generator");
	incarca(consolaGenerator, "consola");
	incarca(tehnicianTastand, "tehnician_tastand");
	incarca(tehnicianStand, "tehnician_stand");
	incarca(thrawn, "thrawn");
	incarca(droidMedical, "droid_medical");
	incarca(rezervorBacta, "rezervor_bacta");
	incarca(patOperatie, "pat_operatie");
	incarca(masutaInstrumente, "masuta_instrumente");
	// ---- Tatooine: fiecare tip de obiect se incarca o singura data ----
	incarca(strazi, "strazi");
	incarca(fundal, "fundal");
	incarca(duneMici, "dune_mici");
	incarca(arcada, "arcada");
	incarca(casaCupola1, "casa1a");
	incarca(casaCupola2, "casa1b");
	incarca(casaDreptunghiulara, "casa2");
	incarca(casaMare, "casa3");
	incarca(turnRotund, "cilindru");
	incarca(coliba, "coliba");
	incarca(cort, "cort");
	incarca(hala, "hala");
	incarca(lazi, "lazi");
	incarca(cladireMare, "mare");
	incarca(rezervor, "rezervor");
	incarca(taraba, "taraba");
	incarca(turnPaza, "turn");
	incarca(vaporator, "vap");
	incarca(casaFerma, "casa_v2");
	incarca(cantina, "cantina");
	incarca(casaLars, "lars");
	incarca(sandcrawler, "sandcrawler");
	incarca(stalpElectric, "stalp");
	incarca(faleza, "faleza");
	incarca(piatraMare1, "piatra_mare1");
	incarca(piatraMare2, "piatra_mare2");
	incarca(piatraMare3, "piatra_mare3");
	incarca(piatraMedie1, "piatra_medie1");
	incarca(piatraMedie2, "piatra_medie2");
	incarca(piatraMedie3, "piatra_medie3");
	incarca(piatraMica1, "piatra_mica1");
	incarca(piatraMica2, "piatra_mica2");
	incarca(jawa, "jawa");
	incarca(tusken, "tusken");
	incarca(rodian, "rodian");
	incarca(twilekFemeie, "twilek_f");
	incarca(twilekBarbat, "twilek_m");
	incarca(eopie, "eopie");
	incarca(dewback, "dewback");
	incarca(droid, "droid");
	incarca(landspeeder, "x34");
	incarca(speederBike, "speeder");
	incarca(atst, "atst");
	incarca(transportTrupe, "transport");
	incarca(rodianSezand, "rodian_sezand");
	incarca(twilekFemeieSezand, "twilek_f_sezand");
	incarca(twilekBarbatSezand, "twilek_m_sezand");
	incarca(paharCantina, "pahar");   // vasul din piata
	incarca(canaCantina, "cana_cantina");   // canile din cantina (scoase din cantina.obj)
	incarca(trooper, "stormtrooper");   // stormtrooper SWBF2 cu E-11
	incarca(mainiFPS, "maini_fps");
	incarca(trooperFaraArma, "stormtrooper_fara_arma");
	incarca(puscaSpate, "pusca_spate");
	incarca(tie, "tie_fighter");
	incarca(manerSaber, "maner");
	incarca(starkiller, "starkiller");
	incarca(saberCore, "saber_core");
	incarca(saberGlow, "saber_glow");
	incarca(usaStanga, "usa_st");     // usa imperiala animata: jumatatea stanga
	incarca(usaDreapta, "usa_dr");    // si jumatatea dreapta
	incarca(geam, "geam");
	incarca(releu, "releu");
	releuAntena.LoadModel("objects/releu/releu_antena.obj", "objects/releu/");
	releuMemorie.LoadModel("objects/releu/releu_memorie.obj", "objects/releu/");
	releuRosu.LoadModel("objects/releu/releu_lumina_rosu.obj", "objects/releu/");
	releuAlbastru.LoadModel("objects/releu/releu_lumina_albastru.obj", "objects/releu/");
	incarca(rucsacCurier, "curier_rucsac");
	incarca(canatStanga, "usa_tatooine_st");    // usa dubla din sat: canatul stang
	incarca(canatDreapta, "usa_tatooine_dr");   // si cel drept
	incarca(golUsa, "gol_usa");             // golul negru din spatele ei

	// lumea fizica (coliziuni) + jucatorul pus pe sol
	initUmbreCantina();  // UMBRE: cantina este deja incarcata, deci putem genera atlasul static.
	construiesteLumea();
	if (capturaFisier.empty()) schimbaStarea(MENIU);
	else {                                  // poza: explorare, fara meniu si fara HUD
		incepeRunda(false);
		modJucator = !capturaCamera;
		schimbaStarea(IN_JOC);
	}

	double acumulat = 0.0;                  // timp trecut, inca nesimulat
	double previousFrame = glfwGetTime();

	while (!glfwWindowShouldClose(glWindow)) {
		// Citim comenzile chiar inainte sa miscam camera.
		glfwPollEvents();
		double now = glfwGetTime();
		// Un cadru lent (ex. la F11) nu trebuie sa arunce camera cativa metri.
		frameTime = std::min(now - previousFrame, 0.05);
		previousFrame = now;
		if (faraFereastra) frameTime = 1.0 / 60.0;   // aceeasi poza de fiecare data, oricat de rapid e PC-ul

		if (retina_width == 0 || retina_height == 0) {
			glfwWaitEvents();
			previousFrame = glfwGetTime();
			continue;
		}

		if (probaPornita) pasProba();        // apasa tastele in locul jucatorului
		timpEcran += (float)frameTime;
		// in pauza si la rezultat lumea sta pe loc; in spatele meniului de start merge mai departe
		if (stareJoc == IN_JOC || stareJoc == MENIU)
			for (acumulat += frameTime; acumulat >= PAS_SIMULARE; acumulat -= PAS_SIMULARE)
				actualizeazaJoc((float)PAS_SIMULARE);
		if (stareJoc == MENIU) cameraMeniului();
		processMovement();   // camera libera se misca la fiecare cadru
		deseneazaCadru((float)(acumulat / PAS_SIMULARE));
		if (capturaFisier.empty()) deseneazaInterfata();
		if (probaPornita) pozaProbei();

		if (!capturaFisier.empty() && timpJoc >= capturaSecunde) {
			bool ok = salveazaCadrul(capturaFisier, retina_width, retina_height);
			printf("%s %s\n", ok ? "Poza salvata:" : "ERROR: nu pot scrie", capturaFisier.c_str());
			glfwSetWindowShouldClose(glWindow, GL_TRUE);
		}

		glfwSwapBuffers(glWindow);
	}

	cleanup();

	return probaPornita ? rezultatProba : 0;
}
