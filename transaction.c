#include "banking.h"

static uint32_t next_transaction_id = 1001;

uint32_t get_next_transaction_id(void)
{
    return next_transaction_id;
}

void set_next_transaction_id(uint32_t id)
{
    if (id > next_transaction_id)
        next_transaction_id = id;
}

static const char *transaction_type_name(TransactionType type)
{
    switch (type)
    {
    case DEPOSIT:
        return "DEPOSIT";

    case WITHDRAW:
        return "WITHDRAW";

    case TRANSFER_OUT:
        return "TRANSFER OUT";

    case TRANSFER_IN:
        return "TRANSFER IN";

    default:
        return "UNKNOWN";
    }
}

void add_transaction(Account *account, TransactionType type,
                     double amount, int related_account)
{
    int i;

    if (account == NULL)
        return;

    /*
     * Keep only the latest 5 transactions.
     * When full, remove the oldest one by shifting left.
     */
    if (account->transaction_count == MAX_TRANSACTIONS)
    {
        for (i = 0; i < MAX_TRANSACTIONS - 1; i++)
            account->transactions[i] = account->transactions[i + 1];

        account->transaction_count--;
    }

    account->transactions[account->transaction_count].transaction_id =
        next_transaction_id++;

    account->transactions[account->transaction_count].type = type;

    account->transactions[account->transaction_count].amount = amount;

    account->transactions[account->transaction_count].related_account =
        related_account;

    account->transaction_count++;
}

void transaction_history(Account *head)
{
    int account_number;
    int i;
    Account *account;

    printf("\nEnter account number: ");
    scanf("%d", &account_number);

    account = find_account(head, account_number);

    if (account == NULL)
    {
        printf("Account not found.\n");
        return;
    }

    printf("\nTransaction History for Account %d\n",
           account->account_number);

    if (account->transaction_count == 0)
    {
        printf("No transactions available.\n");
        return;
    }

    printf("-------------------------------------------------------------\n");
    printf("%-12s %-15s %-12s %-15s\n",
           "ID", "TYPE", "AMOUNT", "RELATED A/C");
    printf("-------------------------------------------------------------\n");

    for (i = 0; i < account->transaction_count; i++)
    {
        printf("%-12u %-15s %-12.2lf %-15d\n",
               account->transactions[i].transaction_id,
               transaction_type_name(account->transactions[i].type),
               account->transactions[i].amount,
               account->transactions[i].related_account);
    }

    printf("-------------------------------------------------------------\n");
}
