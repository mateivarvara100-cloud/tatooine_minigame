#include "Nisip.hpp"

#include <glm/gtc/type_ptr.hpp>

bool Nisip::incarca() {
	shader_.loadShader("shaders/nisip.vert", "shaders/nisip.frag");
	GLint gata = 0;
	glGetProgramiv(shader_.shaderProgram, GL_LINK_STATUS, &gata);
	glGenVertexArrays(1, &vao_);
	return gata == GL_TRUE;
}

void Nisip::deseneaza(const glm::mat4& vedere, const glm::mat4& proiectie, glm::vec3 camera, glm::vec3 drum, glm::vec3 viteza, glm::vec3 culoare, float tarie, float timp) {
	if (tarie < 0.01f) return;
	shader_.useShaderProgram();
	const GLuint p = shader_.shaderProgram;
	glUniformMatrix4fv(glGetUniformLocation(p, "vedere"), 1, GL_FALSE, glm::value_ptr(vedere));
	glUniformMatrix4fv(glGetUniformLocation(p, "proiectie"), 1, GL_FALSE, glm::value_ptr(proiectie));
	glUniform3fv(glGetUniformLocation(p, "camera"), 1, glm::value_ptr(camera));
	glUniform3fv(glGetUniformLocation(p, "drum"), 1, glm::value_ptr(drum));
	glUniform3fv(glGetUniformLocation(p, "viteza"), 1, glm::value_ptr(viteza));
	glUniform3fv(glGetUniformLocation(p, "culoare"), 1, glm::value_ptr(culoare));
	glUniform1f(glGetUniformLocation(p, "tarie"), tarie);
	glUniform1f(glGetUniformLocation(p, "timp"), timp);
	glDisable(GL_CULL_FACE);
	glDepthMask(GL_FALSE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
	glBindVertexArray(vao_);
	glUniform1i(glGetUniformLocation(p, "nori"), 1);
	glDrawArraysInstanced(GL_TRIANGLES, 0, 6, NORI);
	glUniform1i(glGetUniformLocation(p, "nori"), 0);
	glDrawArraysInstanced(GL_TRIANGLES, 0, 6, (GLsizei)(FIRE * tarie));
	glBindVertexArray(0);
	glDisable(GL_BLEND);
	glDepthMask(GL_TRUE);
	glEnable(GL_CULL_FACE);
}
