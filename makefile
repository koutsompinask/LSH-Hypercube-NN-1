CC = g++
SRC = test.cpp hashtable.cpp
OBJ = test.o hashtable.o
EX = main

all : $(EX)

$(EX) : $(OBJ)
	$(CC) $^ -o $@

test.o : test.cpp
	$(CC) -c test.cpp -o test.o

hashtable.o : hashtable.cpp hashtable.h
	$(CC) -c hashtable.cpp -o hashtable.o

clean:
	rm -rf $(OBJ) $(EX)