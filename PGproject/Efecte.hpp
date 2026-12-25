#pragma once

#include <random>
#include <vector>
#include <glm/glm.hpp>
#include "Shader.hpp"

class Efecte {
public:
	bool incarca();
	void sterge();
	void actualizeaza(float dt);
	void deseneaza(const glm::mat4& vedere, const glm::mat4& proiectie, glm::vec3 camera, float inapoi, float furtuna);

	void laser(glm::vec3 coada, glm::vec3 varf, float grosime, glm::vec3 culoare);
	void lumina(glm::vec3 poz, float marime, glm::vec3 culoare, float tarie = 1.0f);
	void con(glm::vec3 varf, glm::vec3 directie, float lungime, float raza, glm::vec3 culoare, float tarie);

	void fulger(glm::vec3 poz, float marime, glm::vec3 culoare, float durata = 0.06f);
	void scantei(glm::vec3 poz, glm::vec3 normala, int cate, glm::vec3 culoare, float viteza = 16.0f);
	void fum(glm::vec3 poz, glm::vec3 viteza, float marime, float durata, float tarie = 0.35f);
	void praf(glm::vec3 poz, glm::vec3 viteza, float marime, float durata, float tarie);
	void urma(glm::vec3 poz, glm::vec3 normala, float marime);
	void explozie(glm::vec3 poz);

private:
	enum Fel { STRALUCIRE, DARA, FUM, INEL, URMA, CON };
	struct Particula {
		Fel fel;
		glm::vec3 poz, viteza;
		glm::vec4 culoare;
		float marime0, marime1, varsta, durata, greutate, franare;
	};
	struct Urma { glm::vec3 poz, normala; float marime, varsta, rotire; };
	struct Varf { glm::vec3 poz; glm::vec2 uv; glm::vec4 culoare; float fel; };

	void adauga(const Particula& p);
	void colturi(glm::vec3 centru, glm::vec3 x, glm::vec3 y, glm::vec4 culoare, Fel fel);
	float aleator(float a, float b) { return std::uniform_real_distribution<float>(a, b)(zar_); }

	std::vector<Particula> particule_;
	std::vector<Urma> urme_;
	std::vector<Varf> varfuri_;
	struct Trasat { glm::vec3 a, b, culoare; float grosime; };
	struct Stea { glm::vec3 poz, culoare; float marime, tarie; };
	struct Fascicul { glm::vec3 varf, directie, culoare; float lungime, raza, tarie; };
	std::vector<Trasat> lasere_;
	std::vector<Stea> stele_;
	std::vector<Fascicul> conuri_;
	std::mt19937 zar_{ 7 };
	gps::Shader shader_;
	GLuint vao_ = 0, vbo_ = 0;
};
