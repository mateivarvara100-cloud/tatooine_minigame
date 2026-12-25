#pragma once

#include <algorithm>

class Arma {
public:
	static constexpr float PAUZA = 0.18f, CALDURA_PE_FOC = 0.07f, SECUNDE_BLOCATA = 1.5f;
	static constexpr float PUTERE = 25.0f;

	void raceste(float cat) { incalzire_ = std::max(0.35f * CALDURA_PE_FOC, incalzire_ * cat); }
	float incalzire() const { return incalzire_; }

	bool poateTrage() const { return pauza_ == 0.0f && !blocata(); }
	bool blocata() const { return blocata_ > 0.0f; }
	float caldura() const { return blocata() ? blocata_ / SECUNDE_BLOCATA : caldura_; }
	float pauza() const { return pauza_; }

	bool trage() {
		if (!poateTrage()) return false;
		pauza_ = PAUZA;
		deLaFoc_ = 0.0f;
		caldura_ += incalzire_;
		if (caldura_ > 0.999f) { blocata_ = SECUNDE_BLOCATA; caldura_ = 0.0f; }
		return true;
	}

	void actualizeaza(float dt) {
		pauza_ = std::max(0.0f, pauza_ - dt);
		deLaFoc_ += dt;
		if (blocata()) blocata_ = std::max(0.0f, blocata_ - dt);
		else if (deLaFoc_ > 0.35f) caldura_ = std::max(0.0f, caldura_ - 0.5f * dt);
	}

private:
	float pauza_ = 0.0f, caldura_ = 0.0f, blocata_ = 0.0f, deLaFoc_ = 10.0f, incalzire_ = CALDURA_PE_FOC;
};

class Viata {
public:
	static constexpr float PLINA = 100.0f;

	Viata() = default;
	explicit Viata(float asteptare) : asteptare_(asteptare) {}

	float maxim() const { return maxim_; }
	void creste(float cat, float limita) { maxim_ = std::min(limita, maxim_ + cat); if (inViata()) puncte_ = maxim_; }

	float puncte() const { return puncte_; }
	bool inViata() const { return puncte_ > 0.0f; }

	bool loveste(float putere) {
		if (!inViata()) return false;
		puncte_ = std::max(0.0f, puncte_ - putere);
		deLaLovitura_ = 0.0f;
		return !inViata();
	}

	void actualizeaza(float dt) {
		deLaLovitura_ += dt;
		if (inViata() && deLaLovitura_ > asteptare_) puncte_ = std::min(maxim_, puncte_ + 14.0f * dt);
	}

private:
	float puncte_ = PLINA, maxim_ = PLINA, asteptare_ = 6.0f, deLaLovitura_ = 100.0f;
};
