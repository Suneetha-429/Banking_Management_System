#include "banking.h"

void display_accounts(Account *head)
{
    Account *temp = head;

    if (head == NULL)
    {
        printf("\nNo accounts available.\n");
        return;
    }

    printf("\n================ ALL ACCOUNTS ================\n");

    while (temp != NULL)
    {
        printf("\nAccount Number : %d\n", temp->account_number);
        printf("Account Name   : %s\n", temp->account_name);
        printf("Contact Number : %s\n", temp->contact);
        printf("Balance        : %.2lf\n", temp->balance);
        printf("Transactions   : %d\n", temp->transaction_count);

        temp = temp->next;
    }

    printf("===============================================\n");
}
