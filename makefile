
CC=gcc

SRC_DIR = src
INC_DIR = include

SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/input.c
OBJECTS = $(SOURCES:.c=.o)
HEADERS = $(INC_DIR)/info.h $(INC_DIR)/input.h
TARGET = cw

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@ //тут флаг