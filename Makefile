CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

OBJ = main.o create_account.o search.o display.o balance.o \
      transaction.o deposit.o withdraw.o transfer.o file.o

bank: $(OBJ)
	$(CC) $(CFLAGS) -o bank $(OBJ)

main.o: main.c banking.h
	$(CC) $(CFLAGS) -c main.c

create_account.o: create_account.c banking.h
	$(CC) $(CFLAGS) -c create_account.c

search.o: search.c banking.h
	$(CC) $(CFLAGS) -c search.c

display.o: display.c banking.h
	$(CC) $(CFLAGS) -c display.c

balance.o: balance.c banking.h
	$(CC) $(CFLAGS) -c balance.c

transaction.o: transaction.c banking.h
	$(CC) $(CFLAGS) -c transaction.c

deposit.o: deposit.c banking.h
	$(CC) $(CFLAGS) -c deposit.c

withdraw.o: withdraw.c banking.h
	$(CC) $(CFLAGS) -c withdraw.c

transfer.o: transfer.c banking.h
	$(CC) $(CFLAGS) -c transfer.c

file.o: file.c banking.h
	$(CC) $(CFLAGS) -c file.c

clean:
	rm -f *.o bank bank.dat
