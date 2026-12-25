#pragma once

#include <random>
#include <vector>
#include "Santinela.hpp"

enum class FazaAparare { Pregatire, Val, Alegere, Cazuta };
enum class Bonus { Viata, Racire, Soldat, Reparatie };

class Aparare {
public:
	static constexpr float POARTA_PLINA = 100.0f, REPARATIE_VAL = 25.0f, REPARATIE_BONUS = 45.0f;
	static constexpr float SECUNDE_LANT = 4.0f, SECUNDE_ALEGERE = 20.0f;
	static constexpr int DROIZI_PENTRU_FORTA = 10, VAL_ASPRU = 12;

	void incepe(unsigned samanta);
	void actualizeaza(float dt, int droiziActivi);
	bool cereDroid(FelSantinela& fel, int droiziActivi);

	void droidDoborat(FelSantinela fel, bool deJucator, bool cuForta);
	bool lovestePoarta(float putere);
	bool folosesteForta();
	bool alege(int care, Bonus& ales);
	void adaugaSoldat() { soldati_++; }
	void incheie() { faza_ = FazaAparare::Cazuta; }

	FazaAparare faza() const { return faza_; }
	bool activa() const { return faza_ != FazaAparare::Cazuta; }
	int val() const { return val_; }
	int ramasi(int droiziActivi) const { return (int)coada_.size() + droiziActivi; }
	float asteptare() const { return asteptare_; }
	float timpInFaza() const { return timpFaza_; }
	float poarta() const { return poarta_; }
	int scor() const { return scor_; }
	int multiplicator() const { return 1 + std::min(3, lant_ / 3); }
	float lant() const { return deLaDoborare_ < SECUNDE_LANT ? 1.0f - deLaDoborare_ / SECUNDE_LANT : 0.0f; }
	int doborati() const { return doborati_; }
	int spreForta() const { return spreForta_; }
	int forte() const { return forte_; }
	int soldati() const { return soldati_; }
	bool furtuna() const { return val_ % 4 == 0 && val_ > 0 && (faza_ == FazaAparare::Val || faza_ == FazaAparare::Pregatire); }
	double timp() const { return timp_; }
	const std::vector<Bonus>& variante() const { return variante_; }

	float asprime() const { return 1.0f + 0.06f * std::max(0, val_ - VAL_ASPRU); }
	float putereDroid() const { return std::min(8.0f, 3.0f + 0.4f * val_) * asprime(); }
	int tragatoriPeJucator() const { return val_ < VAL_ASPRU ? 1 + (val_ + 1) / 3 : 5 + (val_ - VAL_ASPRU) / 4; }

private:
	void pregatesteValul(float secunde);
	int activiMaxim() const { return std::min(24, 3 + (val_ + 1) / 2); }

	FazaAparare faza_ = FazaAparare::Pregatire;
	std::vector<FelSantinela> coada_;
	int val_ = 0, scor_ = 0, lant_ = 0, doborati_ = 0, spreForta_ = 0, forte_ = 0, soldati_ = 0;
	float poarta_ = POARTA_PLINA, asteptare_ = 0.0f, timpFaza_ = 0.0f, pauzaDroid_ = 0.0f, deLaDoborare_ = 100.0f;
	double timp_ = 0.0;
	std::vector<Bonus> variante_ = { Bonus::Viata, Bonus::Racire, Bonus::Soldat };
	std::mt19937 zar_;
};
