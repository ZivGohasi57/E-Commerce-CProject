#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "General.h"
#include "FileHelper.h"
#include "SuperFile.h"
#include "Product.h"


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
		for (int i = 0; i < pMarket->productCount; i++)
		{
			if (!saveProductToCompress(pMarket->productArr[i], fp, "Error write product\n"))
			{
				CLOSE_RETURN_0(fp);
			}
		}
		
	}
	else {
		if (!writeStringToFile(pMarket->name, fp, "Error write supermarket name\n"))
		{
			CLOSE_RETURN_0(fp);
		}

		if (!writeIntToFile(pMarket->productCount, fp, "Error write product count\n"))
		{
			CLOSE_RETURN_0(fp);
		}

		for (int i = 0; i < pMarket->productCount; i++)
		{
			if (!saveProductToFile(pMarket->productArr[i], fp))
			{
				CLOSE_RETURN_0(fp);
			}
		}
	}

	fclose(fp);

	saveCustomersToTextFile(pMarket->customerArr, pMarket->customerCount, customersFileName);

	return 1;
}

int	loadSuperMarketFromFile(SuperMarket* pMarket, const char* fileName,
	const char* customersFileName, int isCompressed)
{
	FILE* fp;
	fp = fopen(fileName, "rb");
	CHECK_MSG_RETURN_0("Error open company file\n", (fp));
	int count , len;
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
		if (!pMarket->name)
		{
			CLOSE_RETURN_0(fp);
		}
		if (!readIntFromFile(&count, fp, "Error reading product count\n"))
		{
			FREE_CLOSE_FILE_RETURN_0((pMarket->name), (fp));
		}
	}
	pMarket->productArr = (Product**)malloc(count * sizeof(Product*));
	if (!pMarket->productArr)
	{
		FREE_CLOSE_FILE_RETURN_0((pMarket->name), (fp));
	}

	pMarket->productCount = count;

	for (int i = 0; i < count; i++)
	{
		pMarket->productArr[i] = (Product*)malloc(sizeof(Product));
		if (!pMarket->productArr[i])
		{
			FREE_CLOSE_FILE_RETURN_0((pMarket->name), (fp));
		}
		if (isCompressed) {
			if (!loadProductFromCompressed(pMarket->productArr[i], fp)) {
				free(pMarket->productArr[i]);
				FREE_CLOSE_FILE_RETURN_0((pMarket->name), (fp));
			}

		}

		else {
			if (!loadProductFromFile(pMarket->productArr[i], fp)) {
				free(pMarket->productArr[i]);
				FREE_CLOSE_FILE_RETURN_0((pMarket->name), (fp));
			}
		}
	}


	fclose(fp);

	pMarket->customerArr = loadCustomersFromTextFile(customersFileName, &pMarket->customerCount);
	
	CHECK_RETURN_0(pMarket->customerArr);
	

	return	1;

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
		customerArr = (Customer*)calloc(customerCount, sizeof(Customer)); //cart will be NULL!!!
		if (!customerArr)
		{
			fclose(fp);
			return NULL;
		}

		for (int i = 0; i < customerCount; i++)
		{
			if (!loadCustomerFromFile(&customerArr[i], fp))
			{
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
	for (int i = 0; i < count; i++)
	{
		free(customerArr[i].name);
		customerArr[i].name = NULL;
		if (customerArr[i].pDerivedObj)
		{
			free(customerArr[i].pDerivedObj);
			customerArr[i].pDerivedObj = NULL;
		}
	}
	free(customerArr);
	fclose(fp);
}