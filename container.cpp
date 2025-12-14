#include "container.h"
#include "mainFunctions.h"
#include <fstream>
#include <iostream>
#include <iomanip>

container::container() {
    // std::cout << "Memuat data pengguna..." << std::endl;
    loggedIn = false;
    activeUser = nullptr;
    loadUserData();
    loadItemData();
    homepage();
}

container::~container() {
    saveUserData();
    saveItemData();
}

void container::homepage() {
    bool continueRunning = true;
   
    while (continueRunning) {
        int option = 0;
        bool inMenu = true;
        clearScreen();
        if (loggedIn) {
            std::cout << "Logged in as " << activeUser->getUsername() << std::endl;
            std::cout << "=== Selamat datang di OpenMarket! ===" << std::endl;
            std::cout << "1. User Menu" << std::endl;
            std::cout << "2. Lihat Market" << std::endl;
            std::cout << "3. Lihat Tokomu" << std::endl;
            std::cout << "4. Logout" << std::endl;
            std::cout << "9. Keluar" << std::endl;
            std::cout << "Pilih opsi: ";
            do {
            std::cin >> option;
                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(1000, '\n');
                    std::cout << "Input tidak valid. Masukkan angka yang benar." << std::endl;
                    std::cout << "Pilih opsi: ";
                    continue;
                }
                switch (option) {
                    case 1:
                        inMenu = false;
                        userMenu();
                        break;
                    case 2:
                        inMenu = false;
                        dashboardMenu();
                        break;
                    case 3:
                        inMenu = false;
                        userShop();
                        break;
                    case 4:
                        inMenu = false;
                        logoutMenu();
                        break;
                    case 9:
                        inMenu = false;
                        continueRunning = false;
                        std::cout << "Terima kasih telah menggunakan OpenMarket!\n(Enter lagi untuk keluar)" << std::endl;
                        std::cin.ignore(1000, '\n'); 
                        std::cin.get();
                        break;
                    default:
                        std::cout << "Opsi tidak valid. Silakan coba lagi." << std::endl;
                        std::cout << "Pilih opsi: ";
                        break;
                }
            } while (inMenu);
        } else {
            std::cout << "=== Selamat datang di OpenMarket! ===" << std::endl;
            std::cout << "1. Register" << std::endl;
            std::cout << "2. Login" << std::endl;
            std::cout << "3. Lihat Market" << std::endl;
            std::cout << "9. Keluar" << std::endl;
            std::cout << "Pilih opsi: ";
            do {
            std::cin >> option;
                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(1000, '\n');
                    std::cout << "Input tidak valid. Masukkan angka yang benar." << std::endl;
                    std::cout << "Pilih opsi: ";
                    continue;
                }
                switch (option) {
                    case 1:
                        inMenu = false;
                        registerMenu();
                        break;
                    case 2:
                        inMenu = false;
                        loginMenu();
                        break;
                    case 3:
                        inMenu = false;
                        dashboardMenu();
                        break;
                    case 9:
                        inMenu = false;
                        continueRunning = false;
                        std::cout << "Terima kasih telah menggunakan OpenMarket!\n(Enter lagi untuk keluar)" << std::endl;
                        std::cin.ignore(1000, '\n'); 
                        std::cin.get();
                        break;
                    default:
                        std::cout << "Opsi tidak valid. Silakan coba lagi." << std::endl;
                        std::cout << "Pilih opsi: ";
                        break;
                }
            }while (inMenu);
        }
    }
    return;
}
void container::dashboardMenu() {
    bool continueDisplay = true;
    int index = 0;
    int increment = 0;
    int page = 1;
    int itemsPerPage = 5;
    int pageMax;
    char userInput;
    
    while (continueDisplay) {
        pageMax = (allItems.size() / itemsPerPage) + ((allItems.size() % itemsPerPage) ? 1 : 0);
        clearScreen();
        if (!loggedIn) {
            std::cout << "=== Market (Guest) ===" << std::endl;
            std::cout << "Login untuk membeli barang!" << std::endl;
        } else {
            std::cout << "=== Market (User: " << activeUser->getUsername() << ") ===" << std::endl;
            std::cout << "Saldo: " << activeUser->getBalance() << std::endl;
        }
        std::cout << "=== OpenMarket ===" << std::endl;
        if (pageMax == 0) {
            std::cout << "\nTidak ada barang di market saat ini. Jadilah yang pertama menjual barang!\n" << std::endl;
            std::cout << "------------------------------------------------------------" << std::endl;
            std::cout << "Tekan Enter untuk kembali." << std::endl;
            std::cin.ignore(1000, '\n'); 
            std::cin.get();
            continueDisplay = false;
            return;
        } else {
        std::cout << "Halaman " << page << "/" << pageMax << std::endl;
        increment = (page-1) * itemsPerPage;
        for (int i = 0; i < itemsPerPage && (increment + i) < allItems.size(); i++) {
            index = increment + i;
            displayItem(allItems[index], index + 1);
            }
        std::cout << "------------------------------------------------------------" << std::endl;
        std::cout << "Halaman " << page << "/" << pageMax << std::endl;
        std::cout << "Navigasi: (p) Pilih barang \n(<) Halaman Sebelumnya, (>) Halaman Selanjutnya, (k) Kembali: ";
        std::cin >> userInput; 
        switch (userInput)
        {   
            case 'p':
                if (!loggedIn) {
                    std::cout << "Anda harus login terlebih dahulu untuk memilih barang. Tekan Enter untuk melanjutkan." << std::endl;
                    std::cin.ignore(1000, '\n'); 
                    std::cin.get();
                    break;
                }
                int itemIndex;
                std::cout << "Masukkan nomor barang yang ingin dipilih: ";
                std::cin >> itemIndex;
                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(1000, '\n');
                    std::cout << "Input tidak valid. Tekan Enter untuk melanjutkan." << std::endl;
                    std::cin.get();
                } else if (itemIndex >= 1 && itemIndex <= allItems.size()) {
                    selectItem(itemIndex - 1);
                } else {
                    std::cout << "Nomor barang tidak valid. Tekan Enter untuk melanjutkan." << std::endl;
                    std::cin.ignore(1000, '\n'); 
                    std::cin.get();
                }
                break;
            case '<':
                if (page > 1) {
                    page--;
                }
                break;
            case '>':
                if (page < pageMax) {
                    page++;
                }   
                break;
            case 'k':
                continueDisplay = false;
                break;
            default:
                std::cout << "Input tidak valid. Silakan coba lagi." << std::endl;
                break;
        }
        }
    }
    return;
}
void container::loginMenu() {
    clearScreen();
    std::cout << "=== Menu Login ===" << std::endl;
    if (allUsers.empty()) {
        std::cout << "Tidak ada pengguna terdaftar. Silakan registrasi terlebih dahulu." << std::endl;
        std::cin.ignore(1000, '\n'); 
        std::cin.get();
        return;
    } 
    std::string usernameInput;
    std::string passwordInput;
    bool inMenu = true;
    int attempts = 0;
    std::cin.ignore(1000, '\n');
    while (inMenu) {
        std::cout << "Masukkan username: ";
        std::getline(std::cin, usernameInput);
        User *inputUser = nullptr;
        bool userFound = false;
        for (auto& user : allUsers) {
            if (user.getUsername() == usernameInput) {
                inputUser = &user;
                userFound = true;
            }
        }
        if (!userFound) {
            attempts++;
            std::cout << "Username tidak ditemukan. Silakan coba lagi." << std::endl;
            if (attempts >= 3) {
                std::cout << "Apakah Anda ingin melanjutkan? (y/n): ";
                if (!confirmChoice()) {
                    std::cout << "Kembali ke halaman utama. Tekan Enter untuk melanjutkan." << std::endl;
                    std::cin.get();
                    inMenu = false;
                    continue;
                } else {
                    attempts = 0; 
                }
            }
            continue;
        } else {
            std::cout << "Masukkan password: ";
            std::getline(std::cin, passwordInput);
            if (inputUser->getPassword() == passwordInput) {
                activeUser = inputUser;
                loggedIn = true;
                activeUserItems.clear();
                for (auto& item : allItems) {
                    if (item.getOwner() == activeUser->getUsername()) {
                        activeUserItems.push_back(&item);
                    }
                }
                std::cout << "Login berhasil! Tekan Enter untuk melanjutkan ke halaman utama." << std::endl;
                std::cin.get();
                inMenu = false;
            } else {
                attempts++;
                std::cout << "Password salah. Silakan coba lagi." << std::endl;
                if (attempts >= 3) {
                    std::cout << "Apakah Anda ingin melanjutkan? (y/n): ";
                    if (!confirmChoice()) {
                        std::cout << "Kembali ke halaman utama. Tekan Enter untuk melanjutkan." << std::endl;
                        std::cin.get();
                        inMenu = false;
                        continue;
                    } else {
                        attempts = 0; 
                    }
                }
            }
        }
    }
    return;
}
void container::logoutMenu(){
        std::cout << "Anda login sebagai " << activeUser->getUsername() << ". Ingin logout? (y/n)" << std::endl;
        std::cin.ignore(1000, '\n');
        bool logoutChoice = confirmChoice();
        if (logoutChoice) {
            loggedIn = false;
            activeUser = nullptr;
            activeUserItems.clear();
            saveItemData();
            saveUserData();
            std::cout << "Logout berhasil. Tekan Enter untuk kembali ke halaman utama." << std::endl;
            std::cin.ignore(1000, '\n'); 
            std::cin.get();
        } else {
            std::cout << "Tetap login. Tekan Enter untuk melanjutkan ke halaman utama." << std::endl;
            std::cin.ignore(1000, '\n'); 
            std::cin.get();
        }
        return;
}
void container::registerMenu() {
    clearScreen();
    std::cout << "=== Menu Registrasi ===" << std::endl;
    User newUser;
    bool successUser = newUser.setName(allUsers);
    bool successPass = false;
    if (successUser) {
        successPass = newUser.setPassword();
        if (successPass) {
            allUsers.push_back(newUser);
            saveUserData();
            std::cout << "Registrasi berhasil! Lanjut Login? (y/n)" << std::endl;
            bool proceedToLogin = confirmChoice();
            if (proceedToLogin) {
                loginMenu();
            } else {
                std::cout << "Kembali ke halaman utama." << std::endl;
                std::cin.ignore(1000, '\n'); 
                std::cin.get();
            }
        }
    } 
    if (successUser == false || successPass == false) {
        std::cout << "Registrasi dibatalkan. Kembali ke halaman utama." << std::endl;
        std::cin.ignore(1000, '\n'); 
        std::cin.get();
    }   
    return;
}
void container::userMenu() {
    clearScreen();
    std::cout << "=== Akun Pengguna ===" << std::endl;
    std::cout << "Username: " << activeUser->getUsername() << std::endl;
    std::cout << "Saldo: " << activeUser->getBalance() << std::endl;
    std::cout << "------------------------------" << std::endl;
    std::cout << "1. Tambah Saldo" << std::endl;
    std::cout << "2. Hapus Akun" << std::endl;
    std::cout << "3. Logout" << std::endl;
    std::cout << "9. Kembali ke Halaman Utama" << std::endl;
    std::cout << "Pilih opsi: ";
    int option = 0;
    bool inMenu = true;
    do {
        std::cin >> option;
        switch (option) {
            case 1:
                clearScreen();
                std::cout << "=== Tambah Saldo ===" << std::endl;
                int amount;
                std::cout << "Masukkan jumlah saldo yang ingin ditambahkan: ";
                std::cin >> amount;
                if (std::cin.fail() || amount <= 0) {
                    std::cin.clear();
                    std::cin.ignore(1000, '\n');
                    std::cout << "Input tidak valid. Kembali ke halaman sebelumnya. \nTekan Enter untuk melanjutkan." << std::endl;
                } else {
                    activeUser->addBalance(amount);
                    std::cout << "Saldo berhasil ditambahkan. Saldo sekarang: " << activeUser->getBalance() << std::endl;
                    std::cout << "Tekan Enter untuk kembali ke halaman sebelumnya." << std::endl;
                }
                std::cin.ignore(1000, '\n');
                std::cin.get();
                inMenu = false;
                break;
            case 2:
                clearScreen();
                std::cout << "=== Hapus Akun ===" << std::endl;
                std::cout << "Apakah Anda yakin ingin menghapus akun Anda? \n (Peringatan: Semua data penjualan akan hilang) (y/n)" << std::endl;
                if (confirmChoice()) {
                    std::string usernameToDelete = activeUser->getUsername();
                    for (auto it = allUsers.begin(); it != allUsers.end(); ++it) {
                        if (it->getUsername() == usernameToDelete) {
                            allUsers.erase(it);
                            break;
                        }
                    }
                    auto it = allItems.begin();
                    while (it != allItems.end()) {
                        if (it->getOwner() == usernameToDelete) {
                            it = allItems.erase(it);
                        } else {
                            ++it;
                        }
                    }
                    
                    activeUserItems.clear();
                    loggedIn = false;
                    activeUser = nullptr;
                    std::cout << "Akun berhasil dihapus. Kembali ke halaman utama." << std::endl;
                    std::cin.ignore(1000, '\n'); 
                    std::cin.get();
                    inMenu = false;
                } else {
                    std::cout << "Penghapusan akun dibatalkan. Kembali ke menu pengguna." << std::endl;
                    std::cin.ignore(1000, '\n'); 
                    std::cin.get();
                    inMenu = false;
                }
                break;
            case 3:
                inMenu = false;
                logoutMenu();
                break;
            case 9:
                inMenu = false;
                break;
            default:
                std::cout << "Opsi tidak valid. Silakan coba lagi." << std::endl;
                break;
        }
    } while (inMenu);
    return;
}
void container::userShop() {
    bool continueDisplay = true;
    int index = 0;
    int increment = 0;
    int page = 1;
    int itemsPerPage = 5;
    int pageMax = (activeUserItems.size() / itemsPerPage) + ((activeUserItems.size() % itemsPerPage) ? 1 : 0);
    char userInput;

    while (continueDisplay)
    {
        clearScreen();
        std::cout << "=== Tokomu (" << activeUser->getUsername() << ") ===" << std::endl;
        if (pageMax == 0) {
            std::cout << "\nTidak ada barang di tokomu saat ini. Jualah barang pertamamu!\n" << std::endl;
            std::cout << "------------------------------------------------------------" << std::endl;
            std::cout << "Navigasi: (j) Jual barang, (k) Kembali: ";
            std::cin >> userInput;
            switch (userInput)
            {   
                case 'j':
                    continueDisplay = false;
                    sellItem();
                    break;
                case 'k':
                    continueDisplay = false;
                    break;
                default:
                    std::cout << "Input tidak valid. Silakan coba lagi." << std::endl;
                    break;
            }        
        } else {
            std::cout << "Halaman " << page << "/" << pageMax << std::endl;
            increment = (page-1) * itemsPerPage;
            for (int i = 0; i < itemsPerPage && (increment + i) < activeUserItems.size(); i++) {
                index = increment + i;
                displayItem(*activeUserItems[index], index + 1);
            }  
            std::cout << "------------------------------------------------------------" << std::endl;
            std::cout << "Halaman " << page << "/" << pageMax << std::endl;
            std::cout << "Navigasi: (j) Jual barang, (u) Ubah barang \n(<) Halaman Sebelumnya, (>) Halaman Selanjutnya, (k) Kembali: ";
            std::cin >> userInput;
            switch (userInput)
        {   
            case 'j':
                continueDisplay = false;
                sellItem();
                break;
            case 'u':
                int itemIndex;
                std::cout << "Masukkan nomor barang yang ingin dipilih: ";
                std::cin >> itemIndex;
                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(1000, '\n');
                    std::cout << "Input tidak valid. Tekan Enter untuk melanjutkan." << std::endl;
                    std::cin.get();
                } else if (itemIndex >= 1 && itemIndex <= activeUserItems.size()) {
                    editItem(itemIndex - 1);
                } else {
                    std::cout << "Nomor barang tidak valid. Tekan Enter untuk melanjutkan." << std::endl;
                    std::cin.ignore(1000, '\n'); 
                    std::cin.get();
                }
                break;
            case '<':
                if (page > 1) {
                    page--;
                }
                break;
            case '>':
                if (page < pageMax) {
                    page++;
                }   
                break;
            case 'k':
                continueDisplay = false;
                break;
            default:
                std::cout << "Input tidak valid. Silakan coba lagi." << std::endl;
                break;
        }
        }
    }
    return;
}
void container::displayItem(const Items& item, int index){
    std::string name;
    std::string description;
    std::string owner;
    int amount;
    int perPrice;
    int totalPrice;
    item.getAllInfo(name, description, owner, amount, perPrice, totalPrice);
    std::cout << "------------------------------------------------------------" << std::endl;
    std::cout << "Nama: " << std::left << std::setw(40) << name 
              << std::right << std::setw(14) << ("[" + std::to_string(index) + "]") << std::endl
              << "Pemilik: " << owner << std::endl
              << "Deskripsi:" << std::endl;
    printWrappedString(description, 60);
    std::cout << std::endl;
    std::cout << std::right << std::setw(30) << "Jumlah Item: " 
              << std::right << std::setw(30) << amount << std::endl;        
    std::cout << std::right << std::setw(30) << "Harga/Item: "
              << std::right << std::setw(30) << perPrice << std::endl;
    std::cout << std::right << std::setw(30) << "Total Harga: "
              << std::right << std::setw(30) << totalPrice << std::endl;
};
void container::selectItem(int itemIndex) {
    clearScreen();
    Items *selectedItem = &allItems[itemIndex];
    std::cout << "=== Market (User: " << activeUser->getUsername() << ") ===" << std::endl;
    std::cout << "Saldo: " << activeUser->getBalance() << std::endl;
    std::cout << "=== Detail Barang ===" << std::endl;
    displayItem(*selectedItem, itemIndex + 1);
    std::cout << "------------------------------------------------------------" << std::endl;
    if (selectedItem->getOwner() != activeUser->getUsername()) {
        User* itemOwner = nullptr;
        for (auto& user : allUsers) {
            if (user.getUsername() == selectedItem->getOwner()) {
                itemOwner = &user;
                break;  
            }
        }
        std::cout << "Beli barang: " << std::endl;
        std::cout << "1. Beli semua" << std::endl;
        std::cout << "2. Beli sebagian" << std::endl;
        std::cout << "3. Kembali ke Market" << std::endl;
        std::cout << "Pilih opsi: ";
        int option = 0;
        bool inMenu = true;
        do {
            std::cin >> option;
            switch (option) {
                case 1:
                    std::cout << "Yakin membeli semua barang? (y/n)" << std::endl;
                    if (confirmChoice()) {
                        int amount;
                        int perPrice;
                        int totalPrice;
                        selectedItem->getPriceInfo(amount, perPrice, totalPrice);
                        if (activeUser->getBalance() >= totalPrice) {
                            activeUser->addBalance(-totalPrice);
                            itemOwner->addBalance(totalPrice);
                            allItems.erase(allItems.begin() + itemIndex);
                            std::cout << "Saldo Anda sekarang: " << activeUser->getBalance() << std::endl;
                            saveUserData();
                            saveItemData();
                            std::cout << "Pembelian berhasil! Tekan Enter untuk kembali." << std::endl;
                        } else {
                            std::cout << "Saldo tidak cukup untuk melakukan pembelian. Tekan Enter untuk kembali." << std::endl;
                        }
                    } else {
                        std::cout << "Pembelian dibatalkan. Tekan Enter untuk kembali." << std::endl;
                    }
                    inMenu = false;
                    break;
                case 2: {
                    int buyAmount;
                    bool repeated = false;
                    bool inInputMenu = true;
                    while (inInputMenu){
                        std::cout << "Masukkan jumlah barang yang ingin dibeli: ";
                        if (!repeated) {
                            std::cout << "(Masukkan 0 untuk membatalkan pembelian)" << std::endl;
                        }
                        std::cin >> buyAmount;
                        if (std::cin.fail()) {
                            std::cin.clear();
                            std::cin.ignore(1000, '\n');
                            std::cout << "Input tidak valid. Tekan Enter untuk mengulangi." << std::endl;
                            repeated = true;
                            continue;
                        }
                        if (buyAmount == 0){
                            std::cout << "Pembelian dibatalkan. Tekan Enter untuk melanjutkan." << std::endl;
                            inInputMenu = false;
                            continue;
                        } else if (buyAmount < 0) {
                            std::cout << "Jumlah barang tidak boleh negatif. Tekan Enter untuk mengulangi." << std::endl;
                            repeated = true;
                            continue;
                        }
                        int amount;
                        int perPrice;
                        int totalPrice;
                        selectedItem->getPriceInfo(amount, perPrice, totalPrice);
                        if (buyAmount > amount) {
                            std::cout << "Jumlah yang diminta melebihi stok tersedia.\nTekan Enter untuk mengulangi." << std::endl;
                            repeated = true;
                            continue;
                        } 
                        int purchaseCost = buyAmount * perPrice;
                        bool confirmAmount = false;
                        std::cout << "Total biaya pembelian: " << purchaseCost << std::endl;
                        if (activeUser->getBalance() < purchaseCost) {
                            std::cout << "Saldo Anda tidak cukup untuk melakukan pembelian." << std::endl;
                            repeated = true;
                            continue;
                        }
                        std::cout << "Yakin membeli " << buyAmount << " barang? (y/n)" << std::endl;
                        std::cin.ignore(1000, '\n');
                        confirmAmount = confirmChoice();
                        if (!confirmAmount) {
                            std::cout << "Pembelian dibatalkan. Tekan Enter untuk melanjutkan." << std::endl;
                            inInputMenu = false;
                            continue;
                        }
                        activeUser->addBalance(-purchaseCost);
                        if (buyAmount == amount) {
                            allItems.erase(allItems.begin() + itemIndex);
                        } else {
                            selectedItem->changeAmount(amount - buyAmount);
                            selectedItem->setTotalPrice();
                        }
                        itemOwner->addBalance(purchaseCost);
                        std::cout << "Saldo Anda sekarang: " << activeUser->getBalance() << std::endl;
                        saveUserData();
                        saveItemData();
                        inInputMenu = false;
                        std::cout << "Pembelian berhasil! Tekan Enter untuk melanjutkan." << std::endl;
                    }
                    inMenu = false;
                    break;
                }
                case 3:
                    std::cin.ignore(1000, '\n'); 
                    return;
                default:
                    std::cout << "Opsi tidak valid. Silakan coba lagi." << std::endl;
                    break;
            }
        } while (inMenu);
    } else {
        std::cout << "Ini adalah barang milik Anda. Tekan Enter untuk melanjutkan." << std::endl;
    }
    std::cin.ignore(1000, '\n'); 
    std::cin.get();
}
void container::editItem(int itemIndex) {
    Items *selectedItem = activeUserItems[itemIndex];
    bool inMenu = true;
    do {
        clearScreen();
        std::cout << "=== Detail Barang ===" << std::endl;
        displayItem(*selectedItem, itemIndex + 1);
        std::cout << "------------------------------------------------------------" << std::endl;
        std::cout << "Edit barang: " << std::endl;
        std::cout << "1. Ubah nama" << std::endl;
        std::cout << "2. Ubah deskripsi" << std::endl;
        std::cout << "3. Ubah jumlah item" << std::endl;
        std::cout << "4. Ubah harga/item" << std::endl;
        std::cout << "5. Hapus barang" << std::endl;
        std::cout << "9. Kembali ke Tokomu" << std::endl;
        std::cout << "Pilih opsi: ";
        int option = 0;
        bool success = false;
        std::cin >> option;
        switch (option) {
            case 1:
                success = selectedItem->setName();
                // if (!success) {
                //     std::cout << "Pengubahan nama dibatalkan. Tekan Enter untuk kembali." << std::endl;
                //     break;
                // } else {
                //     std::cout << "Nama barang berhasil diubah. Tekan Enter untuk kembali." << std::endl;
                // }
                break;
            case 2:
                success = selectedItem->setDescription();
                if (!success) {
                    std::cout << "Pengubahan deskripsi dibatalkan. Tekan Enter untuk kembali." << std::endl;
                    std::cin.ignore(1000, '\n');
                    std::cin.get();
                    break;
                } 
                // else {
                //     std::cout << "Deskripsi barang berhasil diubah. Tekan Enter untuk kembali." << std::endl;
                // }
                break;
            case 3:
                success = selectedItem->setAmount();
                if (!success) {
                    std::cout << "Pengubahan jumlah dibatalkan. Tekan Enter untuk kembali." << std::endl;
                    std::cin.ignore(1000, '\n');
                    std::cin.get();
                    break;
                } 
                // else {
                //     selectedItem->setTotalPrice();
                //     std::cout << "Jumlah barang berhasil diubah. Tekan Enter untuk kembali." << std::endl;
                // }
                break;
            case 4:
                success = selectedItem->setPerPrice();
                if (!success) {
                    std::cout << "Pengubahan harga per item dibatalkan. Tekan Enter untuk kembali." << std::endl;
                    std::cin.ignore(1000, '\n');
                    std::cin.get();
                    break;
                } 
                // else {
                //     selectedItem->setTotalPrice();
                //     std::cout << "Harga/Item berhasil diubah. Tekan Enter untuk kembali." << std::endl;
                // }
                break;
            case 5:
                std::cout << "Yakin menghapus barang ini? (y/n)" << std::endl;
                if (confirmChoice()) {
                    for (auto it = allItems.begin(); it != allItems.end(); ++it) {
                        if (&(*it) == selectedItem) {
                            allItems.erase(it);
                            break;
                        }
                    }
                    activeUserItems.erase(activeUserItems.begin() + itemIndex);
                    std::cout << "Barang berhasil dihapus. Tekan Enter untuk melanjutkan." << std::endl;
                    std::cin.ignore(1000, '\n');
                    std::cin.get();
                    inMenu = false;
                } else {
                    std::cout << "Penghapusan barang dibatalkan. Tekan Enter untuk melanjutkan." << std::endl;
                    std::cin.ignore(1000, '\n');
                    std::cin.get();
                }
                break;
            case 9:
                inMenu = false;
                return;
                break;
            default:
                std::cout << "Opsi tidak valid. Silakan coba lagi." << std::endl;
                break;
        }
    } while (inMenu);
    saveItemData();
    std::cin.ignore(1000, '\n');
    std::cin.get();
}
void container::sellItem(){
    clearScreen();
    std::cout << "=== Jual Barang ===" << std::endl;
    Items newItem(activeUser->getUsername());
    std::cout << "Masukkan detail barang yang ingin dijual:" << std::endl;
    bool successSetName = newItem.setName();
    if (!successSetName) {
        std::cout << "Penambahan barang dibatalkan. Tekan Enter untuk melanjutkan." << std::endl;
        std::cin.ignore(1000, '\n');
        std::cin.get();
        return;
    }
    bool successSetDescription = newItem.setDescription();
    if (!successSetDescription) {
        std::cout << "Penambahan barang dibatalkan. Tekan Enter untuk melanjutkan." << std::endl;
        std::cin.ignore(1000, '\n');
        std::cin.get();
        return;
    }
    bool successSetAmount = newItem.setAmount();
    if (!successSetAmount) {
        std::cout << "Penambahan barang dibatalkan. Tekan Enter untuk melanjutkan." << std::endl;
        std::cin.ignore(1000, '\n');
        std::cin.get();
        return;
    }
    bool successSetPerPrice = newItem.setPerPrice();
    if (!successSetPerPrice) {
        std::cout << "Penambahan barang dibatalkan. Tekan Enter untuk melanjutkan." << std::endl;
        std::cin.ignore(1000, '\n');
        std::cin.get();
        return;
    }
    newItem.setTotalPrice();
    allItems.push_back(newItem);
    activeUserItems.push_back(&allItems.back());
    saveItemData();
    std::cout << "Barang berhasil ditambahkan ke tokomu! Tekan Enter untuk melanjutkan." << std::endl;
    std::cin.ignore(1000, '\n');
    std::cin.get();
    return;
}


void container::loadUserData() {
    std::ifstream file(usersFile);
    if (!file.is_open()) {
        std::cout << "Warning: Data user tidak dapat dibuka." << std::endl;
        return;
    }

    file.seekg(0, std::ios::end);
    if (file.tellg() == 0) {
        std::cout << "Warning: File kosong, tidak ada data untuk diimport." << std::endl;
        file.close();
        return;
    }
    file.seekg(0, std::ios::beg);  
    
    std::string line;
    int lineNumber = 0;
    
    while (std::getline(file, line)) {
        lineNumber++;

        if (line.empty()) {
            continue;
        }
        
        std::vector<std::string> fields = parseCSVLine(line);
        
        if (fields.size() < 3) {
            std::cout << "Warning: Baris " << lineNumber << " tidak valid (jumlah field tidak cukup), dilewati." << std::endl;
            continue;
        }
        
        User user;
        if (fields[0].empty()) {
                std::cout << "Warning: Baris " << lineNumber << " tidak valid (nama kosong), dilewati." << std::endl;
                continue;
            }
        
        user.loadData(fields[0], fields[1], std::stoi(fields[2]));
        allUsers.push_back(user); 
    }
    
    file.close();
    
    if (allUsers.empty()) {
        std::cout << "Warning: Tidak ada data valid yang berhasil diimport." << std::endl;
    } else {
        std::cout << "Data user berhasil diimport." << std::endl;
    }
}
void container::saveUserData() {
    if (allUsers.empty()) {
        // std::cout << "Warning: Tidak ada data valid yang berhasil export." << std::endl;
        return;
    } else {
        std::ofstream file(usersFile);

        if (!file.is_open()) {
            // std::cout << "Warning: Data user tidak dapat disimpan." << std::endl;
            return;
        }
        for (const auto& user : allUsers) {
            file << escapeCSV(user.getUsername()) << ","
                << escapeCSV(user.getPassword()) << ","
                << user.getBalance() << "\n";
        }
        // std::cout << "Data user berhasil disimpan." << std::endl;
        file.close();
    }
}
void container::loadItemData() {
    std::ifstream file(itemsFile);
    if (!file.is_open()) {
        std::cout << "Warning: Data user tidak dapat dibuka." << std::endl;
        return;
    }

    file.seekg(0, std::ios::end);
    if (file.tellg() == 0) {
        std::cout << "Warning: File kosong, tidak ada data untuk diimport." << std::endl;
        file.close();
        return;
    }
    file.seekg(0, std::ios::beg);  
    
    std::string line;
    int lineNumber = 0;
    
    while (std::getline(file, line)) {
        lineNumber++;

        if (line.empty()) {
            continue;
        }
        
        std::vector<std::string> fields = parseCSVLine(line);
        
        if (fields.size() < 6) {
            std::cout << "Warning: Baris " << lineNumber << " tidak valid (jumlah field tidak cukup), dilewati." << std::endl;
            continue;
        }
        
        Items item;
        if (fields[0].empty()) {
                std::cout << "Warning: Baris " << lineNumber << " tidak valid (nama kosong), dilewati." << std::endl;
                continue;
            }
        
        item.loadData(fields[0], fields[1], fields[2], std::stoi(fields[3]), std::stoi(fields[4]), std::stoi(fields[5]));
        allItems.push_back(item); 
    }
    
    file.close();
    
    if (allUsers.empty()) {
        std::cout << "Warning: Tidak ada data valid yang berhasil diimport." << std::endl;
    } else {
        std::cout << "Data user berhasil diimport." << std::endl;
    }
}
void container::saveItemData() {
    if (allItems.empty()) {
        // std::cout << "Warning: Tidak ada data valid yang berhasil export." << std::endl;
        return;
    } else {
        std::ofstream file(itemsFile);

        if (!file.is_open()) {
            // std::cout << "Warning: Data user tidak dapat disimpan." << std::endl;
            return;
        }
        std::string name;
        std::string description;
        std::string owner;
        int amount;
        int perPrice;
        int totalPrice;
        for (const auto& item : allItems) {
            item.getAllInfo(name, description, owner, amount, perPrice, totalPrice);
            file << escapeCSV(name) << ","
                << escapeCSV(description) << ","
                << escapeCSV(owner) << ","
                << amount << ","
                << perPrice << ","
                << totalPrice << "\n";
        }
        // std::cout << "Data item berhasil disimpan." << std::endl;
        file.close();
    }
}

void printWrappedString(const std::string& text, int maxLength) {
    std::cout << "    ";
    int currentLineLength = 4;

    for (size_t i = 0; i < text.length(); i++) {
        char c = text[i];
        int minLength = maxLength - 1;
        if (currentLineLength == 1 && c == ' ') {
            continue;
        } else std::cout << c;
        currentLineLength++;

        if (currentLineLength >= maxLength) { 
            std::cout << '\n';
            currentLineLength = 0;
        } 
    }
    std::cout << '\n'; 
}