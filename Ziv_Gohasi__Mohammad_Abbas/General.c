#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "General.h"

char* getStrExactLength(const char* msg)
{
	char* str;
	char temp[MAX_STR_LEN];
	getsStrFixSize(temp, MAX_STR_LEN, msg);

	str = getDynStr(temp);
	return str;
}

char* getDynStr(char* str)
{
	char* theStr;

	theStr = strdup(str);

	if (!theStr)
		return NULL;

	return theStr;
}

char* getsStrFixSize(char* buffer, int size, const char* msg)
{
	puts(msg);
	return myGets(buffer, size, stdin);
}


char* myGets(char* buffer, int size, FILE* fp)
{
	char* ok;
	if (buffer != NULL && size > 0)
	{
		do
		{
			ok = fgets(buffer, size, fp);
		} while (ok && strlen(buffer) == 0);

		if (ok)
		{
			char* back = buffer + strlen(buffer);
			while ((buffer < back) && iscntrl(*--back));
			*(back + 1) = '\0'; 

			char* front = buffer;
			while (*front && iscntrl(*front)) {
				front++;
			}
			if (front != buffer) {
				memmove(buffer, front, strlen(front) + 1);
			}
			return buffer;
		}

		buffer[0] = '\0';
	}
	return NULL;
}


char** splitCharsToWords(char* str, int* pCount, const char* del, size_t* pTotalLength)
{
	char* word;
	int count = 0;
	char* temp = strdup(str);
	*pTotalLength = 0;
	char** wordsArray = NULL;

	word = strtok(temp, del);
	while (word != NULL)
	{
		wordsArray = (char**)safeRealloc(wordsArray, (count + 1) * sizeof(char*));

		if (!wordsArray)
			return 0;

		wordsArray[count] = getDynStr(word);
		count++;
		*pTotalLength += (int)strlen(word);
		word = strtok(NULL, del);
	}
	*pCount = count;
	free(temp);
	return wordsArray;
}

float getPositiveFloat(const char* msg)
{
	float val;

	do {
		puts(msg);
		scanf("%f", &val);
	} while (val < 0);

	return val;
}

int	getPositiveInt(const char* msg)
{
	int val;

	do {
		puts(msg);
		scanf("%d", &val);
	} while (val < 0);

	return val;
}

int	countCharInString(const char* str, char tav)
{
	int count = 0;

	while (*str)
	{
		if (*str == tav)
			count++;
		str++;
	}

	return count;
}

int	checkEmptyString(char* str)
{
	while (*str)
	{
		if (!isspace(*str))
			return 0;
		str++;
	}

	return 1;
}

void* safeRealloc(void* ptr, size_t size)
{
	void* newPtr = realloc(ptr, size);
	if (!newPtr)
	{
		free(ptr);
		return NULL;
	}
	return newPtr;
}

char* myStrDup(const char* str)
{
	size_t len = strlen(str);
	char* newStr = (char*)malloc((len + 1) * sizeof(char));
	if (newStr)
		strcpy(newStr, str);
	return newStr;
}

int checkAlphaSpaceStr(const char* str)
{
	while (*str)
	{
		if (*str != ' ') 
		{
			if (!isalpha(*str))
				return 0;
		}
		str++;
	}
	return 1;
}

void toLowerStr(char* str)
{
	while (*str)
	{
		*str = tolower(*str);
		str++;
	}
}

void generalArrayFunction(void** array, int count, void (*f)(void*)) {
	for (int i = 0; i < count; i++) {
		f(array[i]);
	}
}

int readStringFromFile(FILE* file, char* str, int length) {
	if (fread(str, sizeof(char), length, file) != length) {
		return 0;
	}
	str[length] = '\0';
	return 1;
}

int readIntFromFile(FILE* file, int* value) {
	int temp;
	if (fread(&temp, sizeof(int), 1, file) != 1) {
		return 0;
	}
	*value = temp;
	return 1;
}

int readFloatFromFile(FILE* file, float* value) {
	if (fread(value, sizeof(float), 1, file) != 1) {
		return 0;
	}
	return 1;
}

void removeNewline(char* str) {
	size_t len = strlen(str);
	if (len > 0 && str[len - 1] == '\n') {
		str[len - 1] = '\0';
	}
}


void clearInputBuffer() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}


