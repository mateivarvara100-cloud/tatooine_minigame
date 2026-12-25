#pragma once

enum class Etapa { Curier, Releu, Predare, Final, Esuata };
enum class Eveniment { CurierAscultat, CodPrimit, ReteaOprita, MemorieLuata, MemoriePredata, JucatorDoborat };

class Misiune {
public:
	static constexpr int SANTINELE = 3;

	void incepe();
	void reiaDin(const Misiune& salvata);
	bool primeste(Eveniment e);
	void actualizeaza(float dt);

	void focTras() { if (!terminata()) focuri_++; }
	void focNimerit() { if (!terminata()) nimerite_++; }
	void folosesteSpeeder() { if (!terminata()) cuSpeeder_ = true; }
	void santinelaDoborata() { if (!terminata()) doborate_++; }
	bool daAlarma();

	Etapa etapa() const { return etapa_; }
	bool terminata() const { return etapa_ == Etapa::Final || etapa_ == Etapa::Esuata; }
	bool areMemoria() const { return etapa_ == Etapa::Predare; }
	bool areCodul() const { return cod_; }
	bool reteaOprita() const { return retea_; }
	bool alarma() const { return alarma_; }
	bool releulELiber() const { return retea_ || doborate_ >= SANTINELE; }
	bool vanatoare() const { return etapa_ == Etapa::Predare && !retea_; }
	double timp() const { return timp_; }
	int focuri() const { return focuri_; }
	int nimerite() const { return nimerite_; }
	int doborate() const { return doborate_; }
	int precizie() const { return focuri_ ? (100 * nimerite_ + focuri_ / 2) / focuri_ : 0; }
	int reluari() const { return reluari_; }
	bool cuSpeeder() const { return cuSpeeder_; }

private:
	Etapa etapa_ = Etapa::Curier;
	double timp_ = 0.0;
	int focuri_ = 0, nimerite_ = 0, doborate_ = 0, reluari_ = 0;
	bool cuSpeeder_ = false, cod_ = false, retea_ = false, alarma_ = false;
};
