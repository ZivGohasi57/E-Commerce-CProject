#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "Product.h"
#include "General.h"
#include "Supermarket.h"

#define MIN_DIG 3
#define MAX_DIG 5

static const char* typeStr[eNofProductType] = { "Fruit Vegtable", "Fridge", "Frozen", "Shelf" };
static const char* typePrefix[eNofProductType] = { "FV", "FR", "FZ", "SH" };


void	initProduct(Product* pProduct)
{
	initProductNoBarcode(pProduct);
	generateBarcode(pProduct);
}

void	initProductNoBarcode(Product* pProduct)
{
	initProductName(pProduct);
	pProduct->type = getProductType();
	initDate(&pProduct->expiryDate);
	pProduct->price = getPositiveFloat("Enter product price\t");
	pProduct->count = getPositiveInt("Enter product number of items\t");
}

void initProductName(Product* pProduct)
{
	do {
		printf("enter product name up to %d chars\n", NAME_LENGTH);
		myGets(pProduct->name, sizeof(pProduct->name), stdin);
	} while (checkEmptyString(pProduct->name));
}

void	printProduct(const Product* pProduct)
{
	char* dateStr = getDateStr(&pProduct->expiryDate);
	printf("%-20s %-10s\t", pProduct->name, pProduct->barcode);
	printf("%-20s %5.2f %13d %7s %15s\n", typeStr[pProduct->type], pProduct->price, pProduct->count, " ", dateStr);
	free(dateStr);
}

void generateBarcode(Product* pProd)
{
	char temp[BARCODE_LENGTH + 1];
	int barcodeNum;

	strcpy(temp, getProductTypePrefix(pProd->type));
	do {
		barcodeNum = MIN_BARCODE + rand() % (RAND_MAX - MIN_BARCODE + 1); 
	} while (barcodeNum > MAX_BARCODE);

	sprintf(temp + strlen(temp), "%d", barcodeNum);

	strcpy(pProd->barcode, temp);
}

void getBarcodeCode(char* code)
{
	char temp[MAX_STR_LEN];
	char msg[MAX_STR_LEN];
	sprintf(msg, "Code should be of %d length exactly\n"
		"Must have %d type prefix letters followed by a %d digits number\n"
		"For example: FR20301",
		BARCODE_LENGTH, PREFIX_LENGTH, BARCODE_DIGITS_LENGTH);
	int ok = 1;
	int digCount = 0;
	do {
		ok = 1;
		digCount = 0;
		getsStrFixSize(temp, MAX_STR_LEN, msg);
		if (strlen(temp) != BARCODE_LENGTH)
		{
			puts("Invalid barcode length");
			ok = 0;
		}
		else
		{
			
			char* typeSubStr = (char*)malloc(PREFIX_LENGTH + 1);
			if (!typeSubStr)
				return;
			strncpy(typeSubStr, temp, PREFIX_LENGTH);
			typeSubStr[PREFIX_LENGTH] = '\0';
			int prefixOk = 0;
			int i;

			for (i = 0; i < eNofProductType; i++)
			{
				if (strcmp(typeSubStr, typePrefix[i]) == 0)
				{
					prefixOk = 1;
					break; 
				}
			}

			free(typeSubStr); 

			if (!prefixOk)
			{
				puts("Invalid type prefix");
				ok = 0;
			}
			else
			{
				for (i = PREFIX_LENGTH; i < BARCODE_LENGTH; i++)
				{
					if (!isdigit(temp[i]))
					{
						puts("Only digits after type prefix\n");
						puts(msg);
						ok = 0;
						break;
					}
					digCount++;
				}

				if (digCount != BARCODE_DIGITS_LENGTH)
				{
					puts("Incorrect number of digits");
					ok = 0;
				}
			}
		}
	} while (!ok);

	strcpy(code, temp);
}

eProductType getProductType()
{
	int option;

	printf("\n");
	do {
		printf("Please enter one of the following types\n");
		for (int i = 0; i < eNofProductType; i++)
			printf("%d for %s\n", i, typeStr[i]);
		scanf("%d", &option);
	} while (option < 0 || option >= eNofProductType);

	getchar();

	return (eProductType)option;
}

const char* getProductTypeStr(eProductType type)
{
	if (type < 0 || type >= eNofProductType)
		return NULL;
	return typeStr[type];
}

const char* getProductTypePrefix(eProductType type)
{
	if (type < 0 || type >= eNofProductType)
		return NULL;
	return typePrefix[type];
}

int		isProduct(const Product* pProduct, const char* barcode)
{
	if (strcmp(pProduct->barcode, barcode) == 0)
		return 1;
	return 0;
}

void	updateProductCount(Product* pProduct)
{
	int count;

	do {
		printf("How many items to add to stock? ");
		scanf("%d", &count);
	} while (count < 1);

	pProduct->count += count;
}

int compareProductByName(const void* item1, const void* item2) {
	const Product* p1 = *(const Product**)item1;
	const Product* p2 = *(const Product**)item2;

	return strcmp(p1->name, p2->name);
}

int compareProductByPrice(const void* item1, const void* item2) {
	const Product* p1 = *(const Product**)item1;
	const Product* p2 = *(const Product**)item2;

	if (p1->price < p2->price) return -1;
	if (p1->price > p2->price) return 1;
	return 0;
}

int compareProductByCount(const void* item1, const void* item2) {
	const Product* p1 = *(const Product**)item1;
	const Product* p2 = *(const Product**)item2;

	return p1->count - p2->count;
}


int getComparator(int productCurrentSort, int (**compare)(const void*, const void*)) {
	switch (productCurrentSort) {
	case 1:
		*compare = compareProductByName;
		return 1;
	case 2:
		*compare = compareProductByCount;
		return 1;
	case 3:
		*compare = compareProductByPrice;
		return 1;
	default:
		printf("Products are not sorted. Unable to perform binary search.\n");
		return 0;
	}
}

Product* readProductFromBinFile(FILE* file) {
	Product* temp = (Product*)malloc(sizeof(Product));
	if (!temp) {
		return NULL;
	}
	if (!readStringFromFile(file, temp->name, NAME_LENGTH + 1)) {
		free(temp);
		return NULL;
	}
	if (!readStringFromFile(file, temp->barcode, BARCODE_LENGTH + 1)) {
		free(temp);
		return NULL;
	}
	fseek(file, 3, SEEK_CUR);
	int typeValue;
	if (!readIntFromFile(file, &typeValue)) {
		free(temp);
		return NULL;
	}
	temp->type = (eProductType)typeValue;
	if (!readFloatFromFile(file, &temp->price)) {
		free(temp);
		return	NULL;
	}
	if (!readIntFromFile(file, &temp->count)) {
		free(temp);
		return NULL;
	}
	if (!readDateFromFile(file, &temp->expiryDate)) {
		free(temp);
		return NULL;
	}
	return temp;
}

int writeProductToBinFile(const Product* product, FILE* file) {
	if (fwrite(&product->name, 1, NAME_LENGTH + 1, file) != NAME_LENGTH + 1) {
		return 0;
	}
	if (fwrite(&product->barcode, 1, BARCODE_LENGTH + 1, file) != BARCODE_LENGTH + 1) {
		return 0;
	}
	for (int i = 0; i < 3;i++) {
		char stam = '\0';
		if (fwrite(&stam, sizeof(char), 1, file) != 1)
			return 0;
	}
	if (fwrite(&product->type, sizeof(int), 1, file) != 1) {
		return 0;
	}
	if (fwrite(&product->price, sizeof(float), 1, file) != 1) {
		return 0;
	}
	if (fwrite(&product->count, sizeof(int), 1, file) != 1) {
		return 0;
	}
	if (!writeDateToFile(file, &product->expiryDate)) {
		return 0;
	}
	return 1;
}

void	freeProduct(Product* pProduct)
{
	
}