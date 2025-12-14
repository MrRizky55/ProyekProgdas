///////////////////////////////////////////////////////////
//  Items.cpp
//  Implementation of the Class Items
//  Created on:      29-Nov-2025 19:17:52
//  Original author: Fawaz
///////////////////////////////////////////////////////////

#include "Items.h"
#include "mainFunctions.h"
#include <iostream>

using namespace std;

Items::Items(){
    itemAmount = 1;
	itemName = "";
	itemOwner = "";
	itemPerPrice = 0;
	itemTotalPrice = 0;
}
Items::Items(std::string owner){
    itemAmount = 1;
	itemName = "";
	itemOwner = owner;
	itemPerPrice = 0;
	itemTotalPrice = 0;
}
Items::~Items(){

}

bool Items::setName(){
    std::string itemName;
    int repeated = 0;
    bool finished = false;
    std::cin.ignore(1, '\n');
    while (!finished)  
    {
        std::cout << "Masukkan nama barang (max 40 huruf): ";
        std::getline(std::cin, itemName);
        if (isValidName(itemName) == false) {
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
            this->itemName = itemName;
            finished = true;
            return true;
        }
    }
    return false;
}
void Items::setOwner(std::string owner){
    itemOwner = owner;
}
bool Items::setDescription(){
    std::string description;
    int repeated = 0;
    bool finished = false;
    std::cin.ignore(1, '\n');
    while (!finished)  
    {
        std::cout << "Masukkan deskripsi barang (max 100 huruf): ";
        std::getline(std::cin, description);
        if (isValidDescription(description) == false) {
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
            itemDescription = description;
            finished = true;
            return true;
        }
    }
    return false;
}
bool Items::setAmount(){
    int amount =  0;
    int repeated = 0;
    bool validInput = false;
    std::cin.ignore(1000, '\n');
    while (!validInput) {
        std::cout << "Masukkan jumlah barang: ";
        std::cin >> amount;         
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            repeated++;               
            std::cout << "Input tidak valid. Masukkan angka yang benar." << std::endl;
            if (repeated >= 3) {
                std::cout << "Apakah Anda ingin melanjutkan? (y/n): ";
                if (!confirmChoice()) {
                    return false;
                } else {
                    repeated = 0; 
                }
            }
        } else if (amount <= 0) {
            repeated++;
            std::cout << "Jumlah barang harus lebih dari 0. Masukkan angka yang benar." << std::endl;
            if (repeated >= 3) {
                std::cout << "Apakah Anda ingin melanjutkan? (y/n): ";
                if (!confirmChoice()) {
                    return false;
                } else {
                    repeated = 0; 
                }
            }
        } else {
            validInput = true;
        }
    }
    itemAmount = amount;
    return true;
}
void Items::changeAmount(int change){
    itemAmount = change;
}
bool Items::setPerPrice(){
    int price =  0;
    int repeated = 0;
    bool validInput = false;
    std::cin.ignore(1000, '\n');
    while (!validInput) {
        std::cout << "Masukkan harga per item: ";
        std::cin >> price;            
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            repeated++;               
            std::cout << "Input tidak valid. Masukkan angka yang benar." << std::endl;
            if (repeated >= 3) {
                std::cout << "Apakah Anda ingin melanjutkan? (y/n): ";
                if (!confirmChoice()) {
                    return false;
                } else {
                    repeated = 0; 
                }
            }
        } else if (price <= 0) {
            repeated++;
            std::cout << "Harga harus lebih dari 0." << std::endl;
            if (repeated >= 3) {
                std::cout << "Apakah Anda ingin melanjutkan? (y/n): ";
                if (!confirmChoice()) {
                    return false;
                } else {
                    repeated = 0; 
                }
            }
        } else {
            validInput = true;
        }
    }
    itemPerPrice = price;
    return true;
}
void Items::setTotalPrice(){
    int totalPrice = itemAmount * itemPerPrice;
    itemTotalPrice = totalPrice;
}

std::string Items::getOwner() const{
    return itemOwner;
}
void Items::getPriceInfo(int &amount, int &perPrice, int &totalPrice) const{
    amount = itemAmount;
    perPrice = itemPerPrice;
    totalPrice = itemTotalPrice;
}

void Items::loadData(std::string name, std::string description, std::string owner, int amount, int perPrice, int totalPrice){
    itemName = name;
    itemDescription = description;
    itemOwner = owner;
    itemAmount = amount;
    itemPerPrice = perPrice;
    itemTotalPrice = totalPrice;
}
void Items::getAllInfo(std::string &name, std::string &description, std::string &owner, int &amount, int &perPrice, int &totalPrice) const{
    amount = itemAmount;
    name = itemName;
    description = itemDescription;
    owner = itemOwner;
    perPrice = itemPerPrice;
    totalPrice = itemTotalPrice;
}

bool isValidDescription(const std::string& description) {
    if (description.empty() || description.length() > 100) {
        cout << "Deskripsi harus diisi dan maksimal 100 karakter" << endl;
        return false;
    }
    return true;
}
bool isValidName(const std::string& name) {
    if (name.empty() || name.length() > 40) {
        cout << "Nama barang harus diisi dan maksimal 40 karakter" << endl;
        return false;
    }
    return true;
}