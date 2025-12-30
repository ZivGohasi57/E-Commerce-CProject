





#ifndef _LIST_
#define _LIST_

#include "def.h"





typedef struct
{
	NODE head;
}LIST;




BOOL		L_init(LIST* pList);					

NODE* L_insert(NODE* pNode, DATA Value, size_t typeSize);	

BOOL		L_delete(NODE* pNode, size_t typeSize, void(*freeFunc)(void*));				

const NODE* L_find(const NODE* pNode, DATA value, int (*compare)(const void*, const void*));		

BOOL		L_free(LIST* pList, size_t typeSize, void(*freeFunc)(void*));					

int			L_print(const LIST* pList, void(*pFunc)(const void*));				

#endif
