#include <iostream>
#include <format>

import math;

using namespace std;
using namespace Maths;

int main() {

	auto e = CreateEmployee("Asif", 123);
	cout << e.id << " : " << e.name << endl;

	cout << format("{:<10}= {}\n", "Square(3)", square(3));
	cout << format("{:<10}= {}\n", "SquareM(3)", squareM(3));
	cout << format("{:<10}= {}\n", "cube(3)", Cube(3));
	cout << format("{:<10}= {}\n", "Add(3)", Add(3, 7));
	cout << format("{:<10}= {}\n", "CircleArea(3)", CircleArea(3.7));
	cout << format("{:<10}= {}\n", "sub(3)", sub(3, 7));

	privateMessage();

	return 0;
}
