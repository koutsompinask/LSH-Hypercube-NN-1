CC = g++
CFLAG = -g -O2
SRC = lsh.cpp hashtable.cpp helper.cpp hypercube.cpp clustering.cpp
OBJLSH = lsh.o hashtable.o helper.o
OBJCUBE = cube.o hypercube.o helper.o 
OBJCLSTR = clustering.o helper.o hashtable.o hypercube.o clusteringMethods.o
OBJ = lsh.o cube.o hypercube.o hashtable.o helper.o clustering.o clusteringMethods.o
EX = lsh cube cluster

all : $(EX)

lsh : $(OBJLSH)
	$(CC) $^ -o  $@

cube : $(OBJCUBE)
	$(CC) $^ -o  $@

cluster : $(OBJCLSTR)
	$(CC) $^ -o  $@

lsh.o : lsh.cpp hashtable.o helper.o
	$(CC) -c lsh.cpp $(CFLAG) -o lsh.o

cube.o : cube.cpp hypercube.o helper.o
	$(CC) -c cube.cpp $(CFLAG) -o cube.o

hashtable.o : hashtable.cpp hashtable.h
	$(CC) -c hashtable.cpp $(CFLAG) -o hashtable.o

hypercube.o : hypercube.cpp hypercube.h
	$(CC) -c hypercube.cpp $(CFLAG) -o hypercube.o

helper.o : helper.cpp helper.h
	$(CC) -c helper.cpp $(CFLAG) -o helper.o

clustering.o : clustering.cpp helper.o clusteringMethods.o 
	$(CC) -c clustering.cpp $(CFLAG) -o clustering.o

clusteringMethods.o : clusteringMethods.cpp hashtable.o hypercube.o helper.o
	$(CC) -c clusteringMethods.cpp $(CFLAG) -o clusteringMethods.o
	
clean:
	rm -rf $(OBJ) $(EX)