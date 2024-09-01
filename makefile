CC = gcc
SRC = main.c s1.c s2.c s3.c s4.c s5.c s6.c s7.c s8.c
OBJ = $(SRC:.c=.o)
TARGET = mp1a

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) -g -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) -g -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

main:
	gcc *.c -o mp1a