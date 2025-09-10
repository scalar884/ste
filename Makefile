CC = gcc
FLAGS = -std=c99 
FILES = main.c
TARGET = ste

$(TARGET): $(FILES)
			$(CC) $(FILES) $(FLAGS) -o $(TARGET)

c: 
			rm $(TARGET)
