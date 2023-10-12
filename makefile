CC = g++
SRC = test.cpp hashtable.cpp helper.cpp priorityqueue.cpp
OBJ = test.o hashtable.o helper.o priorityqueue.o
EX = main

all : $(EX)

$(EX) : $(OBJ)
	$(CC) $^ -o $@

test.o : test.cpp hashtable.o helper.o
	$(CC) -c test.cpp -o test.o

hashtable.o : hashtable.cpp hashtable.h
	$(CC) -c hashtable.cpp -o hashtable.o

helper.o : helper.cpp helper.h
	$(CC) -c helper.cpp -o helper.o

priorityqueue.o : priorityqueue.cpp priorityqueue.h
	$(CC) -c priorityqueue.cpp -o priorityqueue.o

clean:
	rm -rf $(OBJ) $(EX)