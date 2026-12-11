#include "banking.h"

int main(void)
{
    Account *head = NULL;
    char choice;

    load_accounts(&head);

    while (1)
    {
        printf("\n\n");
        printf("------------------ MENU ------------------\n");
        printf("c/C : Create account\n");
        printf("h/H : Transaction history\n");
        printf("w/W : Withdraw amount\n");
        printf("d/D : Deposit amount\n");
        printf("b/B : Balance enquiry\n");
        printf("t/T : Transfer money\n");
        printf("e/E : Display all accounts details\n");
        printf("s/S : Save the accounts info in file\n");
        printf("f/F : Find/Search account\n");
        printf("q/Q : Quit\n");
        printf("-------------------------------------------\n");

        printf("Enter choice: ");
        scanf(" %c", &choice);

        switch (choice)
        {
        case 'c':
        case 'C':
            create_account(&head);
            break;

        case 'h':
        case 'H':
            transaction_history(head);
            break;

        case 'w':
        case 'W':
            withdraw_amount(head);
            break;

        case 'd':
        case 'D':
            deposit(head);
            break;

        case 'b':
        case 'B':
            balance_enquiry(head);
            break;

        case 't':
        case 'T':
            transfer_money(head);
            break;

        case 'e':
        case 'E':
            display_accounts(head);
            break;

        case 's':
        case 'S':
            save_accounts(head);
            break;

        case 'f':
        case 'F':
            search_account(head);
            break;

        case 'q':
        case 'Q':
            save_accounts(head);
            free_accounts(&head);
            printf("Thank you. Program exited.\n");
            return 0;

        default:
            printf("Invalid choice. Try again.\n");
        }
    }
}
