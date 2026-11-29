#pragma once

#include <string>

int getSafeInt(const std::string& prompt, int minVal = -2147483647, int maxVal = 2147483647);
double getSafeDouble(const std::string& prompt, double minVal = -1e9, double maxVal = 1e9);
std::string getSafeString(const std::string& prompt);
void waitForKey();
void setConsoleColor(int colorCode); 


