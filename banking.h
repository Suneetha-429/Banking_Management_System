#ifndef BANKING_H
#define BANKING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define NAME_SIZE 50
#define CONTACT_SIZE 15
#define MAX_TRANSACTIONS 5
#define DATA_FILE "bank.dat"

typedef enum
{
    DEPOSIT = 1,
    WITHDRAW,
    TRANSFER_OUT,
    TRANSFER_IN
} TransactionType;

typedef struct
{
    uint32_t transaction_id;
    TransactionType type;
    double amount;
    int related_account;
} Transaction;

typedef struct Account
{
    int account_number;
    char account_name[NAME_SIZE];
    double balance;
    char contact[CONTACT_SIZE];

    Transaction transactions[MAX_TRANSACTIONS];
    int transaction_count;

    struct Account *next;
} Account;

/* Account functions */
void create_account(Account **head);
Account *find_account(Account *head, int account_number);
void display_accounts(Account *head);
void search_account(Account *head);

/* Banking operations */
void deposit(Account *head);
void withdraw_amount(Account *head);
void balance_enquiry(Account *head);
void transfer_money(Account *head);

/* Transaction functions */
void add_transaction(Account *account, TransactionType type,
                     double amount, int related_account);
void transaction_history(Account *head);
uint32_t get_next_transaction_id(void);
void set_next_transaction_id(uint32_t id);

/* File functions */
void save_accounts(Account *head);
void load_accounts(Account **head);

/* Memory */
void free_accounts(Account **head);

#endif
