#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "General.h"
#include "FileHelper.h"
#include "SuperFile.h"
#include "Product.h"
#include "GeneralList.h"

int	saveSuperMarketToFile(const SuperMarket* pMarket, const char* fileName,
	const char* customersFileName, int isCompressed)
{
	FILE* fp;
	fp = fopen(fileName, "wb");
	CHECK_MSG_RETURN_0("Error open supermarket file to write\n", (fp));

	if (isCompressed) {
		if (!writeCountAndNameLenToCompressed(pMarket->name,pMarket->productCount,fp, "Error write product count\n")) {
			CLOSE_RETURN_0(fp);
		}
		NODE* ptr = pMarket->productList.head.next;
		while(ptr) {
			if (!saveProductToCompress((Product*)ptr->key, fp, "Error write product\n")) {
				CLOSE_RETURN_0(fp);
			}
			ptr = ptr->next;
		}
	}
	else {
		if (!writeStringToFile(pMarket->name, fp, "Error write supermarket name\n")) {
			CLOSE_RETURN_0(fp);
		}
		if (!writeIntToFile(pMarket->productCount, fp, "Error write product count\n")) {
			CLOSE_RETURN_0(fp);
		}
		NODE* ptr = pMarket->productList.head.next;
		while(ptr) {
			if (!saveProductToFile((Product*)ptr->key, fp)) {
				CLOSE_RETURN_0(fp);
			}
			ptr = ptr->next;
		}
	}
	fclose(fp);

	
	
	
	Customer* tempArr = (Customer*)malloc(pMarket->customerCount * sizeof(Customer));
	NODE* cPtr = pMarket->customerList.head.next;
	int i = 0;
	while(cPtr) {
		tempArr[i++] = *(Customer*)cPtr->key; 
		cPtr = cPtr->next;
	}
	
	saveCustomersToTextFile(tempArr, pMarket->customerCount, customersFileName);
	free(tempArr);

	return 1;
}

int	loadSuperMarketFromFile(SuperMarket* pMarket, const char* fileName,
	const char* customersFileName, int isCompressed)
{
	FILE* fp;
	fp = fopen(fileName, "rb");
	CHECK_MSG_RETURN_0("Error open company file\n", (fp));

	int count, len;
	if (isCompressed) {
		if (!readCountAndNameLenFromCompressed(&len,&count, fp, "Error reading product count\n")) {
			CLOSE_RETURN_0(fp);
		}
		pMarket->name = readSuperMarketNameFromCompressed(len, fp, "Error reading supermarket name");
		if (!pMarket->name) {
			CLOSE_RETURN_0(fp);
		}
	}
	else {
		pMarket->name = readStringFromFile(fp, "Error reading supermarket name\n");
		if (!pMarket->name) {
			CLOSE_RETURN_0(fp);
		}
		if (!readIntFromFile(&count, fp, "Error reading product count\n")) {
			FREE_CLOSE_FILE_RETURN_0((pMarket->name), (fp));
		}
	}

	
	pMarket->productCount = count;
	for (int i = 0; i < count; i++)
	{
		Product* pProd = (Product*)malloc(sizeof(Product));
		if (!pProd) {
			FREE_CLOSE_FILE_RETURN_0((pMarket->name), (fp));
		}
		
		int res = isCompressed ? loadProductFromCompressed(pProd, fp) : loadProductFromFile(pProd, fp);
		if (!res) {
			free(pProd);
			FREE_CLOSE_FILE_RETURN_0((pMarket->name), (fp));
		}
		L_insert(&pMarket->productList.head, pProd);
	}
	fclose(fp);

	
	int custCount = 0;
	Customer* custArr = loadCustomersFromTextFile(customersFileName, &custCount);
	if (custArr) {
		pMarket->customerCount = custCount;
		for(int i=0; i<custCount; i++) {
			Customer* newCust = (Customer*)malloc(sizeof(Customer));
			*newCust = custArr[i]; 
			L_insert(&pMarket->customerList.head, newCust);
		}
		
		
		
		
		
		free(custArr);
	}

	return 1;
}


int	saveCustomersToTextFile(const Customer* customerArr, int customerCount, const char* customersFileName)
{
	FILE* fp;
	fp = fopen(customersFileName, "w");
	CHECK_MSG_RETURN_0("Error opening customers file to write\n", (fp));
	
	fprintf(fp, "%d\n", customerCount);
	for (int i = 0; i < customerCount; i++)
		customerArr[i].vTable.saveToFile(&customerArr[i], fp);
	fclose(fp);
	return 1;
}

Customer* loadCustomersFromTextFile(const char* customersFileName, int* pCount)
{
	FILE* fp;
	fp = fopen(customersFileName, "r");
	CHECK_MSG_RETURN_0("Error open customers file to write\n", (fp));

	Customer* customerArr = NULL;
	int customerCount;

	fscanf(fp, "%d\n", &customerCount);
	if (customerCount > 0)
	{
		customerArr = (Customer*)calloc(customerCount, sizeof(Customer)); 
		if (!customerArr) {
			fclose(fp);
			return NULL;
		}
		for (int i = 0; i < customerCount; i++)
		{
			if (!loadCustomerFromFile(&customerArr[i], fp)) {
				freeCustomerCloseFile(customerArr, i, fp);
				return NULL;
			}
		}
	}
	fclose(fp);
	*pCount = customerCount;
	return customerArr;
}

void freeCustomerCloseFile(Customer* customerArr, int count, FILE* fp)
{
	for (int i = 0; i < count; i++) {
		free(customerArr[i].name);
		if (customerArr[i].pDerivedObj) free(customerArr[i].pDerivedObj);
	}
	free(customerArr);
	fclose(fp);
}
