CC = g++
SRC = lsh.cpp hashtable.cpp helper.cpp 
OBJ = lsh.o hashtable.o helper.o 
EX = lsh

all : $(EX)

lsh : $(OBJ)
	$(CC) $^ -o $@

lsh.o : lsh.cpp hashtable.o helper.o
	$(CC) -c lsh.cpp -o lsh.o

hashtable.o : hashtable.cpp hashtable.h
	$(CC) -c hashtable.cpp -o hashtable.o

helper.o : helper.cpp helper.h
	$(CC) -c helper.cpp -o helper.o


clean:
	rm -rf $(OBJ) $(EX)