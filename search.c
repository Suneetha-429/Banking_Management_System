#include "banking.h"

Account *find_account(Account *head, int account_number)
{
    Account *temp = head;

    while (temp != NULL)
    {
        if (temp->account_number == account_number)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

void search_account(Account *head)
{
    int account_number;
    Account *account;

    printf("\nEnter account number to search: ");
    scanf("%d", &account_number);

    account = find_account(head, account_number);

    if (account == NULL)
    {
        printf("Account not found.\n");
        return;
    }

    printf("\nAccount found\n");
    printf("---------------------------\n");
    printf("Account Number : %d\n", account->account_number);
    printf("Account Name   : %s\n", account->account_name);
    printf("Contact Number : %s\n", account->contact);
    printf("Balance        : %.2lf\n", account->balance);
}
