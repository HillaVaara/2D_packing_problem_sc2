CC = g++-16
CFLAGS = -std=c++26
srcfiles := src/main.cpp
exes := run/main.o

main: src/main.cpp
	$(CC) $(CFLAGS) $(srcfiles) -o $(exes)

clean:
	rm -f run/*.o