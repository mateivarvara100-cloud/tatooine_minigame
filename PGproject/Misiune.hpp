#pragma once

enum class Etapa { Curier, Releu, Predare, Final };
enum class Eveniment { CurierAscultat, MemorieLuata, MemoriePredata };

class Misiune {
public:
	void incepe();
	bool primeste(Eveniment e);
	void actualizeaza(float dt);

	void focTras() { if (!terminata()) focuri_++; }
	void folosesteSpeeder() { if (!terminata()) cuSpeeder_ = true; }

	Etapa etapa() const { return etapa_; }
	bool terminata() const { return etapa_ == Etapa::Final; }
	bool areMemoria() const { return etapa_ == Etapa::Predare; }
	double timp() const { return timp_; }
	int focuri() const { return focuri_; }
	bool cuSpeeder() const { return cuSpeeder_; }

private:
	Etapa etapa_ = Etapa::Curier;
	double timp_ = 0.0;
	int focuri_ = 0;
	bool cuSpeeder_ = false;
};
