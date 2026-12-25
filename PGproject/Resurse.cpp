#include "Resurse.hpp"

#include <filesystem>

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
	// exe-ul e in build/Release, in x64/Release sau chiar langa resurse: urcam din folder in folder
	for (fs::path p = folderExe(); ; p = p.parent_path()) {
		const fs::path locuri[] = { p, p / "PGproject" };
		for (const fs::path& loc : locuri)
			if (areResurse(loc)) { fs::current_path(loc); return true; }
		if (p == p.parent_path()) return false;
	}
}
