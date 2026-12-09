module;

using namespace std;

#define LOGGING_ON
#ifdef LOGGING_ON
#define LOG std::cout << "=== " << __func__ << " === "
#else
#define LOG ((void)0)
#endif // LOGGING_ON

export module util;
import <string>;
import <iostream>;

namespace Maths
{
	export int squareM(int x)
	{
		LOG;
		return x * x;
	}

	export int Cube(int x)
	{
		LOG;
		return x * x * x;
	}

	export int Add(int x, int y)
	{
		LOG;
		return x + y;
	}
}

struct Employee {
	string name;
	int id;
};

export Employee CreateEmployee(const string &name, int id) {
	return { name, id };
}