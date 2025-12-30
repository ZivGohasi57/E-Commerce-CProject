#ifndef CLUBMEMBER_H
#define CLUBMEMBER_H
#include "Customer.h"
#include "CustomerVTable.h"

typedef struct {

    void* pBase;
    int totalMonths;


}ClubMember;

int     initClubMember(Customer* pClubMember);
void    printClubMember(const Customer* data);
void    freeClubMember(Customer* data);
int     askForMembershipMonths();
void* ClubMember_init_For_File(int totalMonths);
int initClubMemberForFile(Customer* customer, int totalMonths);


#endif
