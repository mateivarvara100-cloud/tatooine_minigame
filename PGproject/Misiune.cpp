#include "Misiune.hpp"

void Misiune::incepe() { *this = Misiune(); }

bool Misiune::primeste(Eveniment e) {
	// din fiecare etapa se iese printr-un singur eveniment
	switch (etapa_) {
	case Etapa::Curier:  if (e != Eveniment::CurierAscultat) return false; etapa_ = Etapa::Releu;   return true;
	case Etapa::Releu:   if (e != Eveniment::MemorieLuata)   return false; etapa_ = Etapa::Predare; return true;
	case Etapa::Predare: if (e != Eveniment::MemoriePredata) return false; etapa_ = Etapa::Final;   return true;
	case Etapa::Final:   break;
	}
	return false;
}

void Misiune::actualizeaza(float dt) {
	if (!terminata()) timp_ += dt;
}
