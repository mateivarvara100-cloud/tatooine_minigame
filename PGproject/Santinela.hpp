#pragma once

#include <functional>
#include <random>
#include <vector>
#include <glm/glm.hpp>
#include "Navigatie.hpp"

enum class StareSantinela { Coboara, Patrula, Cauta, Ataca, Revine, Oprita, Cade, Distrusa };
enum class Semnal { Banuieste, Avertizeaza, Trage, Alarma, PierdeUrma, Explodeaza, Detoneaza };
enum class FelSantinela { Obisnuita, Rapida, Grea };

struct TiparSantinela { float viata, raza, plutire, vitezaMers, vitezaLaterala; };
const TiparSantinela& tiparSantinela(FelSantinela fel);

struct EvenimentSantinela {
	Semnal ce;
	int cine;
	glm::vec3 poz, directie;
};

struct Imprejurimi {
	const Navigatie* harta = nullptr;
	std::function<bool(glm::vec3, glm::vec3)> seVede;
	glm::vec3 jucator = glm::vec3(0.0f), vitezaJucator = glm::vec3(0.0f);
	bool jucatorInViata = true;
	bool alarmaData = false;
	float vedere = 1.0f, vant = 0.0f;
	bool jucatorAdapostit = false;
	glm::vec3 poarta = glm::vec3(0.0f);
	float latimePoarta = 0.0f;
};

class Santinela {
public:
	static constexpr float RAZA_DETONARE = 4.2f, SECUNDE_EPAVA = 8.0f;
	static constexpr float VEDERE = 62.0f, SEMIUNGHI = 38.0f;
	static constexpr float VITEZA_FOC = 110.0f;
	static constexpr float SECUNDE_APEL = 2.0f;

	void incepePatrula(int numar, const std::vector<glm::vec2>& traseu, bool circuit, const Navigatie& harta);
	void incepeVanatoarea(int numar, glm::vec2 loc, glm::vec3 jucator, const Navigatie& harta);
	void incepeAsaltul(int numar, unsigned samanta, FelSantinela fel, glm::vec2 loc, glm::vec3 poarta, const Navigatie& harta);
	void actualizeaza(float dt, const Imprejurimi& lume, std::vector<EvenimentSantinela>& evenimente);

	bool loveste(float putere, glm::vec3 directie, glm::vec3 jucator);
	bool aude(glm::vec3 loc, float raza);
	void cheama(glm::vec3 loc);
	void opreste();
	void impinge(glm::vec2 d, const Navigatie& harta);
	void arunca(glm::vec3 viteza);
	void lasaLaJucator(bool voie) { voie_ = voie; }
	void amageste(bool spreJucator) { spreJucator_ = spreJucator; }

	bool activa() const { return stare_ != StareSantinela::Oprita && !cazuta(); }
	bool cazuta() const { return stare_ == StareSantinela::Cade || stare_ == StareSantinela::Distrusa; }
	bool ataca() const { return stare_ == StareSantinela::Ataca; }
	bool transmite() const { return ataca() && apel_ > 0.0f && apel_ < 1.0f; }
	bool vaneaza() const { return vanator_; }
	bool peJucator() const { return ataca() && spreJucator_ && voie_; }
	bool seVede() const { return stare_ != StareSantinela::Distrusa || (fel_ != FelSantinela::Rapida && timpStare_ < SECUNDE_EPAVA); }
	bool locLiber() const { return stare_ == StareSantinela::Distrusa && timpStare_ > SECUNDE_EPAVA + 0.5f; }

	StareSantinela stare() const { return stare_; }
	FelSantinela fel() const { return fel_; }
	float raza() const { return tiparSantinela(fel_).raza; }
	float plutire() const { return tiparSantinela(fel_).plutire; }
	float viata() const { return viata_; }
	float viataPlina() const { return tiparSantinela(fel_).viata; }
	glm::vec3 soc() const;
	float atentie() const { return atentie_; }
	float apel() const { return apel_; }
	float clipire() const { return clipire_; }
	float timpInStare() const { return timpStare_; }
	glm::vec3 poz() const { return poz_; }
	glm::vec3 poz(float f) const { return glm::mix(pozVeche_, poz_, f); }
	float unghi(float f) const { return unghiVechi_ + (unghi_ - unghiVechi_) * f; }
	float privire(float f) const { return privireVeche_ + (privire_ - privireVeche_) * f; }
	float ruliu(float f) const { return ruliuVechi_ + (ruliu_ - ruliuVechi_) * f; }
	glm::vec3 viteza() const { return viteza_; }
	glm::vec3 directie() const;
	glm::vec3 gura(int tun) const;

private:
	void schimba(StareSantinela s);
	void priveste(float dt, const Imprejurimi& lume);
	void patruleaza(float dt, const Navigatie& harta);
	void cauta(float dt, const Imprejurimi& lume, std::vector<EvenimentSantinela>& e);
	void ataca(float dt, const Imprejurimi& lume, std::vector<EvenimentSantinela>& e);
	void asediaza(float dt, const Imprejurimi& lume, std::vector<EvenimentSantinela>& e);
	void navaleste(float dt, const Imprejurimi& lume, std::vector<EvenimentSantinela>& e);
	void alegePunctul(const Imprejurimi& lume);
	void trage(glm::vec3 tinta, float abatere, std::vector<EvenimentSantinela>& e);
	bool mergiSpre(glm::vec2 tinta, float viteza, float aproape, float dt, const Navigatie& harta);
	void misca(glm::vec2 vitezaDorita, float dt, const Navigatie& harta);
	void intoarce(glm::vec3 spre, float gradePeSecunda, float dt);
	void cade(float dt, const Navigatie& harta, std::vector<EvenimentSantinela>& e);
	float aleator(float a, float b) { return std::uniform_real_distribution<float>(a, b)(zar_); }

	int numar_ = 0;
	bool vanator_ = false, asalt_ = false, spreJucator_ = true, voie_ = true;
	FelSantinela fel_ = FelSantinela::Obisnuita;
	StareSantinela stare_ = StareSantinela::Patrula;
	glm::vec3 poz_ = glm::vec3(0.0f), pozVeche_ = glm::vec3(0.0f), viteza_ = glm::vec3(0.0f);
	float unghi_ = 0.0f, unghiVechi_ = 0.0f, privire_ = 0.0f, privireVeche_ = 0.0f, ruliu_ = 0.0f, ruliuVechi_ = 0.0f;
	float viata_ = 100.0f, atentie_ = 0.0f, apel_ = 0.0f, clipire_ = 0.0f, timpStare_ = 0.0f;
	float urmatoareaPrivire_ = 0.0f, faraContact_ = 0.0f, avertizare_ = 0.0f, pauzaFoc_ = 0.0f, schimbaSensul_ = 0.0f, sens_ = 1.0f;
	int focuriRafala_ = 0, tun_ = 0;
	bool vede_ = false, grabita_ = false, ajunsa_ = false;
	glm::vec3 ultimaPozitie_ = glm::vec3(0.0f), punct_ = glm::vec3(0.0f);
	glm::vec3 directieSoc_ = glm::vec3(0.0f);
	float varstaSoc_ = 10.0f, tarieSoc_ = 0.0f, pauzaDrum_ = 0.0f, schimbaTinta_ = 0.0f;

	std::vector<glm::vec2> traseu_, drum_;
	bool circuit_ = false;
	int urmatorul_ = 0, pasTraseu_ = 1;
	size_t pasDrum_ = 0;
	glm::vec2 tintaDrum_ = glm::vec2(1e9f);
	std::mt19937 zar_;
};
