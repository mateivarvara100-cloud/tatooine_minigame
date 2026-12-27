#include "Model3D.hpp"
#include "Resurse.hpp"
#include <sstream>

namespace gps {

	struct CititorMateriale : tinyobj::MaterialReader {
		std::string folder;
		bool operator()(const std::string& nume, std::vector<tinyobj::material_t>* materiale, std::map<std::string, int>* harta, std::string* err) override {
			std::string text;
			if (!citesteResursa(folder + nume, text) && err) *err += "Cannot open file [" + folder + nume + "]\n";
			std::istringstream in(text);
			tinyobj::LoadMtl(harta, materiale, &in);
			return true;
		}
	};

    void Model3D::LoadModel(std::string fileName, std::string basePath)	{

		ReadOBJ(fileName, basePath);
	}

	void Model3D::adaugaTriunghiuri(const glm::mat4& m, std::vector<glm::vec3>& out) const {
		for (size_t i = 0; i < meshes.size(); i++) {
			const std::vector<gps::Vertex>& v = meshes[i].vertices;
			const std::vector<GLuint>& ind = meshes[i].indices;
			for (size_t k = 0; k < ind.size(); k++)
				out.push_back(glm::vec3(m * glm::vec4(v[ind[k]].Position, 1.0f)));
		}
	}

	void Model3D::Draw(gps::Shader& shaderProgram, bool doarAdancime) {

		for (int i = 0; i < meshes.size(); i++)
			meshes[i].Draw(shaderProgram, doarAdancime);
	}

	void Model3D::DrawMaterialGroup(gps::Shader& shader, const std::string& prefix) {
		for (auto& mesh : meshes)
			if (mesh.materialName.compare(0, prefix.size(), prefix) == 0)
				mesh.Draw(shader);
	}

	void Model3D::ReadOBJ(std::string fileName, std::string basePath) {

        std::cout << "Loading : " << fileName << std::endl;
		tinyobj::attrib_t attrib;
		std::vector<tinyobj::shape_t> shapes;
		std::vector<tinyobj::material_t> materials;
		int materialId;

		std::string err;
		CititorMateriale cititor;
		cititor.folder = basePath;
		std::string text;
		bool ret = citesteResursa(fileName, text);
		if (!ret) err = "Cannot open file [" + fileName + "]\n";
		std::istringstream obj(text);
		if (ret) ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &err, &obj, &cititor, GL_TRUE);

		if (!err.empty()) {

			std::cerr << err << std::endl;
		}

		if (!ret) {

			exit(1);
		}

		std::vector<glm::vec4> skinVarf;
		{
			std::string fisSkin = fileName.substr(0, fileName.find_last_of('.')) + ".skin";
			std::string textSkin;
			bool areSkin = citesteResursa(fisSkin, textSkin);
			std::istringstream fs(textSkin);
			std::string cuv; int nOase = 0, nVarf = 0;
			if (areSkin && (fs >> cuv >> nOase >> nVarf) && cuv == "skin" && nVarf * 3 == (int)attrib.vertices.size()) {
				osParinte.assign(nOase, -1); osPivot.assign(nOase, glm::vec3(0.0f));
				for (int i = 0; i < nOase; i++) {
					int id, p; float x, y, z; fs >> cuv >> id >> p >> x >> y >> z;
					osParinte[id] = p; osPivot[id] = glm::vec3(x, y, z);
				}
				skinVarf.resize(nVarf);
				for (int i = 0; i < nVarf; i++) {
					float a, b, w; fs >> a >> b >> w;
					skinVarf[i] = glm::vec4(a, b, w, 1.0f);
				}
				std::cout << "Schelet: " << fisSkin << " (" << nOase << " oase)" << std::endl;
			}
		}

		std::cout << "# of shapes    : " << shapes.size() << std::endl;
		std::cout << "# of materials : " << materials.size() << std::endl;

		std::vector<int> grupMaterial;
		std::vector<std::vector<gps::Vertex> > grupVarfuri;
		std::vector<std::vector<GLuint> > grupIndici;

		for (size_t s = 0; s < shapes.size(); s++) {

			int mat = shapes[s].mesh.material_ids.empty() ? -1 : shapes[s].mesh.material_ids[0];
			int g = -1;
			for (size_t k = 0; k < grupMaterial.size(); k++) if (grupMaterial[k] == mat) { g = (int)k; break; }
			if (g < 0) {
				g = (int)grupMaterial.size();
				grupMaterial.push_back(mat);
				grupVarfuri.push_back(std::vector<gps::Vertex>());
				grupIndici.push_back(std::vector<GLuint>());
			}
			std::vector<gps::Vertex>& vertices = grupVarfuri[g];
			std::vector<GLuint>& indices = grupIndici[g];

			size_t index_offset = 0;
			for (size_t f = 0; f < shapes[s].mesh.num_face_vertices.size(); f++) {

				int fv = shapes[s].mesh.num_face_vertices[f];

				for (size_t v = 0; v < fv; v++) {

					tinyobj::index_t idx = shapes[s].mesh.indices[index_offset + v];

					float vx = attrib.vertices[3 * idx.vertex_index + 0];
					float vy = attrib.vertices[3 * idx.vertex_index + 1];
					float vz = attrib.vertices[3 * idx.vertex_index + 2];
					float nx = attrib.normals[3 * idx.normal_index + 0];
					float ny = attrib.normals[3 * idx.normal_index + 1];
					float nz = attrib.normals[3 * idx.normal_index + 2];
					float tx = 0.0f;
					float ty = 0.0f;

					if (idx.texcoord_index != -1) {

						tx = attrib.texcoords[2 * idx.texcoord_index + 0];
						ty = attrib.texcoords[2 * idx.texcoord_index + 1];
					}

					glm::vec3 vertexPosition(vx, vy, vz);
					glm::vec3 vertexNormal(nx, ny, nz);
					glm::vec2 vertexTexCoords(tx, ty);

					gps::Vertex currentVertex;
					currentVertex.Position = vertexPosition;
					currentVertex.Normal = vertexNormal;
					currentVertex.TexCoords = vertexTexCoords;
					if (!skinVarf.empty()) currentVertex.Skin = skinVarf[idx.vertex_index];
					minim = glm::min(minim, vertexPosition);
					maxim = glm::max(maxim, vertexPosition);

					indices.push_back((GLuint)vertices.size());
					vertices.push_back(currentVertex);
				}

				index_offset += fv;
			}
		}

		for (size_t g = 0; g < grupMaterial.size(); g++) {

			std::vector<gps::Texture> textures;
			materialId = grupMaterial[g];

			if (materials.size() > 0) {

				if (materialId != -1) {

					std::string ambientTexturePath = materials[materialId].ambient_texname;

					if (!ambientTexturePath.empty()) {

						gps::Texture currentTexture;
						currentTexture = LoadTexture(basePath + ambientTexturePath, "ambientTexture");
						textures.push_back(currentTexture);
					}

					std::string diffuseTexturePath = materials[materialId].diffuse_texname;

					if (!diffuseTexturePath.empty()) {

						gps::Texture currentTexture;
						currentTexture = LoadTexture(basePath + diffuseTexturePath, "diffuseTexture");
						textures.push_back(currentTexture);
					}

					std::string specularTexturePath = materials[materialId].specular_texname;

					if (!specularTexturePath.empty()) {

						gps::Texture currentTexture;
						currentTexture = LoadTexture(basePath + specularTexturePath, "specularTexture");
						textures.push_back(currentTexture);
					}
				}
			}

			if (!grupIndici[g].empty()) {
				meshes.emplace_back(grupVarfuri[g], grupIndici[g], textures);
				if (materialId >= 0 && materialId < (int)materials.size())
					meshes.back().materialName = materials[materialId].name;
			}
		}
	}

	gps::Texture Model3D::LoadTexture(std::string path, std::string type) {

			for (int i = 0; i < loadedTextures.size(); i++) {

				if (loadedTextures[i].path == path)	{

					return loadedTextures[i];
				}
			}

			gps::Texture currentTexture;
			currentTexture.id = ReadTextureFromFile(path.c_str());
			currentTexture.type = std::string(type);
			currentTexture.path = path;

			loadedTextures.push_back(currentTexture);

			return currentTexture;
		}

	GLuint Model3D::ReadTextureFromFile(const char* file_name) {

		int x, y, n;
		int force_channels = 4;
		std::string date;
		unsigned char* image_data = NULL;
		if (citesteResursa(file_name, date))
			image_data = stbi_load_from_memory((const unsigned char*)date.data(), (int)date.size(), &x, &y, &n, force_channels);

		if (!image_data) {
			fprintf(stderr, "ERROR: could not load %s\n", file_name);
			return false;
		}
		if ((x & (x - 1)) != 0 || (y & (y - 1)) != 0) {
			fprintf(
				stderr, "WARNING: texture %s is not power-of-2 dimensions\n", file_name
			);
		}

		int width_in_bytes = x * 4;
		unsigned char *top = NULL;
		unsigned char *bottom = NULL;
		unsigned char temp = 0;
		int half_height = y / 2;

		for (int row = 0; row < half_height; row++) {

			top = image_data + row * width_in_bytes;
			bottom = image_data + (y - row - 1) * width_in_bytes;

			for (int col = 0; col < width_in_bytes; col++) {

				temp = *top;
				*top = *bottom;
				*bottom = temp;
				top++;
				bottom++;
			}
		}

		GLuint textureID;
		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_2D, textureID);
		glTexImage2D(
			GL_TEXTURE_2D,
			0,
			GL_SRGB,
			x,
			y,
			0,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			image_data
		);
		stbi_image_free(image_data);
		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glBindTexture(GL_TEXTURE_2D, 0);

		return textureID;
	}

	Model3D::~Model3D() {

        for (size_t i = 0; i < loadedTextures.size(); i++) {

            glDeleteTextures(1, &loadedTextures.at(i).id);
        }

        for (size_t i = 0; i < meshes.size(); i++) {

            GLuint VBO = meshes.at(i).getBuffers().VBO;
            GLuint EBO = meshes.at(i).getBuffers().EBO;
            GLuint VAO = meshes.at(i).getBuffers().VAO;
            glDeleteBuffers(1, &VBO);
            glDeleteBuffers(1, &EBO);
            glDeleteVertexArrays(1, &VAO);
        }
	}
}
