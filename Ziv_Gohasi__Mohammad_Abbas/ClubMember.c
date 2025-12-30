
#include <stdio.h>
#include "ClubMember.h"
#include <stdlib.h>


int initClubMember(Customer* pClubMember) {
    if (!initCustomer(pClubMember)) {
        return 0;
    }
    ClubMember* pClub = (ClubMember*)malloc(sizeof(ClubMember));
    if (!pClub) {
        freeCustomer(pClubMember);
        return 0;
    }
    pClubMember->pDerived = pClub;
    pClub->pBase = pClubMember;

    printf("Enter total months of membership: ");
    scanf("%d", &pClub->totalMonths);


    pClubMember->table.print = printClubMember;
    pClubMember->table.free = freeClubMember;

    return 1;
}

void* ClubMember_init_For_File(int totalMonths) {
    ClubMember* member = (ClubMember*)malloc(sizeof(ClubMember));
    if (!member) {
        return NULL;
    }
    member->totalMonths = totalMonths;
    return member;
}




void printClubMember(const Customer* data)
{
    printCustomer(data);
    ClubMember* temp = (ClubMember*)data->pDerived;
    printf("Total months of membership: %d\n", temp->totalMonths);

}

void freeClubMember(Customer* data) {

    free(data->pDerived);
    freeCustomer(data);

}

int askForMembershipMonths() {
    int choice = -1;
    while (choice <= 0) {
        printf("Please enter the total months of membership\n");
        scanf("%d", &choice);
        if (choice <= 0) {
            printf("Total months should be positive\n");
        }
    }
    return choice;
}

int initClubMemberForFile(Customer* customer, int totalMonths) {
    ClubMember* member = (ClubMember*)malloc(sizeof(ClubMember));
    if (!member) return 0;

    member->pBase = customer;
    member->totalMonths = totalMonths;
    customer->pDerived = member;
    customer->table.free = freeClubMember;
    customer->table.print = printClubMember;

    return 1;
}