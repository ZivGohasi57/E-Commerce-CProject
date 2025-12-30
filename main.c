#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "main.h"
#include "General.h"
#include "Supermarket.h"
#include "SuperFile.h"

const char* FILE_NAME;

int main(int argc, char* argv[])
{
	if (argc != 3) {
		printf("Error in prams\n");
		return -1;
	}
	int isCompressed;
	if (!sscanf(argv[1], "%d", &isCompressed)) {
		printf("Error in prams\n");
		return -1;
	}
	FILE_NAME = argv[2];

	SuperMarket	market;
	srand((unsigned int)time(NULL));

	if (!initSuperMarket(&market, FILE_NAME, CUSTOMER_FILE_NAME, isCompressed)) {
		printf("Error init Super Market\n");
		return 0;
	}

	int option;
	int stop = 0;

	do {
		option = menu();
		switch (option)
		{
		case eShowSuperMarket:
			printSuperMarket(&market);
			break;

		case eAddProduct:
			if (!addProduct(&market))
				printf("Error adding product\n");
			break;
		
		
		case eRemoveProduct:
			if (!removeProduct(&market))
				printf("Error removing product\n");
			break;

		case eAddCustomer:
			if (!addCustomer(&market))
				printf("Error adding customer\n");
			break;

		case eCustomerDoShopping:
			if (!doShopping(&market))
				printf("Error in shopping\n");
			break;

		case ePrintCart:
			doPrintCart(&market);
			break;

		case eCustomerManageShoppingCart:
			if (!manageShoppingCart(&market))
				printf("Error in shopping cart managment\n");
			break;

		case eSortProducts:
			sortProducts(&market);
			break;

		case eSearchProduct:
			findProduct(&market);
			break;

		case ePrintProductByType:
			printProductByType(&market);
			break;

		case EXIT:
			printMessage("Thank", "You", "For", "Shopping", "With", "Us", NULL);
			stop = 1;
			break;

		default:
			printf("Wrong option\n");
			break;
		}
	} while (!stop);

	handleCustomerStillShoppingAtExit(&market);

	if (!saveSuperMarketToFile(&market, FILE_NAME, CUSTOMER_FILE_NAME, isCompressed))
		printf("Error saving supermarket to file\n");

	freeAllResources(&market);
	return 1;
}

int menu()
{
	int option;
	printf("\n");
	printf("Please choose one of the following options\n");
	for (int i = 0; i < eNofOptions; i++)
		printf("%d - %s\n", i, menuStrings[i]);
	printf("%d - Quit\n", EXIT);
	scanf("%d", &option);
	char tav;
	scanf("%c", &tav);
	return option;
}
