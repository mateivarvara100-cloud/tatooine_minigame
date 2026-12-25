#pragma once
#include <string>

// Salveaza ca .png ce s-a desenat in fereastra. Se apeleaza inainte de glfwSwapBuffers.
bool salveazaCadrul(const std::string& fisier, int latime, int inaltime);
