#include "mainFunctions.h"
#include <cstdlib>
#include <iostream>
#include <cctype>

void clearScreen() {
    // Cross-platform screen clearing
    #ifdef _WIN32
        std::system("cls");
    #else
        std::system("clear");
    #endif
}

bool confirmChoice(){
    char userInput;
    std::cin >> userInput;
    if (userInput == 'y' || userInput == 'Y') {
        return true;
    } else {
        return false;
    }
}


// Fungsi untuk escape field CSV
std::string escapeCSV(const std::string& field) {
    // Jika ada koma, newline, atau quotes, wrap dengan quotes
    if (field.find(',') != std::string::npos || 
        field.find('"') != std::string::npos || 
        field.find('\n') != std::string::npos) {
        
        std::string escaped = "\"";
        for (char c : field) {
            if (c == '"') {
                escaped += "\"\""; // Double quotes untuk escape
            } else {
                escaped += c;
            }
        }
        escaped += "\"";
        return escaped;
    }
    return field;
}

// Parse satu baris CSV dengan quotes
std::vector<std::string> parseCSVLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;
    
    for (size_t i = 0; i < line.length(); i++) {
        char c = line[i];
        
        if (c == '"') {

            if (inQuotes && i + 1 < line.length() && line[i + 1] == '"') {
                field += '"';
                i++; 
            } else {
                inQuotes = !inQuotes; 
            }
        } else if (c == ',' && !inQuotes) {
            fields.push_back(field);
            field.clear();
        } else {
            field += c;
        }
    }
    
    fields.push_back(field); 
    return fields;
}

