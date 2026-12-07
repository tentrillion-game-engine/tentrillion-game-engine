#include "tentrillion_error_reporter.hpp"
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>

constexpr const char *tentrillion_error_reporter_title =
	"TenTrillion Game Engine Error Reporter";

bool check_if_launched_by_parent_tentrillion() {
#ifdef __linux__

#elif WIN32

#endif
	return false;
}

#ifdef __linux__

#endif

void show_error_box(const char *description) {
#ifdef __linux__

#elif WIN32

#endif
}

#ifdef WIN32
#include <windows.h>

int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
					_In_ PWSTR pCmdLine, _In_ int nCmdShow) {
	// TODO
}
#elif __linux__

int main() {
	if (!check_if_launched_by_parent_tentrillion())
		show_error_box(not_launched_from_parent_default);
}

#endif