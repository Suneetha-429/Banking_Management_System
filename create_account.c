#include "banking.h"

void create_account(Account **head)
{
    Account *new_account;
    Account *last;
    int account_number;

    printf("\nEnter account number: ");
    scanf("%d", &account_number);

    if (account_number <= 0)
    {
        printf("Invalid account number.\n");
        return;
    }

    if (find_account(*head, account_number) != NULL)
    {
        printf("Account number already exists.\n");
        return;
    }

    new_account = (Account *)malloc(sizeof(Account));

    if (new_account == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    new_account->account_number = account_number;

    printf("Enter account name: ");
    scanf(" %49[^\n]", new_account->account_name);

    printf("Enter contact number: ");
    scanf(" %14s", new_account->contact);

    printf("Enter initial balance: ");
    scanf("%lf", &new_account->balance);

    if (new_account->balance < 0)
    {
        printf("Balance cannot be negative.\n");
        free(new_account);
        return;
    }

    new_account->transaction_count = 0;
    new_account->next = NULL;

    if (*head == NULL)
    {
        *head = new_account;
    }
    else
    {
        last = *head;

        while (last->next != NULL)
            last = last->next;

        last->next = new_account;
    }

    printf("\nAccount created successfully.\n");
    printf("Account Number: %d\n", account_number);
}
