module;
#include <numbers>
#include <iostream>

using namespace std;

export module geometry;

export double CircleArea(double radious) {
	return numbers::pi * radious * radious;
}