#pragma once

#define EXIT -1

typedef enum
{
	eShowSuperMarket, eAddProduct, eAddCustomer, eCustomerDoShopping, ePrintCart, eCustomerManageShoppingCart, eSortProduct, eSearchProduct,
	ePrintProductByType, eNofOptions
} eMenuOptions;

const char* menuStrings[eNofOptions] = { "Show SuperMarket", "Add Product",
								"Add Customer", "Customer Shopping","Print Shopping Cart","Customer Shopping Cart Managment","Sort Products", "Search Product",
								"Print Product By Type" };;

typedef enum
{
	eDSY, 
	eSearchByName,
	eSearchByCount,
	eSearchByPrice,
	eSearchByNumOptions
} eSearchType;

int menu();