#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "Product.h"
#include "General.h"
#include "FileHelper.h"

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

int		saveProductToFile(const Product* pProduct, FILE* fp)
{
	if (fwrite(pProduct, sizeof(Product), 1, fp) != 1)
	{
		puts("Error saving product to file\n");
		return 0;
	}
	return 1;
}

int		loadProductFromFile(Product* pProduct, FILE* fp)
{
	if (fread(pProduct, sizeof(Product), 1, fp) != 1)
	{
		puts("Error reading product from file\n");
		return 0;
	}
	return 1;
}






int saveProductToCompress(Product* pProduct, FILE* fp , char* msg) {
	int len = (int)strlen(pProduct->name);
	if (!saveProductBarcodeToCompress(pProduct, fp, len, msg)) {
		return 0;
	}

	if (!writeCharsToFile(pProduct->name, len, fp, msg)) {
		return 0;
	}

	if (!saveProductCountAndPriceToCompress(pProduct, fp, msg)) {
		return 0;
	}

	if (!saveProductDateToCompress(pProduct, fp, msg)) {
		return 0;
	}
	
	return 1;
}

int saveProductBarcodeToCompress(Product* pProduct, FILE* fp, int nameLen, const char* msg) {
	BYTE data[4] = { 0 };
	data[0] = ((pProduct->barcode[2] - '0') << 4) | (pProduct->barcode[3] - '0');
	data[1] = ((pProduct->barcode[4] - '0') << 4) | (pProduct->barcode[5] - '0');
	data[2] = ((pProduct->barcode[6] - '0') << 4) | (pProduct->type << 2) | nameLen >> 2;
	data[3] = nameLen << 6;

	if (!writeBytesToFile(data, 4, fp, msg)) {
		return 0;
	}
	return 1;
}

int saveProductCountAndPriceToCompress(Product* pProduct, FILE* fp, const char* msg) {
	BYTE data[3] = { 0 };
	data[0] = pProduct->count;
	int cents = ((int)(pProduct->price * 100) % 100);
	int noCents = (int)pProduct->price;
	data[1] = (cents << 1) | (noCents >> 8);
	data[2] = noCents;

	if (!writeBytesToFile(data, 3, fp, msg)) {
		return 0;
	}
	return 1;
}


int saveProductDateToCompress(Product* pProduct, FILE* fp, const char* msg) {
	BYTE data[2] = { 0 };

	data[0] = (pProduct->expiryDate.day << 3) | (pProduct->expiryDate.month >> 1);
	data[1] = ((pProduct->expiryDate.month << 7) | ((pProduct->expiryDate.year - 2024) << 4));

	if (!writeBytesToFile(data, 2, fp, msg)) {
		return 0;
	}
	return 1;
}


int	 loadProductFromCompressed(Product* pProduct, FILE* fp) {
	BYTE data[5];
	if (fread(data, sizeof(BYTE), 4, fp) != 4) {
		return 0;
	}
	
	readBarcodeFromCompressed(data, pProduct->barcode, &pProduct->type);
	if (!readProductNameFromCompressed(data, pProduct->name, fp)) {
		return 0;
	}
	
	if (fread(data, sizeof(BYTE), 5, fp) != 5) {
		return 0;
	}
	readProductCountAndPriceFromCompressed(data, &pProduct->price, &pProduct->count);

	readDateFromCompressed(&pProduct->expiryDate, data);
	return 1;
}




int	compareProductsByName(const void* prod1, const void* prod2)
{
	const Product* pProd1 = (Product*)prod1;
	const Product* pProd2 = (Product*)prod2;

	return strcmp(pProd1->name, pProd2->name);
}

int	compareProductsByCount(const void* prod1, const void* prod2)
{
	const Product* pProd1 = (Product*)prod1;
	const Product* pProd2 = (Product*)prod2;

	return pProd1->count - pProd2->count;
}

int	compareProductsByPrice(const void* prod1, const void* prod2)
{
	const Product* pProd1 = (Product*)prod1;
	const Product* pProd2 = (Product*)prod2;

	if (pProd1->price > pProd2->price)
		return 1;
	if (pProd1->price < pProd2->price)
		return -1;
	return 0;
}

void printProduct(const Product* pProduct)
{
	char* dateStr = getDateStr(&pProduct->expiryDate);
	printf("%-20s %-10s\t", pProduct->name, pProduct->barcode);
	printf("%-20s %5.2f %13d %7s %15s\n", typeStr[pProduct->type], pProduct->price, pProduct->count, " ", dateStr);
	free(dateStr);
}

void printProductPtr(void* v1)
{
	Product* pProduct = *(Product**)v1;
	printProduct(pProduct);
}

void generateBarcode(Product* pProd)
{
	char temp[BARCODE_LENGTH + 1];
	int barcodeNum;

	strcpy(temp, getProductTypePrefix(pProd->type));
	do {
		barcodeNum = MIN_BARCODE + rand() % (RAND_MAX - MIN_BARCODE + 1); //Minimum 5 digits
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
			//check first PREFIX_LENGTH letters are upper case and valid type prefix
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
					break; //found valid type prefix
				}
			}

			free(typeSubStr); //free the allocated memory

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

int isProduct(const Product* pProduct, const char* barcode)
{
	if (strcmp(pProduct->barcode, barcode) == 0)
		return 1;
	return 0;
}

void updateProductCount(Product* pProduct)
{
	int count;

	do {
		printf("How many items to add to stock? ");
		scanf("%d", &count);
	} while (count < 1);

	pProduct->count += count;
}


void	freeProduct(Product* pProduct)
{
	//nothing to free!!!!
}

void readBarcodeFromCompressed(const BYTE* data, char* Barcode, eProductType* category) {

	int type = (data[2] >> 2) & 0x3;
	*category = type;
	strcpy(Barcode, typePrefix[type]);
	Barcode[2] = (char)((data[0] >> 4) + '0');
	Barcode[3] = (char)((data[0] & 0xf) + '0');
	Barcode[4] = (char)((data[1] >> 4) + '0');
	Barcode[5] = (char)((data[1] & 0xf) + '0');
	Barcode[6] = (char)((data[2] >> 4) + '0');
	Barcode[7] = '\0';

}

int readProductNameFromCompressed(const BYTE* data, char* name, FILE* fp) {
	int len;
	len = (data[2] & 0x3) << 2 | (data[3] >> 6);

	char* temp = (char*)malloc(sizeof(char) * len + 1);
	CHECK_RETURN_0(temp);

	if (fread(temp, sizeof(char), len, fp) != len) {
		free(temp);
		return 0;
	}
	temp[len] = '\0';
	strcpy(name, temp);
	free(temp);
	return 1;
}

int readProductCountAndPriceFromCompressed(const BYTE* data, float* price, int* count) {
	*count = data[0];
	float cents = (float)(data[1] >> 1);
	float noCents = (float)(data[2] | ((data[1] & 0x1) << 8));
	cents = cents / 100;
	*price = noCents + cents;
	return 1;
}