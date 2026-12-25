#include "Captura.hpp"

#ifndef GLEW_STATIC
#define GLEW_STATIC
#endif
#include <GL/glew.h>
#include <vector>

#define STBI_MSC_SECURE_CRT
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

bool salveazaCadrul(const std::string& fisier, int latime, int inaltime) {
	std::vector<unsigned char> pixeli((size_t)latime * inaltime * 3);
	glPixelStorei(GL_PACK_ALIGNMENT, 1);
	glReadPixels(0, 0, latime, inaltime, GL_RGB, GL_UNSIGNED_BYTE, pixeli.data());
	stbi_flip_vertically_on_write(1);   // OpenGL incepe de jos, .png de sus
	return stbi_write_png(fisier.c_str(), latime, inaltime, 3, pixeli.data(), latime * 3) != 0;
}
