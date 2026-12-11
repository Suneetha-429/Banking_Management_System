void save_accounts(Account *head)
{
    FILE *fp;
    Account *temp;
    int count = 0;
    uint32_t next_id;

    fp = fopen(DATA_FILE, "wb");

    if (fp == NULL)
    {
        perror("bank.dat");
        return;
    }

    temp = head;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    next_id = get_next_transaction_id();

    fwrite(&next_id, sizeof(next_id), 1, fp);
    fwrite(&count, sizeof(count), 1, fp);

    temp = head;

    while (temp != NULL)
    {
        fwrite(&temp->account_number,
                sizeof(temp->account_number), 1, fp);

        fwrite(temp->account_name,
                sizeof(temp->account_name), 1, fp);

        fwrite(&temp->balance,
                sizeof(temp->balance), 1, fp);

        fwrite(temp->contact,
                sizeof(temp->contact), 1, fp);

        fwrite(&temp->transaction_count,
                sizeof(temp->transaction_count), 1, fp);

        fwrite(temp->transactions,
                sizeof(temp->transactions), 1, fp);

        temp = temp->next;
    }

    fclose(fp);

    printf("Accounts saved successfully.\n");
}

void load_accounts(Account **head)
{
    FILE *fp;
    int count;
    int i;
    uint32_t next_id;

    fp = fopen(DATA_FILE, "rb");

    if (fp == NULL)
        return;

    if (fread(&next_id, sizeof(next_id), 1, fp) != 1 ||
        fread(&count, sizeof(count), 1, fp) != 1)
    {
        fclose(fp);
        return;
    }

    set_next_transaction_id(next_id);

    for (i = 0; i < count; i++)
    {
        Account *new_account;
        Account *last;

        new_account = (Account *)malloc(sizeof(Account));

        if (new_account == NULL)
        {
            printf("Memory allocation failed while loading data.\n");
            fclose(fp);
            return;
        }

        if (fread(&new_account->account_number,
                  sizeof(new_account->account_number), 1, fp) != 1 ||
            fread(new_account->account_name,
                  sizeof(new_account->account_name), 1, fp) != 1 ||
            fread(&new_account->balance,
                  sizeof(new_account->balance), 1, fp) != 1 ||
            fread(new_account->contact,
                  sizeof(new_account->contact), 1, fp) != 1 ||
            fread(&new_account->transaction_count,
                  sizeof(new_account->transaction_count), 1, fp) != 1 ||
            fread(new_account->transactions,
                  sizeof(new_account->transactions), 1, fp) != 1)
        {
            free(new_account);
            printf("Invalid/corrupted bank.dat file.\n");
            fclose(fp);
            return;
        }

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
    }

    fclose(fp);

    printf("Previous account data loaded successfully.\n");
}

void free_accounts(Account **head)
{
    Account *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}
