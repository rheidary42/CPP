#include "ScalarConverter.hpp"

#include <iostream>

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		std::cerr << "Usage: ./convert <num/char>" << std::endl;
		return 1;
	}
	char *&value = argv[1];

	ScalarConverter::convert(value);

	return 0;
}