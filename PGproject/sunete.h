#pragma once

bool areAcoperis(glm::vec3 p) {
	float t;
	return lume.raza(p + glm::vec3(0.0f, 4.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), 40.0f, t);
}

void sunetUsa(float deschidere, float tinta, glm::vec3 loc) {
	if (glm::distance(loc, jucPoz) > 90.0f) return;
	if (deschidere == 0.0f && tinta == 1.0f) sunet.redaLa(Z_USA_DESCHIDE, loc);
	if (deschidere == 1.0f && tinta == 0.0f) sunet.redaLa(Z_USA_INCHIDE, loc);
}

void pasJucator() {
	const glm::vec2 piata(640.0f, -618.0f);
	const bool dale = glm::distance(glm::vec2(jucPoz.x, jucPoz.z), piata) < 30.0f;
	const Zgomot z = inCantina(jucPoz) || dale ? Z_PAS_PIATRA : subAcoperis ? Z_PAS_METAL : Z_PAS_NISIP;
	sunet.reda(z, jucAlearga ? 1.0f : 0.7f, laIntamplare(0.93f, 1.07f));
	if (!jucAlearga) return;
	zgomotLa(jucPoz, ZGOMOT_ALERGARE);
	if (z == Z_PAS_NISIP) efecte.praf(jucPoz + glm::vec3(0.0f, 0.2f, 0.0f), glm::vec3(laIntamplare(-0.8f, 0.8f), 0.9f, laIntamplare(-0.8f, 0.8f)), 0.45f, 0.9f, 0.22f);
}

void sunetulLumii(float dt) {
	sunet.volum(sunetPornit ? 1.0f : 0.0f);
	if (stareJoc != IN_JOC && stareJoc != MENIU) return;
	sunet.ascultator(camJucPoz, modJucator ? camJucDir : -glm::vec3(glm::inverse(myCamera.getViewMatrix())[2]));
	if ((pauzaVant -= dt) <= 0.0f) { pauzaVant = 0.25f; subAcoperis = areAcoperis(jucPoz); }
	vantInauntru += ((subAcoperis ? 1.0f : 0.0f) - vantInauntru) * std::min(1.0f, 3.0f * dt);
	sunet.bucla(0, Z_VANT, 1.0f - 0.75f * vantInauntru);
	sunet.bucla(10, Z_FURTUNA, furtuna.suflu() * (1.0f - 0.8f * vantInauntru));
	const glm::vec3 sala(530.0f, 8.0f, -372.0f);
	sunet.buclaLa(1, Z_MURMUR, sala, glm::distance(camJucPoz, sala) > 220.0f ? 0.0f : inCantina(jucPoz) ? 1.0f : 0.4f);
	std::vector<std::pair<float, int>> aproape;
	for (int i = 0; i < (int)santinele.size(); i++)
		if (santinele[i].activa() && glm::distance(santinele[i].poz(), camJucPoz) < 120.0f) aproape.push_back({ glm::distance(santinele[i].poz(), camJucPoz), i });
	std::sort(aproape.begin(), aproape.end());
	for (int i = 0; i < 8; i++) {
		const bool canta = i < (int)aproape.size();
		sunet.buclaLa(2 + i, Z_ZUMZET, canta ? santinele[aproape[i].second].poz() : camJucPoz, canta ? 1.0f : 0.0f);
	}
	sunet.buclaLa(11, Z_VADER, pozitieVader() + glm::vec3(0.0f, 6.5f, 0.0f), vaderSeVede() ? 1.0f : 0.0f);
}
