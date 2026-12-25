CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic
TARGET = bank

all: $(TARGET)

$(TARGET): bank_account.c
	$(CC) $(CFLAGS) bank_account.c -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe accounts.dat accounts.tmp
