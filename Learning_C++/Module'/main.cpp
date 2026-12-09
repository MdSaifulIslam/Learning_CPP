import util;

#include <iostream>
#include <format>

using namespace std;
using namespace Maths;

int main() {

	auto e = CreateEmployee("Asif", 123);
	cout << e.id << " : " << e.name << endl;

	cout << format("{:<10}= {}\n", "Square(3)", square(3));
	cout << format("{:<10}= {}\n", "cube(3)", Cube(3));
	cout << format("{:<10}= {}\n", "Add(3)", Add(3, 7));

	return 0;
}
