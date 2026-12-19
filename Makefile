CC = g++-16
CFLAGS = -std=c++26
srcfiles := src/main.cpp src/rectangulars.cpp src/operations.cpp src/algorithm.cpp
exes := run/main.o
# Only main.o required in exes? Then delete this and the line below
# run/rectangulars.o

all: main

main: $(srcfiles)
	$(CC) $(CFLAGS) $(srcfiles) -o $(exes)

clean:
	rm -f run/*.o