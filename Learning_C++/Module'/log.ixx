module;

#include <iostream>
#include <format>
#include <source_location>

export module math:log;

using namespace std;

class Logger {
private:
	inline static bool s_Enabled = true;

public:
	static void Log(
		const char* message = "",
		const source_location& loc = source_location::current()) {

		if (!s_Enabled) return;

		cout << format("{:<20} [{}]\n",
			message,
			loc.function_name());
	}

	static void Disable() { s_Enabled = false; }
	static void Enable() { s_Enabled = true; }
};