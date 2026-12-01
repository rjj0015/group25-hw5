CC=g++

all:  main.o
	$(CC) -std=c++11  main.o -o all.out

main.o: main.cpp
	$(CC) -c -std=c++11 main.cpp

clean: 
	rm -f *.o *.out