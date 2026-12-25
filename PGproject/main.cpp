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
#include "tatooine.h"
#include "animatie.h"
#include "lume.h"
#include "Resurse.hpp"
#include "Captura.hpp"
#include "Hud.hpp"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <filesystem>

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

gps::Model3D strazi;
gps::Model3D fundal;
gps::Model3D duneMici;
gps::Model3D arcada;
gps::Model3D casaCupola1;
gps::Model3D casaCupola2;
gps::Model3D casaDreptunghiulara;
gps::Model3D casaMare;
gps::Model3D turnRotund;
gps::Model3D coliba;
gps::Model3D cort;
gps::Model3D hala;
gps::Model3D lazi;
gps::Model3D cladireMare;
gps::Model3D rezervor;
gps::Model3D taraba;
gps::Model3D turnPaza;
gps::Model3D vaporator;
gps::Model3D casaFerma;
gps::Model3D cantina;
gps::Model3D casaLars;
gps::Model3D sandcrawler;
gps::Model3D stalpElectric;
gps::Model3D faleza;
gps::Model3D piatraMare1;
gps::Model3D piatraMare2;
gps::Model3D piatraMare3;
gps::Model3D piatraMedie1;
gps::Model3D piatraMedie2;
gps::Model3D piatraMedie3;
gps::Model3D piatraMica1;
gps::Model3D piatraMica2;
gps::Model3D jawa;
gps::Model3D tusken;
gps::Model3D rodian;
gps::Model3D twilekFemeie;
gps::Model3D twilekBarbat;
gps::Model3D eopie;
gps::Model3D dewback;
gps::Model3D droid;
gps::Model3D landspeeder;
gps::Model3D speederBike;
gps::Model3D atst;
gps::Model3D transportTrupe;
gps::Model3D rodianSezand;
gps::Model3D twilekFemeieSezand;
gps::Model3D twilekBarbatSezand;
gps::Model3D paharCantina;
gps::Model3D canaCantina;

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

gps::Model3D lampaTavan;
gps::Model3D panouButoaneA;
gps::Model3D panouButoaneB;
gps::Model3D patSupraetajat;
gps::Model3D rastelArme;
gps::Model3D panouPistoale;
gps::Model3D rastelLansatoare;
gps::Model3D tunEWeb;
gps::Model3D laziMunitie;
gps::Model3D raftDetonatoare;
gps::Model3D masaArmurier;
gps::Model3D generatorPutere;
gps::Model3D consolaGenerator;
gps::Model3D tehnicianTastand;
gps::Model3D tehnicianStand;
gps::Model3D thrawn;
gps::Model3D droidMedical;
gps::Model3D rezervorBacta;
gps::Model3D patOperatie;
gps::Model3D masutaInstrumente;
gps::Model3D trooper;
gps::Model3D mainiFPS;
gps::Model3D trooperFaraArma;
gps::Model3D puscaSpate;
gps::Model3D tie;
gps::Model3D starkiller;
gps::Model3D saberCore;
gps::Model3D saberGlow;
gps::Model3D manerSaber;

glm::vec3 vaderPosition(0.0f, 0.0f, 0.0f);

float timpDuel = 0.0f;
double frameTime = 0.0;

gps::Shader shaderUmbra;
gps::Shader* shaderCurent = &myCustomShader;
gps::Model3D usaStanga, usaDreapta;

Lume lume;
bool colectezLume = false;

bool iluminareOn = true;
bool umbreOn = true;
bool ceataOn = false;
bool sincronizare = false;
bool sabiiOn = true;
bool lanternaOn = false;
glm::vec3 dirLuna = glm::normalize(glm::vec3(0.45f, -0.78f, 0.45f));
glm::vec3 culoareLuna(0.62f, 0.68f, 0.85f);
glm::vec3 luminaAmbient(0.46f, 0.48f, 0.56f);
const int UMBRA_REZ[2] = { 2048, 4096 };
const float UMBRA_RAZA[2] = { 60.0f, 420.0f };
GLuint umbraFBO[3] = {}, umbraTex[3] = {};
glm::mat4 vedereLampi[8];
glm::mat4 lightSpace[2] = { glm::mat4(1.0f), glm::mat4(1.0f) };

bool modJucator = true;
glm::vec3 jucPoz(345.0f, 0.0f, -330.0f);
float jucUnghi = -90.0f;
float jucPitch = -12.0f;
float jucFaza = 0.0f;
float jucMers = 0.0f;
float jucVy = 0.0f;
bool jucAlearga = false;
const float JUC_SCALA = 0.33f;
const float JUC_RAZA = 1.3f;
const float JUC_OCHI = 5.4f;
const float JUC_VITEZA = 10.0f, JUC_VITEZA_MISIUNE = 24.0f, JUC_VITEZA_EXPLORARE = 55.0f;
glm::vec3 camJucPoz(0.0f), camJucDir(0.0f, 0.0f, -1.0f);

const int NR_SPEEDERE = 2;
const glm::vec3 SPEEDERE_START[NR_SPEEDERE] = { glm::vec3(345.0f, 1.10f, -300.0f), glm::vec3(345.0f, 1.10f, -362.0f) };
glm::vec3 speedere[NR_SPEEDERE] = { SPEEDERE_START[0], SPEEDERE_START[1] };
float unghiSpeedere[NR_SPEEDERE] = { 90.0f, 90.0f };
int speederAles = 0;
float speederViteza = 0.0f;
bool peSpeeder = false;
const float SPEEDER_PLUTIRE = 1.1f;
const float SPEEDER_VITEZA = 70.0f, SPEEDER_TURBO = 130.0f;
const glm::vec3 SPEEDER_SA(0.0f, 2.25f, -2.3f);
const float JUC_SOLD = 3.04f;

const double PAS_SIMULARE = 1.0 / 120.0;
double timpJoc = 0.0;
float ochiCurent = JUC_OCHI;
float rotireTaste = 0.0f;
float intarziereCadru = 0.0f;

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

std::string capturaFisier;
float capturaSecunde = 1.0f;
bool capturaCamera = false, furtunaDeLaInceput = false;
bool faraFereastra = false;

#include "joc.h"

float usaDeschidere[NR_USI_IMPERIALE];
bool usaDeschisa[NR_USI_IMPERIALE];
gps::Model3D geam;
gps::Model3D canatStanga, canatDreapta, golUsa;
const float GROSIME_USA_SAT = 0.3f;
float usaSatDeschidere[NR_USI_SAT];
bool usaSatDeschisa[NR_USI_SAT];
bool usaSatCeruta[NR_USI_SAT];

glm::mat4 oaseNeutre[NR_OASE];
bool pasUmbraActiv = false;
glm::mat4 projection(1.0f);
glm::vec4 plane[6];

GLenum modPoligon = GL_FILL;
bool flatOn = false;

glm::vec3 dsPozitie(0.0f);
float dsUnghi = 0.0f;
float dsScala = 1.0f;

struct PunctTur { glm::vec3 poz, tinta; };
const PunctTur turCamera[] = {
	{ glm::vec3( 900.0f,  80.0f, -100.0f), glm::vec3( 600.0f, 10.0f, -300.0f) },
	{ glm::vec3( 650.0f,  30.0f, -260.0f), glm::vec3( 540.0f,  5.0f, -370.0f) },
	{ glm::vec3( 450.0f,  40.0f, -280.0f), glm::vec3( 358.0f,  5.0f, -330.0f) },
	{ glm::vec3( 250.0f, 110.0f, -420.0f), glm::vec3(   0.0f, 20.0f, -680.0f) },
	{ glm::vec3(   0.0f, 160.0f, -480.0f), glm::vec3(   0.0f, 30.0f, -720.0f) },
	{ glm::vec3(-250.0f, 150.0f, -500.0f), glm::vec3(-300.0f, 30.0f, -680.0f) },
	{ glm::vec3( 900.0f,  80.0f, -100.0f), glm::vec3( 600.0f, 10.0f, -300.0f) },
};
const int NR_PUNCTE_TUR = sizeof(turCamera) / sizeof(turCamera[0]);
const float SECUNDE_PE_BUCATA = 8.0f;
bool turOn = false;
float turTimp = 0.0f;

bool focCerut = false;
bool poateTrage() { return stareJoc == IN_JOC && controlJucator() && !peSpeeder && !turOn; }

void butonMouse(GLFWwindow*, int buton, int actiune, int) {
	if (buton != GLFW_MOUSE_BUTTON_LEFT || actiune != GLFW_PRESS) return;
	if (stareJoc != IN_JOC) clickInMeniu();
	else if (dialog) avanseazaDialogul();
	else if (poateTrage()) focCerut = true;
}

float yaw = -90.0f;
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

int usaApropiata(bool* inFata = nullptr);
int speederApropiat();
void coboaraDePeSpeeder();

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {
	if (key >= 0 && key < 1024) {
		if (action == GLFW_PRESS) pressedKeys[key] = true;
		else if (action == GLFW_RELEASE) pressedKeys[key] = false;
	}
	if (action != GLFW_PRESS) return;

	if (key == GLFW_KEY_F11) {
		static int winX = 100, winY = 100, winW = 800, winH = 600;
		if (glfwGetWindowMonitor(window) == NULL) {
			glfwGetWindowPos(window, &winX, &winY);
			glfwGetWindowSize(window, &winW, &winH);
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
		glfwSwapInterval(sincronizare ? 1 : 0);
	}
	if (key == GLFW_KEY_V) {
		sincronizare = !sincronizare;
		glfwSwapInterval(sincronizare ? 1 : 0);
	}

	if (stareJoc != IN_JOC) { tastaInMeniu(key); return; }
	if (key == GLFW_KEY_ESCAPE) { schimbaStarea(PAUZA); return; }
	if (dialog) {
		if (key == GLFW_KEY_E || key == GLFW_KEY_ENTER) avanseazaDialogul();
		return;
	}

	if (!viata.inViata()) return;
	if (key == GLFW_KEY_E) apasaE();
	if (key == GLFW_KEY_B && modJucator && !modAparare) {
		if (peSpeeder) coboaraDePeSpeeder();
		else {
			int i = speederApropiat();
			if (i >= 0) {
				speederAles = i;
				peSpeeder = true;
				lanternaOn = false;
				jucUnghi = unghiSpeedere[i];
				jucVy = 0.0f;
			}
		}
	}
	if (key == GLFW_KEY_SPACE && modJucator && !turOn && !peSpeeder && jucVy == 0.0f
		&& fabsf(jucPoz.y - lume.inaltimeSol(jucPoz.x, jucPoz.z, jucPoz.y + 0.1f, -1e9f)) < 0.1f) jucVy = 22.0f;
	if (key == GLFW_KEY_T && !peSpeeder) lanternaOn = !lanternaOn;

	if (modAparare) { tastaInAparare(key); return; }
	if (modMisiune) return;

	if (key == GLFW_KEY_Q) {
		modJucator = !modJucator;
		turOn = false;
		if (!modJucator) {
			myCamera = gps::Camera(camJucPoz, camJucPoz + camJucDir, glm::vec3(0.0f, 1.0f, 0.0f));
			yaw = glm::degrees(atan2f(camJucDir.z, camJucDir.x));
			pitch = glm::degrees(asinf(camJucDir.y));
		}
	}
	if (key == GLFW_KEY_U) umbreOn = !umbreOn;
	if (key == GLFW_KEY_F) ceataOn = !ceataOn;
	if (key == GLFW_KEY_G) furtunaOn = !furtunaOn;
	if (key == GLFW_KEY_H) stralucireOn = !stralucireOn;
	if (key == GLFW_KEY_I) iluminareOn = !iluminareOn;
	if (key == GLFW_KEY_R) { dsPozitie = glm::vec3(0.0f); dsUnghi = 0.0f; dsScala = 1.0f; }

	if (key == GLFW_KEY_1) modPoligon = GL_FILL;
	if (key == GLFW_KEY_2) modPoligon = GL_LINE;
	if (key == GLFW_KEY_3) modPoligon = GL_POINT;
	if (key == GLFW_KEY_4) flatOn = !flatOn;
	if (key == GLFW_KEY_C) {
		turOn = !turOn;
		turTimp = 0.0f;
		modJucator = false;
	}

	if (key == GLFW_KEY_TAB) { timpDuel = 0.0f; sabiiOn = true; stareVeche = stareaCurenta(); }
	if (key == GLFW_KEY_L) sabiiOn = !sabiiOn;
	if (key == GLFW_KEY_P) {
		glm::vec3 dir = modJucator ? camJucDir : -glm::vec3(glm::inverse(myCamera.getViewMatrix())[2]);
		char titlu[180];
		snprintf(titlu, sizeof(titlu), "Player %.1f %.1f %.1f | Camera %.1f %.1f %.1f | Direction %.2f %.2f %.2f",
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
	float dt = (float)frameTime;
	if (stareJoc != IN_JOC) return;
	if (modJucator) return;

	if (turOn) {
		turTimp += dt;
		int i = (int)(turTimp / SECUNDE_PE_BUCATA);
		
		if (i >= NR_PUNCTE_TUR - 1) { 
			turTimp = 0.0f; i = 0; 
		}    

		float f = turTimp / SECUNDE_PE_BUCATA - i;

		glm::vec3 poz = glm::mix(turCamera[i].poz, turCamera[i + 1].poz, f);
		glm::vec3 tinta = glm::mix(turCamera[i].tinta, turCamera[i + 1].tinta, f);

		myCamera = gps::Camera(poz, tinta, glm::vec3(0.0f, 1.0f, 0.0f));

		glm::vec3 dir = glm::normalize(tinta - poz);
		yaw = glm::degrees(atan2f(dir.z, dir.x));
		pitch = glm::degrees(asinf(dir.y));
		return;
	}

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

void focusFereastra(GLFWwindow*, int are);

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

	if (faraFereastra) {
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

	glfwSwapInterval(0);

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

void setInt(const char* nume, int v) { glUniform1i(glGetUniformLocation(shaderCurent->shaderProgram, nume), v); }

glm::mat4 pozitie(float x, float y, float z, float unghi) {
	glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, z));
	return glm::rotate(m, glm::radians(unghi), glm::vec3(0.0f, 1.0f, 0.0f));
}

void adaugaCutie(gps::Model3D& obiect, const glm::mat4& m) {
	glm::vec3 a = obiect.minim, b = obiect.maxim;
	glm::vec3 c[8];

	for (int i = 0; i < 8; i++) 
		c[i] = glm::vec3(m * glm::vec4((i & 1) ? b.x : a.x, (i & 2) ? b.y : a.y, (i & 4) ? b.z : a.z, 1.0f));

	int f[12][3] = { {0,1,3},{0,3,2},{4,6,7},{4,7,5},{0,4,5},{0,5,1},{2,3,7},{2,7,6},{0,2,6},{0,6,4},{1,5,7},{1,7,3} };
	for (int i = 0; i < 12; i++) 
		for (int j = 0; j < 3; j++) 
			lume.tri.push_back(c[f[i][j]]);
}

glm::vec3 culoareaCetii() { return glm::mix(glm::vec3(0.20f, 0.19f, 0.20f), CULOARE_FURTUNA, furtuna.tarie()); }

void calculeazaPlane(const glm::mat4& matrice) {
	glm::mat4 rand = glm::transpose(matrice);
	for (int i = 0; i < 3; i++) {
		plane[2*i] = rand[3] + rand[i];
		plane[2*i+1] = rand[3] - rand[i];
	}
	for (int i = 0; i < 6; i++) plane[i] /= glm::length(glm::vec3(plane[i]));
}

bool vizibil(const gps::Model3D& obiect, const glm::mat4& m) {
	if (&obiect == &decor || &obiect == &strazi || &obiect == &fundal ||
		&obiect == &duneMici) return true;

	glm::vec3 mijloc = (obiect.minim + obiect.maxim) * 0.5f;
	glm::vec4 centru = m * glm::vec4(mijloc, 1.0f);
	glm::vec3 scala(glm::length(m[0]), glm::length(m[1]), glm::length(m[2]));
	float raza = glm::length(scala * (obiect.maxim - mijloc));
	if (!pasUmbraActiv && raza < 15.0f && &obiect != &usaStanga && &obiect != &usaDreapta &&
		&obiect != &canatStanga && &obiect != &canatDreapta && &obiect != &golUsa && glm::distance(glm::vec3(centru), camJucPoz) > 400.0f + raza) {
		return false;
	}

	if (obiect.areSchelet()) raza *= 1.4f;
	for (int i = 0; i < 6; i++)
		if (glm::dot(plane[i], centru) < -raza) return false;
	return true;
}

void deseneaza(gps::Model3D& obiect, const glm::mat4& m, bool doarCutie = false) {
	if (colectezLume) { if (doarCutie) adaugaCutie(obiect, m); else obiect.adaugaTriunghiuri(m, lume.tri); return; }
	if (!vizibil(obiect, m)) return;
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(m));
	obiect.Draw(*shaderCurent, pasUmbraActiv);
}

void setFloat(const char* nume, float v) { glUniform1f(glGetUniformLocation(shaderCurent->shaderProgram, nume), v); }
void setVec3(const char* nume, glm::vec3 v) { glUniform3fv(glGetUniformLocation(shaderCurent->shaderProgram, nume), 1, glm::value_ptr(v)); }

void deseneazaLuminos(gps::Model3D& obiect, const glm::mat4& m, float tarie = 1.0f) {
	setInt("fixLumina", 1);
	setFloat("stralucire", tarie);
	deseneaza(obiect, m);
	setInt("fixLumina", 0);
	setFloat("stralucire", 1.0f);
}

void adaugaCilindruPersonaj(gps::Model3D& obiect, const glm::mat4& m) {
	glm::vec3 c = glm::vec3(m * glm::vec4((obiect.minim + obiect.maxim) * 0.5f, 1.0f));
	float scala = glm::length(glm::vec3(m[0]));
	glm::vec3 d = (obiect.maxim - obiect.minim) * scala;
	float y0 = m[3][1] + obiect.minim.y * scala;
	lume.adaugaCilindru(c.x, c.z, 0.35f * std::max(d.x, d.z), y0, y0 + d.y);
}

void deseneazaPersonajFix(gps::Model3D& obiect, const glm::mat4& m) {
	if (colectezLume) adaugaCilindruPersonaj(obiect, m);
	else deseneaza(obiect, m);
}

void trimiteOase(const glm::mat4* oase) {
	glUniformMatrix4fv(glGetUniformLocation(shaderCurent->shaderProgram, "oase"), NR_OASE, GL_FALSE, glm::value_ptr(oase[0]));
}

void deseneazaPersonaj(gps::Model3D& obiect, const glm::mat4& m, const glm::mat4* oase, bool staticInLume) {
	if (colectezLume) { if (staticInLume) adaugaCilindruPersonaj(obiect, m); return; }
	trimiteOase(oase);
	deseneaza(obiect, m);
}

bool estePersonaj(int tip) {
	return tip == JAWA || tip == TUSKEN || tip == RODIAN || tip == TWILEK_F || tip == TWILEK_M || tip == EOPIE || tip == DEWBACK ||
		tip == DROID || tip == RODIAN_SEZAND || tip == TWILEK_F_SEZAND || tip == TWILEK_M_SEZAND;
}

#include "piete.h"
bool animalMergator(const Plasare& p);

void deseneazaPlasari(const Plasare* plasari, int numar)
{
	for (int i = 0; i < numar; i++) {
		if (mutatLaPiata(plasari[i])) continue;
		if (animalMergator(plasari[i])) continue;
		glm::mat4 m = pozitie(plasari[i].x, plasari[i].y, plasari[i].z, plasari[i].unghi);
		int tip = plasari[i].tip;
		if (colectezLume && estePersonaj(tip)) { adaugaCilindruPersonaj(*modeleTatooine[tip], m); continue; }
		if (modeleTatooine[tip]->areSchelet() && !colectezLume) {
			if (tip == JAWA || tip == RODIAN || tip == TWILEK_F || tip == TWILEK_M) {
				Poza p;
				aplicaVorbit(p, (float)timpJoc, plasari[i].x * 0.37f + plasari[i].z * 0.61f);
				glm::mat4 oase[NR_OASE];
				calculeazaOase(*modeleTatooine[tip], p, oase);
				trimiteOase(oase);
			}
			else
				trimiteOase(oaseNeutre);
		}
		bool cutie = tip == VAPORATOR || tip == LAZI || tip == STALP || tip == X34 || tip == SPEEDER || tip == ATST || tip == TRANSPORT || tip == REZERVOR;
		bool ambeleFete = tip == CANTINA && !pasUmbraActiv && !colectezLume;
		if (ambeleFete) glDisable(GL_CULL_FACE);
		deseneaza(*modeleTatooine[tip], m, cutie);
		if (ambeleFete) glEnable(GL_CULL_FACE);
	}
	if (!colectezLume) trimiteOase(oaseNeutre);
}

#include "cetateni.h"
#include "patrule.h"
#include "animale.h"

glm::vec3 palmaAsezat(int tip) {
	if (tip == TWILEK_F_SEZAND) return glm::vec3(-1.03f, 1.63f, 1.35f);
	if (tip == TWILEK_M_SEZAND) return glm::vec3(-1.08f, 1.45f, 1.38f);
	return glm::vec3(-1.07f, 1.42f, 1.38f);
}

void deseneazaClientiCantina() {
	float timp = (float)timpJoc;
	for (int i = 0; i < NR_CLIENTI_CANTINA; i++) {
		const Plasare& c = clientiCantina[i];
		gps::Model3D& m = *modeleTatooine[c.tip];
		glm::mat4 model = pozitie(c.x, c.y, c.z, c.unghi);
		if (c.tip == JAWA) {
			model = glm::translate(model, glm::vec3(0, 0, -0.36f));
			model = glm::scale(model, glm::vec3(1.16f));
		}
		if (colectezLume) { adaugaCilindruPersonaj(m, model); continue; }
		Poza p;
		glm::mat4 oase[NR_OASE];
		if (c.tip == JAWA) {
			aplicaMainiPeTejghea(p, timp, i * 2.7f);
			calculeazaOase(m, p, oase);
			deseneazaPersonaj(m, model, oase, false);
			continue;
		}
		bool dreapta = (i % 3 != 1);
		float perioada = 13.0f + 9.0f * fmodf(i * 0.618f, 1.0f);
		float c0 = fmodf(timp + i * 3.7f, perioada);
		float f = glm::clamp(std::min(c0 / 2.0f, (6.5f - c0) / 2.0f), 0.0f, 1.0f);
		f = f * f * (3.0f - 2.0f * f);
		float sorb = (c0 > 2.0f && c0 < 4.5f) ? sinf((c0 - 2.0f) / 2.5f * PI_F) : 0.0f;
		float bratJos = (c.tip == TWILEK_F_SEZAND) ? 14.0f : 6.0f;
		aplicaBaut(p, f, sorb, dreapta, bratJos);
		p.rot[OS_CAP].y += 12.0f * sinf(timp * 0.3f + i * 1.7f) * (1.0f - f);
		calculeazaOase(m, p, oase);
		deseneazaPersonaj(m, model, oase, false);
		int antebrat = dreapta ? OS_ANTEBRAT_DR : OS_ANTEBRAT_ST;
		glm::vec3 inPalma = palmaAsezat(c.tip) + glm::vec3(0.09f, 0.13f, -0.04f);
		if (!dreapta) inPalma.x = -inPalma.x;
		glm::vec3 palma = glm::vec3(model * oase[antebrat] * glm::vec4(inPalma, 1.0f));
		glm::mat4 cana = pozitie(palma.x, palma.y, palma.z, c.unghi);
		cana = glm::rotate(cana, glm::radians(-35.0f * sorb), glm::vec3(1.0f, 0.0f, 0.0f));
		deseneaza(canaCantina, cana);
	}
}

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

void deseneazaTehnicianTastand(const glm::mat4& model, int nr) {
	Poza p;
	aplicaTastare(p, (float)timpJoc + nr * 0.7f);
	glm::mat4 oase[NR_OASE];
	calculeazaOase(tehnicianTastand, p, oase);
	deseneazaPersonaj(tehnicianTastand, model, oase, false);
}

glm::mat4 matriceUsa(int i) {
	const UsaImperiala& u = usiImperiale[i];
	glm::mat4 m = pozitie(u.x, u.y, u.z, u.unghi);
	return glm::scale(m, glm::vec3(u.latime, u.inaltime, u.grosime));
}

void deseneazaUsi() {
	if (colectezLume) return;
	for (int i = 0; i < NR_USI_IMPERIALE; i++) {
		glm::mat4 m = matriceUsa(i);
		float d = usaDeschidere[i] * 0.5f;
		setInt("usaClip", 1);
		glUniformMatrix4fv(glGetUniformLocation(shaderCurent->shaderProgram, "usaInv"), 1, GL_FALSE, glm::value_ptr(glm::inverse(m)));
		if (d < 0.5f) {
			deseneaza(usaStanga, m * glm::translate(glm::mat4(1.0f), glm::vec3(-d, 0.0f, 0.0f)));
			deseneaza(usaDreapta, m * glm::translate(glm::mat4(1.0f), glm::vec3(d, 0.0f, 0.0f)));
		}
		setInt("usaClip", 0);
	}
}

glm::mat4 pozitieUsaSat(int i) {
	const UsaSat& u = usiSat[i];
	glm::mat4 m = pozitie(u.x, u.y, u.z, u.unghi);
	return glm::rotate(m, glm::radians(u.inclinare), glm::vec3(1.0f, 0.0f, 0.0f));
}

const float UNGHI_CANAT_DESCHIS = 100.0f;

glm::mat4 matriceCanat(int i, bool dreapta) {
	const UsaSat& u = usiSat[i];
	const float parte = dreapta ? 1.0f : -1.0f;
	glm::mat4 m = glm::translate(pozitieUsaSat(i), glm::vec3(parte * u.latime * 0.5f, 0.0f, 0.0f));
	m = glm::rotate(m, glm::radians(parte * UNGHI_CANAT_DESCHIS * usaSatDeschidere[i]), glm::vec3(0.0f, 1.0f, 0.0f));
	m = glm::translate(m, glm::vec3(-parte * u.latime * 0.25f, 0.0f, 0.0f));
	return glm::scale(m, glm::vec3(u.latime * 0.5f, u.inaltime, GROSIME_USA_SAT));
}

void deseneazaUsiSat() {
	for (int i = 0; i < NR_USI_SAT; i++) {
		const UsaSat& u = usiSat[i];
		glm::mat4 baza = pozitieUsaSat(i);
		glm::mat4 m = glm::scale(baza, glm::vec3(u.latime, u.inaltime, GROSIME_USA_SAT));
		if (u.gol) deseneaza(golUsa, m * glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -0.6f)));
		if (colectezLume) continue;
		deseneaza(canatStanga, matriceCanat(i, false));
		deseneaza(canatDreapta, matriceCanat(i, true));
	}
}

void deseneazaGeamuri() {
	if (!colectezLume) {
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glDepthMask(GL_FALSE);
		glDisable(GL_CULL_FACE);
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

Poza pozaJucator() {
	Poza p;
	float ampl = jucAlearga ? 38.0f : 24.0f;
	aplicaMers(p, jucFaza, jucMers, ampl, 0.0f, 0.35f);
	glm::vec3 umeri = (trooper.osPivot.size() > OS_BRAT_DR) ? (trooper.osPivot[OS_BRAT_ST] + trooper.osPivot[OS_BRAT_DR]) * 0.5f : glm::vec3(0.0f);
	p.brate = rotatieInJur(umeri, 2.5f * jucMers * sinf(2.0f * jucFaza), glm::vec3(1.0f, 0.0f, 0.0f));
	if (peSpeeder) {
		p.rot[OS_COAPSA_ST].x -= 80.0f;
		p.rot[OS_COAPSA_DR].x -= 80.0f;
		p.rot[OS_GAMBA_ST].x += 75.0f;
		p.rot[OS_GAMBA_DR].x += 75.0f;
		p.rot[OS_BRAT_ST] += glm::vec3(-23.8f, 8.1f, 8.1f);
		p.rot[OS_ANTEBRAT_ST] += glm::vec3(-10.3f, 23.0f, 0.0f);
		p.rot[OS_BRAT_DR] += glm::vec3(-23.8f, -8.1f, -8.1f);
		p.rot[OS_ANTEBRAT_DR] += glm::vec3(-10.3f, -23.0f, 0.0f);
	}
	return p;
}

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

glm::mat4 aliniaza(glm::vec3 a, glm::vec3 b) {
	a = glm::normalize(a);
	b = glm::normalize(b);
	glm::vec3 axa = glm::cross(a, b);
	if (glm::length(axa) < 0.0001f) return glm::mat4(1);
	float unghi = acosf(glm::clamp(glm::dot(a, b), -1.0f, 1.0f));
	return glm::rotate(glm::mat4(1), unghi, glm::normalize(axa));
}

bool inCantina(const glm::vec3& p) {
	return p.x > 484.0f && p.x < 576.0f && p.z > -401.0f && (p.z < -345.0f ||
		(p.z < -341.0f && p.x > 485.0f && p.x < 495.0f)) && p.y < 8.0f;
}

void coboaraDePeSpeeder() {
	peSpeeder = false;
	speederViteza = 0.0f;
	float u = glm::radians(unghiSpeedere[speederAles]);
	jucPoz = speedere[speederAles] + glm::vec3(-cosf(u), 0.0f, sinf(u)) * 3.5f;
	stareVeche = stareaCurenta();
}

#include "lupta.h"
#include "aparare.h"
#include "sunete.h"

float etapa(float inceput, float sfarsit) {
	float u = glm::clamp((timpDuel - inceput) / (sfarsit - inceput), 0.f, 1.f);
	return u*u*(3.f - 2.f*u);
}

struct CadruDuel {
	float timp, distanta, sold, trunchi, cap, coapsaSt, gambaSt, coapsaDr, gambaDr;
};

float vitezaDuel(float a, float b) {
	if (a*b <= 0) return 0;
	return 2*a*b/(a+b);
}

CadruDuel miscareStarkiller() {
	static const float cadre[][9] = {
		{5.45f,0,3.55f,4,0, 0,0, 0,0},
		{5.60f,.42f,3.48f,-24,14, -12,12, -24,9},
		{5.88f,3.65f,3.82f,-51,20, -32,8, -61,-20},
		{6.12f,6.12f,2.81f,-63,24, -48,-20, -77,-33},
		{6.32f,7.36f,.56f,-81,22, -106,-76, -109,-76},
		{6.44f,7.64f,.60f,-92,10, -110,-69, -117,-86},
		{6.72f,7.91f,.57f,-89,5, -96,-81, -99,-79},
		{7.10f,7.91f,.57f,-89,5, -96,-81, -99,-79},
		{7.54f,7.75f,.63f,-37,28, -113,-46, -119,-31},
		{7.98f,7.34f,.78f,15,12, -118,-17, -121,-10},
		{8.38f,6.32f,1.98f,46,3, -82,22, -87,10},
		{8.78f,5.46f,3.24f,26,-6, -37,23, -35,12},
		{9.12f,5.07f,3.55f,3,0, 0,0, 0,0},
		{9.37f,5.07f,3.55f,3,0, 0,0, 0,0},
		{9.74f,5.43f,3.31f,12,-5, 6,38, -27,12},
		{10.22f,6.21f,2.11f,18,0, 5,94, -79,3},
		{10.65f,6.21f,2.11f,22,28, 5,94, -79,3}
	};
	const int n = sizeof(cadre) / sizeof(cadre[0]);
	int i = 1;
	while (i+1 < n && timpDuel > cadre[i][0]) i++;
	int a = i-1, b = i, inainte = i>1 ? i-2 : 0, dupa = i+1 < n ? i+1 : i;
	float dt = cadre[b][0]-cadre[a][0];
	float u = glm::clamp((timpDuel-cadre[a][0])/dt,0.f,1.f);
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
		m = glm::rotate(m, glm::radians(-90.0f), glm::vec3(0,1,0));
		if (vader) m = glm::scale(m, glm::vec3(2));
		if (colectezLume) {
			if (vader) lume.adaugaCilindru(loc.x, loc.z, 1.45f, loc.y, loc.y + 8.f);
			continue;
		}
		
		Poza p;
		p.rot[OS_CORP].x = semn * (4 + 3*pas);
		if (vader) {
			p.rot[OS_CAP].y = 17*forta;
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
		glm::vec3 directie = tinta - centru;
		directie.x = -semn * std::max(.45f,-semn*directie.x);
		directie = glm::mix(glm::normalize(directie), glm::vec3(-semn,.25f,.2f),oprire);
		directie = glm::normalize(directie);
		glm::vec3 axa = glm::normalize(glm::vec3(glm::inverse(mana)*glm::vec4(directie,0)));
		if (vader) {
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
			deseneazaLuminos(saberCore, lama, 2.5f);
		}
	}
}

void deseneazaVaderLaPoarta(bool normal, glm::mat4& lamaVader) {
	if (!vaderSeVede()) return;
	const VaderLaPoarta& v = vaderPoarta;
	const float t = (float)timpJoc, gest = glm::smoothstep(0.0f, 0.14f, v.gest) - glm::smoothstep(0.75f, 1.5f, v.gest), pas = sinf(v.faza) * v.mers;
	const bool inapoi = v.mers > 0.0f && aparare.forte() == 0 && v.gest > 2.5f;
	const glm::vec3 loc = pozitieVader();
	const float heading = inapoi ? -90.0f : 90.0f;
	glm::mat4 m = glm::scale(pozitie(loc.x, loc.y + 0.10f * fabsf(cosf(v.faza)) * v.mers, loc.z, heading + 180.0f), glm::vec3(2.0f));
	Poza p;
	p.rot[OS_CORP].x = -3.0f * v.mers - 5.0f * gest + 0.6f * sinf(t * 1.6f);
	p.rot[OS_CORP].y = -14.0f * gest;
	p.rot[OS_CAP].y = 14.0f * gest;
	p.rot[OS_COAPSA_ST].x = 17.0f * pas;
	p.rot[OS_COAPSA_DR].x = -17.0f * pas;
	p.rot[OS_BRAT_DR].x = 11.0f * pas + 83.0f * gest;
	p.rot[OS_BRAT_DR].z = 10.0f * gest;
	p.rot[OS_ANTEBRAT_DR].x = 10.0f - 20.0f * gest;
	p.rot[OS_BRAT_ST].x = 8.0f - 7.0f * pas;
	p.rot[OS_ANTEBRAT_ST].x = 14.0f;
	glm::mat4 oase[NR_OASE];
	calculeazaOase(model1, p, oase);
	const glm::vec3 palma(0.967f, 2.1f, -0.516f), directie = glm::normalize(glm::vec3(0.52f * (inapoi ? -1.0f : 1.0f), 0.55f, 0.42f));
	const glm::mat4 mana = m * oase[OS_ANTEBRAT_ST];
	const glm::vec3 centru = glm::vec3(mana * glm::vec4(palma, 1.0f)), axa = glm::normalize(glm::vec3(glm::inverse(mana) * glm::vec4(directie, 0.0f)));
	oase[OS_GAMBA_ST] = oase[OS_ANTEBRAT_ST] * glm::translate(glm::mat4(1.0f), palma) * aliniaza(glm::vec3(-0.03118f, 0.69708f, -0.71632f), axa) * glm::translate(glm::mat4(1.0f), -palma);
	deseneazaPersonaj(model1, m, oase, false);
	trimiteOase(oaseNeutre);
	if (!normal || v.sabie <= 0.0f) return;
	lamaVader = glm::translate(glm::mat4(1.0f), centru + directie * 0.57f) * aliniaza(glm::vec3(0.0f, 1.0f, 0.0f), directie);
	lamaVader = glm::scale(lamaVader, glm::vec3(2.0f, 2.0f * v.sabie, 2.0f));
	deseneazaLuminos(saberCore, lamaVader, 2.5f);
}

void deseneazaObiecteMisiune(bool normal) {
	deseneazaPersonajFix(tehnicianStand, pozitie(OFITER_POZ.x, OFITER_POZ.y, OFITER_POZ.z, OFITER_UNGHI));
	const glm::mat4 m = matriceReleu();
	deseneaza(releu, m);
	if (colectezLume) { deseneaza(panouRetea, matricePanou(), true); return; }
	deseneaza(releuAntena, glm::rotate(m, 0.35f * (float)timpJoc, glm::vec3(0.0f, 1.0f, 0.0f)));
	if (!modMisiune || misiune.etapa() == Etapa::Curier || misiune.etapa() == Etapa::Releu)
		deseneaza(releuMemorie, m * glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.407f, 0.914f) * (0.35f * progresReleu)));
	if (normal) deseneazaLuminos(releulEActiv() ? releuRosu : releuAlbastru, m, 2.6f);
	deseneaza(panouRetea, matricePanou());
	if (normal) deseneazaLuminos(panoulEActiv() ? panouRosu : panouAlbastru, matricePanou(), 1.3f);
}

void deseneazaScena(bool pasUmbra)
{
	modelLoc = glGetUniformLocation(shaderCurent->shaderProgram, "model");
	bool normal = !pasUmbra && !colectezLume;
	trimiteOase(oaseNeutre);

	deseneaza(decor, glm::mat4(1.0f));

	deseneaza(strazi, glm::mat4(1.0f));
	deseneaza(fundal, glm::mat4(1.0f));
	deseneaza(duneMici, glm::mat4(1.0f));
	deseneazaPlasari(cladiriSat, NR_CLADIRI_SAT);
	deseneazaPlasari(locuitoriSat, NR_LOCUITORI_SAT);
	deseneazaPlasari(catune, NR_CATUNE);
	deseneazaPlasari(desert, NR_DESERT);
	deseneazaPlasari(locuitoriDesert, NR_LOCUITORI_DESERT);
	deseneazaPlasari(bazaImperiala, NR_BAZA_IMPERIALA);
	for (int i = 0; i < NR_SPEEDERE && !colectezLume; i++) {
		model = pozitie(speedere[i].x, speedere[i].y, speedere[i].z, unghiSpeedere[i]);
		deseneaza(speederBike, model);
	}
	deseneazaPiete();
	deseneazaObiecteMisiune(normal);
	deseneazaBarman();
	deseneazaClientiCantina();

	glm::mat4 lamaVader(1), lamaStarkiller(1);
	if (modAparare) deseneazaVaderLaPoarta(normal, lamaVader);
	else deseneazaDuel(normal, lamaVader, lamaStarkiller);

	if (normal) {
		model = glm::translate(glm::mat4(1.0f), glm::vec3(-1700.0f, 3650.0f, -3300.0f) + dsPozitie);
		model = glm::rotate(model, glm::radians((float)timpJoc * 6.0f + dsUnghi), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(5.6f * dsScala));
		deseneazaLuminos(model2, model);

		float t = (float)timpJoc;
		float unghiZbor = t * 3.0f;
		float rad = glm::radians(unghiZbor);
		glm::vec3 centruZbor(0.0f, 1850.0f, -1100.0f);
		float razaZbor = 650.0f;
		model = glm::translate(glm::mat4(1.0f), centruZbor + glm::vec3(razaZbor * cos(rad), 0.0f, razaZbor * sin(rad)));
		model = glm::rotate(model, glm::radians(-(unghiZbor + 90.0f)), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::rotate(model, glm::radians(-8.0f), glm::vec3(1.0f, 0.0f, 0.0f));
		model = glm::scale(model, glm::vec3(14.0f));
		deseneazaLuminos(model3, model);
	}

	const auto deseneazaTrooper = [&](glm::vec3 poz, float unghi, const Poza& p) {
		glm::mat4 oase[NR_OASE];
		calculeazaOase(trooper, p, oase);
		model = glm::scale(pozitie(poz.x, poz.y, poz.z, unghi), glm::vec3(0.39f));
		deseneazaPersonaj(trooper, model, oase, true);
	};
	const int soldati = modAparare ? aparare.soldati() : 0;
	for (int i = 0; i < soldati; i++) {
		const SoldatPoarta& s = soldatiPoarta[i];
		Poza p;
		aplicaMers(p, s.faza, s.mers, 26.0f, 12.0f, 0.1f);
		aplicaTintire(p, trooper, glm::smoothstep(0.0f, 1.0f, s.tinteste));
		deseneazaTrooper(s.poz, s.unghi, p);
	}
	for (int i = std::min(soldati, GARZI_LA_POARTA); i < NR_GARZI_BAZA; i++) {
		glm::vec3 poz(garziBaza[i].x, garziBaza[i].y, garziBaza[i].z);
		float unghi = garziBaza[i].unghi;
		Poza p;
		if (i < 4) {
			const bool peDroizi = garziLupta > 0.0f;
			const float cat = peDroizi ? garziLupta : garziTintesc;
			glm::vec3 spre = (peDroizi ? tintaGarzilor : cetateni[0].poz) - poz;
			unghi = glm::mix(unghi, glm::degrees(atan2f(spre.x, spre.z)), cat);
			aplicaTintire(p, trooper, cat);
		}
		deseneazaTrooper(poz, unghi, p);
	}

	deseneazaSantinele(normal);
	deseneazaCetateni();
	deseneazaPatrule();
	deseneazaATST();
	deseneazaAnimale();

	if (normal) {
		for (int i = 0; i < 8; i++) {
			const LuminaPunct& l = luminiCantina[i];
			deseneazaLuminos(lampaTavan, glm::translate(glm::mat4(1.0f), glm::vec3(l.x, l.y + 0.65f, l.z)), 1.5f);
		}
		for (int i = 0; i < NR_LAMPI_TAVAN; i++) {
			const LampaTavan& l = lampiTavan[i];
			deseneazaLuminos(lampaTavan, glm::translate(glm::mat4(1.0f), glm::vec3(l.x, l.y, l.z)));
		}
	}

	for (int i = 0; i < NR_DECOR_BAZA; i++) {
		model = pozitie(decorBaza[i].x, decorBaza[i].y, decorBaza[i].z, decorBaza[i].unghi);
		model = glm::scale(model, glm::vec3(decorBaza[i].scala));
		if (decorBaza[i].tip == PANOU_BUTOANE_A) deseneaza(panouButoaneA, model, true);
		else deseneaza(panouButoaneB, model, true);
	}

	for (int i = 0; i < NR_MOBILIER_BAZA; i++) {
		model = pozitie(mobilierBaza[i].x, mobilierBaza[i].y, mobilierBaza[i].z, mobilierBaza[i].unghi);
		if (mobilierBaza[i].tip == PAT_SUPRAETAJAT) deseneaza(patSupraetajat, model, true);
		else deseneaza(rastelArme, model, true);
	}

	for (int i = 0; i < NR_ARMURERIE; i++) {
		model = pozitie(armurerie[i].x, armurerie[i].y, armurerie[i].z, armurerie[i].unghi);
		model = glm::scale(model, glm::vec3(1.3f));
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

	for (int i = 0; i < NR_INFIRMERIE; i++) {
		model = pozitie(infirmerie[i].x, infirmerie[i].y, infirmerie[i].z, infirmerie[i].unghi);
		switch (infirmerie[i].tip) {
		case INF_PAT_OPERATIE:       deseneaza(patOperatie, model, true); break;
		case INF_DROID_MEDICAL:      deseneazaMedic(model, i); break;
		case INF_REZERVOR_BACTA:     deseneaza(rezervorBacta, model, true); break;
		case INF_MASUTA_INSTRUMENTE: deseneaza(masutaInstrumente, model, true); break;
		}
	}

	glm::vec2 hexuri[5] = { glm::vec2(0.0f, -86.0f), glm::vec2(-133.0f, -162.0f), glm::vec2(133.0f, -162.0f),
	                        glm::vec2(-133.0f, -318.0f), glm::vec2(133.0f, -318.0f) };
	for (int i = 0; i < 5; i++) {
		glm::vec2 dir = glm::normalize(hexuri[i] - glm::vec2(0.0f, -240.0f));
		float unghiTie = atan2(-dir.x, -dir.y);
		model = glm::translate(glm::mat4(1.0f), glm::vec3(hexuri[i].x, 4.91f + 1.65f * 9.0f, hexuri[i].y));
		model = glm::rotate(model, unghiTie, glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(9.0f));
		deseneaza(tie, model, true);
	}

	deseneazaUsi();
	deseneazaUsiSat();

	const bool mort = !viata.inViata();
	bool langaJucator = glm::distance(camJucPoz, jucPoz + glm::vec3(0, 4, 0)) < 2.4f;
	if (!colectezLume && ((pasUmbraActiv && !mort) || peSpeeder || (!modJucator && !langaJucator))) {
		glm::mat4 oase[NR_OASE];
		gps::Model3D& corp = peSpeeder ? trooperFaraArma : trooper;
		calculeazaOase(corp, pozaJucator(), oase);
		model = pozitie(jucPoz.x, jucPoz.y, jucPoz.z, jucUnghi);
		model = glm::scale(model, glm::vec3(JUC_SCALA));
		deseneazaPersonaj(corp, model, oase, false);
		trimiteOase(oaseNeutre);
		if (peSpeeder) deseneaza(puscaSpate, model * oase[OS_CORP]);
	}

	if (normal && (modAparare ? vaderPoarta.sabie > 0.0f && vaderSeVede() : sabiiOn && timpDuel < 5.32f)) {
		setInt("fixLumina", 1);
		setVec3("culoareCeata", glm::vec3(0.0f));
		glEnable(GL_BLEND);
		glBlendFunc(GL_ONE, GL_ONE);
		glDepthMask(GL_FALSE);
		deseneaza(saberGlow, lamaVader);
		if (!modAparare) deseneaza(saberGlow, lamaStarkiller);
		glDepthMask(GL_TRUE);
		glDisable(GL_BLEND);
		setInt("fixLumina", 0);
		setVec3("culoareCeata", culoareaCetii());
	}
}

void construiesteLumea() {
	double t0 = glfwGetTime();
	colectezLume = true;
	lume.tri.reserve(6000000);
	deseneazaScena(false);
	deseneazaGeamuri();
	colectezLume = false;
	lume.construieste();
	hartaPietei.construieste(lume, COLT_HARTA_0, COLT_HARTA_1, 1.8f, 6.5f);
	hartaPortii.construieste(lume, COLT_PORTII_0, COLT_PORTII_1, 1.8f, 6.5f);
	printf("Lumea fizica: %d triunghiuri, grila %d x %d (%.1f s)\n", (int)lume.tri.size() / 3, lume.nx, lume.nz, glfwGetTime() - t0);
}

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

void initUmbreCantina() {
	glBindFramebuffer(GL_FRAMEBUFFER, umbraFBO[2]);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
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

void randeazaUmbre(glm::vec3 centru, int k) {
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
	glDisable(GL_CULL_FACE);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(2.0f, 4.0f);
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

void trimiteLumini(glm::vec3 centru) {
	bool inSala = camJucPoz.x >= 484 && camJucPoz.x <= 576 && camJucPoz.z >= -400 &&
		camJucPoz.z <= -347 && camJucPoz.y > 1.0f && camJucPoz.y < 13.0f;
	setInt("inSala", inSala);
	static float dist[NR_LUMINI_PUNCT];
	int alese[8], n = 0;
	if (inSala) n = 8;
	else {
		for (int i = 0; i < NR_LUMINI_PUNCT; i++)
			dist[i] = glm::length(glm::vec3(luminiPunct[i].x, luminiPunct[i].y, luminiPunct[i].z) - centru) - luminiPunct[i].raza;
		for (n = 0; n < 8; n++) {
			int cea = -1;
			for (int i = 0; i < NR_LUMINI_PUNCT; i++)
				if (dist[i] < 150.0f && (cea < 0 || dist[i] < dist[cea])) cea = i;
			if (cea < 0) break;
			alese[n] = cea;
			dist[cea] = 1e9f;
		}
	}
	glm::vec3 poz[8], cul[8]; float raza[8];
	for (int k = 0; k < n; k++) {
		const LuminaPunct& l = inSala ? luminiCantina[k] : luminiPunct[alese[k]];
		poz[k] = glm::vec3(l.x, l.y, l.z); cul[k] = glm::vec3(l.r, l.g, l.b); raza[k] = l.raza;
	}
	if (!inSala) {
		const std::vector<LuminaDinamica> mobile = luminiDinamice(centru);
		n = std::min(n, 8 - (int)mobile.size());
		for (const LuminaDinamica& l : mobile) { poz[n] = l.poz; cul[n] = l.culoare; raza[n++] = l.raza; }
	}
	GLuint p = myCustomShader.shaderProgram;
	glUniform1i(glGetUniformLocation(p, "nrLumini"), n);
	if (n > 0) {
		glUniform3fv(glGetUniformLocation(p, "luminaPoz"), n, glm::value_ptr(poz[0]));
		glUniform3fv(glGetUniformLocation(p, "luminaCul"), n, glm::value_ptr(cul[0]));
		glUniform1fv(glGetUniformLocation(p, "luminaRaza"), n, raza);
	}
}

int usaApropiata(bool* privita) {
	glm::vec3 poz = jucPoz;
	glm::vec2 fata(sinf(glm::radians(jucUnghi)), cosf(glm::radians(jucUnghi)));
	if (!modJucator) {
		poz = camJucPoz - glm::vec3(0.0f, JUC_OCHI, 0.0f);
		glm::vec3 d = -glm::vec3(glm::inverse(myCamera.getViewMatrix())[2]);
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
			if (u.gol) continue;
			x = u.x; y = u.y; z = u.z; latime = u.latime; inaltime = u.inaltime; unghi = glm::radians(u.unghi);
		}
		float yTest = modJucator ? poz.y : camJucPoz.y;
		if (yTest < y - 5.0f || yTest > y + inaltime + 6.0f) continue;
		glm::vec2 spreUsa(x - poz.x, z - poz.z);
		float d = glm::length(spreUsa);
		if (d > 18.0f + latime * 0.5f) continue;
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

float apropie(float valoare, float tinta, float pas) {
	if (valoare < tinta) return std::min(tinta, valoare + pas);
	if (valoare > tinta) return std::max(tinta, valoare - pas);
	return valoare;
}

void actualizeazaUsi(float dt) {
	for (int i = 0; i < NR_USI_IMPERIALE; i++) {
		float tinta = (usiImperiale[i].seDeschide && usaDeschisa[i]) ? 1.0f : 0.0f;
		sunetUsa(usaDeschidere[i], tinta, glm::vec3(usiImperiale[i].x, usiImperiale[i].y + 4.0f, usiImperiale[i].z));
		usaDeschidere[i] = apropie(usaDeschidere[i], tinta, dt * 1.8f);
	}
	for (int i = 0; i < NR_USI_SAT; i++) {
		float tinta = (usaSatDeschisa[i] || usaSatCeruta[i]) ? 1.0f : 0.0f;
		sunetUsa(usaSatDeschidere[i], tinta, glm::vec3(usiSat[i].x, usiSat[i].y + 3.0f, usiSat[i].z));
		usaSatDeschidere[i] = apropie(usaSatDeschidere[i], tinta, dt * 1.5f);
	}
}

void impingeDinUsa(glm::vec3& p, float raza, float x, float y, float z, float unghi, float latime, float inaltime, float grosime) {
	if (p.y < y - 1.0f || p.y > y + inaltime) return;
	float a = glm::radians(unghi);
	glm::vec3 ax(cosf(a), 0.0f, -sinf(a)), nr(sinf(a), 0.0f, cosf(a));
	glm::vec3 d = p - glm::vec3(x, y, z);
	float du = glm::dot(d, ax), dn = glm::dot(d, nr);
	float lim = raza + grosime * 0.5f;
	if (fabsf(du) < latime * 0.5f && fabsf(dn) < lim)
		p += nr * ((dn >= 0.0f ? 1.0f : -1.0f) * lim - dn);
}

void ciocnireUsi(glm::vec3& p, float raza) {
	glm::vec3 loc = pozitieStarkiller();
	float cazut = etapa(5.55f,6.32f) - etapa(7.15f,8.45f);
	glm::vec3 axa(1,0,0);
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

void ciocnesteJucator(glm::vec3& p) {
	impingeDinCurier(p, JUC_RAZA);
	if (modAparare) impingeDinAparatori(p, JUC_RAZA);
	impingeDinSantinele(p, JUC_RAZA);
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

int speederApropiat() {
	for (int i = 0; i < NR_SPEEDERE; i++)
		if (glm::distance(glm::vec2(jucPoz.x, jucPoz.z), glm::vec2(speedere[i].x, speedere[i].z)) < 8.0f) return i;
	return -1;
}

void aseazaPeSa() {
	glm::mat4 m = glm::translate(glm::mat4(1.0f), speedere[speederAles]);
	m = glm::rotate(m, glm::radians(unghiSpeedere[speederAles]), glm::vec3(0.0f, 1.0f, 0.0f));
	jucPoz = glm::vec3(m * glm::vec4(SPEEDER_SA, 1.0f)) - glm::vec3(0.0f, JUC_SOLD, 0.0f);
}

void conduceSpeeder(float dt) {
	glm::vec3& speederPoz = speedere[speederAles];
	float& speederUnghi = unghiSpeedere[speederAles];
	bool turbo = pressedKeys[GLFW_KEY_LEFT_SHIFT] || pressedKeys[GLFW_KEY_RIGHT_SHIFT];
	float tinta = 0.0f;
	if (controlJucator()) {
		if (pressedKeys[GLFW_KEY_A]) rotireTaste += 80.0f * dt;
		if (pressedKeys[GLFW_KEY_D]) rotireTaste -= 80.0f * dt;
		jucUnghi += rotireTaste;
		if (pressedKeys[GLFW_KEY_W]) tinta = turbo ? SPEEDER_TURBO : SPEEDER_VITEZA;
		if (pressedKeys[GLFW_KEY_S]) tinta = -15.0f;
	}
	speederUnghi = jucUnghi;
	speederViteza += (tinta - speederViteza) * std::min(1.0f, dt * 1.5f);
	float u = glm::radians(speederUnghi);
	glm::vec3 fata(sinf(u), 0.0f, cosf(u));
	glm::vec3 pas = fata * speederViteza * dt;
	int pasi = (int)ceilf(glm::length(pas) / 0.5f);
	bool lovit = false;
	for (int k = 0; k < pasi; k++) {
		glm::vec3 vechi = speederPoz;
		speederPoz += pas / (float)pasi;
		float solPas = lume.inaltimeSol(speederPoz.x, speederPoz.z, speederPoz.y + 3.0f, -1e9f);
		if (solPas < -1e8f || solPas > vechi.y + 2.0f) { speederPoz = vechi; lovit = true; break; }
		if (solPas + SPEEDER_PLUTIRE > speederPoz.y) speederPoz.y = solPas + SPEEDER_PLUTIRE;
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
	if (lovit) speederViteza *= powf(0.9f, dt * 60.0f);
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
		dir = glm::normalize(dir) * (jucAlearga ? (inLupta() ? JUC_VITEZA_MISIUNE : JUC_VITEZA_EXPLORARE) : JUC_VITEZA);
		if (!subAcoperis) dir *= furtuna.incetinire(glm::normalize(dir));
		dir *= dt;
		int pasi = (int)ceilf(glm::length(dir) / 0.4f);
		for (int k = 0; k < pasi; k++) {
			glm::vec3 vechi = jucPoz;
			jucPoz += dir / (float)pasi;
			float sol = lume.inaltimeSol(jucPoz.x, jucPoz.z, jucPoz.y + 1.6f, -1e9f);
			if (sol < jucPoz.y - 30.0f && sol > -1e8f) { jucPoz = vechi; break; }
			ciocnesteJucator(jucPoz);
		}
	}
	float sol = lume.inaltimeSol(jucPoz.x, jucPoz.z, jucPoz.y + 1.6f, -1e9f);
	if (sol > -1e8f) {
		if (jucPoz.y <= sol + 0.6f && jucVy <= 0.0f) { jucPoz.y = sol; jucVy = 0.0f; }
		else {
			jucVy -= 60.0f * dt;
			jucPoz.y += jucVy * dt;
			if (jucPoz.y < sol) { jucPoz.y = sol; jucVy = 0.0f; }
		}
	}
	float dist = glm::length(glm::vec2(jucPoz.x - inainte.x, jucPoz.z - inainte.z));
	float lungimePas = jucAlearga ? 15.0f : 6.5f;
	const float fazaVeche = jucFaza;
	jucFaza += dist / lungimePas * 2.0f * PI_F;
	if (jucVy == 0.0f && floorf(jucFaza / PI_F) != floorf(fazaVeche / PI_F)) pasJucator();
	float tintaMers = (merge && dist > 0.001f) ? 1.0f : 0.0f;
	jucMers += (tintaMers - jucMers) * std::min(1.0f, dt * 8.0f);
	float ochiTinta = inCantina(jucPoz) ? 3.9f : JUC_OCHI;
	ochiCurent += (ochiTinta - ochiCurent) * std::min(1.0f, dt * 4.0f);
}

glm::mat4 vedereJucator() {
	float u = glm::radians(jucUnghi), pt = glm::radians(jucPitch);
	camJucDir = glm::vec3(sinf(u) * cosf(pt), sinf(pt), cosf(u) * cosf(pt));
	if (peSpeeder) {
		glm::vec3 tinta = jucPoz + glm::vec3(0.0f, 5.0f, 0.0f);
		glm::vec3 ochi = tinta - camJucDir * 16.0f + glm::vec3(0.0f, 3.0f, 0.0f);
		lume.impingeSfera(ochi, 1.0f);
		camJucPoz = ochi;
		return glm::lookAt(ochi, tinta, glm::vec3(0.0f, 1.0f, 0.0f));
	}
	glm::vec3 ochi = ochiiJucatorului();
	glm::vec3 sus(0.0f, 1.0f, 0.0f);
	const glm::vec3 dreapta = glm::normalize(glm::cross(camJucDir, sus));
	if (!viata.inViata()) {
		const float cazut = glm::smoothstep(0.0f, 0.75f, timpMoarte);
		ochi.y -= (ochiCurent - 0.9f) * cazut;
		sus = glm::normalize(sus * cosf(1.25f * cazut) + dreapta * sinf(1.25f * cazut));
	}
	camJucPoz = ochi;
	const float t = (float)timpJoc, z = zguduire * zguduire;
	glm::vec3 dir = camJucDir + (dreapta * sinf(t * 71.0f) + glm::vec3(0.0f, 1.0f, 0.0f) * sinf(t * 93.0f + 1.3f)) * 0.03f * z + glm::vec3(0.0f, 0.009f * impuls * impuls, 0.0f);
	sus += dreapta * (0.035f * z * sinf(t * 57.0f + 0.7f));
	return glm::lookAt(ochi, ochi + dir, sus);
}

void actualizeazaTransformariObiect(float dt) {
	if (inLupta()) return;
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

void deseneazaBlaster(const glm::mat4& view) {
	if (ridicata <= 0.0f) return;
	trimiteOase(oaseNeutre);

	const float t = std::max(0.0f, Arma::PAUZA - arma.pauza() - intarziereCadru) / 0.16f;
	const float recul = afisare > 0.0f && t < 1.0f ? 6.75f * t * (1.0f - t) * (1.0f - t) : 0.0f;
	const float jos = 1.0f - glm::smoothstep(0.0f, 1.0f, ridicata), alergare = glm::smoothstep(0.0f, 1.0f, coborata);
	const float leganat = jucMers * (jucAlearga ? 1.6f : 1.0f);
	const float respiratie = 0.0025f * sinf((float)timpJoc * 1.7f);
	const glm::mat4 camera = glm::inverse(view);
	const float aspect = (float)retina_width / retina_height;
	glm::vec3 gura = guraTevii() + glm::vec3(0.0f, 0.026f * recul - jos, 0.045f * recul);
	gura += glm::vec3(0.011f * sinf(jucFaza), -0.010f * fabsf(cosf(jucFaza)), 0.0f) * leganat;
	gura += glm::vec3(-0.05f, -0.10f, 0.10f) * alergare + glm::vec3(0.0f, respiratie, 0.0f);

	const glm::vec3 teava(0.892f, 11.126f, 4.102f);
	static const glm::mat4 aliniere = glm::lookAt(teava, teava + glm::vec3(0.627f, -0.467f, 0.624f), glm::vec3(0, 1, 0));
	glm::mat4 m = glm::translate(camera, gura);
	m = glm::rotate(m, 0.125f + 0.35f * alergare, glm::vec3(0, 1, 0));
	m = glm::rotate(m, 0.10f + 0.025f * recul - 0.16f * alergare, glm::vec3(1, 0, 0));
	const glm::mat4 suport = glm::scale(m, glm::vec3(0.27f));

	const GLint projLoc = glGetUniformLocation(shaderCurent->shaderProgram, "projection");
	const glm::mat4 proiectieArma = glm::perspective(glm::radians(55.0f), aspect, 0.025f, 5.0f);
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(proiectieArma));
	glDepthRange(0, 0.05);
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(suport * aliniere));
	trooper.DrawMaterialGroup(*shaderCurent, "e11_");
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(suport));
	mainiFPS.Draw(*shaderCurent);
	glDepthRange(0, 1);
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
}

#include "interfata.h"

void actualizeazaJoc(float dt)
{
	stareVeche = stareaCurenta();
	timpJoc += dt;
	timpDuel = std::min(10.65f, timpDuel + dt);
	actualizeazaTransformariObiect(dt);
	actualizeazaJucator(dt);
	if (!modAparare) actualizeazaCetateni(dt);
	actualizeazaPatrule(dt);
	actualizeazaATST(dt);
	actualizeazaAnimale(dt);
	actualizeazaLupta(dt);
	actualizeazaUsi(dt);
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

	if (iluminareOn && umbreOn) {
		glm::vec3 centru = modJucator ? jucPoz : camJucPoz;
		randeazaUmbre(centru, 0);
		randeazaUmbre(centru, 1);
	}

	const float vreme = furtuna.tarie();
	const glm::vec3 culoareCeata = culoareaCetii(), drumVant = furtuna.drum() - furtuna.viteza() * intarziereCadru;
	postprocesare.incepe(retina_width, retina_height);
	if (ceataOn) glClearColor(culoareCeata.r, culoareCeata.g, culoareCeata.b, 1.0f);
	else glClearColor(0.02f, 0.03f, 0.06f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	myCustomShader.useShaderProgram();
	GLuint p = myCustomShader.shaderProgram;
	glUniformMatrix4fv(glGetUniformLocation(p, "view"), 1, GL_FALSE, glm::value_ptr(view));
	glUniformMatrix4fv(glGetUniformLocation(p, "lightSpace0"), 1, GL_FALSE, glm::value_ptr(lightSpace[0]));
	glUniformMatrix4fv(glGetUniformLocation(p, "lightSpace1"), 1, GL_FALSE, glm::value_ptr(lightSpace[1]));
	glUniform3fv(glGetUniformLocation(p, "pozCamera"), 1, glm::value_ptr(camJucPoz));
	glUniform3fv(glGetUniformLocation(p, "dirLuna"), 1, glm::value_ptr(dirLuna));
	glUniform3fv(glGetUniformLocation(p, "culoareLuna"), 1, glm::value_ptr(culoareLuna * (1.0f - 0.62f * vreme)));
	glUniform3fv(glGetUniformLocation(p, "ambient"), 1, glm::value_ptr(glm::mix(luminaAmbient, glm::vec3(0.50f, 0.44f, 0.36f), vreme)));
	setInt("iluminare", iluminareOn);
	setInt("umbre", umbreOn);
	setInt("ceata", ceataOn);
	glUniform1f(glGetUniformLocation(p, "densitateCeata"), 0.003f);
	glUniform3fv(glGetUniformLocation(p, "culoareCeata"), 1, glm::value_ptr(culoareCeata));
	glUniform1f(glGetUniformLocation(p, "furtuna"), furtuna.densitate() * (1.0f - 0.7f * vantInauntru));
	glUniform3fv(glGetUniformLocation(p, "drumVant"), 1, glm::value_ptr(drumVant));
	glUniform1f(glGetUniformLocation(p, "stralucire"), 1.0f);
	setInt("lanterna", lanternaOn);
	glm::vec3 directiePrivire = -glm::vec3(glm::inverse(view)[2]);
	glUniform3fv(glGetUniformLocation(p, "lanternaDir"), 1, glm::value_ptr(directiePrivire));
	setInt("fixLumina", 0);
	setInt("usaClip", 0);
	glActiveTexture(GL_TEXTURE7);
	glBindTexture(GL_TEXTURE_2D, umbraTex[2]);
	glActiveTexture(GL_TEXTURE5);
	glBindTexture(GL_TEXTURE_2D, umbraTex[0]);
	glActiveTexture(GL_TEXTURE6);
	glBindTexture(GL_TEXTURE_2D, umbraTex[1]);
	setInt("shadowMap0", 5);
	setInt("shadowMap1", 6);
	glActiveTexture(GL_TEXTURE0);
	trimiteLumini(modJucator ? jucPoz : camJucPoz);

	setInt("flatShading", flatOn);

	shaderCurent = &myCustomShader;
	calculeazaPlane(projection * view);
	if (!ceataOn || vreme > 0.0f) {
		skyboxShader.useShaderProgram();
		glUniform1f(glGetUniformLocation(skyboxShader.shaderProgram, "acoperit"), ceataOn ? 1.6f : vreme);
		glUniform3fv(glGetUniformLocation(skyboxShader.shaderProgram, "culoareCeata"), 1, glm::value_ptr(culoareCeata));
		glUniform3fv(glGetUniformLocation(skyboxShader.shaderProgram, "drumVant"), 1, glm::value_ptr(drumVant));
		mySkyBox.Draw(skyboxShader, view, projection);
		myCustomShader.useShaderProgram();
	}
	glPolygonMode(GL_FRONT_AND_BACK, modPoligon);
	glPointSize(2.0f);
	deseneazaScena(false);
	deseneazaGeamuri();
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	deseneazaEfectele(view);
	deseneazaBlaster(view);
	postprocesare.incheie(stralucireOn, modAparare && varstaForta < 0.7f ? varstaForta / 0.7f : 1.0f);
}

void deseneazaCadru(float f)
{
	const StareMiscare acum = stareaCurenta();
	const float unghi = jucUnghi;
	puneStarea(amestecaStari(stareVeche, acum, f));
	intarziereCadru = (1.0f - f) * (float)PAS_SIMULARE;
	jucUnghi -= rotireTaste * (1.0f - f);
	if (peSpeeder) {
		unghiSpeedere[speederAles] = jucUnghi;
		aseazaPeSa();
	}
	renderScene();
	jucUnghi = unghi;
	puneStarea(acum);
}

void cleanup() {
	sunet.opreste();
	postprocesare.sterge();
	glDeleteFramebuffers(3, umbraFBO);
	glDeleteTextures(3, umbraTex);

	glfwDestroyWindow(glWindow);
	glfwTerminate();
}

void incarca(gps::Model3D& obiect, std::string nume) {
	obiect.LoadModel("objects/" + nume + "/" + nume + ".obj", "objects/" + nume + "/");
}

#include "proba.h"

bool citesteArgumente(int argc, const char* argv[]) {
	if (argc > 2 && std::string(argv[argc - 1]) == "furtuna") { furtunaDeLaInceput = true; argc--; }
	if (argc < 2) return true;
	if (std::string(argv[1]) == "--proba" && argc <= 5) {
		faraFereastra = probaPornita = true;
		if (argc == 5) parteProba = argv[4];
		if (argc >= 4) cadreProba = std::max(10.0f, (float)atof(argv[3]));
		if (argc >= 3) probaFolder = std::filesystem::absolute(argv[2]).string();
		return true;
	}
	bool pozitie = argc == 9;
	if (std::string(argv[1]) != "--captura" || (argc != 3 && argc != 4 && !pozitie)) {
		fprintf(stderr, "Folosire: PGproject [--captura poza.png [secunde] [x y z rotire inclinare] [furtuna]] [--proba [folder] [cadre pe secunda] [aparare | misiune | meniu]]\n");
		return false;
	}
	faraFereastra = true;
	capturaFisier = std::filesystem::absolute(argv[2]).string();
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
	if (!hud.incarca("objects/font_hud/Rajdhani-SemiBold.ttf", "objects/font_hud/Rajdhani-Bold.ttf") || !efecte.incarca() || !nisip.incarca() || !scut.incarca() || !postprocesare.incarca()) { cleanup(); return 1; }

	projection = glm::perspective(glm::radians(55.0f), (float)retina_width / (float)retina_height, 0.5f, 6000.0f);

	GLint projLoc = glGetUniformLocation(myCustomShader.shaderProgram, "projection");
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

	incarca(model1, "vader");
	incarca(model2, "death_star");
	incarca(model3, "star_destroyer");
	incarca(decor, "baza");
	incarca(lampaTavan, "lampa_tavan");
	incarca(panouButoaneA, "ds_buttonpanel_001_a");
	incarca(panouButoaneB, "ds_buttonpanel_001_b");
	incarca(patSupraetajat, "pat_supraetajat");
	incarca(rastelArme, "rastel_e11");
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
	incarca(paharCantina, "pahar");
	incarca(canaCantina, "cana_cantina");
	incarca(trooper, "stormtrooper");
	incarca(mainiFPS, "maini_fps");
	incarca(trooperFaraArma, "stormtrooper_fara_arma");
	incarca(puscaSpate, "pusca_spate");
	incarca(tie, "tie_fighter");
	incarca(manerSaber, "maner");
	incarca(starkiller, "starkiller");
	incarca(saberCore, "saber_core");
	incarca(saberGlow, "saber_glow");
	incarca(usaStanga, "usa_st");
	incarca(usaDreapta, "usa_dr");
	incarca(geam, "geam");
	incarca(releu, "releu");
	releuAntena.LoadModel("objects/releu/releu_antena.obj", "objects/releu/");
	releuMemorie.LoadModel("objects/releu/releu_memorie.obj", "objects/releu/");
	releuRosu.LoadModel("objects/releu/releu_lumina_rosu.obj", "objects/releu/");
	releuAlbastru.LoadModel("objects/releu/releu_lumina_albastru.obj", "objects/releu/");
	incarca(rucsacCurier, "curier_rucsac");
	incarca(santinela, "santinela");
	ochiAlbastru.LoadModel("objects/santinela/santinela_ochi_albastru.obj", "objects/santinela/");
	ochiGalben.LoadModel("objects/santinela/santinela_ochi_galben.obj", "objects/santinela/");
	ochiRosu.LoadModel("objects/santinela/santinela_ochi_rosu.obj", "objects/santinela/");
	incarca(droidRapid, "droid_rapid");
	ochiRapid.LoadModel("objects/droid_rapid/droid_rapid_ochi.obj", "objects/droid_rapid/");
	incarca(droidGreu, "droid_greu");
	ochiGreu.LoadModel("objects/droid_greu/droid_greu_ochi.obj", "objects/droid_greu/");
	incarca(panouRetea, "panou_retea");
	panouRosu.LoadModel("objects/panou_retea/panou_rosu.obj", "objects/panou_retea/");
	panouAlbastru.LoadModel("objects/panou_retea/panou_albastru.obj", "objects/panou_retea/");
	incarca(canatStanga, "usa_tatooine_st");
	incarca(canatDreapta, "usa_tatooine_dr");
	incarca(golUsa, "gol_usa");

	initUmbreCantina();
	construiesteLumea();
	if (!faraFereastra && !sunet.porneste("sunete")) fprintf(stderr, "Jocul porneste fara sunet\n");
	if (probaPornita) incepeInregistrarea();
	if (!faraFereastra) citesteRezultatele();
	if (capturaFisier.empty()) schimbaStarea(MENIU);
	else {
		incepeRunda(M_EXPLORARE);
		modJucator = !capturaCamera;
		if (furtunaDeLaInceput) { furtunaOn = true; furtuna.incepe(1.0f); }
		schimbaStarea(IN_JOC);
	}

	double acumulat = 0.0;
	double previousFrame = glfwGetTime();

	while (!glfwWindowShouldClose(glWindow)) {
		glfwPollEvents();
		double now = glfwGetTime();
		frameTime = std::min(now - previousFrame, 0.05);
		previousFrame = now;
		if (faraFereastra) frameTime = 1.0 / cadreProba;

		if (retina_width == 0 || retina_height == 0) {
			glfwWaitEvents();
			previousFrame = glfwGetTime();
			continue;
		}

		if (probaPornita) pasProba();
		timpEcran += (float)frameTime;
		if (stareJoc == IN_JOC || stareJoc == MENIU)
			for (acumulat += frameTime; acumulat >= PAS_SIMULARE; acumulat -= PAS_SIMULARE)
				actualizeazaJoc((float)PAS_SIMULARE);
		if (stareJoc == MENIU) cameraMeniului();
		processMovement();
		deseneazaCadru((float)(acumulat / PAS_SIMULARE));
		sunetulLumii((float)frameTime);
		if (capturaFisier.empty()) deseneazaInterfata();
		if (probaPornita) { pozaProbei(); inregistreazaSunetul(); }

		if (!capturaFisier.empty() && timpJoc >= capturaSecunde) {
			bool ok = salveazaCadrul(capturaFisier, retina_width, retina_height);
			printf("%s %s\n", ok ? "Poza salvata:" : "ERROR: nu pot scrie", capturaFisier.c_str());
			glfwSetWindowShouldClose(glWindow, GL_TRUE);
		}

		glfwSwapBuffers(glWindow);
	}
	if (probaPornita) incheieInregistrarea();

	cleanup();

	return probaPornita ? rezultatProba : 0;
}
