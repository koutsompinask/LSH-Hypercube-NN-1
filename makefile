CC = g++
SRC = lsh.cpp hashtable.cpp helper.cpp hypercube.cpp clustering.cpp
OBJLSH = lsh.o hashtable.o helper.o
OBJCUBE = cube.o hypercube.o helper.o 
OBJCLSTR = clustering.o helper.o
OBJ = lsh.o cube.o hypercube.o hashtable.o helper.o clustering.o
EX = lsh cube clustering

all : $(EX)

lsh : $(OBJLSH)
	$(CC) $^ -o $@

cube : $(OBJCUBE)
	$(CC) $^ -o $@

clustering : $(OBJCLSTR)
	$(CC) $^ -o $@

lsh.o : lsh.cpp hashtable.o helper.o
	$(CC) -c lsh.cpp -o lsh.o

cube.o : cube.cpp hypercube.o helper.o
	$(CC) -c cube.cpp -o cube.o

hashtable.o : hashtable.cpp hashtable.h
	$(CC) -c hashtable.cpp -o hashtable.o

hypercube.o : hypercube.cpp hypercube.h
	$(CC) -c hypercube.cpp -o hypercube.o

helper.o : helper.cpp helper.h
	$(CC) -c helper.cpp -o helper.o

clustering.o : clustering.cpp helper.o
	$(CC) -c clustering.cpp -o clustering.o
	
clean:
	rm -rf $(OBJ) $(EX)