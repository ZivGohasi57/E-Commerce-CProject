#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Supermarket.h"

#include "ClubMember.h"

#include "Product.h"
#include "Customer.h"
#include "General.h"
#include "ShoppingCart.h"
#include "CustomerVTable.h"


int		initSuperMarket(SuperMarket* pMarket)
{
	pMarket->customerCount = 0;
	pMarket->customerArr = NULL;
	pMarket->productCount = 0;
	pMarket->productArr = NULL;
	pMarket->name = getStrExactLength("Enter market name");

	if (!pMarket->name)
		return 0;

	return 1;
}

void	printSuperMarket(const SuperMarket* pMarket)
{
	printf("Super Market Name: %s\t", pMarket->name);
	printf("\n");
	printAllProducts(pMarket);
	printf("\n");
	printAllCustomers(pMarket);
}

int		addProduct(SuperMarket* pMarket)
{
	char answer;
	char barcode[BARCODE_LENGTH + 1];
	Product* pProd = NULL;

	printf("\n");
	printf("Adding new product? y/Y: ");
	scanf("%c", &answer);
	getchar();

	if (toupper(answer) == 'Y')
	{
		if (!addNewProduct(pMarket))
		{
			free(pProd);
			return 0;
		}
		return 1;
	}
	else if (pMarket->productCount > 0)
	{
		printf("Do you want to increase the amount of an existing product? y/Y: ");
		scanf("%c", &answer);
		getchar();
		if (toupper(answer) == 'Y')
		{
			printAllProducts(pMarket);
			pProd = getProductFromUser(pMarket, barcode);
			if (pProd != NULL) 
				updateProductCount(pProd);
		}
	}
	else
		return 0;

	return 1;
}

int		addNewProduct(SuperMarket* pMarket)
{

	Product** pTempArr = (Product**)realloc(pMarket->productArr, (pMarket->productCount + 1) * sizeof(Product*));
	if (!pTempArr)
	{
		freeProducts(pMarket);
		return 0;
	}
	pMarket->productArr = pTempArr;

	Product* pProd = (Product*)calloc(1, sizeof(Product));
	if (!pProd)
	{
		free(pMarket->productArr);
		return 0;
	}

	initProductNoBarcode(pProd);

	do
	{
		generateBarcode(pProd);
	} while (!isBarcodeUnique(pMarket, pProd->barcode)); 

	pMarket->productArr[pMarket->productCount] = pProd;
	pMarket->productCount++;
	return 1;
}

int		isBarcodeUnique(const SuperMarket* pMarket, const char* barcode)
{
	for (int i = 0; i < pMarket->productCount; i++)
	{
		if (strcmp(pMarket->productArr[i]->barcode, barcode) == 0)
			return 0; 
	}
	return 1; 
}

int isCustomerIdUnique(const SuperMarket* pMarket, const char* id)
{
	for (int i = 0; i < pMarket->customerCount; i++)
	{
		Customer pCustomer = pMarket->customerArr[i];
		if (strcmp(pCustomer.id, id) == 0)
		{
			printf("ID %s is not unique\n", id);
			return 0; 
		}
	}
	return 1; 
}

int addCustomer(SuperMarket* pMarket) {
	Customer* cust = (Customer*)malloc(sizeof(Customer));
	if (!cust) {
		return 0;
	}

	if (!initializeCustomer(pMarket, cust)) {
		freeCustomer(cust);
		return 0;
	}

	if (isCustomerInMarket(pMarket, cust)) {
		freeCustomer(cust);
		return 0;
	}

	Customer* newArr = (Customer*)safeRealloc(pMarket->customerArr, (pMarket->customerCount + 1) * sizeof(Customer));
	if (!newArr) {
		freeCustomer(cust);
		return 0;
	}
	pMarket->customerArr = newArr;

	pMarket->customerArr[pMarket->customerCount] = *cust;
	pMarket->customerCount++;

	return 1;
}

int initializeCustomer(const SuperMarket* pMarket, Customer* cust) {
	int choice = askForMemberShip();
	do {
		if (choice) {
			if (!initClubMember(cust)) {
				return 0;
			}
		}
		else {
			if (!initCustomer(cust)) {
				return 0;
			}
		}
	} while (!isCustomerIdUnique(pMarket, cust->id));

	return 1;
}

int		isCustomerInMarket(SuperMarket* pMarket, Customer* pCust)
{
	for (int i = 0; i < pMarket->customerCount; i++)
	{
		Customer* pCustomer = &pMarket->customerArr[i];
		if (strcmp(pCustomer->name, pCust->name) == 0)
			return 1;
	}
	return 0;
}

int	doShopping(SuperMarket* pMarket)
{
	Customer* pCustomer = getCustomerShopPay(pMarket);
	if (!pCustomer)
		return 0;

	if (pCustomer->pCart == NULL)
	{
		pCustomer->pCart = (ShoppingCart*)malloc(sizeof(ShoppingCart));
		if (!pCustomer->pCart)
			return 0;
		initCart(pCustomer->pCart);
	}
	fillCart(pMarket, pCustomer->pCart);
	if (pCustomer->pCart->itemArr->head.next == NULL) 
	{
		free(pCustomer->pCart);
		pCustomer->pCart = NULL;
	}
	printf("---------- Shopping ended ----------\n");
	return 1;
}

Customer* doPrintCart(SuperMarket* pMarket)
{
	Customer* pCustomer = getCustomerShopPay(pMarket);
	if (!pCustomer)
		return NULL;
	if (pCustomer->pCart == NULL)
	{
		printf("Customer cart is empty\n");
		return NULL;
	}
	printCustomerCart(pCustomer);
	return pCustomer;
}

int	manageShoppingCart(SuperMarket* pMarket)
{
	Customer* pCustomer = doPrintCart(pMarket);
	char answer;

	if (!pCustomer)
		return 0;


	printf("Do you want to pay for the cart? y/Y, anything else to cancel shopping!\t");
	do {
		answer = getchar();
	} while (isspace(answer));

	

	if (answer == 'y' || answer == 'Y')
		pay(pCustomer);
	else {
		clearCart(pMarket, pCustomer);
		cancelShopping(pCustomer);
	}
	return 1;

}

Customer* getCustomerShopPay(SuperMarket* pMarket)
{
	if (pMarket->customerCount == 0)
	{
		printf("No customer listed to market\n");
		return NULL;
	}

	if (pMarket->productCount == 0)
	{
		printf("No products in market - cannot shop\n");
		return NULL;
	}

	Customer* pCustomer = getCustomerWhoShop(pMarket);
	if (!pCustomer)
	{
		printf("this customer is not listed\n");
		return NULL;
	}

	return pCustomer;
}

void printProductWrapper(void* element) {
	printProduct((Product*)element);
}

void printAllProducts(const SuperMarket* pMarket) {
	printf("There are %d products\n", pMarket->productCount);
	printf("%-20s %-10s\t", "Name", "Barcode");
	printf("%-20s %-10s %-20s %-15s\n", "Type", "Price", "Count In Stoke", "Expiry Date");
	printf("-------------------------------------------------------------------------------------------------\n");

	generalArrayFunction((void**)pMarket->productArr, pMarket->productCount, printProductWrapper);
}

void printAllCustomers(const SuperMarket* pMarket)
{
	printf("There are %d listed customers\n", pMarket->customerCount);
	for (int i = 0; i < pMarket->customerCount; i++) {
		pMarket->customerArr[i].table.print(&pMarket->customerArr[i]);
	}
}



Customer* getCustomerWhoShop(SuperMarket* pMarket)
{
	printAllCustomers(pMarket);
	char searchTerm[MAX_STR_LEN];
	getsStrFixSize(searchTerm, sizeof(searchTerm), "Who is shopping? Enter customer id\n");

	Customer* pCustomer = FindCustomerById(pMarket, searchTerm);

	return pCustomer;
}


void fillCart(SuperMarket* pMarket, ShoppingCart* pCart)
{
	printAllProducts(pMarket);
	char op;
	while (1)
	{
		printf("Do you want to shop for a product? y/Y, anything else to exit!!\t");
		do {
			scanf("%c", &op);
		} while (isspace(op));
		getchar(); 
		if (op != 'y' && op != 'Y')
			break;
		int count;
		Product* pProd = getProductAndCount(pMarket, &count);
		if (pProd)
		{
			if (!addItemToCart(pCart, pProd->barcode, pProd->price, count))
			{
				printf("Error adding item\n");
				return;
			}
			pProd->count -= count; 
		}
	}
}

void clearCart(SuperMarket* pMarket, Customer* pCustomer)
{
	if (pCustomer->pCart == NULL)
		return;
	NODE* pNode = pCustomer->pCart->itemArr->head.next;

	while (pNode)
	{
		ShoppingItem* item = (ShoppingItem*)pNode->key;
		Product* pProd = getProductByBarcode(pMarket, item->barcode);
		if (pProd)
			pProd->count += item->count;
		pNode = pNode->next;
	}
}

Product* getProductAndCount(SuperMarket* pMarket, int* pCount)
{
	char barcode[BARCODE_LENGTH + 1];
	Product* pProd = getProductFromUser(pMarket, barcode);
	if (pProd == NULL)
	{
		printf("No such product\n");
		return NULL;
	}

	if (pProd->count == 0)
	{
		printf("This product is out of stock\n");
		return NULL;
	}

	int count;
	do {
		printf("How many items do you want? max %d\n", pProd->count);
		scanf("%d", &count);
	} while (count <= 0 || count > pProd->count);
	*pCount = count;
	return pProd;
}

void	printProductByType(SuperMarket* pMarket)
{
	if (pMarket->productCount == 0)
	{
		printf("No products in market\n");
		return;
	}
	eProductType	type = getProductType();
	int count = 0;
	for (int i = 0; i < pMarket->productCount; i++)
	{
		if (pMarket->productArr[i]->type == type)
		{
			count++;
			printProduct(pMarket->productArr[i]);
		}
	}
	if (count == 0)
		printf("There are no product of type %s in market %s\n", getProductTypeStr(type), pMarket->name);
}

Product* getProductFromUser(SuperMarket* pMarket, char* barcode)
{
	getBarcodeCode(barcode);
	Product* pProd = getProductByBarcode(pMarket, barcode);
	if (!pProd)
	{
		printf("No such product barcode\n");
		return NULL;
	}
	return pProd;
}

void	freeMarket(SuperMarket* pMarket)
{
	freeCustomers(pMarket);
	freeProducts(pMarket);
	
}

void freeProducts(SuperMarket* pMarket)
{
	for (int i = 0; i < pMarket->productCount; i++)
	{
		freeProduct(pMarket->productArr[i]);
		free(pMarket->productArr[i]);
	}
	free(pMarket->productArr);
}

void freeCustomers(SuperMarket* pMarket)
{
	for (int i = 0; i < pMarket->customerCount; i++) {

		Customer* pCustomer = &pMarket->customerArr[i];
		if (pCustomer->table.free) {
			pCustomer->table.free(pCustomer);
		}
	}
}


void	getUniquBarcode(char* barcode, SuperMarket* pMarket)
{
	int cont = 1;
	while (cont)
	{
		getBarcodeCode(barcode);
		int index = getProductIndexByBarcode(pMarket, barcode);
		if (index == -1)
			cont = 0;
		else
			printf("This product already in market\n");
	}
}

int getProductIndexByBarcode(SuperMarket* pMarket, const char* barcode)
{
	for (int i = 0; i < pMarket->productCount; i++)
	{
		if (isProduct(pMarket->productArr[i], barcode))
			return i;
	}
	return -1;
}

Product* getProductByBarcode(SuperMarket* pMarket, const char* barcode)
{
	for (int i = 0; i < pMarket->productCount; i++)
	{
		if (isProduct(pMarket->productArr[i], barcode))
			return pMarket->productArr[i];
	}
	return NULL;

}


Customer* FindCustomerById(SuperMarket* pMarket, const char* id)
{
	for (int i = 0; i < pMarket->customerCount; i++)
	{
		if (isCustomerById(&pMarket->customerArr[i], id))
			return &pMarket->customerArr[i];
	}
	return  NULL;
}

int printMenuSorting() {
	int choice;
	printf("\nBased on what field do you want to sort?\n");
	printf("Enter 1 for Name\n");
	printf("Enter 2 for Count\n");
	printf("Enter 3 for Price\n");

	if (!scanf("%d", &choice)) {
		printf("Invalid input. Please enter a valid number.\n");
		while (getchar() != '\n') {}
	}
	return choice;
}






int SortProduct(SuperMarket* pMarket) {

	int choice = printMenuSorting();

	switch (choice) {
	case 1:
		qsort(pMarket->productArr, pMarket->productCount, sizeof(Product*), compareProductByName);
		printf("Sorted by Name.\n");
		return 1;
	case 2:
		qsort(pMarket->productArr, pMarket->productCount, sizeof(Product*), compareProductByCount);
		printf("Sorted by Count.\n");
		return 2;
	case 3:
		qsort(pMarket->productArr, pMarket->productCount, sizeof(Product*), compareProductByPrice);
		printf("Sorted by Price.\n");
		return 3;
	default:
		return -1;
	}

}


Product* performSearch(SuperMarket* pMarket, void* key, int (*compare)(const void*, const void*)) {
	return *(Product**)bsearch(&key, pMarket->productArr, pMarket->productCount, sizeof(Product*), compare);
}




void inputSearchKey(int productCurrentSort, Product* key) {
	switch (productCurrentSort) {
	case 1:
		printf("Enter product name: ");
		scanf("%s", key->name);
		break;
	case 2:
		printf("Enter product count: ");
		scanf("%d", &key->count);
		break;
	case 3:
		printf("Enter product price: ");
		scanf("%f", &key->price);
		break;
	}
}



void searchProduct(SuperMarket* pMarket, int productCurrentSort) {
	if (pMarket->productCount == 0) {
		printf("No products available for search.\n");
		return;
	}

	int (*compare)(const void*, const void*);
	if (!getComparator(productCurrentSort, &compare)) return;

	Product key = { 0 };
	inputSearchKey(productCurrentSort, &key);

	Product* foundProduct = performSearch(pMarket, &key, compare);

	if (foundProduct) {
		printf("Product found:\n\n");
		printf("-------------------------------------------------------------------------------------------------\n");
		printProduct(foundProduct);
	}
	else {
		printf("No product found matching the criteria.\n");
	}
}

int writeCustomersArrToFile(const char* filename, Customer* customers, int numCustomers) {
	FILE* file = fopen(filename, "w");
	if (!file) {
		perror("Failed to open file");
		return 0;
	}

	fprintf(file, "%d\n", numCustomers);

	for (int i = 0; i < numCustomers; i++) {
		writeCustomerToFile(file, &customers[i]);
	}
	fclose(file);
	return 1;
}

int readSuperMarketFromBinFile(const char* filename, SuperMarket* pMarket) {
	FILE* file = fopen(filename, "rb");
	if (!file) {
		return 0;
	}
	int len;
	if (fread(&len, sizeof(int), 1, file) != 1) {
		fclose(file);
		return 0;
	}
	pMarket->name = (char*)malloc((sizeof(char) * len));
	if (!pMarket->name) {
		free(pMarket->name);
		fclose(file);
		return 0;
	}
	if (fread(pMarket->name, sizeof(char), len, file) != len) {
		free(pMarket->name);
		fclose(file);
		return 0;
	}

	pMarket->name[len] = '\0';

	pMarket->productArr = readProductArrFromBinFile(file, pMarket);
	if (!pMarket->productArr) {
		free(pMarket->name);
		fclose(file);
		return 0;
	}
	pMarket->customerArr = NULL;
	pMarket->customerCount = 0;
	fclose(file);
	return 1;
}

Product** readProductArrFromBinFile(FILE* file, SuperMarket* pMarket) {

	if (fread(&pMarket->productCount, sizeof(int), 1, file) != 1) {
		return NULL;
	}
	Product** productArr = (Product**)malloc(pMarket->productCount * sizeof(Product*));
	if (!productArr) {
		free(productArr);
		return NULL;
	}

	for (int i = 0; i < pMarket->productCount; i++) {
		productArr[i] = readProductFromBinFile(file);
		if (!productArr[i]) {
			free(productArr);
			return NULL;
		}
	}
	return productArr;
}

int writeProductArrToBinFile(FILE* file, SuperMarket* pMarket) {
	int i;
	if (!file) {
		return 0;
	}
	if (fwrite(&pMarket->productCount, sizeof(int), 1, file) != 1) {
		return 0;
	}
	for (i = 0; i < pMarket->productCount; i++) {
		if (!writeProductToBinFile(pMarket->productArr[i], file))
			return 0;
	}
	return 1;
}

int writeSuperMarketToBinFile(const char* filename, SuperMarket* pMarket) {
	FILE* file = fopen(filename, "wb");
	int len = (int)strlen(pMarket->name);
	if (fwrite(&len, sizeof(int), 1, file) != 1) {
		fclose(file);
		return 0;
	}
	if (fwrite(pMarket->name, sizeof(char), len, file) != len) {
		fclose(file);
		return 0;
	}
	if (!writeProductArrToBinFile(file, pMarket)) {
		fclose(file);
		return 0;
	}
	return 1;
}

Customer* readCustomerArrFromTxtFile(const char* file, SuperMarket* market) {
	FILE* f = fopen(file, "r");

	if (!f) return NULL;


	if (fscanf(f, "%d", &market->customerCount) != 1 || market->customerCount < 1) {
		fclose(f);
		return NULL;
	}

	Customer* customerArr = (Customer*)malloc(market->customerCount * sizeof(Customer));
	if (!customerArr) {
		fclose(f);
		return NULL;
	}
	for (int i = 0; i < market->customerCount; i++) {
		customerArr[i] = *readSingleCustomer(f);
		if (!&customerArr[i]) {
			free(customerArr);
			fclose(f);
			return NULL;
		}
	}
	fclose(f);
	return customerArr;
}


int readSuperMarketFromFiles(const char* bf, const char* tf, SuperMarket* market) {

	if (!readSuperMarketFromBinFile(bf, market)) {
		return 0;
	}
	market->customerArr = readCustomerArrFromTxtFile(tf, market);
	if (!market->customerArr) {
		return 0;
	}
	return 1;

}

int writeSuperMarketToFiles(const char* bf, const char* tf, SuperMarket* market) {

	if (!writeCustomersArrToFile(tf, market->customerArr, market->customerCount)) {
		return 0;
	}
	if (!writeSuperMarketToBinFile(bf, market)) {
		return 0;
	}
	return 1;
}