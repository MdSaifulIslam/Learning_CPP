module;
#include <iostream>

#define LOGGING_ON
#ifdef LOGGING_ON
#define LOG std::cout << "=== " << __func__ << " === "
#else
#define LOG ((void)0)
#endif // LOGGING_ON

module util;

int square(int x)
{
	LOG;
	return x * x;
}

int Cube(int x)
{
	LOG;
	return x * x * x;
}

int Add(int x, int y)
{
	LOG;
	return x + y;
}
