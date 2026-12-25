#include "Aparare.hpp"

#include <algorithm>

void Aparare::incepe(unsigned samanta) {
	*this = Aparare();
	zar_.seed(samanta);
	pregatesteValul(6.0f);
}

void Aparare::pregatesteValul(float secunde) {
	val_++;
	faza_ = FazaAparare::Pregatire;
	asteptare_ = secunde;
	timpFaza_ = 0.0f;
	const int normali = 3 + (val_ + 1) / 3;
	const int rapizi = val_ < 2 ? 0 : 1 + 2 * val_ / 3;
	const int grei = val_ < 4 ? 0 : 1 + (val_ - 4) / 3;
	coada_.assign(normali, FelSantinela::Obisnuita);
	coada_.insert(coada_.end(), rapizi, FelSantinela::Rapida);
	coada_.insert(coada_.end(), grei, FelSantinela::Grea);
	std::shuffle(coada_.begin(), coada_.end(), zar_);
}

void Aparare::actualizeaza(float dt, int droiziActivi) {
	timpFaza_ += dt;
	if (!activa()) return;
	timp_ += dt;
	pauzaDroid_ = std::max(0.0f, pauzaDroid_ - dt);
	deLaDoborare_ += dt;
	if (deLaDoborare_ > SECUNDE_LANT) lant_ = 0;
	switch (faza_) {
	case FazaAparare::Pregatire:
		asteptare_ -= dt;
		if (asteptare_ > 0.0f) break;
		faza_ = FazaAparare::Val;
		timpFaza_ = 0.0f;
		break;
	case FazaAparare::Val:
		if (!coada_.empty() || droiziActivi > 0) break;
		faza_ = FazaAparare::Alegere;
		timpFaza_ = 0.0f;
		asteptare_ = SECUNDE_ALEGERE;
		scor_ += 250 * val_;
		poarta_ = std::min(POARTA_PLINA, poarta_ + REPARATIE_VAL);
		variante_ = { Bonus::Viata, Bonus::Racire, Bonus::Soldat };
		if (poarta_ < POARTA_PLINA) variante_.push_back(Bonus::Reparatie);
		break;
	case FazaAparare::Alegere:
		asteptare_ = std::max(0.0f, asteptare_ - dt);
		break;
	case FazaAparare::Cazuta: break;
	}
}

bool Aparare::cereDroid(FelSantinela& fel, int droiziActivi) {
	if (faza_ != FazaAparare::Val || coada_.empty() || pauzaDroid_ > 0.0f || droiziActivi >= activiMaxim()) return false;
	fel = coada_.back();
	coada_.pop_back();
	pauzaDroid_ = val_ < 14 ? 2.2f - 0.12f * val_ : 7.3f / val_;
	return true;
}

void Aparare::droidDoborat(FelSantinela fel, bool deJucator, bool cuForta) {
	if (!activa()) return;
	const int puncte = fel == FelSantinela::Grea ? 300 : fel == FelSantinela::Rapida ? 75 : 100;
	if (!deJucator) { scor_ += puncte / 2; return; }
	doborati_++;
	lant_++;
	deLaDoborare_ = 0.0f;
	scor_ += puncte * multiplicator();
	if (cuForta || ++spreForta_ < DROIZI_PENTRU_FORTA) return;
	spreForta_ = 0;
	forte_++;
}

bool Aparare::lovestePoarta(float putere) {
	if (!activa()) return false;
	poarta_ = std::max(0.0f, poarta_ - putere);
	if (poarta_ > 0.0f) return false;
	faza_ = FazaAparare::Cazuta;
	timpFaza_ = 0.0f;
	return true;
}

bool Aparare::folosesteForta() {
	if (!activa() || forte_ == 0) return false;
	forte_--;
	return true;
}

bool Aparare::alege(int care, Bonus& ales) {
	if (faza_ != FazaAparare::Alegere || care < 0 || care >= (int)variante_.size()) return false;
	ales = variante_[care];
	if (ales == Bonus::Soldat) adaugaSoldat();
	if (ales == Bonus::Reparatie) poarta_ = std::min(POARTA_PLINA, poarta_ + REPARATIE_BONUS);
	pregatesteValul(4.0f);
	return true;
}
