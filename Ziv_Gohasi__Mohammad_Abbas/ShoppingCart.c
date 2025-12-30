#include <stdio.h>
#include <stdlib.h>

#include "ClubMember.h"
#include <string.h>




BOOL initCart(ShoppingCart* pCart) {
	if (!pCart) {
		return False;
	}


	if (!pCart->itemArr) {
		pCart->itemArr = (LIST*)malloc(sizeof(LIST));
		if (!pCart->itemArr) {
			return False;
		}
	}


	if (!L_init(pCart->itemArr)) {
		free(pCart->itemArr);
		pCart->itemArr = NULL;
		return False;
	}
	return True;
}

float	getTotalPrice(const ShoppingCart* pCart)
{
	float price = 0;
	ShoppingItem* pItem;
	NODE* temp = pCart->itemArr->head.next;
	while (temp)
	{
		pItem = temp->key;
		price += (pItem->price * (float)pItem->count);
		temp = temp->next;
	}
	return price;
}

int addItemToCart(ShoppingCart* pCart, const char* barcode, float price, int count) {
	if (!pCart || !barcode || count <= 0 || price < 0) {
		return 0;
	}

	const NODE* pItem = getItemByBarcode(pCart, barcode);

	if (!pItem) {
		ShoppingItem* item = createItem(barcode, price, count);
		if (!item) {
			return 0;
		}

		NODE* prev = &pCart->itemArr->head;
		NODE* temp = prev->next;

		while (temp && strcmp(((ShoppingItem*)temp->key)->barcode, item->barcode) <= 0) {
			prev = temp;
			temp = temp->next;
		}

		if (!L_insert(prev, item, sizeof(ShoppingItem))) {
			free(item);
			return 0;
		}
	}
	else {
		((ShoppingItem*)pItem->key)->count += count;
	}

	return 1;
}



float printShoppingCart(const ShoppingCart* pCart, const int totalMonths) {
	if (!pCart || !pCart->itemArr) {
		printf("The shopping cart is empty or not initialized.\n");
		return 0.0f;
	}

	float price = 0;
	NODE* temp = pCart->itemArr->head.next;

	if (!temp) {
		printf("The shopping cart is empty.\n");
		return 0.0f;
	}

	while (temp) {
		ShoppingItem* item = (ShoppingItem*)temp->key;
		price += (item->price * (float)item->count);
		temp = temp->next;
	}

	L_print(pCart->itemArr, printItem);  


	float totalPrice = finalizeTotalPrice(totalMonths, price);

	printf("Total bill to pay: %.2f\n", totalPrice);
	return totalPrice;
}



float finalizeTotalPrice(int totalMonths, float price) {
	if (totalMonths <= 0) {
		return price;
	}
	float discount;
	if (totalMonths < FIRST_LEVEL) {
		discount = (float)totalMonths * DISCOUNT_FOR_MONTH;
	}
	else if (totalMonths < SECOND_LEVEL) {
		discount = BASE_DISCOUNT_FOR_SECOND_LEVEL + ((totalMonths / 12)) * DISCOUNT_FOR_YEAR;
	}
	else {
		discount = DISCOUNT_FOR_LOYAL_MEMBER;
	}
	price *= (1.0f - discount);
	return price;
}

const NODE* getItemByBarcode(const ShoppingCart* pCart, const char* barcode) {
	if (!pCart || !barcode || !pCart->itemArr->head.next)
		return NULL;

	return L_find(pCart->itemArr->head.next, (void*)barcode, compareItemByBarcode);
}


void	freeShoppingCart(ShoppingCart* pCart)
{
	if (!pCart) {
		return;
	}
	if (!L_free(pCart->itemArr, sizeof(ShoppingItem), freeShoppingItem)) {
		printf("Error in freeShoppingCart\n");
	}
}


