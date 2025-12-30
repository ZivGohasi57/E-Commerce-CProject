#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Supermarket.h"
#include "Product.h"
#include "Customer.h"
#include "ClubMember.h"
#include "General.h"
#include "ShoppingCart.h"
#include "FileHelper.h"
#include "SuperFile.h"

int initSuperMarket(SuperMarket* pMarket, const char* fileName, const char* customersFileName, int isCompressed)
{
	pMarket->productCount = 0;
	pMarket->customerCount = 0;
	pMarket->sortOpt = eNone;

	
	L_init(&pMarket->productList);
	L_init(&pMarket->customerList);

	if (loadSuperMarketFromFile(pMarket, fileName, customersFileName, isCompressed) == 1)
	{
		printf("Supermarket successfully loaded from files\n");
		return 1;
	}

	pMarket->name = getStrExactLength("Enter market name");
	return pMarket->name != NULL;
}

void printSuperMarket(const SuperMarket* pMarket)
{
	printf("Super Market Name: %s\t", pMarket->name);
	printf("\n");
	printAllProducts(pMarket);
	printf("\n");
	printAllCustomers(pMarket);
}

int addProduct(SuperMarket* pMarket)
{
	char answer;
	char barcode[BARCODE_LENGTH + 1];
	Product* pProd = NULL;

	printf("\nAdding new product? y/Y: ");
	scanf("%c", &answer);
	getchar();

	if (toupper(answer) == 'Y')
	{
		if (!addNewProduct(pMarket)) return 0;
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
	return 1;
}

int addNewProduct(SuperMarket* pMarket)
{
	Product* pProd = (Product*)calloc(1, sizeof(Product));
	if (!pProd) return 0;

	initProductNoBarcode(pProd);

	do {
		generateBarcode(pProd);
	} while (!isBarcodeUnique(pMarket, pProd->barcode));

	
	if (!L_insert(&pMarket->productList.head, pProd)) {
		free(pProd);
		return 0;
	}
	
	pMarket->productCount++;
	return 1;
}


int removeProduct(SuperMarket* pMarket)
{
	char barcode[BARCODE_LENGTH + 1];
	printf("Enter barcode to remove: ");
	getBarcodeCode(barcode);

	NODE* pNode = &pMarket->productList.head;
	while(pNode->next != NULL) {
		Product* pProd = (Product*)pNode->next->key;
		if(strcmp(pProd->barcode, barcode) == 0) {
			
			
			
			L_delete(pNode, (void(*)(void*))freeProduct); 
			
			
			
			
			free(pProd); 
			
			pMarket->productCount--;
			printf("Product removed.\n");
			return 1;
		}
		pNode = pNode->next;
	}
	printf("Product not found.\n");
	return 0;
}

int isBarcodeUnique(const SuperMarket* pMarket, const char* barcode)
{
	NODE* ptr = pMarket->productList.head.next;
	while(ptr) {
		Product* p = (Product*)ptr->key;
		if (strcmp(p->barcode, barcode) == 0) return 0;
		ptr = ptr->next;
	}
	return 1;
}

int addCustomer(SuperMarket* pMarket)
{
	Customer* pCust = (Customer*)malloc(sizeof(Customer));
	if (!pCust) return 0;

	if (!initCustomer(pCust)) {
		free(pCust);
		return 0;
	}

	if (!isCustomerIdUnique(pMarket, pCust->sId)) {
		freeCustomer(pCust); 
		free(pCust);
		return 0;
	}

	int isClubMember;
	printf("Is the customer a club member? 1 for yes, 0 for no: ");
	do {
		scanf("%d", &isClubMember);
	} while (isClubMember != 0 && isClubMember != 1);

	if (isClubMember) {
		
		
		
		
		initClubMemberNoId(pCust); 
	}

	
	if (!L_insert(&pMarket->customerList.head, pCust)) {
		freeCustomer(pCust);
		free(pCust);
		return 0;
	}

	pMarket->customerCount++;
	return 1;
}

int isCustomerIdUnique(const SuperMarket* pMarket, const char* id)
{
	NODE* ptr = pMarket->customerList.head.next;
	while(ptr) {
		Customer* c = (Customer*)ptr->key;
		if (strcmp(c->sId, id) == 0) {
			printf("ID %s is not unique\n", id);
			return 0;
		}
		ptr = ptr->next;
	}
	return 1;
}

void printAllProducts(const SuperMarket* pMarket)
{
	printf("There are %d products\n", pMarket->productCount);
	printf("%-20s %-10s\t", "Name", "Barcode");
	printf("%-20s %-10s %-20s %-15s\n", "Type", "Price", "Count In Stock", "Expiry Date");
	printf("----------------------------------------------------------------------------------\n");
	L_print(&pMarket->productList, printProductPtr);
}

void printAllCustomers(const SuperMarket* pMarket)
{
	printf("There are %d listed customers\n", pMarket->customerCount);
	NODE* ptr = pMarket->customerList.head.next;
	while(ptr) {
		Customer* c = (Customer*)ptr->key;
		c->vTable.print(c);
		ptr = ptr->next;
	}
}

Customer* getCustomerWhoShop(SuperMarket* pMarket)
{
	printAllCustomers(pMarket);
	char searchTerm[MAX_STR_LEN];
	getsStrFixSize(searchTerm, sizeof(searchTerm), "Who is shopping? Enter customer id\n");
	return FindCustomerById(pMarket, searchTerm);
}

Customer* FindCustomerById(SuperMarket* pMarket, const char* id)
{
	NODE* ptr = pMarket->customerList.head.next;
	while(ptr) {
		Customer* c = (Customer*)ptr->key;
		if (isCustomerById(c, id)) return c;
		ptr = ptr->next;
	}
	return NULL;
}

Product* getProductByBarcode(SuperMarket* pMarket, const char* barcode)
{
	NODE* ptr = pMarket->productList.head.next;
	while(ptr) {
		Product* p = (Product*)ptr->key;
		if (strcmp(p->barcode, barcode) == 0) return p;
		ptr = ptr->next;
	}
	return NULL;
}

Product* getProductFromUser(SuperMarket* pMarket, char* barcode)
{
	getBarcodeCode(barcode);
	Product* pProd = getProductByBarcode(pMarket, barcode);
	if (!pProd) {
		printf("No such product barcode\n");
		return NULL;
	}
	return pProd;
}

void getUniquBarcode(char* barcode, SuperMarket* pMarket)
{
	int cont = 1;
	while (cont) {
		getBarcodeCode(barcode);
		if (!getProductByBarcode(pMarket, barcode)) cont = 0;
		else printf("This product already in market\n");
	}
}


void freeCustomerPtr(void* pCustPtr) {
	Customer* pCust = (Customer*)pCustPtr;
	if (pCust) {
		pCust->vTable.deleteObj(pCust);
		free(pCust);
	}
}


void freeProductPtr(void* pProdPtr) {
	Product* pProd = (Product*)pProdPtr;
	if (pProd) {
		freeProduct(pProd); 
		free(pProd);        
	}
}

void freeAllResources(SuperMarket* pMarket)
{
	free(pMarket->name);
	L_free(&pMarket->productList, freeProductPtr);
	L_free(&pMarket->customerList, freeCustomerPtr);
}


void freeMarket(SuperMarket* pMarket) {
	freeAllResources(pMarket);
}


eSortOption showSortMenu() { return eNone; }
void sortProducts(SuperMarket* pMarket) { printf("Sorting is not supported in Linked List mode.\n"); }
void findProduct(const SuperMarket* pMarket) { printf("Binary search not supported in List mode.\n"); }


int doShopping(SuperMarket* pMarket) {
	Customer* pCustomer = getCustomerShopPay(pMarket);
	if (!pCustomer) return 0;
	if (pCustomer->pCart == NULL) {
		pCustomer->pCart = (ShoppingCart*)malloc(sizeof(ShoppingCart));
		if (!pCustomer->pCart) return 0;
		initCart(pCustomer->pCart);
	}
	fillCart(pMarket, pCustomer->pCart);
	if (pCustomer->pCart->shoppingItems.head.next == NULL) {
		free(pCustomer->pCart);
		pCustomer->pCart = NULL;
	}
	printf("---------- Shopping ended ----------\n");
	return 1;
}

Customer* doPrintCart(SuperMarket* pMarket) {
	Customer* pCustomer = getCustomerShopPay(pMarket);
	if (!pCustomer) return NULL;
	if (pCustomer->pCart == NULL) {
		printf("Customer cart is empty\n");
		return NULL;
	}
	printCustomerCart(pCustomer);
	return pCustomer;
}

int manageShoppingCart(SuperMarket* pMarket) {
	Customer* pCustomer = doPrintCart(pMarket);
	char answer;
	if (!pCustomer) return 0;
	printf("Do you want to pay for the cart? y/Y, anything else to cancel shopping!\t");
	do { scanf("%c", &answer); } while (isspace(answer));
	getchar(); 
	if (answer == 'y' || answer == 'Y') pay(pCustomer);
	else {
		clearCart(pMarket, pCustomer);
		cancelShopping(pCustomer);
	}
	return 1;
}

Customer* getCustomerShopPay(SuperMarket* pMarket) {
	if (pMarket->customerCount == 0) { printf("No customer listed\n"); return NULL; }
	if (pMarket->productCount == 0) { printf("No products in market\n"); return NULL; }
	Customer* pCustomer = getCustomerWhoShop(pMarket);
	if (!pCustomer) { printf("this customer is not listed\n"); return NULL; }
	return pCustomer;
}

void fillCart(SuperMarket* pMarket, ShoppingCart* pCart) {
	printAllProducts(pMarket);
	char op;
	while (1) {
		printf("Do you want to shop for a product? y/Y, anything else to exit!!\t");
		do { scanf("%c", &op); } while (isspace(op));
		getchar();
		if (op != 'y' && op != 'Y') break;
		int count;
		Product* pProd = getProductAndCount(pMarket, &count);
		if (pProd) {
			if (!addItemToCart(pCart, pProd->barcode, pProd->price, count)) {
				printf("Error adding item\n");
				return;
			}
			pProd->count -= count;
		}
	}
}

void clearCart(SuperMarket* pMarket, Customer* pCustomer) {
	if (pCustomer->pCart == NULL) return;
	NODE* currentNode = pCustomer->pCart->shoppingItems.head.next;
	while (currentNode != NULL) {
		ShoppingItem* pItem = (ShoppingItem*)currentNode->key;
		Product* pProd = getProductByBarcode(pMarket, pItem->barcode);
		if (pProd) pProd->count += pItem->count;
		currentNode = currentNode->next;
	}
}

Product* getProductAndCount(SuperMarket* pMarket, int* pCount) {
	char barcode[BARCODE_LENGTH + 1];
	Product* pProd = getProductFromUser(pMarket, barcode);
	if (pProd == NULL) { printf("No such product\n"); return NULL; }
	if (pProd->count == 0) { printf("This product is out of stock\n"); return NULL; }
	int count;
	do {
		printf("How many items do you want? max %d\n", pProd->count);
		scanf("%d", &count);
	} while (count <= 0 || count > pProd->count);
	*pCount = count;
	return pProd;
}

void printProductByType(SuperMarket* pMarket) {
	if (pMarket->productCount == 0) { printf("No products in market\n"); return; }
	eProductType type = getProductType();
	int count = 0;
	NODE* ptr = pMarket->productList.head.next;
	while(ptr) {
		Product* p = (Product*)ptr->key;
		if (p->type == type) {
			count++;
			printProduct(p);
		}
		ptr = ptr->next;
	}
	if (count == 0)
		printf("There are no product of type %s in market %s\n", getProductTypeStr(type), pMarket->name);
}

void handleCustomerStillShoppingAtExit(SuperMarket* pMarket) {
	NODE* ptr = pMarket->customerList.head.next;
	while(ptr) {
		Customer* c = (Customer*)ptr->key;
		if (c->pCart) {
			printf("Market is closing must pay!!!\n");
			pay(c);
		}
		ptr = ptr->next;
	}
}
