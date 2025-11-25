CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

SRC = src/main.c src/parser.c src/executor.c src/utils.c
OBJ = $(SRC:.c=.o)
TARGET = minishell

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
