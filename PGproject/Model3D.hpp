#ifndef Model3D_hpp
#define Model3D_hpp

#include "Mesh.hpp"

#include "tiny_obj_loader.h"
#include "stb_image.h"

#include <iostream>
#include <string>
#include <vector>

namespace gps {

    class Model3D {

    public:
        ~Model3D();

		void LoadModel(std::string fileName);

		void LoadModel(std::string fileName, std::string basePath);

		void Draw(gps::Shader& shaderProgram, bool doarAdancime = false);
		void DrawMaterialGroup(gps::Shader& shader, const std::string& prefix);

		// ---- schelet pentru animatie (citit din fisierul .skin de langa .obj, daca exista) ----
		std::vector<int> osParinte;        // parintele fiecarui os (-1 = radacina)
		std::vector<glm::vec3> osPivot;    // articulatia fiecarui os, in coordonatele modelului
		bool areSchelet() const { return !osPivot.empty(); }

		// cutia care cuprinde modelul (in coordonatele lui)
		glm::vec3 minim = glm::vec3(1e9f), maxim = glm::vec3(-1e9f);

		// adauga triunghiurile modelului, transformate cu matricea m, in lista out (3 puncte / triunghi) - pentru coliziuni
		void adaugaTriunghiuri(const glm::mat4& m, std::vector<glm::vec3>& out) const;

    private:
		// Component meshes - group of objects
        std::vector<gps::Mesh> meshes;
		// Associated textures
        std::vector<gps::Texture> loadedTextures;

		// Does the parsing of the .obj file and fills in the data structure
		void ReadOBJ(std::string fileName, std::string basePath);

		// Retrieves a texture associated with the object - by its name and type
		gps::Texture LoadTexture(std::string path, std::string type);

		// Reads the pixel data from an image file and loads it into the video memory
		GLuint ReadTextureFromFile(const char* file_name);
    };
}

#endif /* Model3D_hpp */
