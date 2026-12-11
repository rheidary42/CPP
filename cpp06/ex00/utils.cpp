#include "ScalarConverter.hpp"
#include "utils.hpp"
#include <limits>
#include <iomanip>

std::string types[] = {"char: ", "int: ", "float: ", "double: "};

int findType(const std::string &str, bool &impossible, int &outOfRangei, int &outOfRangef, int &outOfRanged)
{
	if (str == "+inf" || str == "-inf" || str == "+inff" || str == "-inff" ||
        str == "nan"  || str == "nanf")
        return 4; // special

	if (str.empty())
		return 6; // empty

	if (str.length() == 1 && !std::isdigit(static_cast<unsigned char>(str[0])))
	{
		if (!std::isprint(static_cast<unsigned char>(str[0])))
			impossible = true;
		return 0; // char
	}

	// bool implicitly converts to size_type, so either pos 1 or 0
	if (str.find('-', str[0] == '-') != std::string::npos)
		return 5; // invalid - multiple '-' signs

	if (str.find_first_not_of("-0123456789.f") != std::string::npos)
		return 5; // invalid - contains invalid characters

	if (str.find_first_of("0123456789") == std::string::npos)
		return 5; // invalid - no digits
	
	std::size_t dot  = str.find('.');
	std::size_t fpos = str.find('f');

	if (dot  != std::string::npos && str.find('.', dot + 1)  != std::string::npos)
		return 5; // invalid - multiple dots
	if (fpos != std::string::npos && str.find('f', fpos + 1) != std::string::npos)
		return 5; // invalid - multiple f's
	if (fpos != std::string::npos && fpos != str.length() - 1)
		return 5; // invalid - f not at end
	if (fpos != std::string::npos && dot == std::string::npos)
		return 5; // invalid - f without dot

	checkLimits(str, outOfRangei, outOfRangef, outOfRanged);

	if (fpos != std::string::npos)
		return 2; // float
	else if (dot != std::string::npos)
		return 3; // double
	else
		return 1; // int
}

void checkLimits(const std::string &str, int &outOfRangei, int &outOfRangef, int &outOfRanged)
{
	long double n = std::strtold(str.c_str(), NULL);

	// not handling underflow because we only check at 1 precision
	// and underflow is not UB and rounds to 0

	if (n < std::numeric_limits<int>::min())
		outOfRangei = 1; 
	else if (n > std::numeric_limits<int>::max())
		outOfRangei = 2;
	if (n < -std::numeric_limits<float>::max())
		outOfRangef = 1;
	else if (n > std::numeric_limits<float>::max())
		outOfRangef = 2;
	if (n < -std::numeric_limits<double>::max())
		outOfRanged = 1;
	else if (n > std::numeric_limits<double>::max())
		outOfRanged = 2;
}

void printFromChar(const std::string &str, bool &impossible)
{
	std::cout << types[0];
	if (impossible)
		std::cout << "impossible";
	else
		std::cout << "'" << str[0] << "'";
	std::cout << std::endl;

	std::cout << types[1] << static_cast<int>(str[0]) << std::endl;
	std::cout << types[2] << static_cast<float>(str[0]) << "f" << std::endl;
	std::cout << types[3] << static_cast<double>(str[0]) << std::endl;
}

void printFromInt(const std::string &str, int outOfRangei, int outOfRangef, int outOfRanged)
{
	long double n = std::strtold(str.c_str(), NULL);

	std::cout << types[0];
	if (n < 0 || n > 127)
		std::cout << "impossible";
	else if (std::isprint(static_cast<unsigned char>(n)))
		std::cout << "'" << static_cast<char>(n) << "'";
	else
		std::cout << "Non displayable";
	std::cout << std::endl;


	std::cout << types[1];
	if (outOfRangei != 0)
		std::cout << "impossible";
	else
		std::cout << static_cast<int>(n);
	std::cout << std::endl;


	std::cout << types[2];
	if (outOfRangef != 0)
		std::cout << "impossible";
	else
	std::cout << std::fixed << std::setprecision(1) << static_cast<float>(n) << "f";
	std::cout << std::endl;

	std::cout << types[3];
	if (outOfRanged != 0)
		std::cout << "impossible";
	else
		std::cout << std::fixed << std::setprecision(1) << static_cast<double>(n);
	std::cout << std::endl;
}

void printFromFloat(const std::string &str, int outOfRangei, int outOfRangef, int outOfRanged)
{
	(void)str;
	(void)outOfRangei;
	(void)outOfRangef;
	(void)outOfRanged;
}

void printFromDouble(const std::string &str, int outOfRangei, int outOfRangef, int outOfRanged)
{
	(void)str;
	(void)outOfRangei;
	(void)outOfRangef;
	(void)outOfRanged;
}

void printInvalid(void)
{
	for (std::size_t i = 0; i < sizeof(types) / sizeof(types[0]); ++i)
		std::cout << types[i] << "impossible" << std::endl;
}

void printSpecial(const std::string &str)
{
	(void)str;
}

void printEmpty(void)
{

	std::cout << types[0] << "Non displayable" << std::endl;
	std::cout << types[1] << static_cast<int>(0) << std::endl;
	std::cout << types[2] << static_cast<float>(0) << "f" << std::endl;
	std::cout << types[3] << static_cast<double>(0) << std::endl;
}