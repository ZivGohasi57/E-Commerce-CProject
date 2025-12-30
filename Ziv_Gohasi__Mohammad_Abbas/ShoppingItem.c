#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include  "ShoppingItem.h"




void printItem(const void* pItem)
{
	ShoppingItem* item = (ShoppingItem*)pItem;
	printf("Item %s count %d price per item %.2f\n", item->barcode, item->count, item->price);
}

ShoppingItem* createItem(const char* barcode, float price, int count)
{
	ShoppingItem* pItem = (ShoppingItem*)malloc(1 * sizeof(ShoppingItem));
	if (!pItem)
		return NULL;
	strcpy(pItem->barcode, barcode);
	pItem->price = price;
	pItem->count = count;

	return pItem;

}


int compareItemByBarcode(const void* item1, const void* barcode) {
	const ShoppingItem* pItem1 = (const ShoppingItem*)item1;
	const char* pBarcode = (const char*)barcode;

	return strcmp(pItem1->barcode, pBarcode);
}


void freeShoppingItem(void* data) {
	ShoppingItem* pItem = (ShoppingItem*)data;
	free(pItem);
}