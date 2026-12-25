#pragma once
// lume.h - lumea fizica: toate triunghiurile scenei intr-o grila (vazuta de sus), pentru
//          inaltimea solului sub personaje, ciocniri cu peretii si raze (camera din spatele jucatorului)

#include <vector>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

struct Lume {
	std::vector<glm::vec3> tri;        // 3 puncte pentru fiecare triunghi
	std::vector<glm::vec3> normala;    // normala fiecarui triunghi
	float celula = 8.0f;               // latura unei celule din grila
	float x0 = 0, z0 = 0;              // coltul grilei
	int nx = 0, nz = 0;
	std::vector<int> start;            // grila compacta: triunghiurile celulei c sunt lista[start[c] .. start[c+1])
	std::vector<int> lista;

	// personajele statice (oameni, droizi, animale) sunt cilindri verticali, nu triunghiuri: mai simplu si mai rapid
	// coordonate: x, z = centrul vazut de sus in planul podelei, raza = cat de lat e, y0, y1 = inaltimea de jos si de sus a cilindrului, ca sa nu fii blocat de un personaj care este sub tine
	struct Cilindru { float x, z, raza, y0, y1; };
	std::vector<Cilindru> cilindri;
	void adaugaCilindru(float x, float z, float raza, float y0, float y1) { Cilindru c = { x, z, raza, y0, y1 }; cilindri.push_back(c); }

	// impinge sfera (orizontal) afara din cilindri
	// primeste pozitia jucatorului(sfera cu centru si raza) si o muta in afara oricarui cilindru care o intersecteaza
	bool impingeDinCilindri(glm::vec3& centru, float raza) const {
		bool atins = false;
		for (size_t i = 0; i < cilindri.size(); i++) {
			const Cilindru& c = cilindri[i];
			// verificare verticala: daca jucatorul e mai jos de talpi sau mai sus de capul personajului, nu conteaza
			if (centru.y < c.y0 - raza || centru.y > c.y1 + raza) continue;
			// verificare orizontala: cat de departe e jucatorul de cilindru pe fiecare axa(pe centre)
			float dx = centru.x - c.x, dz = centru.z - c.z;
			// cat de departe trb sa fie centrele ca sa nu se atinga
			float r = raza + c.raza;
			// distanta dintre centrele jucatorului si cilindrului: daca e mai mare decat r, nu se ating
			float d2 = dx * dx + dz * dz;
			if (d2 >= r * r) continue;
			float d = sqrtf(d2);
			// daca jucatorul e exact pe centru cilindrului, impinge-l intr-o directie oarecare
			if (d < 1e-4f) { dx = 1.0f; dz = 0.0f; d = 1.0f; }
			// punem jucatorul pe marginea cilindrului: pornim din centrul cilindrului si mergem r pe directia spre jucator
			// (dx/d, dz/d) = directia de la cilindru spre jucator, de lungime 1; r = raza jucatorului + raza cilindrului
			centru.x = c.x + dx / d * r; centru.z = c.z + dz / d * r;
			atins = true;
		}
		return atins;
	}
	// harta pe un grid x = coloane z = linii: pentru fiecare celula, lista triunghiurilor care o ating (vazute de sus)
	int celulaX(float x) const { return std::min(nx - 1, std::max(0, (int)((x - x0) / celula))); }
	int celulaZ(float z) const { return std::min(nz - 1, std::max(0, (int)((z - z0) / celula))); }

	// pune fiecare triunghi in toate celulele atinse de cutia lui (vazuta de sus)
	void construieste() {
		int n = (int)tri.size() / 3;
		normala.resize(n);
		float mnx = 1e9f, mnz = 1e9f, mxx = -1e9f, mxz = -1e9f;
		for (int i = 0; i < n; i++) {
			glm::vec3 a = tri[3 * i], b = tri[3 * i + 1], c = tri[3 * i + 2];
			glm::vec3 nr = glm::cross(b - a, c - a);
			float l = glm::length(nr);
			// daca triunghiul e degenerat, normala lui e verticala (nu conteaza)
			normala[i] = l > 1e-12f ? nr / l : glm::vec3(0.0f, 1.0f, 0.0f);
			// calcul cel mai mic si cel mai mare x si z din toata scena, ca sa stim dimensiunea grilei (vazuta de sus)
			mnx = std::min(mnx, std::min(a.x, std::min(b.x, c.x))); mxx = std::max(mxx, std::max(a.x, std::max(b.x, c.x)));
			mnz = std::min(mnz, std::min(a.z, std::min(b.z, c.z))); mxz = std::max(mxz, std::max(a.z, std::max(b.z, c.z)));
		}
		while (((mxx - mnx) / celula) * ((mxz - mnz) / celula) > 4.0e6f) celula *= 2.0f;   // grila de maxim ~4 milioane de celule, daca e peste, dublam dimensiunea celulei pana este ok dimensiunea
		x0 = mnx; z0 = mnz;
		// nr de coloane si nr de linii din grila (vazuta de sus)
		nx = (int)((mxx - mnx) / celula) + 1; nz = (int)((mxz - mnz) / celula) + 1;
		// pregateste vectorul start, cu cate un loc pe celula, plus unul
		start.assign((size_t)nx * nz + 1, 0);
		for (int pas = 0; pas < 2; pas++) {        // pasul 0 numara, pasul 1 completeaza
			std::vector<int> pozitie;
			if (pas == 1) {
				for (size_t c = 1; c < start.size(); c++) start[c] += start[c - 1];
				lista.resize(start.back());
				pozitie.assign(start.begin(), start.end() - 1);
			}
			for (int i = 0; i < n; i++) {
				glm::vec3 a = tri[3 * i], b = tri[3 * i + 1], c = tri[3 * i + 2];
				// ax si bx sunt prima si ultima coloana(celulaX) atinsa de triunghi, az si bz sunt prima si ultima linie(celulaZ) atinsa de triunghi
				int ax = celulaX(std::min(a.x, std::min(b.x, c.x))), bx = celulaX(std::max(a.x, std::max(b.x, c.x)));
				int az = celulaZ(std::min(a.z, std::min(b.z, c.z))), bz = celulaZ(std::max(a.z, std::max(b.z, c.z)));
				
				//trecem prin toate celulele din acel dreptunghi, un triunghi poate fi in mai multe celule, dar nu in toate
				for (int z = az; z <= bz; z++)
					for (int x = ax; x <= bx; x++) {
						// grila ca un vector, k = indexul celulei (coloana + linia * nr coloane)
						size_t k = (size_t)z * nx + x;
						if (pas == 0) start[k + 1]++; // doar numaram cate triunghiuri intra in celula k
						else lista[pozitie[k]++] = i; // punem triunghiul i in celula k, la pozitia curenta, si mutam pozitia curenta la urmatorul loc
					}
			}
		}
	}

	// inaltimea celui mai inalt sol (triunghi aproape orizontal) sub punctul (x, z), care nu e mai sus de yMax
	float inaltimeSol(float x, float z, float yMax, float yLipsa = -1e9f) const {
		if (nx == 0) return yLipsa;
		size_t k = (size_t)celulaZ(z) * nx + celulaX(x); // nr celulei in care este punctul (x, z)
		float best = yLipsa;
		for (int j = start[k]; j < start[k + 1]; j++) { // trecem prin triunghiurile celulei k
			int i = lista[j]; // nr triunghiului
			if (std::fabs(normala[i].y) < 0.6f) continue; // daca normal triunghiului nu are Y mare, inseamna ca triunghiul e aproape vertical (perete) si nu conteaza pentru sol
			glm::vec3 a = tri[3 * i], b = tri[3 * i + 1], c = tri[3 * i + 2];
			// coordonate baricentrice ale punctului (x, z) in triunghiul abc, privit de sus
			float d = (b.z - c.z) * (a.x - c.x) + (c.x - b.x) * (a.z - c.z);
			// d aproape 0: triunghiul vazut de sus e o linie (vertical), nu are arie -> sarim peste el
			if (std::fabs(d) < 1e-9f) continue;
			// u = cat de aproape e punctul de coltul a
			float u = ((b.z - c.z) * (x - c.x) + (c.x - b.x) * (z - c.z)) / d;
			// v = cat de aproape e punctul de coltul b (pentru c ramane 1 - u - v)
			float v = ((c.z - a.z) * (x - c.x) + (a.x - c.x) * (z - c.z)) / d;
			// punctul e in triunghi doar daca u >= 0, v >= 0 si u + v <= 1 (1e-4 = toleranta pentru zecimale)
			if (u < -1e-4f || v < -1e-4f || u + v > 1.0001f) continue;
			// inaltimea triunghiului in punct: media ponderata a inaltimilor celor 3 colturi
			float y = u * a.y + v * b.y + (1.0f - u - v) * c.y;
			// retinem cea mai mare inaltime care nu e deasupra lui yMax
			if (y <= yMax && y > best) best = y;
		}
		return best;
	}

	// cel mai apropiat punct de p pe triunghiul abc (Ericson, Real-Time Collision Detection), ca sa nu poti intra in pereti
    // triunghiul se imparte in 7 zone: 3 colturi, 3 margini si interiorul; vedem in care zona e p
	static glm::vec3 punctPeTriunghi(glm::vec3 p, glm::vec3 a, glm::vec3 b, glm::vec3 c) {
		// ab, ac = laturile din coltul a; ap = de la a la p
		glm::vec3 ab = b - a, ac = c - a, ap = p - a;
		// d1, d2 = cat de departe e p pe directia laturilor ab si ac, de la a (negativ = in spatele lui a)
		float d1 = glm::dot(ab, ap), d2 = glm::dot(ac, ap);
		// p e in spatele lui a pe ambele laturi: cel mai apropiat punct e coltul a
		if (d1 <= 0 && d2 <= 0) return a;
		// la fel, dar privind din coltul b
		glm::vec3 bp = p - b; float d3 = glm::dot(ab, bp), d4 = glm::dot(ac, bp);
		// p e in zona coltului b: cel mai apropiat punct e b
		if (d3 >= 0 && d4 <= d3) return b;
		// vc <= 0 inseamna ca p e in afara laturii ab
		float vc = d1 * d4 - d3 * d2;
		// p e in zona laturii ab: cel mai apropiat punct e pe latura ab, la fractiunea d1 / (d1 - d3) din ea
		if (vc <= 0 && d1 >= 0 && d3 <= 0) return a + ab * (d1 / (d1 - d3));
		// la fel, privind din coltul c
		glm::vec3 cp = p - c; float d5 = glm::dot(ab, cp), d6 = glm::dot(ac, cp);
		// p e in zona coltului c: cel mai apropiat punct e c
		if (d6 >= 0 && d5 <= d6) return c;
		// vb <= 0 inseamna ca p e in afara laturii ac
		float vb = d5 * d2 - d1 * d6;
		// p e in zona laturii ac: cel mai apropiat punct e pe latura ac
		if (vb <= 0 && d2 >= 0 && d6 <= 0) return a + ac * (d2 / (d2 - d6));
		// va <= 0 inseamna ca p e in afara laturii bc
		float va = d3 * d6 - d5 * d4;
		// p e in zona laturii bc: cel mai apropiat punct e pe latura bc
		if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) return b + (c - b) * ((d4 - d3) / ((d4 - d3) + (d5 - d6)));
		// altfel p e deasupra interiorului triunghiului: cel mai apropiat punct e proiectia lui p pe triunghi
		float den = 1.0f / (va + vb + vc);
		return a + ab * (vb * den) + ac * (vc * den);
	}

	// primul triunghi lovit de raza care pleaca din o pe directia d (lungime 1), mai aproape de "departe"
	// mergem din celula in celula de-a lungul razei, deci testam doar triunghiurile de langa ea; t = distanta pana la impact
	bool raza(glm::vec3 o, glm::vec3 d, float departe, float& t) const {
		t = departe;
		if (nx == 0) return false;
		bool lovit = false;
		int cx = (int)floorf((o.x - x0) / celula), cz = (int)floorf((o.z - z0) / celula);
		const int sensX = d.x > 0.0f ? 1 : -1, sensZ = d.z > 0.0f ? 1 : -1;
		// distanta pe raza dintre doua linii ale grilei si pana la prima linie, pe fiecare axa
		const float pasX = std::fabs(d.x) > 1e-7f ? celula / std::fabs(d.x) : 1e30f;
		const float pasZ = std::fabs(d.z) > 1e-7f ? celula / std::fabs(d.z) : 1e30f;
		float urmX = pasX < 1e30f ? (x0 + (cx + (sensX > 0 ? 1 : 0)) * celula - o.x) / d.x : 1e30f;
		float urmZ = pasZ < 1e30f ? (z0 + (cz + (sensZ > 0 ? 1 : 0)) * celula - o.z) / d.z : 1e30f;
		// ne oprim cand celula urmatoare incepe dupa cel mai apropiat impact
		for (float intrare = 0.0f; intrare <= t;) {
			if (cx >= 0 && cx < nx && cz >= 0 && cz < nz) {
				size_t k = (size_t)cz * nx + cx;
				for (int j = start[k]; j < start[k + 1]; j++) {
					const int i = lista[j];
					const float dist = razaTriunghi(o, d, tri[3 * i], tri[3 * i + 1], tri[3 * i + 2]);
					if (dist >= 0.0f && dist < t) { t = dist; lovit = true; }
				}
			}
			if (urmX < urmZ) { intrare = urmX; urmX += pasX; cx += sensX; }
			else { intrare = urmZ; urmZ += pasZ; cz += sensZ; }
		}
		return lovit;
	}

	// distanta pana la triunghiul abc (din orice parte a lui) sau -1 daca raza nu il atinge (Moller-Trumbore)
	static float razaTriunghi(glm::vec3 o, glm::vec3 d, glm::vec3 a, glm::vec3 b, glm::vec3 c) {
		const glm::vec3 ab = b - a, ac = c - a, p = glm::cross(d, ac);
		const float det = glm::dot(ab, p);
		if (std::fabs(det) < 1e-9f) return -1.0f;          // raza e paralela cu triunghiul
		const glm::vec3 ao = o - a, q = glm::cross(ao, ab);
		// u, v = coordonatele baricentrice ale punctului de impact
		const float u = glm::dot(ao, p) / det, v = glm::dot(d, q) / det;
		if (u < 0.0f || v < 0.0f || u + v > 1.0f) return -1.0f;
		return glm::dot(ac, q) / det;
	}

	// impinge o sfera (doar orizontal) afara din peretii cu care se intersecteaza; true = a atins ceva
	bool impingeSfera(glm::vec3& centru, float raza) const {
		if (nx == 0) return false;
		bool atins = false;
		// celulele atinse de patratul din jurul sferei (centru +- raza), vazut de sus
		int ax = celulaX(centru.x - raza), bx = celulaX(centru.x + raza);
		int az = celulaZ(centru.z - raza), bz = celulaZ(centru.z + raza);
		for (int z = az; z <= bz; z++)
			for (int x = ax; x <= bx; x++) {
				size_t k = (size_t)z * nx + x;                        // numarul celulei
				for (int j = start[k]; j < start[k + 1]; j++) {      // triunghiurile din celula
					int i = lista[j];
					if (std::fabs(normala[i].y) >= 0.6f) continue;   // solul il trateaza inaltimeSol
					// peretele: daca sfera il atinge, e impinsa afara
					if (impingeDinTriunghi(centru, raza, tri[3 * i], tri[3 * i + 1], tri[3 * i + 2], normala[i])) atins = true;
				}
			}
		// la final, ciocnirea cu personajele (cilindrii)
		if (impingeDinCilindri(centru, raza)) atins = true;
		return atins;
	}

	static bool impingeDinTriunghi(glm::vec3& centru, float raza, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 n) {
		// q = punctul din triunghi cel mai apropiat de centrul sferei
		glm::vec3 q = punctPeTriunghi(centru, a, b, c);
		// d = de la perete spre centrul sferei
		glm::vec3 d = centru - q;
		// distanta la patrat >= raza la patrat: sfera nu atinge peretele
		if (glm::dot(d, d) >= raza * raza) return false;
		// h = aceeasi directie, dar doar pe orizontala (impingem doar pe orizontala, nu in sus/jos)
		glm::vec3 h(d.x, 0.0f, d.z);
		float lh = glm::length(h);
		if (lh < 1e-4f) {                          // centrul chiar pe perete: impinge pe normala
			// nu avem directie din d, folosim normala peretelui (tot pe orizontala)
			h = glm::vec3(n.x, 0.0f, n.z); lh = glm::length(h);
			if (lh < 1e-4f) return false;                         // perete orizontal, nu avem in ce directie sa impingem
			if (glm::dot(h, centru - a) < 0) h = -h;             // normala trebuie sa arate spre partea unde e sfera
			h /= lh; centru += h * raza; return true;            // il mutam cu raza, pe normala
		}
		float dist = glm::length(d);                               // distanta reala pana la perete
		// impingem pe directia h cu cat a intrat sfera in perete (raza - dist), plus 0.001 ca sa nu mai atinga
		centru += (h / lh) * (raza - dist + 0.001f);
		return true;
	}
};
