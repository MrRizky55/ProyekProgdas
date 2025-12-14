///////////////////////////////////////////////////////////
//  User.cpp
//  Implementation of the Class User
//  Created on:      29-Nov-2025 19:17:52
//  Original author: Fawaz
///////////////////////////////////////////////////////////

#include "User.h"
#include <iostream>

User::User(){
    balance = 0;
    password = "";
    username = "";
}

User::~User(){

}


void User::addBalance(int amount){
    balance += amount;
}

bool User::setName(const std::vector<User>& allUsers){
    std::string newName;
    int repeated = 0;
    bool finished = false;
    std::cin.ignore(1000, '\n');
    while (!finished)  
    {
        std::cout << "Masukkan username baru: ";
        std::getline(std::cin, newName);
        if (isValidUsername(newName) == false || unusedName(newName, allUsers) == false) {
            repeated++;
            if (repeated >= 3) {
                std::cout << "Apakah Anda ingin melanjutkan? (y/n): ";
                if (!confirmChoice()) {
                    return false;
                }
                repeated = 0;
            }
            continue;
        } else {
            username = newName;
            std::cout << "Username berhasil diatur menjadi: " << username << std::endl;
            finished = true;
            return true;
        }
        
    }
    return false;
}
bool User::setPassword(){
    std::string newPassword;
    int repeated = 0;
    bool finished = false;
    while (!finished)  
    {
        std::cout << "Masukkan password baru: ";
        std::getline(std::cin, newPassword);
        if (isValidPassword(newPassword) == false) {
            repeated++;
            if (repeated >= 3) {
                std::cout << "Apakah Anda ingin melanjutkan? (y/n): ";
                if (!confirmChoice()) {
                    return false;
                }
                repeated = 0;
            } 
            continue;
        } else {
            password = newPassword;
            std::cout << "Password berhasil diatur." << std::endl;
            finished = true;
            return true;
        }
    }
    return false;
}

void User::loadData(std::string nama, std::string sandi, int uang){
    username = nama;
    password = sandi;
    balance = uang;
}

std::string User::getUsername() const {
    return username;
}
std::string User::getPassword() const {
    return password;
}
int User::getBalance() const {
    return balance;
}

bool isValidUsername(const std::string& input) {
    if (input.length() < 1 || input.length() > 20) {
        std::cout << "Input harus berisi 1-20 karakter" << std::endl;
        return false;
    }

    if (!std::isalpha(input[0])) {
        std::cout << "Input harus diawali dengan huruf" << std::endl;
        return false;
    }
    
    for (char c : input) {
        if (!std::isalnum(c) && c != '_' && c != '-') {
            std::cout << "Input hanya boleh mengandung huruf, angka, _ dan -" << std::endl;
            return false;
        }
    }
    return true;
}
bool isValidPassword(const std::string& input) {
    if (input.length() < 1 || input.length() > 20) {
        std::cout << "Input harus berisi 1-20 karakter" << std::endl;
        return false;
    }
    bool hasUpper = false;
    bool hasLower = false;
    for (char c : input) {
        if (std::isupper(c)) {
            hasUpper = true;
        }
        if (std::islower(c)) {
            hasLower = true;
        }
    }
    if (!hasUpper) {
        std::cout << "Password harus mengandung setidaknya 1 huruf besar" << std::endl;
        return false;
    }
    if (!hasLower) {
        std::cout << "Password harus mengandung setidaknya 1 huruf kecil" << std::endl;
        return false;
    }
    
    return true;
}

bool unusedName(const std::string& newName,const std::vector<User>& allUsers) {
    for (const auto& user : allUsers) {
            if (user.getUsername() == newName) {
                std::cout << "Username sudah digunakan. Silakan pilih yang lain." << std::endl;
                return false;
            }
        }
    return true;
}
       