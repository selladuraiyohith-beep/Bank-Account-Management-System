CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic
TARGET = bank
SOURCE = bank_account.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
