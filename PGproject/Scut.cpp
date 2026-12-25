#include "Scut.hpp"

#include <algorithm>
#include <glm/gtc/type_ptr.hpp>

bool Scut::incarca() {
	shader_.loadShader("shaders/scut.vert", "shaders/scut.frag");
	GLint gata = 0;
	glGetProgramiv(shader_.shaderProgram, GL_LINK_STATUS, &gata);
	glGenVertexArrays(1, &vao_);
	incepe();
	return gata == GL_TRUE;
}

void Scut::incepe() {
	for (glm::vec4& l : lovituri_) l = glm::vec4(0.0f, 0.0f, 100.0f, 0.0f);
	urmatoarea_ = 0;
	palpaire_ = 0.0f;
}

void Scut::lovitura(glm::vec3 loc, float tarie) {
	lovituri_[urmatoarea_] = glm::vec4(loc.z, loc.y, 0.0f, tarie);
	urmatoarea_ = (urmatoarea_ + 1) % LOVITURI;
	palpaire_ = std::min(1.0f, palpaire_ + 0.35f * tarie);
}

void Scut::actualizeaza(float dt) {
	for (glm::vec4& l : lovituri_) l.z += dt;
	palpaire_ = std::max(0.0f, palpaire_ - 1.6f * dt);
}

void Scut::deseneaza(const glm::mat4& vedere, const glm::mat4& proiectie, glm::vec3 camera, glm::vec3 colt0, glm::vec3 colt1, float intreg, float cazut, float timp) {
	if (cazut >= 1.0f) return;
	shader_.useShaderProgram();
	const GLuint p = shader_.shaderProgram;
	glUniformMatrix4fv(glGetUniformLocation(p, "vedere"), 1, GL_FALSE, glm::value_ptr(vedere));
	glUniformMatrix4fv(glGetUniformLocation(p, "proiectie"), 1, GL_FALSE, glm::value_ptr(proiectie));
	glUniform3fv(glGetUniformLocation(p, "camera"), 1, glm::value_ptr(camera));
	glUniform3fv(glGetUniformLocation(p, "colt0"), 1, glm::value_ptr(colt0));
	glUniform3fv(glGetUniformLocation(p, "colt1"), 1, glm::value_ptr(colt1));
	glUniform1f(glGetUniformLocation(p, "intreg"), intreg);
	glUniform1f(glGetUniformLocation(p, "cazut"), cazut);
	glUniform1f(glGetUniformLocation(p, "palpaire"), palpaire_);
	glUniform1f(glGetUniformLocation(p, "timp"), timp);
	glUniform4fv(glGetUniformLocation(p, "lovituri"), LOVITURI, glm::value_ptr(lovituri_[0]));
	glDisable(GL_CULL_FACE);
	glDepthMask(GL_FALSE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_ONE, GL_ONE);
	glBindVertexArray(vao_);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glBindVertexArray(0);
	glDisable(GL_BLEND);
	glDepthMask(GL_TRUE);
	glEnable(GL_CULL_FACE);
}
