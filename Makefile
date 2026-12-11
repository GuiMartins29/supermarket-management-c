# Makefile do Sistema de Gestao de Supermercado
# Uso: "make" para compilar, "make run" para compilar e correr, "make clean" para apagar o executavel

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
SRC     = $(wildcard src/*.c)
TARGET  = supermercado

$(TARGET): $(SRC) $(wildcard src/*.h)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: run clean
