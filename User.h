///////////////////////////////////////////////////////////
//  User.h
//  Implementation of the Class User
//  Created on:      29-Nov-2025 19:17:52
//  Original author: Fawaz
///////////////////////////////////////////////////////////

#if !defined(EA_D0DAD32C_118F_4b56_A3D4_B62E807CD6FE__INCLUDED_)
#define EA_D0DAD32C_118F_4b56_A3D4_B62E807CD6FE__INCLUDED_
#include <string>
#include "mainFunctions.h"

class User
{

public:
	User();
	virtual ~User();

	void addBalance(int amount);
	bool setName(const std::vector<User>& allUsers);
	bool setPassword();
	void loadData(std::string, std::string, int);
	
	std::string getUsername() const;
	std::string getPassword() const;
	int getBalance() const;

private:
	int balance;
	std::string password;
	std::string username;

};

bool isValidUsername(const std::string& input);
bool isValidPassword(const std::string& input);
bool unusedName(const std::string& newName,const std::vector<User>& allUsers);


#endif // !defined(EA_D0DAD32C_118F_4b56_A3D4_B62E807CD6FE__INCLUDED_)
