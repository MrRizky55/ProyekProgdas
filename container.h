#if !defined(EA_9A2B3C4D_5E6F_4123_89AB_CDEF01234567__INCLUDED_)
#define EA_9A2B3C4D_5E6F_4123_89AB_CDEF01234567__INCLUDED_
#include "User.h"
#include "Items.h"
#include <vector>
#include <string>

class container
{
public:
    container();
    virtual ~container();

    void loadUserData();
    void saveUserData();
    void loadItemData();
    void saveItemData();

    void homepage();
    void registerMenu();
    void loginMenu();
    void logoutMenu();
    void dashboardMenu();
    void userMenu();
    void userShop();
    void displayItem(const Items& barang, int index);
    void selectItem(int itemIndex);
    void editItem(int itemIndex);
    void sellItem(); 

private:
    std::string usersFile = "users.csv";
    std::string itemsFile = "items.csv";
    std::vector<User> allUsers;
    std::vector<Items> allItems;
    std::vector<Items*> activeUserItems;
    bool loggedIn;
    User* activeUser;
};

void printWrappedString(const std::string& text, int maxLength);

#endif // !defined(EA_9A2B3C4D_5E6F_4123_89AB_CDEF01234567__INCLUDED_)