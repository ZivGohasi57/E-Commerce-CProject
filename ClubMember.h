#pragma once


#define YEAR_1 2 
#define YEAR_1_DISCOUNT	0.1F   
#define YEAR_2	5			
#define BASE_2_DISCOUNT	2.5F
#define YEAR_2_DISCOUNT 0.5F	
#define MAX_DISCOUNT	7.5F	


struct Customer_;

typedef struct ClubMember_
{
	void* pBase;
	int totalMonths;
}ClubMember;

void	initClubMemberVTable(struct Customer_* pCust);
int		initClubMemberNoId(struct Customer_* pCust);
int		initMemeberFromFile(struct Customer_* pCust, FILE* fp);
float	memberDiscount(const struct Customer_* pCustomer);
int		initClubMember(struct Customer_* pCust);
void	printClubMember(const struct Customer_* pCust);
void	freeClubMember(struct Customer_* pCust);
void	saveClubMemberToFile(const struct Customer_* pCust, FILE* fp);