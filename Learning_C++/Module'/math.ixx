export module math;

export import geometry;
export import util;
import :basic;
import :log;
import <iostream>;
import <string>;

export void privateMessage();

export int sub(int x, int y) {
	Logger::Log();
	return x - y;
}

export int square(int x) {
	Logger::Log();
	return Multiply(x, x);
}

module: private;

std::string getMessage() {
	return "Hello from private module.";
}

void privateMessage() {
	std::cout << getMessage() << endl;
}
