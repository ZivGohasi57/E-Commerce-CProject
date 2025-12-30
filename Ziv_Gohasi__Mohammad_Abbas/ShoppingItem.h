#pragma once
#include "Product.h"
#include "list.h"

typedef struct
{
	char		barcode[BARCODE_LENGTH + 1];
	float		price;
	int			count;
}ShoppingItem;

void			printItem(const void* data);
ShoppingItem*	createItem(const char* barcode, float price, int count);
int				compareItemByBarcode(const void* item1, const void* barcode);
void			freeShoppingItem(void* pItem);