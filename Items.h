///////////////////////////////////////////////////////////
//  Items.h
//  Implementation of the Class Items
//  Created on:      29-Nov-2025 19:17:52
//  Original author: Fawaz
///////////////////////////////////////////////////////////

#if !defined(EA_5C6F3B46_78BE_4b45_89E5_C30483B35F56__INCLUDED_)
#define EA_5C6F3B46_78BE_4b45_89E5_C30483B35F56__INCLUDED_
#include <string>

class Items
{

public:
	Items();
	Items(std::string owner);
	virtual ~Items();

	bool setName();
	void setOwner(std::string owner);
	bool setDescription();
	bool setAmount();
	void changeAmount(int change);
	bool setPerPrice();
	void setTotalPrice();

	std::string getOwner() const;
	void getPriceInfo(int &amount, int &perPrice, int &totalPrice) const;

	void loadData(std::string name, std::string description, std::string owner, int amount, int perPrice, int totalPrice);
	void getAllInfo(std::string &name, std::string &description, std::string &owner, int &amount, int &perPrice, int &totalPrice) const;

private:
	int itemAmount;
	std::string itemName;
	std::string itemDescription;
	std::string itemOwner;
	int itemPerPrice;
	int itemTotalPrice;

};

bool isValidName(const std::string& input);
bool isValidDescription(const std::string& input);

#endif // !defined(EA_5C6F3B46_78BE_4b45_89E5_C30483B35F56__INCLUDED_)
