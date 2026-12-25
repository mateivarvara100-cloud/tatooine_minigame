#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include "Model3D.hpp"

#define NR_OASE 10
enum Os {
	OS_CORP, OS_COAPSA_ST, OS_GAMBA_ST, OS_COAPSA_DR, OS_GAMBA_DR,
	OS_BRAT_ST, OS_ANTEBRAT_ST, OS_BRAT_DR, OS_ANTEBRAT_DR, OS_CAP
};

struct Poza {
	glm::vec3 rot[NR_OASE];
	glm::vec3 deplasare;
	glm::mat4 brate;
	Poza() {
		for (int i = 0; i < NR_OASE; i++) rot[i] = glm::vec3(0.0f);
		deplasare = glm::vec3(0.0f);
		brate = glm::mat4(1.0f);
	}
};

const float PI_F = 3.14159265f;
#ifndef UNGHI_TINTIRE
#define UNGHI_TINTIRE 31.4f
#endif
#ifndef UNGHI_BRAT_SUS
#define UNGHI_BRAT_SUS 80.0f
#define UNGHI_ANTEBRAT_SUS 100.0f
#endif

inline glm::mat4 rotatieInJur(glm::vec3 pivot, float grade, glm::vec3 axa) {
	return glm::translate(glm::mat4(1.0f), pivot) * glm::rotate(glm::mat4(1.0f), glm::radians(grade), axa) * glm::translate(glm::mat4(1.0f), -pivot);
}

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

inline void aplicaMers(Poza& p, float faza, float intensitate, float amplPicioare, float amplBrate, float legananare) {
	float s = sinf(faza), c = cosf(faza);
	float a = amplPicioare * intensitate;
	p.rot[OS_COAPSA_ST].x += -a * s;
	p.rot[OS_COAPSA_DR].x += a * s;
	p.rot[OS_GAMBA_ST].x += 1.5f * a * std::max(0.0f, c);
	p.rot[OS_GAMBA_DR].x += 1.5f * a * std::max(0.0f, -c);
	p.rot[OS_COAPSA_ST].x -= 0.3f * a * std::max(0.0f, c);
	p.rot[OS_COAPSA_DR].x -= 0.3f * a * std::max(0.0f, -c);
	p.rot[OS_BRAT_ST].x += amplBrate * intensitate * s;
	p.rot[OS_BRAT_DR].x += -amplBrate * intensitate * s;
	p.deplasare.y += -legananare * intensitate * fabsf(s);
}

inline void aplicaMainiSus(Poza& p, float t) {
	p.rot[OS_BRAT_ST].z += UNGHI_BRAT_SUS * t;
	p.rot[OS_ANTEBRAT_ST].z += UNGHI_ANTEBRAT_SUS * t;
	p.rot[OS_BRAT_DR].z -= UNGHI_BRAT_SUS * t;
	p.rot[OS_ANTEBRAT_DR].z -= UNGHI_ANTEBRAT_SUS * t;
}

inline void aplicaTintire(Poza& p, const gps::Model3D& m, float t) {
	if ((int)m.osPivot.size() < NR_OASE || t <= 0.0f) return;
	glm::vec3 umeri = 0.5f * (m.osPivot[OS_BRAT_ST] + m.osPivot[OS_BRAT_DR]);
	p.brate = rotatieInJur(umeri, -43.f * t, glm::vec3(0,1,0)) * p.brate;
	p.brate = rotatieInJur(umeri, (7.f - UNGHI_TINTIRE) * t, glm::vec3(1,0,0)) * p.brate;
	p.rot[OS_CAP].x += 6.0f * t;
}

inline float amesteca(float a, float b, float f) { return a + (b - a) * f; }
inline void aplicaBaut(Poza& p, float f, float sorb, bool dreapta, float bratJos) {
	int brat = dreapta ? OS_BRAT_DR : OS_BRAT_ST;
	int liber = dreapta ? OS_BRAT_ST : OS_BRAT_DR;
	float semn = dreapta ? 1.0f : -1.0f;
	p.rot[brat].x += amesteca(bratJos, 10.0f, f);
	p.rot[brat].y += semn * amesteca(16.0f, 46.0f, f);
	p.rot[brat].z += semn * amesteca(6.0f, -28.0f, f);
	p.rot[brat + 1].x += amesteca(-8.0f, -110.0f, f);
	p.rot[brat + 1].y += semn * amesteca(8.0f, -15.0f, f);
	p.rot[liber].x += bratJos + 4.0f;
	p.rot[liber].y += -semn * 18.0f;
	p.rot[liber].z += -semn * 6.0f;
	p.rot[liber + 1].x += -10.0f;
	p.rot[liber + 1].y += -semn * 10.0f;
	p.rot[OS_CAP].x -= 10.0f * sorb;
}

inline void aplicaMainiPeTejghea(Poza& p, float t, float faza) {
	p.rot[OS_BRAT_DR].x = -102.0f;
	p.rot[OS_BRAT_ST].x = -99.0f;
	p.rot[OS_CAP].y += 30.0f * sinf(t * 0.4f + faza);
}

inline void aplicaBarman(Poza& p) {
	p.deplasare.z += 0.35f;
	p.rot[OS_CORP].x += 25.0f;
	p.rot[OS_COAPSA_ST].x -= 25.0f;
	p.rot[OS_COAPSA_DR].x -= 25.0f;
	p.rot[OS_CAP].x -= 20.0f;
	p.rot[OS_BRAT_DR] += glm::vec3(-20.0f, 45.0f, 0.0f);
	p.rot[OS_ANTEBRAT_DR] += glm::vec3(15.0f, 65.0f, -70.0f);
	p.rot[OS_BRAT_ST] += glm::vec3(-20.0f, -45.0f, 0.0f);
	p.rot[OS_ANTEBRAT_ST] += glm::vec3(15.0f, -65.0f, 70.0f);
}

inline void aplicaVorbit(Poza& p, float t, float faza) {
	p.rot[OS_CAP].y += 25.0f * sinf(t * 0.35f + faza);
	p.rot[OS_CAP].x += 5.0f * sinf(t * 2.1f + faza * 1.3f);
	p.rot[OS_CORP].y += 5.0f * sinf(t * 0.23f + faza * 0.7f);
	float g = std::max(0.0f, sinf(t * 0.6f + faza * 1.9f));
	g = g * g;
	bool dreapta = sinf(faza * 3.1f) > 0.0f;
	int brat = dreapta ? OS_BRAT_DR : OS_BRAT_ST;
	float semn = dreapta ? 1.0f : -1.0f;
	p.rot[brat].x -= 15.0f * g;
	p.rot[brat + 1].x -= (45.0f + 10.0f * sinf(t * 3.0f + faza)) * g;
	p.rot[brat + 1].y += semn * 15.0f * g;
	p.rot[OS_BRAT_ST].x += 2.0f * sinf(t * 1.1f + faza);
	p.rot[OS_BRAT_DR].x += 2.0f * sinf(t * 1.1f + faza + 1.0f);
}

inline void aplicaTastare(Poza& p, float t) {
	p.rot[OS_ANTEBRAT_ST].x -= 5.0f * std::max(0.0f, sinf(t * 14.0f));
	p.rot[OS_ANTEBRAT_DR].x -= 5.0f * std::max(0.0f, sinf(t * 14.0f + 2.1f));
}

inline void aplicaMersPatruped(Poza& p, float faza, float ampl) {
	float s = sinf(faza), c = cosf(faza);
	p.rot[OS_COAPSA_ST].x += -ampl * s;
	p.rot[OS_BRAT_DR].x += -ampl * s;
	p.rot[OS_COAPSA_DR].x += ampl * s;
	p.rot[OS_BRAT_ST].x += ampl * s;
	p.rot[OS_GAMBA_ST].x += 1.2f * ampl * std::max(0.0f, c);
	p.rot[OS_ANTEBRAT_DR].x += 1.2f * ampl * std::max(0.0f, c);
	p.rot[OS_GAMBA_DR].x += 1.2f * ampl * std::max(0.0f, -c);
	p.rot[OS_ANTEBRAT_ST].x += 1.2f * ampl * std::max(0.0f, -c);
	p.rot[OS_CAP].x += 4.0f * sinf(2.0f * faza);
	p.deplasare.y += -0.08f * fabsf(s);
}

inline void aplicaMersATST(Poza& p, float faza, float ampl) {
	float s = sinf(faza), c = cosf(faza);
	p.rot[OS_COAPSA_ST].x += -ampl * s;
	p.rot[OS_COAPSA_DR].x += ampl * s;
	p.rot[OS_GAMBA_ST].x += -1.2f * ampl * std::max(0.0f, c);
	p.rot[OS_GAMBA_DR].x += -1.2f * ampl * std::max(0.0f, -c);
	p.deplasare.y += -0.4f * fabsf(s);
}
