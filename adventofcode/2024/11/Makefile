all: blink

stone.o: stone.cc
	clang++ -g -c -o stone.o stone.cc -Wall -Werror -pedantic

main.o: main.cc
	clang++ -g -c -o main.o main.cc -Wall -Werror -pedantic

blink: stone.o main.o
	clang++ -g -o blink stone.o main.o -Wall -Werror -pedantic

clean:
	rm -f *.o

clobber: clean
	rm blink
