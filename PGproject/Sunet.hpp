#pragma once

#include <memory>
#include <string>
#include <glm/glm.hpp>

enum Zgomot {
	Z_FOC, Z_FOC_SANTINELA, Z_LOVIT, Z_PERETE, Z_EXPLOZIE, Z_PAS_NISIP, Z_PAS_PIATRA, Z_PAS_METAL, Z_USA_DESCHIDE, Z_USA_INCHIDE,
	Z_RANIT, Z_AVERTIZARE, Z_BANUIESTE, Z_PIERDE_URMA, Z_APEL, Z_ALARMA, Z_SUPRAINCALZIRE, Z_ARMA_RACITA, Z_RETEA_OPRITA, Z_MEMORIE,
	Z_MARCAJ, Z_DOBORAT, Z_OBIECTIV, Z_COD, Z_MENIU, Z_VICTORIE, Z_INFRANGERE, Z_VANT, Z_MURMUR, Z_ZUMZET, Z_FURTUNA,
	Z_IZBITURA, Z_FOC_GREU, Z_BIP, Z_SCUT, Z_SCUT_CADE, Z_VAL, Z_FORTA, Z_FORTA_GATA, Z_SABIE, Z_VADER, NR_ZGOMOTE
};

class Sunet {
public:
	static constexpr int CANALE = 16;

	Sunet();
	~Sunet();
	bool porneste(const std::string& folder, bool faraPlaca = false);
	void opreste();

	void ascultator(glm::vec3 poz, glm::vec3 fata);
	void volum(float v);
	void reda(Zgomot z, float volum = 1.0f, float ton = 1.0f);
	void redaLa(Zgomot z, glm::vec3 poz, float volum = 1.0f, float ton = 1.0f);
	void bucla(int canal, Zgomot z, float volum);
	void buclaLa(int canal, Zgomot z, glm::vec3 poz, float volum);
	void tacere();
	int amesteca(float* esantioane, int cadre);

private:
	struct Motor;
	void porneste(Zgomot z, const glm::vec3* poz, float volum, float ton);
	void pornesteBucla(int canal, Zgomot z, const glm::vec3* poz, float volum);
	std::unique_ptr<Motor> motor_;
};
