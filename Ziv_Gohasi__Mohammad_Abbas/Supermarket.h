#pragma once
#include "Customer.h"
#include "Product.h"
#include "ShoppingCart.h"

typedef struct
{
	char*		name;
	Customer*	customerArr;
	int			customerCount;
	Product**	productArr;
	int			productCount;
}SuperMarket;


int			initSuperMarket(SuperMarket* pMarket);
void		printSuperMarket(const SuperMarket* pMarket);
int			addProduct(SuperMarket* pMarket);
int			addNewProduct(SuperMarket* pMarket);
int			addCustomer(SuperMarket* pMarket);
int			isCustomerInMarket(SuperMarket* pMarket, Customer* pCust);
int			doShopping(SuperMarket* pMarket);
Customer*	doPrintCart(SuperMarket* pMarket);
int			manageShoppingCart(SuperMarket* pMarket);
Customer*	getCustomerShopPay(SuperMarket* pMarket);
void		fillCart(SuperMarket* pMarket, ShoppingCart* pCart);
void		clearCart(SuperMarket* pMarket, Customer* pCustomer);
int			initializeCustomer(const SuperMarket* pMarket, Customer* cust);

void		printProductWrapper(void* element);
void		printProductByType(SuperMarket* pMarket);
void		printAllProducts(const SuperMarket* pMarket);
void		printAllCustomers(const SuperMarket* pMarket);
int			isBarcodeUnique(const SuperMarket* pMarket, const char* barcode);
int 		isCustomerIdUnique(const SuperMarket* pMarket, const char* id);


int			getProductIndexByBarcode(SuperMarket* pMarket, const char* barcode);
Product*	getProductByBarcode(SuperMarket* pMarket, const char* barcode);
Product*	getProductFromUser(SuperMarket* pMarket, char* barcode);
void		getUniquBarcode(char* barcode, SuperMarket* pMarket);
Customer*	FindCustomerById(SuperMarket* pMarket, const char* id);

int			printMenuSorting();
int			SortProduct(SuperMarket* pMarket);
void		searchProduct(SuperMarket* pMarket, int productCurrentSort);
void		inputSearchKey(int productCurrentSort, Product* key);
Product*	performSearch(SuperMarket* pMarket, void* key, int (*compare)(const void*, const void*));

Customer*	getCustomerWhoShop(SuperMarket* pMarket);
Product*	getProductAndCount(SuperMarket* pMarket, int* pCount);

int			writeCustomersArrToFile(const char* filename, Customer* customers, int numCustomers);
Product**	readProductArrFromBinFile(FILE* file, SuperMarket* pMarket);
int			readSuperMarketFromBinFile(const char* filename, SuperMarket* pMarket);
int			writeProductArrToBinFile(FILE* file, SuperMarket* pMarket);
int			writeSuperMarketToBinFile(const char* filename, SuperMarket* pMarket);
Customer*	readCustomerArrFromTxtFile(const char* file, SuperMarket* market);
int			readSuperMarketFromFiles(const char* bf, const char* tf, SuperMarket* market);
int			writeSuperMarketToFiles(const char* bf, const char* tf, SuperMarket* market);

void		freeMarket(SuperMarket* pMarket);
void		freeProducts(SuperMarket* pMarket);
void		freeCustomers(SuperMarket* pMarket);



