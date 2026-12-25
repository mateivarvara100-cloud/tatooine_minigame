#include "Misiune.hpp"

void Misiune::incepe() { *this = Misiune(); }

void Misiune::reiaDin(const Misiune& salvata) {
	const double timp = timp_;
	const int reluari = reluari_ + 1;
	*this = salvata;
	timp_ = timp;
	reluari_ = reluari;
}

bool Misiune::primeste(Eveniment e) {
	switch (e) {
	case Eveniment::CurierAscultat:
		if (etapa_ != Etapa::Curier) return false;
		etapa_ = Etapa::Releu;
		return true;
	case Eveniment::CodPrimit:
		if (etapa_ != Etapa::Releu || cod_) return false;
		cod_ = true;
		return true;
	case Eveniment::ReteaOprita:
		if (etapa_ != Etapa::Releu || !cod_ || retea_) return false;
		retea_ = true;
		return true;
	case Eveniment::MemorieLuata:
		if (etapa_ != Etapa::Releu || !releulELiber()) return false;
		etapa_ = Etapa::Predare;
		return true;
	case Eveniment::MemoriePredata:
		if (etapa_ != Etapa::Predare) return false;
		etapa_ = Etapa::Final;
		return true;
	case Eveniment::JucatorDoborat:
		if (terminata()) return false;
		etapa_ = Etapa::Esuata;
		return true;
	}
	return false;
}

bool Misiune::daAlarma() {
	if (terminata() || retea_ || alarma_) return false;
	alarma_ = true;
	return true;
}

void Misiune::actualizeaza(float dt) {
	if (!terminata()) timp_ += dt;
}
