#pragma once
#include "list.h"
#include "ShoppingItem.h"
#include "Customer.h"

#define FIRST_LEVEL 24
#define SECOND_LEVEL 60
#define DISCOUNT_FOR_MONTH 0.001f
#define DISCOUNT_FOR_YEAR 0.005f
#define BASE_DISCOUNT_FOR_SECOND_LEVEL 0.025f
#define DISCOUNT_FOR_LOYAL_MEMBER 0.075f
typedef struct
{
	LIST* itemArr;
}ShoppingCart;


BOOL		initCart(ShoppingCart* pCart);
float		getTotalPrice(const ShoppingCart* pCart);
const NODE* getItemByBarcode(const ShoppingCart* pCart, const char* barcode);
int			addItemToCart(ShoppingCart* pCart, const char* barcode, float price, int count);
float		printShoppingCart(const ShoppingCart* pCart, const int totalMonths);
float		finalizeTotalPrice(const int totalMonths, const float price);
void		freeShoppingCart(ShoppingCart* pCart);