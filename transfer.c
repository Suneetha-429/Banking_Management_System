#include "banking.h"

void transfer_money(Account *head)
{
    int from_account_number;
    int to_account_number;
    double amount;

    Account *from_account;
    Account *to_account;

    printf("\nEnter sender account number: ");
    scanf("%d", &from_account_number);

    printf("Enter receiver account number: ");
    scanf("%d", &to_account_number);

    if (from_account_number == to_account_number)
    {
        printf("Sender and receiver accounts cannot be the same.\n");
        return;
    }

    from_account = find_account(head, from_account_number);
    to_account = find_account(head, to_account_number);

    if (from_account == NULL)
    {
        printf("Sender account not found.\n");
        return;
    }

    if (to_account == NULL)
    {
        printf("Receiver account not found.\n");
        return;
    }

    printf("Enter transfer amount: ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("Amount must be greater than zero.\n");
        return;
    }

    if (amount > from_account->balance)
    {
        printf("Insufficient balance in sender account.\n");
        return;
    }

    from_account->balance -= amount;
    to_account->balance += amount;

    add_transaction(from_account, TRANSFER_OUT,
                    amount, to_account_number);

    add_transaction(to_account, TRANSFER_IN,
                    amount, from_account_number);

    printf("\nTransfer successful.\n");
    printf("Transferred %.2lf from A/C %d to A/C %d\n",
           amount, from_account_number, to_account_number);
}
