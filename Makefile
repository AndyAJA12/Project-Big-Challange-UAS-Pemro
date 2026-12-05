CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# Daftar seluruh berkas object dari modul A1, A2, dan A3
OBJS = main.o wordlist.o sorting.o parser.o cleaner.o binwrite.o binread.o display.o
TARGET = main.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET) hasil10.bin