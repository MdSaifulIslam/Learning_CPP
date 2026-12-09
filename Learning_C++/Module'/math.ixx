export module math;

export import geometry;
export import util;
import :basic;
import :log;

export int sub(int x, int y) {
	Logger::Log();
	return x - y;
}

export int square(int x) {
	Logger::Log();
	return Multiply(x, x);
}