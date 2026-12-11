#include "banking.h"

void deposit(Account *head)
{
    int account_number;
    double amount;
    Account *account;

    printf("\nEnter account number: ");
    scanf("%d", &account_number);

    account = find_account(head, account_number);

    if (account == NULL)
    {
        printf("Account not found.\n");
        return;
    }

    printf("Enter deposit amount: ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("Amount must be greater than zero.\n");
        return;
    }

    account->balance += amount;

    add_transaction(account, DEPOSIT, amount, 0);

    printf("\nDeposit successful.\n");
    printf("New balance: %.2lf\n", account->balance);
}
