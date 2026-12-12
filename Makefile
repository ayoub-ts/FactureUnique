CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = facture_unique
SRCS = main.c facture.c

all: $(TARGET)

$(TARGET): $(SRCS) facture.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

test: $(TARGET)
	@printf "1\nAnnex B Customer\nACC-2026-001\nAnnex B\n1\n1\n1\n1\n0\n250\n0\n180\n0\n30\n130\n8\n0\n" | ./$(TARGET)

clean:
	rm -f $(TARGET)
