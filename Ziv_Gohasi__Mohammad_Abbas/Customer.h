#pragma once
#include "ShoppingCart.h"
#include "CustomerVTable.h"

#define CUSTOMER_ID_LENGTH 9
#define NAMES_SEP " "
#define NAME_PARTS_SEP "- "


typedef struct _Customer
{
	char* id;
	char* name;
	ShoppingCart* pCart;
	void* pDerived;
	CustomerVTable table;
}Customer;

int		initCustomer(Customer* pCustomer);
int		askForMemberShip();
void	getCustomerID(Customer* pCustomer);
void	printCustomer(const Customer* data);
void	printCustomerCart(const Customer* cust);

int		isCustomerIdValid(const char* id);

int		isCustomerById(const Customer* pCust, const char* id);

void	getNamePart(char* part, const char* msg);
void	upperLowerCustomerName(char* name);

char* combineFirstLast(char** parts);
void	pay(Customer* pCustomer);
void	cancelShopping(Customer* pCustomer);
void	writeCustomerToFile(FILE* file, const Customer* customer);
Customer* readSingleCustomer(FILE* file);

void	freeCustomer(Customer* data);



