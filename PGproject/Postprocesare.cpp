#include "Postprocesare.hpp"

#include <algorithm>
#include <cstdio>

namespace {
	GLuint texturaNoua(int latime, int inaltime) {
		GLuint t;
		glGenTextures(1, &t);
		glBindTexture(GL_TEXTURE_2D, t);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, latime, inaltime, 0, GL_RGBA, GL_FLOAT, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		return t;
	}

	GLuint fboCuTextura(GLuint textura) {
		GLuint f;
		glGenFramebuffers(1, &f);
		glBindFramebuffer(GL_FRAMEBUFFER, f);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textura, 0);
		return f;
	}

	bool legat(const gps::Shader& s) {
		GLint gata = 0;
		glGetProgramiv(s.shaderProgram, GL_LINK_STATUS, &gata);
		return gata == GL_TRUE;
	}
}

bool Postprocesare::incarca() {
	micsoreaza_.loadShader("shaders/ecran.vert", "shaders/micsoreaza.frag");
	mareste_.loadShader("shaders/ecran.vert", "shaders/mareste.frag");
	compune_.loadShader("shaders/ecran.vert", "shaders/compune.frag");
	glGenVertexArrays(1, &vao_);
	return legat(micsoreaza_) && legat(mareste_) && legat(compune_);
}

void Postprocesare::sterge() {
	glDeleteFramebuffers(1, &scenaFBO_);
	glDeleteRenderbuffers(1, &scenaCuloare_);
	glDeleteRenderbuffers(1, &scenaAdancime_);
	glDeleteFramebuffers(1, &simplaFBO_);
	glDeleteTextures(1, &simplaTextura_);
	glDeleteFramebuffers(TREPTE, treptaFBO_);
	glDeleteTextures(TREPTE, treptaTextura_);
	latime_ = inaltime_ = 0;
}

void Postprocesare::pregateste(int latime, int inaltime) {
	sterge();
	latime_ = latime;
	inaltime_ = inaltime;
	glActiveTexture(GL_TEXTURE0);

	GLint maxim = 1;
	glGetIntegerv(GL_MAX_SAMPLES, &maxim);
	const int mostre = std::min(4, (int)maxim);
	glGenRenderbuffers(1, &scenaCuloare_);
	glBindRenderbuffer(GL_RENDERBUFFER, scenaCuloare_);
	glRenderbufferStorageMultisample(GL_RENDERBUFFER, mostre, GL_RGBA16F, latime, inaltime);
	glGenRenderbuffers(1, &scenaAdancime_);
	glBindRenderbuffer(GL_RENDERBUFFER, scenaAdancime_);
	glRenderbufferStorageMultisample(GL_RENDERBUFFER, mostre, GL_DEPTH_COMPONENT24, latime, inaltime);
	glGenFramebuffers(1, &scenaFBO_);
	glBindFramebuffer(GL_FRAMEBUFFER, scenaFBO_);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, scenaCuloare_);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, scenaAdancime_);
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) fprintf(stderr, "ERROR: ecranul HDR nu poate fi creat\n");

	simplaTextura_ = texturaNoua(latime, inaltime);
	simplaFBO_ = fboCuTextura(simplaTextura_);
	for (int i = 0; i < TREPTE; i++) {
		treptaLatime_[i] = std::max(1, latime >> (i + 1));
		treptaInaltime_[i] = std::max(1, inaltime >> (i + 1));
		treptaTextura_[i] = texturaNoua(treptaLatime_[i], treptaInaltime_[i]);
		treptaFBO_[i] = fboCuTextura(treptaTextura_[i]);
	}
	glBindTexture(GL_TEXTURE_2D, 0);
}

void Postprocesare::incepe(int latime, int inaltime) {
	if (latime != latime_ || inaltime != inaltime_) pregateste(latime, inaltime);
	glBindFramebuffer(GL_FRAMEBUFFER, scenaFBO_);
	glViewport(0, 0, latime, inaltime);
}

void Postprocesare::deseneazaPeste(gps::Shader& shader, GLuint fbo, int latime, int inaltime, GLuint textura) {
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);
	glViewport(0, 0, latime, inaltime);
	shader.useShaderProgram();
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textura);
	glUniform1i(glGetUniformLocation(shader.shaderProgram, "imagine"), 0);
	glDrawArrays(GL_TRIANGLES, 0, 3);
}

void Postprocesare::incheie(bool stralucire, float unda) {
	glBindFramebuffer(GL_READ_FRAMEBUFFER, scenaFBO_);
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, simplaFBO_);
	glBlitFramebuffer(0, 0, latime_, inaltime_, 0, 0, latime_, inaltime_, GL_COLOR_BUFFER_BIT, GL_NEAREST);

	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glDisable(GL_BLEND);
	glBindVertexArray(vao_);
	if (stralucire) {
		micsoreaza_.useShaderProgram();
		const GLint prima = glGetUniformLocation(micsoreaza_.shaderProgram, "prima");
		for (int i = 0; i < TREPTE; i++) {
			micsoreaza_.useShaderProgram();
			glUniform1i(prima, i == 0);
			deseneazaPeste(micsoreaza_, treptaFBO_[i], treptaLatime_[i], treptaInaltime_[i], i == 0 ? simplaTextura_ : treptaTextura_[i - 1]);
		}
		glEnable(GL_BLEND);
		glBlendFunc(GL_ONE, GL_ONE);
		for (int i = TREPTE - 1; i > 0; i--) deseneazaPeste(mareste_, treptaFBO_[i - 1], treptaLatime_[i - 1], treptaInaltime_[i - 1], treptaTextura_[i]);
		glDisable(GL_BLEND);
	}
	compune_.useShaderProgram();
	glUniform1i(glGetUniformLocation(compune_.shaderProgram, "stralucire"), 1);
	glUniform1f(glGetUniformLocation(compune_.shaderProgram, "tarie"), stralucire ? 0.22f : 0.0f);
	glUniform1f(glGetUniformLocation(compune_.shaderProgram, "unda"), unda);
	glUniform1f(glGetUniformLocation(compune_.shaderProgram, "aspect"), (float)latime_ / inaltime_);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, treptaTextura_[0]);
	deseneazaPeste(compune_, 0, latime_, inaltime_, simplaTextura_);
	glBindVertexArray(0);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
}
