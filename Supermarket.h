#pragma once
#include "Customer.h"
#include "Product.h"
#include "ShoppingCart.h"
#include "GeneralList.h"

typedef enum { eNone, eName, eCount, ePrice, eNofSortOpt } eSortOption;

typedef struct
{
	char*		name;
	LIST		customerList; 
	LIST		productList;  
	int			productCount; 
	int			customerCount; 
	eSortOption sortOpt;
} SuperMarket;

int		initSuperMarket(SuperMarket* pMarket, const char* fileName, const char* customersFileName, int isCompressed);
void	printSuperMarket(const SuperMarket* pMarket);
int		addProduct(SuperMarket* pMarket);
int		addNewProduct(SuperMarket* pMarket);
int		removeProduct(SuperMarket* pMarket); 
int		addCustomer(SuperMarket* pMarket);
int		doShopping(SuperMarket* pMarket);
Customer* doPrintCart(SuperMarket* pMarket);
int		manageShoppingCart(SuperMarket* pMarket);
Customer* getCustomerShopPay(SuperMarket* pMarket);
void	fillCart(SuperMarket* pMarket, ShoppingCart* pCart);
void	clearCart(SuperMarket* pMarket, Customer* pCustomer);

void	printProductByType(SuperMarket* pMarket);
void	printAllProducts(const SuperMarket* pMarket);
void	printAllCustomers(const SuperMarket* pMarket);
int		isBarcodeUnique(const SuperMarket* pMarket, const char* barcode);
int 	isCustomerIdUnique(const SuperMarket* pMarket, const char* id);

Product* getProductByBarcode(SuperMarket* pMarket, const char* barcode);
Product* getProductFromUser(SuperMarket* pMarket, char* barcode);
void	getUniquBarcode(char* barcode, SuperMarket* pMarket);
Customer* FindCustomerById(SuperMarket* pMarket, const char* id);

eSortOption showSortMenu();
void	sortProducts(SuperMarket* pMarket);
void	findProduct(const SuperMarket* pMarket);

Customer* getCustomerWhoShop(SuperMarket* pMarket);
Product* getProductAndCount(SuperMarket* pMarket, int* pCount);

void	freeAllResources(SuperMarket* pMarket); 
void	handleCustomerStillShoppingAtExit(SuperMarket* pMarket);
