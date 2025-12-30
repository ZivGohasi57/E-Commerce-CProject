#pragma once

#define MIN_YEAR 2024
#define MAX_YEAR 2030

#define MAX_DATE_STR_LEN 11 
#define DATE_FORMAT_LEN 8 

typedef struct
{
	int		day;
	int		month;
	int		year;
}Date;

int		initDate(Date* pDate);
int		isValidDate(int day, int month, int year);
void	printDate(const Date* pDate);
char* getDateStr(const Date* pDate);
int		readDateFromFile(FILE* file, Date* date);
int		writeDateToFile(FILE* file, const Date* date);
