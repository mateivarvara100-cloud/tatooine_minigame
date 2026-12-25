#pragma once
// Misiune - etapele misiunii "Semnal pierdut". Nu stie nimic despre desen sau taste,
// deci poate fi testata separat (tests/test_misiune.cpp).

enum class Etapa { Curier, Releu, Predare, Final };
enum class Eveniment { CurierAscultat, MemorieLuata, MemoriePredata };

class Misiune {
public:
	void incepe();                       // runda noua, de la zero
	bool primeste(Eveniment e);          // false = evenimentul nu are sens acum si nu schimba nimic
	void actualizeaza(float dt);         // cronometrul merge doar cat timp misiunea e in desfasurare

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
	double timp_ = 0.0;                  // secunde
	int focuri_ = 0;
	bool cuSpeeder_ = false;
};
