#ifndef UTILS_HPP
#define UTILS_HPP

#include <iostream>

int	findType(const std::string &str, bool &impossible, int &outOfRangei, int &outOfRangef, int &outOfRanged);

void printFromChar(const std::string &str, bool &impossible);
void printFromInt(const std::string &str, int outOfRangei, int outOfRangef, int outOfRanged);
void printFromFloat(const std::string &str, int outOfRangei, int outOfRangef, int outOfRanged);
void printFromDouble(const std::string &str, int outOfRangei, int outOfRangef, int outOfRanged);
void printInvalid(void);
void printSpecial(const std::string &str);
void printEmpty(void);

void checkLimits(const std::string &str, int &outOfRangei, int &outOfRangef, int &outOfRanged);

#endif