#include "Santinela.hpp"

#include <algorithm>
#include <cmath>

namespace {
	const float VITEZA_PATRULARE = 7.0f, VITEZA_CAUTARE = 12.0f, VITEZA_URMARIRE = 21.0f, VITEZA_VANATOARE = 27.0f, VITEZA_LATERALA = 15.0f;
	const float ACCELERATIE = 48.0f;

	const TiparSantinela TIPARE[] = {
		{ 100.0f, 1.5f, 5.2f, 21.0f, 15.0f },
		{ 40.0f, 1.25f, 3.4f, 25.0f, 9.0f },
		{ 300.0f, 2.9f, 7.4f, 8.0f, 4.5f },
	};

	glm::vec2 plan(glm::vec3 p) { return glm::vec2(p.x, p.z); }
	float grade(glm::vec2 d) { return glm::degrees(std::atan2(d.x, d.y)); }
	float diferenta(float a, float b) { return std::fmod(a - b + 900.0f, 360.0f) - 180.0f; }
	glm::vec3 piept(glm::vec3 jucator) { return jucator + glm::vec3(0.0f, 3.6f, 0.0f); }
	glm::vec3 cap(glm::vec3 jucator) { return jucator + glm::vec3(0.0f, 5.2f, 0.0f); }
}

const TiparSantinela& tiparSantinela(FelSantinela fel) { return TIPARE[(int)fel]; }

void Santinela::incepePatrula(int numar, const std::vector<glm::vec2>& traseu, bool circuit, const Navigatie& harta) {
	*this = Santinela();
	numar_ = numar;
	zar_.seed(1000u + numar);
	traseu_ = traseu;
	circuit_ = circuit;
	urmatorul_ = traseu.size() > 1 ? 1 : 0;
	urmatoareaPrivire_ = 0.031f * numar;
	poz_ = pozVeche_ = glm::vec3(traseu[0].x, harta.sol(traseu[0]) + plutire(), traseu[0].y);
	if (traseu.size() > 1) unghi_ = unghiVechi_ = grade(traseu[1] - traseu[0]);
}

void Santinela::incepeVanatoarea(int numar, glm::vec2 loc, glm::vec3 jucator, const Navigatie& harta) {
	*this = Santinela();
	numar_ = numar;
	zar_.seed(1000u + numar);
	vanator_ = true;
	stare_ = StareSantinela::Coboara;
	traseu_ = { loc };
	poz_ = pozVeche_ = glm::vec3(loc.x, harta.sol(loc) + plutire() + 55.0f, loc.y);
	unghi_ = unghiVechi_ = grade(plan(jucator) - loc);
	ultimaPozitie_ = jucator;
	atentie_ = 1.0f;
}

void Santinela::incepeAsaltul(int numar, unsigned samanta, FelSantinela fel, glm::vec2 loc, glm::vec3 poarta, const Navigatie& harta) {
	incepeVanatoarea(numar, loc, poarta, harta);
	zar_.seed(samanta);
	asalt_ = true;
	fel_ = fel;
	viata_ = viataPlina();
	poz_.y = pozVeche_.y = harta.sol(loc) + plutire() + 55.0f;
	spreJucator_ = fel == FelSantinela::Rapida || (fel == FelSantinela::Obisnuita && aleator(0.0f, 1.0f) < 0.6f);
	schimbaTinta_ = aleator(4.0f, 8.0f);
	tun_ = numar;
}

glm::vec3 Santinela::directie() const {
	const float u = glm::radians(unghi_), p = glm::radians(privire_);
	return glm::vec3(std::sin(u) * std::cos(p), std::sin(p), std::cos(u) * std::cos(p));
}

glm::vec3 Santinela::gura(int tun) const {
	const glm::vec3 fata = directie();
	const glm::vec3 dreapta = glm::normalize(glm::cross(fata, glm::vec3(0.0f, 1.0f, 0.0f)));
	if (fel_ == FelSantinela::Grea) return poz_ + fata * 3.6f + dreapta * (tun % 2 ? 2.75f : -2.75f);
	return poz_ + fata * 1.7f - glm::cross(dreapta, fata) * 0.88f + dreapta * (tun % 2 ? 0.095f : -0.095f);
}

void Santinela::schimba(StareSantinela s) {
	stare_ = s;
	timpStare_ = 0.0f;
	drum_.clear();
	pasDrum_ = 0;
	tintaDrum_ = glm::vec2(1e9f);
	ajunsa_ = false;
	if (s != StareSantinela::Cauta) grabita_ = false;
	if (s == StareSantinela::Ataca) {
		avertizare_ = vanator_ ? 0.3f : 0.5f;
		faraContact_ = apel_ = 0.0f;
		focuriRafala_ = 3;
		pauzaFoc_ = 0.0f;
		schimbaSensul_ = aleator(0.6f, 1.4f);
		sens_ = aleator(0.0f, 1.0f) < 0.5f ? -1.0f : 1.0f;
	}
}

void Santinela::priveste(float dt, const Imprejurimi& lume) {
	urmatoareaPrivire_ -= dt;
	if (urmatoareaPrivire_ <= 0.0f) {
		urmatoareaPrivire_ += 0.1f;
		const glm::vec3 spre = piept(lume.jucator) - poz_;
		const float departe = glm::length(spre);
		const bool atenta = stare_ == StareSantinela::Ataca || stare_ == StareSantinela::Cauta;
		const float unghi = std::fabs(diferenta(grade(plan(spre)), unghi_));
		const float limita = stare_ == StareSantinela::Ataca ? 110.0f : stare_ == StareSantinela::Cauta ? 55.0f : SEMIUNGHI;
		vede_ = lume.jucatorInViata && departe < VEDERE * (atenta ? 1.3f : 1.0f) * (vanator_ ? 0.5f + 0.5f * lume.vedere : lume.vedere) && (unghi < limita || departe < 8.0f) &&
			(lume.seVede(poz_, piept(lume.jucator)) || lume.seVede(poz_, cap(lume.jucator)));
	}
	if (vede_) {
		const float departe = glm::clamp((glm::length(lume.jucator - poz_) - 12.0f) / (VEDERE - 12.0f), 0.0f, 1.0f);
		const float ritm = (2.0f + (0.45f - 2.0f) * departe) * (stare_ == StareSantinela::Cauta ? 2.0f : 1.0f);
		atentie_ = std::min(1.0f, atentie_ + ritm * dt);
		ultimaPozitie_ = lume.jucator;
	}
	else if (stare_ != StareSantinela::Ataca) atentie_ = std::max(0.0f, atentie_ - 0.3f * dt);
}

void Santinela::misca(glm::vec2 dorita, float dt, const Navigatie& harta) {
	glm::vec2 v = plan(viteza_), d = dorita - v;
	const float l = glm::length(d), pas = ACCELERATIE * dt;
	v = l > pas ? v + d / l * pas : dorita;
	const glm::vec2 aici = plan(poz_);
	glm::vec2 nou = aici + v * dt;
	if (!harta.liber(nou) && harta.liber(aici)) {
		if (harta.liber(glm::vec2(nou.x, aici.y))) nou.y = aici.y;
		else if (harta.liber(glm::vec2(aici.x, nou.y))) nou.x = aici.x;
		else nou = aici;
		v = (nou - aici) / dt;
		sens_ = -sens_;
		schimbaSensul_ = aleator(0.8f, 1.6f);
	}
	const float sol = harta.sol(nou);
	const float y = sol > -1e8f ? sol + plutire() : poz_.y;
	poz_ = glm::vec3(nou.x, poz_.y + (y - poz_.y) * std::min(1.0f, 5.0f * dt), nou.y);
	viteza_ = glm::vec3(v.x, 0.0f, v.y);
	const float u = glm::radians(unghi_);
	const float lateral = v.x * std::cos(u) - v.y * std::sin(u);
	ruliu_ += (glm::clamp(-lateral * 1.6f, -24.0f, 24.0f) - ruliu_) * std::min(1.0f, 6.0f * dt);
}

void Santinela::intoarce(glm::vec3 spre, float gradePeSecunda, float dt) {
	const glm::vec3 d = spre - poz_;
	const float plat = glm::length(plan(d));
	if (plat > 0.2f) unghi_ += glm::clamp(diferenta(grade(plan(d)), unghi_), -gradePeSecunda * dt, gradePeSecunda * dt);
	const float sus = glm::clamp(glm::degrees(std::atan2(d.y, std::max(plat, 0.2f))), -45.0f, 45.0f);
	privire_ += glm::clamp(sus - privire_, -120.0f * dt, 120.0f * dt);
}

bool Santinela::mergiSpre(glm::vec2 tinta, float viteza, float aproape, float dt, const Navigatie& harta) {
	pauzaDrum_ -= dt;
	if (glm::length(tinta - tintaDrum_) > 4.0f && (!asalt_ || pauzaDrum_ <= 0.0f || drum_.empty())) {
		pauzaDrum_ = 0.25f;
		drum_ = harta.drum(plan(poz_), tinta);
		pasDrum_ = 0;
		tintaDrum_ = tinta;
	}
	while (pasDrum_ < drum_.size() && glm::length(drum_[pasDrum_] - plan(poz_)) < (pasDrum_ + 1 < drum_.size() ? 2.0f : aproape)) pasDrum_++;
	if (pasDrum_ >= drum_.size()) { misca(glm::vec2(0.0f), dt, harta); return true; }
	const glm::vec2 d = drum_[pasDrum_] - plan(poz_);
	misca(glm::normalize(d) * viteza, dt, harta);
	return false;
}

void Santinela::patruleaza(float dt, const Navigatie& harta) {
	if (traseu_.size() < 2) { misca(glm::vec2(0.0f), dt, harta); return; }
	const glm::vec2 tinta = traseu_[urmatorul_];
	intoarce(glm::vec3(tinta.x, poz_.y - 3.0f, tinta.y), 80.0f, dt);
	const bool intoarsa = std::fabs(diferenta(grade(tinta - plan(poz_)), unghi_)) < 35.0f;
	if (glm::length(tinta - plan(poz_)) < 2.0f) {
		const int nr = (int)traseu_.size();
		if (circuit_) urmatorul_ = (urmatorul_ + 1) % nr;
		else {
			if (urmatorul_ + pasTraseu_ < 0 || urmatorul_ + pasTraseu_ >= nr) pasTraseu_ = -pasTraseu_;
			urmatorul_ += pasTraseu_;
		}
		return;
	}
	if (intoarsa) mergiSpre(tinta, VITEZA_PATRULARE, 1.5f, dt, harta);
	else misca(glm::vec2(0.0f), dt, harta);
}

void Santinela::cauta(float dt, const Imprejurimi& lume, std::vector<EvenimentSantinela>& e) {
	if (atentie_ >= 1.0f) {
		schimba(StareSantinela::Ataca);
		e.push_back({ Semnal::Avertizeaza, numar_, poz_, directie() });
		return;
	}
	if (vede_ || timpStare_ < (grabita_ ? 0.2f : 0.7f)) {
		intoarce(piept(ultimaPozitie_), 170.0f, dt);
		misca(glm::vec2(0.0f), dt, *lume.harta);
		return;
	}
	if (!ajunsa_) {
		if (pasDrum_ < drum_.size()) intoarce(glm::vec3(drum_[pasDrum_].x, poz_.y - 1.0f, drum_[pasDrum_].y), 170.0f, dt);
		ajunsa_ = mergiSpre(plan(ultimaPozitie_), grabita_ ? VITEZA_URMARIRE : VITEZA_CAUTARE, 4.0f, dt, *lume.harta) || timpStare_ > 25.0f;
		if (ajunsa_) timpStare_ = 1.0f;
		return;
	}
	misca(glm::vec2(0.0f), dt, *lume.harta);
	unghi_ += 95.0f * std::cos(timpStare_ * 1.5f) * dt;
	privire_ += (-8.0f - privire_) * std::min(1.0f, 3.0f * dt);
	if (vanator_ && timpStare_ > 2.5f) {
		ultimaPozitie_ = lume.jucator;
		ajunsa_ = false;
		timpStare_ = 0.7f;
		return;
	}
	if (timpStare_ > 6.5f) {
		schimba(StareSantinela::Revine);
		e.push_back({ Semnal::PierdeUrma, numar_, poz_, directie() });
	}
}

void Santinela::ataca(float dt, const Imprejurimi& lume, std::vector<EvenimentSantinela>& e) {
	if (!lume.jucatorInViata) { schimba(StareSantinela::Revine); atentie_ = 0.0f; return; }
	faraContact_ = vede_ ? 0.0f : faraContact_ + dt;
	avertizare_ = std::max(0.0f, avertizare_ - dt);

	const bool cheamaAjutor = !vanator_ && !lume.alarmaData;
	if (cheamaAjutor) {
		apel_ = std::min(1.0f, apel_ + dt / SECUNDE_APEL);
		if (apel_ >= 1.0f) e.push_back({ Semnal::Alarma, numar_, poz_, ultimaPozitie_ });
	}

	const glm::vec2 spre = plan(ultimaPozitie_) - plan(poz_);
	const float departe = std::max(glm::length(spre), 0.01f);
	if (faraContact_ > 0.8f) {
		if (pasDrum_ < drum_.size()) intoarce(glm::vec3(drum_[pasDrum_].x, poz_.y, drum_[pasDrum_].y), 200.0f, dt);
		const bool ajunsa = mergiSpre(plan(ultimaPozitie_), vanator_ ? VITEZA_VANATOARE : VITEZA_URMARIRE, 4.0f, dt, *lume.harta);
		if (ajunsa || faraContact_ > (vanator_ ? 14.0f : 8.0f)) {
			schimba(StareSantinela::Cauta);
			atentie_ = 0.6f;
			ajunsa_ = ajunsa;
			timpStare_ = 1.0f;
		}
		return;
	}
	tintaDrum_ = glm::vec2(1e9f);

	intoarce(piept(ultimaPozitie_), 220.0f, dt);
	schimbaSensul_ -= dt;
	if (schimbaSensul_ <= 0.0f) { sens_ = -sens_; schimbaSensul_ = aleator(0.5f, 1.4f); }
	const glm::vec2 fata = spre / departe, lateral(fata.y, -fata.x);
	glm::vec2 v = lateral * (sens_ * VITEZA_LATERALA);
	if (departe > 34.0f) v += fata * (vanator_ ? VITEZA_VANATOARE : VITEZA_CAUTARE);
	else if (departe < 16.0f) v -= fata * VITEZA_LATERALA;
	if (cheamaAjutor && departe < 26.0f) v -= fata * 6.0f;
	misca(v, dt, *lume.harta);

	pauzaFoc_ = std::max(0.0f, pauzaFoc_ - dt);
	if (cheamaAjutor || avertizare_ > 0.0f || pauzaFoc_ > 0.0f || !vede_ || departe > 75.0f) return;
	if (std::fabs(diferenta(grade(spre), unghi_)) > 12.0f) return;
	const glm::vec3 origine = gura(tun_);
	glm::vec3 tinta = piept(lume.jucator);
	tinta += lume.vitezaJucator * (glm::length(tinta - origine) / VITEZA_FOC * aleator(0.4f, 1.0f));
	trage(tinta, 0.036f * (1.0f + 0.7f * lume.vant), e);
	if (--focuriRafala_ > 0) pauzaFoc_ = 0.2f;
	else { focuriRafala_ = 3; pauzaFoc_ = aleator(0.8f, 1.3f); }
}

void Santinela::trage(glm::vec3 tinta, float imprastiere, std::vector<EvenimentSantinela>& e) {
	const glm::vec3 origine = gura(tun_++);
	glm::vec3 d = glm::normalize(tinta - origine);
	const glm::vec3 dreapta = glm::normalize(glm::cross(d, glm::vec3(0.0f, 1.0f, 0.0f))), sus = glm::cross(dreapta, d);
	const float abatere = imprastiere * std::sqrt(aleator(0.0f, 1.0f)), rotire = aleator(0.0f, 6.2832f);
	d = glm::normalize(d + dreapta * (abatere * std::cos(rotire)) + sus * (abatere * std::sin(rotire)));
	e.push_back({ Semnal::Trage, numar_, origine, d });
}

void Santinela::alegePunctul(const Imprejurimi& lume) {
	punct_ = lume.poarta + glm::vec3(0.0f, aleator(2.5f, 13.0f), aleator(-0.42f, 0.42f) * lume.latimePoarta);
}

void Santinela::asediaza(float dt, const Imprejurimi& lume, std::vector<EvenimentSantinela>& e) {
	const bool grea = fel_ == FelSantinela::Grea;
	avertizare_ = std::max(0.0f, avertizare_ - dt);
	schimbaTinta_ -= dt;
	if (schimbaTinta_ <= 0.0f && !grea) { schimbaTinta_ = aleator(4.0f, 8.0f); spreJucator_ = aleator(0.0f, 1.0f) < 0.6f; }
	const float panaLaJucator = glm::length(plan(lume.jucator) - plan(poz_));
	if (grea) spreJucator_ = panaLaJucator < 24.0f;
	const bool laJucator = spreJucator_ && voie_ && lume.jucatorInViata && !lume.jucatorAdapostit;
	if (punct_ == glm::vec3(0.0f)) alegePunctul(lume);
	const glm::vec3 tinta = laJucator ? piept(lume.jucator) : punct_;
	urmatoareaPrivire_ -= dt;
	if (urmatoareaPrivire_ <= 0.0f) {
		urmatoareaPrivire_ += 0.12f;
		vede_ = lume.seVede(poz_, tinta) || (laJucator && lume.seVede(poz_, cap(lume.jucator)));
		if (!vede_ && !laJucator) alegePunctul(lume);
	}
	faraContact_ = vede_ ? 0.0f : faraContact_ + dt;
	ultimaPozitie_ = lume.jucator;
	const TiparSantinela& eu = TIPARE[(int)fel_];
	const float bataie = grea ? 46.0f : laJucator ? 34.0f : 40.0f;
	const glm::vec2 spre = plan(tinta) - plan(poz_);
	const float departe = std::max(glm::length(spre), 0.01f);
	if (faraContact_ > 0.8f || departe > bataie + 22.0f) {
		if (pasDrum_ < drum_.size()) intoarce(glm::vec3(drum_[pasDrum_].x, poz_.y, drum_[pasDrum_].y), 200.0f, dt);
		mergiSpre(laJucator ? plan(lume.jucator) : plan(lume.poarta) + glm::vec2(20.0f, 0.0f), eu.vitezaMers, 4.0f, dt, *lume.harta);
	}
	else {
		tintaDrum_ = glm::vec2(1e9f);
		intoarce(tinta, grea ? 90.0f : 220.0f, dt);
		schimbaSensul_ -= dt;
		if (schimbaSensul_ <= 0.0f) { sens_ = -sens_; schimbaSensul_ = aleator(0.6f, 1.6f); }
		const glm::vec2 fata = spre / departe, lateral(fata.y, -fata.x);
		glm::vec2 v = lateral * (sens_ * eu.vitezaLaterala);
		if (departe > bataie) v += fata * (eu.vitezaMers * 0.6f);
		else if (departe < bataie * 0.45f) v -= fata * eu.vitezaLaterala;
		misca(v, dt, *lume.harta);
	}

	pauzaFoc_ = std::max(0.0f, pauzaFoc_ - dt);
	if (avertizare_ > 0.0f || pauzaFoc_ > 0.0f || !vede_ || departe > 75.0f) return;
	if (std::fabs(diferenta(grade(spre), unghi_)) > 12.0f) return;
	glm::vec3 loc = tinta;
	if (laJucator) loc += lume.vitezaJucator * (glm::length(tinta - poz_) / VITEZA_FOC * aleator(0.4f, 1.0f));
	trage(loc, (grea ? 0.02f : 0.036f) * (1.0f + 0.7f * lume.vant), e);
	if (grea) { pauzaFoc_ = aleator(2.3f, 2.9f); alegePunctul(lume); return; }
	if (--focuriRafala_ > 0) { pauzaFoc_ = 0.2f; return; }
	focuriRafala_ = 3;
	pauzaFoc_ = laJucator ? aleator(0.9f, 1.4f) : aleator(1.3f, 2.0f);
	alegePunctul(lume);
}

void Santinela::navaleste(float dt, const Imprejurimi& lume, std::vector<EvenimentSantinela>& e) {
	const bool laJucator = lume.jucatorInViata && !lume.jucatorAdapostit;
	if (punct_ == glm::vec3(0.0f)) alegePunctul(lume);
	const glm::vec3 tinta = laJucator ? piept(lume.jucator) : glm::vec3(punct_.x, poz_.y, punct_.z);
	ultimaPozitie_ = lume.jucator;
	if (glm::length(tinta - poz_) < RAZA_DETONARE || poz_.x < lume.poarta.x + 3.0f) {
		stare_ = StareSantinela::Distrusa;
		timpStare_ = 0.0f;
		viteza_ = glm::vec3(0.0f);
		e.push_back({ Semnal::Detoneaza, numar_, poz_, directie() });
		return;
	}
	const glm::vec2 aici = plan(poz_), spre = plan(tinta) - aici;
	const float departe = std::max(glm::length(spre), 0.01f), viteza = TIPARE[(int)fel_].vitezaMers;
	intoarce(tinta, 300.0f, dt);
	if (departe > 9.0f && !lume.harta->linieLibera(aici, plan(tinta))) { mergiSpre(plan(tinta), viteza, 2.0f, dt, *lume.harta); return; }
	tintaDrum_ = glm::vec2(1e9f);
	const glm::vec2 fata = spre / departe, lateral(fata.y, -fata.x);
	const float serpuit = std::sin(timpStare_ * 4.6f + numar_) * TIPARE[(int)fel_].vitezaLaterala * glm::clamp((departe - 8.0f) / 14.0f, 0.0f, 1.0f);
	misca(fata * viteza + lateral * serpuit, dt, *lume.harta);
}

void Santinela::cade(float dt, const Navigatie& harta, std::vector<EvenimentSantinela>& e) {
	viteza_.y -= 42.0f * dt;
	poz_ += viteza_ * dt;
	unghi_ += 420.0f * dt;
	ruliu_ += 260.0f * dt;
	const float sol = harta.sol(plan(poz_));
	if (poz_.y > sol + 1.1f && timpStare_ < 3.0f) return;
	poz_.y = std::max(poz_.y, sol + 1.1f);
	viteza_ = glm::vec3(0.0f);
	privire_ = -20.0f;
	stare_ = StareSantinela::Distrusa;
	e.push_back({ Semnal::Explodeaza, numar_, poz_, glm::vec3(0.0f, 1.0f, 0.0f) });
}

void Santinela::actualizeaza(float dt, const Imprejurimi& lume, std::vector<EvenimentSantinela>& e) {
	pozVeche_ = poz_;
	unghiVechi_ = unghi_;
	privireVeche_ = privire_;
	ruliuVechi_ = ruliu_;
	timpStare_ += dt;
	clipire_ = std::max(0.0f, clipire_ - dt);
	varstaSoc_ += dt;
	switch (stare_) {
	case StareSantinela::Distrusa: return;
	case StareSantinela::Cade: cade(dt, *lume.harta, e); return;
	case StareSantinela::Oprita: {
		viteza_ *= std::max(0.0f, 1.0f - 3.0f * dt);
		const float sol = lume.harta->sol(plan(poz_)) + 1.5f;
		poz_.y += (sol - poz_.y) * std::min(1.0f, 1.6f * dt);
		privire_ += (-25.0f - privire_) * std::min(1.0f, 2.0f * dt);
		ruliu_ *= std::max(0.0f, 1.0f - 3.0f * dt);
		return;
	}
	case StareSantinela::Coboara: {
		const float sol = lume.harta->sol(plan(poz_)) + plutire();
		poz_.y += (sol - poz_.y) * std::min(1.0f, 3.2f * dt);
		ultimaPozitie_ = lume.jucator;
		intoarce(piept(lume.jucator), 200.0f, dt);
		if (poz_.y - sol < 1.5f) {
			schimba(StareSantinela::Ataca);
			e.push_back({ Semnal::Avertizeaza, numar_, poz_, directie() });
		}
		return;
	}
	default: break;
	}

	if (asalt_) {
		if (fel_ == FelSantinela::Rapida) navaleste(dt, lume, e);
		else asediaza(dt, lume, e);
		return;
	}
	priveste(dt, lume);
	if ((stare_ == StareSantinela::Patrula || stare_ == StareSantinela::Revine) && atentie_ > 0.4f) {
		schimba(StareSantinela::Cauta);
		e.push_back({ Semnal::Banuieste, numar_, poz_, directie() });
	}
	switch (stare_) {
	case StareSantinela::Patrula: patruleaza(dt, *lume.harta); break;
	case StareSantinela::Cauta: cauta(dt, lume, e); break;
	case StareSantinela::Ataca: ataca(dt, lume, e); break;
	case StareSantinela::Revine: {
		if (pasDrum_ < drum_.size()) intoarce(glm::vec3(drum_[pasDrum_].x, poz_.y - 2.0f, drum_[pasDrum_].y), 100.0f, dt);
		if (mergiSpre(traseu_[urmatorul_], VITEZA_PATRULARE, 2.0f, dt, *lume.harta)) schimba(StareSantinela::Patrula);
		break;
	}
	default: break;
	}
}

bool Santinela::loveste(float putere, glm::vec3 directie, glm::vec3 jucator) {
	if (!activa()) return false;
	viata_ -= putere;
	clipire_ = 0.14f;
	viteza_ += glm::vec3(directie.x, 0.0f, directie.z) * (fel_ == FelSantinela::Grea ? 1.5f : 9.0f);
	if (fel_ != FelSantinela::Grea && varstaSoc_ > 0.9f) pauzaFoc_ = std::max(pauzaFoc_, 0.28f);
	directieSoc_ = directie;
	varstaSoc_ = 0.0f;
	tarieSoc_ = fel_ == FelSantinela::Grea ? 0.35f : 1.0f;
	if (viata_ <= 0.0f && fel_ == FelSantinela::Rapida) {
		stare_ = StareSantinela::Distrusa;
		timpStare_ = 0.0f;
		viteza_ = glm::vec3(0.0f);
		return true;
	}
	if (viata_ <= 0.0f) {
		schimba(StareSantinela::Cade);
		viteza_ = glm::vec3(directie.x, 0.0f, directie.z) * 6.0f + glm::vec3(0.0f, 7.0f, 0.0f);
		return true;
	}
	ultimaPozitie_ = jucator;
	atentie_ = 1.0f;
	if (stare_ == StareSantinela::Patrula || stare_ == StareSantinela::Revine) schimba(StareSantinela::Cauta);
	return false;
}

void Santinela::arunca(glm::vec3 viteza) {
	if (stare_ == StareSantinela::Cade) viteza_ = viteza;
	else if (activa()) viteza_ += glm::vec3(viteza.x, 0.0f, viteza.z);
}

glm::vec3 Santinela::soc() const {
	const float t = varstaSoc_ / 0.38f;
	return t >= 1.0f ? glm::vec3(0.0f) : directieSoc_ * (tarieSoc_ * 5.2f * t * (1.0f - t) * (1.0f - t) * (1.0f - t) * 1.8f);
}

bool Santinela::aude(glm::vec3 loc, float raza) {
	if (glm::length(loc - poz_) > raza) return false;
	if (stare_ != StareSantinela::Patrula && stare_ != StareSantinela::Revine && stare_ != StareSantinela::Cauta) return false;
	if (stare_ != StareSantinela::Cauta) schimba(StareSantinela::Cauta);
	else if (ajunsa_) { ajunsa_ = false; timpStare_ = 0.5f; }
	ultimaPozitie_ = loc;
	return true;
}

void Santinela::cheama(glm::vec3 loc) {
	if (!aude(loc, 1e9f)) return;
	grabita_ = true;
	atentie_ = std::max(atentie_, 0.6f);
}

void Santinela::opreste() {
	if (activa()) { schimba(StareSantinela::Oprita); atentie_ = 0.0f; }
}

void Santinela::impinge(glm::vec2 d, const Navigatie& harta) {
	const glm::vec2 nou = plan(poz_) + d;
	if (!activa() || !harta.liber(nou)) return;
	poz_.x = nou.x;
	poz_.z = nou.y;
}
