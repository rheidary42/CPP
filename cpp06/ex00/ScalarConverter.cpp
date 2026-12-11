#include "ScalarConverter.hpp"
#include "utils.hpp"
#include <iomanip>

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
	(void)other;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
	(void)other;
	return *this;
}

ScalarConverter::~ScalarConverter() {}

void ScalarConverter::convert(const std::string &str)
{
	bool impossible = false;
	// out of range values =
	// 0 = in range
	// 1 = underflow
	// 2 = overflow
	int outOfRangei = 0, outOfRangef = 0, outOfRanged = 0;

	int type = findType(str, impossible, outOfRangei, outOfRangef, outOfRanged);

	switch (type)
	{
		case 0: // char
			printFromChar(str, impossible);
			break;
		case 1: // int
			printFromInt(str, outOfRangei, outOfRangef, outOfRanged);
			break;
		case 2: // float
			printFromFloat(str, outOfRangei, outOfRangef, outOfRanged);
			break;
		case 3: // double
			printFromDouble(str, outOfRangei, outOfRangef, outOfRanged);
			break;
		case 4: // special
			printSpecial(str);
			break;
		case 5: // invalid
			printInvalid();
			break;
		case 6: // empty
			printEmpty();
			break;
		default:
			std::cout << "Testing" << std::endl;
	}
}