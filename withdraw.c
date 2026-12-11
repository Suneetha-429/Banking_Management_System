#include "banking.h"

void withdraw_amount(Account *head)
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

    printf("Enter withdrawal amount: ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("Amount must be greater than zero.\n");
        return;
    }

    if (amount > account->balance)
    {
        printf("Insufficient balance.\n");
        return;
    }

    account->balance -= amount;

    add_transaction(account, WITHDRAW, amount, 0);

    printf("\nWithdrawal successful.\n");
    printf("Remaining balance: %.2lf\n", account->balance);
}
