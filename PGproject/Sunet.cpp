#include "Sunet.hpp"

#include <cstdio>
#include <vector>
#include "miniaudio.h"

namespace {
	struct Reteta { const char* fisier; int variante, voci; float volum, aproape; };
	const Reteta retete[NR_ZGOMOTE] = {
		{ "foc", 3, 3, 0.55f, 14.0f }, { "foc_santinela", 2, 6, 0.60f, 14.0f }, { "lovit", 3, 3, 0.80f, 14.0f }, { "perete", 3, 3, 0.55f, 10.0f },
		{ "explozie", 1, 4, 1.00f, 26.0f }, { "pas_nisip", 4, 2, 0.22f, 4.0f }, { "pas_piatra", 4, 2, 0.28f, 4.0f }, { "pas_metal", 4, 2, 0.28f, 4.0f },
		{ "usa_deschide", 1, 3, 0.55f, 10.0f }, { "usa_inchide", 1, 3, 0.55f, 10.0f }, { "ranit", 1, 3, 0.75f, 10.0f }, { "avertizare", 1, 4, 0.70f, 16.0f },
		{ "banuieste", 1, 4, 0.60f, 14.0f }, { "pierde_urma", 1, 4, 0.45f, 14.0f }, { "apel", 1, 6, 0.55f, 16.0f }, { "alarma", 1, 2, 0.60f, 60.0f },
		{ "supraincalzire", 1, 1, 0.55f, 10.0f }, { "arma_racita", 1, 1, 0.40f, 10.0f }, { "retea_oprita", 1, 1, 0.80f, 40.0f }, { "memorie", 1, 1, 0.70f, 14.0f },
		{ "marcaj", 1, 3, 0.45f, 10.0f }, { "doborat", 1, 2, 0.55f, 10.0f }, { "obiectiv", 1, 1, 0.45f, 10.0f }, { "cod", 1, 1, 0.45f, 10.0f },
		{ "meniu", 1, 2, 0.35f, 10.0f }, { "victorie", 1, 1, 0.55f, 10.0f }, { "infrangere", 1, 1, 0.60f, 10.0f },
		{ "vant", 1, 0, 0.35f, 10.0f }, { "murmur", 1, 0, 0.60f, 9.0f }, { "zumzet", 1, 0, 0.42f, 6.0f }, { "furtuna", 1, 0, 0.42f, 10.0f },
		{ "izbitura", 1, 4, 0.62f, 10.0f }, { "foc_greu", 1, 4, 0.85f, 22.0f }, { "bip", 1, 3, 0.50f, 14.0f }, { "scut", 1, 5, 0.55f, 16.0f }, { "scut_cade", 1, 1, 0.90f, 40.0f },
		{ "val", 1, 1, 0.60f, 40.0f }, { "forta", 1, 1, 1.00f, 40.0f }, { "forta_gata", 1, 1, 0.65f, 40.0f }, { "sabie", 1, 1, 0.70f, 14.0f }, { "vader", 1, 0, 0.75f, 9.0f },
	};
	const float DEPARTE = 320.0f;
}

struct Sunet::Motor {
	ma_engine motor;
	std::vector<std::unique_ptr<ma_sound>> voci[NR_ZGOMOTE];
	size_t urmatoarea[NR_ZGOMOTE] = {};
	std::unique_ptr<ma_sound> bucle[CANALE];
	Zgomot inBucla[CANALE] = {};
	std::string folder;

	std::unique_ptr<ma_sound> incarca(const std::string& fisier, float aproape) {
		auto s = std::make_unique<ma_sound>();
		if (ma_sound_init_from_file(&motor, (folder + "/" + fisier + ".ogg").c_str(), MA_SOUND_FLAG_DECODE, NULL, NULL, s.get()) != MA_SUCCESS) {
			fprintf(stderr, "Sunet lipsa: %s\n", fisier.c_str());
			return nullptr;
		}
		ma_sound_set_min_distance(s.get(), aproape);
		ma_sound_set_max_distance(s.get(), DEPARTE);
		return s;
	}
};

Sunet::Sunet() = default;
Sunet::~Sunet() { opreste(); }

bool Sunet::porneste(const std::string& folder, bool faraPlaca) {
	motor_ = std::make_unique<Motor>();
	motor_->folder = folder;
	ma_engine_config setari = ma_engine_config_init();
	if (faraPlaca) {
		setari.noDevice = MA_TRUE;
		setari.channels = 2;
		setari.sampleRate = 44100;
	}
	if (ma_engine_init(&setari, &motor_->motor) != MA_SUCCESS) {
		motor_.reset();
		return false;
	}
	for (int z = 0; z < NR_ZGOMOTE; z++) {
		const Reteta& r = retete[z];
		for (int voce = 0; voce < r.voci; voce++)
			for (int v = 1; v <= r.variante; v++) {
				auto s = motor_->incarca(r.variante > 1 ? r.fisier + ("_" + std::to_string(v)) : r.fisier, r.aproape);
				if (s) motor_->voci[z].push_back(std::move(s));
			}
	}
	return true;
}

void Sunet::opreste() {
	if (!motor_) return;
	for (auto& lista : motor_->voci)
		for (auto& s : lista) ma_sound_uninit(s.get());
	for (auto& s : motor_->bucle)
		if (s) ma_sound_uninit(s.get());
	ma_engine_uninit(&motor_->motor);
	motor_.reset();
}

void Sunet::ascultator(glm::vec3 poz, glm::vec3 fata) {
	if (!motor_) return;
	ma_engine_listener_set_position(&motor_->motor, 0, poz.x, poz.y, poz.z);
	ma_engine_listener_set_direction(&motor_->motor, 0, fata.x, fata.y, fata.z);
	ma_engine_listener_set_world_up(&motor_->motor, 0, 0.0f, 1.0f, 0.0f);
}

void Sunet::volum(float v) {
	if (motor_) ma_engine_set_volume(&motor_->motor, v);
}

void Sunet::porneste(Zgomot z, const glm::vec3* poz, float volum, float ton) {
	if (!motor_ || motor_->voci[z].empty()) return;
	ma_sound* s = motor_->voci[z][motor_->urmatoarea[z]++ % motor_->voci[z].size()].get();
	ma_sound_stop(s);
	ma_sound_seek_to_pcm_frame(s, 0);
	ma_sound_set_spatialization_enabled(s, poz ? MA_TRUE : MA_FALSE);
	if (poz) ma_sound_set_position(s, poz->x, poz->y, poz->z);
	ma_sound_set_volume(s, volum * retete[z].volum);
	ma_sound_set_pitch(s, ton);
	ma_sound_start(s);
}

void Sunet::reda(Zgomot z, float volum, float ton) { porneste(z, nullptr, volum, ton); }
void Sunet::redaLa(Zgomot z, glm::vec3 poz, float volum, float ton) { porneste(z, &poz, volum, ton); }

void Sunet::pornesteBucla(int canal, Zgomot z, const glm::vec3* poz, float volum) {
	if (!motor_) return;
	auto& s = motor_->bucle[canal];
	if (s && motor_->inBucla[canal] != z) { ma_sound_uninit(s.get()); s.reset(); }
	if (!s) {
		if (volum < 0.005f) return;
		s = motor_->incarca(retete[z].fisier, retete[z].aproape);
		if (!s) return;
		motor_->inBucla[canal] = z;
		ma_sound_set_looping(s.get(), MA_TRUE);
		ma_sound_set_spatialization_enabled(s.get(), poz ? MA_TRUE : MA_FALSE);
	}
	if (poz) ma_sound_set_position(s.get(), poz->x, poz->y, poz->z);
	ma_sound_set_volume(s.get(), volum * retete[z].volum);
	const bool canta = ma_sound_is_playing(s.get()) == MA_TRUE;
	if (volum >= 0.005f && !canta) ma_sound_start(s.get());
	if (volum < 0.005f && canta) ma_sound_stop(s.get());
}

void Sunet::bucla(int canal, Zgomot z, float volum) { pornesteBucla(canal, z, nullptr, volum); }
void Sunet::buclaLa(int canal, Zgomot z, glm::vec3 poz, float volum) { pornesteBucla(canal, z, &poz, volum); }

void Sunet::tacere() {
	if (!motor_) return;
	for (auto& lista : motor_->voci)
		for (auto& s : lista) ma_sound_stop(s.get());
	for (auto& s : motor_->bucle)
		if (s) ma_sound_stop(s.get());
}

int Sunet::amesteca(float* esantioane, int cadre) {
	ma_uint64 citite = 0;
	if (motor_) ma_engine_read_pcm_frames(&motor_->motor, esantioane, (ma_uint64)cadre, &citite);
	return (int)citite;
}
