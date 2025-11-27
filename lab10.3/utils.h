#ifndef UTILS_H
#define UTILS_H

#include <string>

// Прототипи функцій для безпечного вводу
int getValidInt(const std::string& prompt);
double getValidDouble(const std::string& prompt);
std::string getValidString(const std::string& prompt);

#endif