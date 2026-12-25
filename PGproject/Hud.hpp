#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <glm/glm.hpp>
#include "Shader.hpp"

class Hud {
public:
	enum Font { NORMAL, GROS };
	enum Aliniere { STANGA, CENTRU, DREAPTA };

	bool incarca(const std::string& fontNormal, const std::string& fontGros);

	void incepe(int latimePixeli, int inaltimePixeli);
	void termina();

	float latime() const { return latime_; }
	float inaltime() const { return 1080.0f; }

	void dreptunghi(float x, float y, float w, float h, glm::vec4 culoare) { degrade(x, y, w, h, culoare, culoare); }
	void degrade(float x, float y, float w, float h, glm::vec4 stanga, glm::vec4 dreapta);
	void patrulater(glm::vec2 a, glm::vec2 b, glm::vec2 c, glm::vec2 d, glm::vec4 culoare);
	void linie(glm::vec2 a, glm::vec2 b, float grosime, glm::vec4 culoare);
	void arc(glm::vec2 centru, float raza, float grosime, float parte, glm::vec4 culoare);

	float text(float x, float y, float marime, const std::string& t, glm::vec4 culoare, Aliniere a = STANGA, Font f = NORMAL, float spatiere = 0.0f);
	float latimeText(float marime, const std::string& t, Font f = NORMAL, float spatiere = 0.0f) const;
	std::vector<std::string> randuri(float marime, const std::string& t, float latimeMaxima, Font f = NORMAL) const;

private:
	struct Varf { glm::vec2 poz, uv; glm::vec4 culoare; };
	struct Litera { glm::vec2 uv0, uv1, deplasare, marime; float avans = 0.0f; };

	bool incarcaFont(const std::string& fisier, Font f, std::vector<unsigned char>& atlas, int& x, int& y, int& rand);
	const Litera* gaseste(Font f, int cod) const;

	std::unordered_map<int, Litera> litere_[2];
	std::vector<Varf> varfuri_;
	gps::Shader shader_;
	GLuint vao_ = 0, vbo_ = 0, textura_ = 0;
	float latime_ = 1920.0f;
};

int urmatorulCaracter(const std::string& t, size_t& i);
