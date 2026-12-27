#include "Resurse.hpp"

#include "stb_image.h"

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <unordered_map>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace fs = std::filesystem;

static fs::path folderExe() {
#ifdef _WIN32
	wchar_t cale[32768];
	DWORD n = GetModuleFileNameW(NULL, cale, 32768);
	if (n > 0 && n < 32768) return fs::path(cale).parent_path();
#else
	std::error_code e;
	fs::path p = fs::read_symlink("/proc/self/exe", e);
	if (!e) return p.parent_path();
#endif
	return fs::current_path();
}

static bool areResurse(const fs::path& p) {
	std::error_code e;
	return fs::exists(p / "shaders" / "shaderStart.vert", e) && fs::is_directory(p / "objects", e);
}

bool gasesteResursele() {
	if (areResurse(fs::current_path())) return true;
	for (fs::path p = folderExe(); ; p = p.parent_path()) {
		const fs::path locuri[] = { p, p / "PGproject" };
		for (const fs::path& loc : locuri)
			if (areResurse(loc)) { fs::current_path(loc); return true; }
		if (p == p.parent_path()) return false;
	}
}

struct IntrarePachet {
	uint32_t pozitie, marime, comprimat;
};

static const char* FISIER_PACHET = "objects/modele.pak";
static const std::string SEMN_PACHET = "PGPAK1";

static uint32_t citesteNumar(std::istream& in) {
	unsigned char b[4] = {};
	in.read(reinterpret_cast<char*>(b), 4);
	return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24);
}

static std::unordered_map<std::string, IntrarePachet> citesteCuprinsul() {
	std::unordered_map<std::string, IntrarePachet> cuprins;
	std::ifstream in(FISIER_PACHET, std::ios::binary);
	std::string semn(SEMN_PACHET.size(), ' ');
	in.read(semn.data(), semn.size());
	if (!in || semn != SEMN_PACHET) return cuprins;
	uint32_t nr = citesteNumar(in);
	for (uint32_t i = 0; i < nr && in; i++) {
		std::string nume(citesteNumar(in) & 0xffff, ' ');
		in.read(nume.data(), nume.size());
		IntrarePachet e;
		e.pozitie = citesteNumar(in);
		e.marime = citesteNumar(in);
		e.comprimat = citesteNumar(in);
		if (in) cuprins[nume] = e;
	}
	return cuprins;
}

bool citesteResursa(const std::string& cale, std::string& date) {
	std::ifstream fisier(cale, std::ios::binary);
	if (fisier) {
		date.assign(std::istreambuf_iterator<char>(fisier), std::istreambuf_iterator<char>());
		return true;
	}
	static const std::unordered_map<std::string, IntrarePachet> cuprins = citesteCuprinsul();
	auto it = cuprins.find(cale);
	if (it == cuprins.end()) return false;
	const IntrarePachet& e = it->second;
	std::ifstream pachet(FISIER_PACHET, std::ios::binary);
	pachet.seekg(e.pozitie);
	std::string brut(e.comprimat, ' ');
	pachet.read(brut.data(), brut.size());
	if (!pachet) return false;
	for (size_t i = 0; i < brut.size(); i++) brut[i] ^= (char)(i * 167 + 13);
	date.resize(e.marime);
	return stbi_zlib_decode_buffer(date.data(), (int)date.size(), brut.data(), (int)brut.size()) == (int)e.marime;
}
