#ifndef MAINFUNCTIONS_H
#define MAINFUNCTIONS_H


#include <string>
#include <vector>

void clearScreen();
bool confirmChoice();
std::string escapeCSV(const std::string& field);
std::vector<std::string> parseCSVLine(const std::string& line); 
#endif // MAINFUNCTIONS_H