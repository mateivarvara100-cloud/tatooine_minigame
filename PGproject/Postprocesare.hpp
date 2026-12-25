#pragma once

#include "Shader.hpp"

class Postprocesare {
public:
	bool incarca();
	void sterge();
	void incepe(int latime, int inaltime);
	void incheie(bool stralucire, float unda = 1.0f);

private:
	static constexpr int TREPTE = 6;

	void pregateste(int latime, int inaltime);
	void deseneazaPeste(gps::Shader& shader, GLuint fbo, int latime, int inaltime, GLuint textura);

	int latime_ = 0, inaltime_ = 0;
	GLuint vao_ = 0;
	GLuint scenaFBO_ = 0, scenaCuloare_ = 0, scenaAdancime_ = 0;
	GLuint simplaFBO_ = 0, simplaTextura_ = 0;
	GLuint treptaFBO_[TREPTE] = {}, treptaTextura_[TREPTE] = {};
	int treptaLatime_[TREPTE] = {}, treptaInaltime_[TREPTE] = {};
	gps::Shader micsoreaza_, mareste_, compune_;
};
