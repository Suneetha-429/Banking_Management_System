#include "banking.h"

void balance_enquiry(Account *head)
{
    int account_number;
    Account *account;

    printf("\nEnter account number: ");
    scanf("%d", &account_number);

    account = find_account(head, account_number);

    if (account == NULL)
    {
        printf("Account not found.\n");
        return;
    }

    printf("\nAccount Number : %d\n", account->account_number);
    printf("Account Name   : %s\n", account->account_name);
    printf("Balance        : %.2lf\n", account->balance);
}
