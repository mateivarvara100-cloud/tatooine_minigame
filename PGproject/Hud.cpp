#include "Hud.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <glm/gtc/type_ptr.hpp>

#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "stb_truetype.h"

// Literele se pastreaza ca distanta pana la contur (SDF), nu ca pixeli: raman clare la orice marime.
static const int LATURA_ATLAS = 1024;
static const float MARIME_ATLAS = 52.0f;
static const int MARGINE_SDF = 7;

int urmatorulCaracter(const std::string& t, size_t& i) {
	unsigned char c = (unsigned char)t[i++];
	int continuari = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
	int cod = continuari == 0 ? c : c & (0x3F >> continuari);
	while (continuari-- > 0 && i < t.size()) cod = (cod << 6) | ((unsigned char)t[i++] & 0x3F);
	return cod;
}

bool Hud::incarcaFont(const std::string& fisier, Font f, std::vector<unsigned char>& atlas, int& x, int& y, int& rand) {
	std::ifstream in(fisier, std::ios::binary);
	std::vector<unsigned char> ttf((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	stbtt_fontinfo info;
	if (ttf.empty() || !stbtt_InitFont(&info, ttf.data(), stbtt_GetFontOffsetForIndex(ttf.data(), 0))) {
		fprintf(stderr, "ERROR: nu pot citi fontul %s\n", fisier.c_str());
		return false;
	}
	const float scala = stbtt_ScaleForPixelHeight(&info, MARIME_ATLAS);

	std::vector<int> coduri;
	for (int c = 32; c < 127; c++) coduri.push_back(c);
	const std::string extra = "\xC4\x82\xC3\x82\xC3\x8E\xC8\x98\xC8\x9A\xC4\x83\xC3\xA2\xC3\xAE\xC8\x99\xC8\x9B\xC2\xB7\xE2\x80\x93\xE2\x80\xA6";   // Ă Â Î Ș Ț ă â î ș ț · – …
	for (size_t i = 0; i < extra.size();) coduri.push_back(urmatorulCaracter(extra, i));

	for (int cod : coduri) {
		int glif = stbtt_FindGlyphIndex(&info, cod);
		// fontul are ț desenat corect (cu virgula), dar la codul vechi, al lui t cu sedila
		if (glif == 0 && cod == 0x21A) glif = stbtt_FindGlyphIndex(&info, 0x162);
		if (glif == 0 && cod == 0x21B) glif = stbtt_FindGlyphIndex(&info, 0x163);
		int avans, stanga, w = 0, h = 0, dx = 0, dy = 0;
		stbtt_GetGlyphHMetrics(&info, glif, &avans, &stanga);
		Litera l;
		l.avans = avans * scala;
		unsigned char* sdf = stbtt_GetGlyphSDF(&info, scala, glif, MARGINE_SDF, 128, 128.0f / MARGINE_SDF, &w, &h, &dx, &dy);
		if (sdf) {
			if (x + w > LATURA_ATLAS) { x = 1; y += rand + 1; rand = 0; }
			if (y + h > LATURA_ATLAS) { fprintf(stderr, "ERROR: literele nu incap in atlas\n"); stbtt_FreeSDF(sdf, NULL); return false; }
			for (int r = 0; r < h; r++) std::copy(sdf + r * w, sdf + (r + 1) * w, atlas.begin() + (size_t)(y + r) * LATURA_ATLAS + x);
			l.uv0 = glm::vec2(x, y) / (float)LATURA_ATLAS;
			l.uv1 = glm::vec2(x + w, y + h) / (float)LATURA_ATLAS;
			l.deplasare = glm::vec2(dx, dy);
			l.marime = glm::vec2(w, h);
			x += w + 1;
			rand = std::max(rand, h);
			stbtt_FreeSDF(sdf, NULL);
		}
		litere_[f][cod] = l;
	}
	return true;
}

bool Hud::incarca(const std::string& fontNormal, const std::string& fontGros) {
	std::vector<unsigned char> atlas((size_t)LATURA_ATLAS * LATURA_ATLAS, 0);
	int x = 1, y = 1, rand = 0;   // un pixel liber la margine: uv.x negativ inseamna in shader "fara litera"
	if (!incarcaFont(fontNormal, NORMAL, atlas, x, y, rand) || !incarcaFont(fontGros, GROS, atlas, x, y, rand)) return false;

	glGenTextures(1, &textura_);
	glBindTexture(GL_TEXTURE_2D, textura_);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, LATURA_ATLAS, LATURA_ATLAS, 0, GL_RED, GL_UNSIGNED_BYTE, atlas.data());
	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glBindTexture(GL_TEXTURE_2D, 0);

	glGenVertexArrays(1, &vao_);
	glGenBuffers(1, &vbo_);
	glBindVertexArray(vao_);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Varf), (void*)offsetof(Varf, poz));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Varf), (void*)offsetof(Varf, uv));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Varf), (void*)offsetof(Varf, culoare));
	glBindVertexArray(0);

	shader_.loadShader("shaders/hud.vert", "shaders/hud.frag");
	return true;
}

void Hud::incepe(int latimePixeli, int inaltimePixeli) {
	varfuri_.clear();
	latime_ = 1080.0f * latimePixeli / std::max(1, inaltimePixeli);
}

void Hud::termina() {
	if (varfuri_.empty()) return;
	shader_.useShaderProgram();
	glUniform2f(glGetUniformLocation(shader_.shaderProgram, "ecran"), latime_, 1080.0f);
	glUniform1i(glGetUniformLocation(shader_.shaderProgram, "atlas"), 0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textura_);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindVertexArray(vao_);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_);
	glBufferData(GL_ARRAY_BUFFER, varfuri_.size() * sizeof(Varf), varfuri_.data(), GL_STREAM_DRAW);
	glDrawArrays(GL_TRIANGLES, 0, (GLsizei)varfuri_.size());
	glBindVertexArray(0);
	glBindTexture(GL_TEXTURE_2D, 0);
	glDisable(GL_BLEND);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
}

void Hud::degrade(float x, float y, float w, float h, glm::vec4 stanga, glm::vec4 dreapta) {
	const glm::vec2 faraTextura(-1.0f);
	const Varf a{ {x, y}, faraTextura, stanga }, b{ {x + w, y}, faraTextura, dreapta },
		c{ {x + w, y + h}, faraTextura, dreapta }, d{ {x, y + h}, faraTextura, stanga };
	varfuri_.insert(varfuri_.end(), { a, b, c, a, c, d });
}

void Hud::patrulater(glm::vec2 a, glm::vec2 b, glm::vec2 c, glm::vec2 d, glm::vec4 culoare) {
	const glm::vec2 faraTextura(-1.0f);
	const Varf va{ a, faraTextura, culoare }, vb{ b, faraTextura, culoare }, vc{ c, faraTextura, culoare }, vd{ d, faraTextura, culoare };
	varfuri_.insert(varfuri_.end(), { va, vb, vc, va, vc, vd });
}

void Hud::linie(glm::vec2 a, glm::vec2 b, float grosime, glm::vec4 culoare) {
	glm::vec2 d = b - a;
	float l = glm::length(d);
	if (l < 0.001f) return;
	glm::vec2 n = glm::vec2(-d.y, d.x) / l * (grosime * 0.5f);
	patrulater(a - n, b - n, b + n, a + n, culoare);
}

void Hud::arc(glm::vec2 centru, float raza, float grosime, float parte, glm::vec4 culoare) {
	const int bucati = (int)ceilf(48 * glm::clamp(parte, 0.0f, 1.0f));
	const float total = 6.2831853f * glm::clamp(parte, 0.0f, 1.0f);
	for (int i = 0; i < bucati; i++) {
		float u0 = total * i / bucati, u1 = total * (i + 1) / bucati;
		glm::vec2 d0(sinf(u0), -cosf(u0)), d1(sinf(u1), -cosf(u1));
		patrulater(centru + d0 * raza, centru + d1 * raza, centru + d1 * (raza - grosime), centru + d0 * (raza - grosime), culoare);
	}
}

const Hud::Litera* Hud::gaseste(Font f, int cod) const {
	auto i = litere_[f].find(cod);
	if (i == litere_[f].end()) i = litere_[f].find('?');
	return i == litere_[f].end() ? nullptr : &i->second;
}

float Hud::latimeText(float marime, const std::string& t, Font f, float spatiere) const {
	const float k = marime / MARIME_ATLAS;
	float x = 0.0f;
	for (size_t i = 0; i < t.size();)
		if (const Litera* l = gaseste(f, urmatorulCaracter(t, i))) x += l->avans * k + spatiere;
	return t.empty() ? 0.0f : x - spatiere;
}

float Hud::text(float x, float y, float marime, const std::string& t, glm::vec4 culoare, Aliniere a, Font f, float spatiere) {
	const float k = marime / MARIME_ATLAS;
	if (a != STANGA) x -= latimeText(marime, t, f, spatiere) * (a == CENTRU ? 0.5f : 1.0f);
	for (size_t i = 0; i < t.size();) {
		const Litera* l = gaseste(f, urmatorulCaracter(t, i));
		if (!l) continue;
		if (l->marime.x > 0.0f) {
			glm::vec2 p0 = glm::vec2(x, y) + l->deplasare * k, p1 = p0 + l->marime * k;
			const Varf va{ p0, l->uv0, culoare }, vb{ {p1.x, p0.y}, {l->uv1.x, l->uv0.y}, culoare },
				vc{ p1, l->uv1, culoare }, vd{ {p0.x, p1.y}, {l->uv0.x, l->uv1.y}, culoare };
			varfuri_.insert(varfuri_.end(), { va, vb, vc, va, vc, vd });
		}
		x += l->avans * k + spatiere;
	}
	return x;
}

std::vector<std::string> Hud::randuri(float marime, const std::string& t, float latimeMaxima, Font f) const {
	std::vector<std::string> gata;
	std::string rand;
	for (size_t i = 0; i < t.size();) {
		size_t j = t.find(' ', i);
		if (j == std::string::npos) j = t.size();
		std::string cuvant = t.substr(i, j - i);
		if (!rand.empty() && latimeText(marime, rand + " " + cuvant, f) > latimeMaxima) { gata.push_back(rand); rand.clear(); }
		rand += (rand.empty() ? "" : " ") + cuvant;
		i = j + 1;
	}
	if (!rand.empty()) gata.push_back(rand);
	return gata;
}
