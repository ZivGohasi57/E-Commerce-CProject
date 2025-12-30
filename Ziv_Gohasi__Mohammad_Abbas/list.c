




#include <stdio.h>
#include <stdlib.h>
#include "list.h"

#include <string.h>







BOOL L_init(LIST* pList)
{
	if (pList == NULL)
		return False;	

	pList->head.next = NULL;
	pList->head.key = NULL;
	return True;
}









NODE* L_insert(NODE* pNode, DATA Value, size_t typeSize)
{
	if (!pNode || !Value)
		return NULL;

	NODE* tmp = (NODE*)malloc(sizeof(NODE));	
	if (!tmp) {
		return NULL;
	}

	tmp->key = malloc(sizeof(typeSize));
	if (!tmp->key) {
		free(tmp);
		return NULL;
	}

	memcpy(tmp->key, Value, typeSize);
	tmp->next = pNode->next;
	pNode->next = tmp;

	return tmp;
}








BOOL L_delete(NODE* pNode, size_t typeSize, void(*freeFunc)(void*))
{
	if (!pNode)
		return False;


	NODE* tmp = pNode->next;
	if (!tmp)
		return False;

	pNode->next = tmp->next;
	if (tmp->key) {
		memset(tmp->key, 0, typeSize);
		freeFunc(tmp->key);
	}
	free(tmp);
	return True;
}









const NODE* L_find(const NODE* pNode, DATA value, int (*compare)(const void*, const void*)) {
	if (!pNode) return NULL;

	while (pNode != NULL) {
		if (compare(pNode->key, value) == 0) {
			return pNode; 
		}
		pNode = pNode->next;
	}

	return NULL; 
}








BOOL L_free(LIST* pList, size_t typeSize, void(*freeFunc)(void*))
{
	BOOL cont = True;
	if (!pList)
		return False;

	NODE* tmp = &(pList->head);
	while (cont)
		cont = L_delete(tmp, typeSize, freeFunc);

	return True;
}








int L_print(const LIST* pList, void(*pFunc)(const void*))
{
	int		c = 0;

	if (!pList) return 0;

	printf("\n");
	for (NODE* tmp = pList->head.next; tmp; tmp = tmp->next, c++)
		pFunc(tmp->key);
	printf("\n");
	return c;
}
