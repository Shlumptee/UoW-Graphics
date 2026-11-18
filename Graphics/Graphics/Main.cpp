#include "Math.h"

#include <iostream>

int main()
{
	Vector3 v1(1, 2, 3);
	Vector3 v2(2, 2, 2);
	
	std::cout << v1.Dot(v2) << std::endl;
	std::cout << Dot(v1, v2) << std::endl;

	Matrix m1;
	m1.Translate(v1);
	std::cout << m1.m[3] << ", " << m1.m[7] << ", " << m1.m[11] << std::endl;
	m1.Translate(v2);
	std::cout << m1.m[3] << ", " << m1.m[7] << ", " << m1.m[11] << std::endl;

	return 1;
}