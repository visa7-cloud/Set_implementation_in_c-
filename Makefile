CXXFLAGS = -Wall -Wextra -std=c++11

CXXINCLUDES = .

main.exe: main.o 
	g++ $(CXXFLAGS) main.o -o main.exe

main.o: main.cpp set.hpp
	g++ $(CXXFLAGS) -I$(CXXINCLUDES) -c main.cpp -o main.o

debug: CXXFLAGS += -DDEBUG_SET -g
debug: clean main.exe

.PHONY: clean doc all run

clean:
	rm -f *.o main.exe studenti.txt

doc:
	doxygen

all: main.exe doc

run: main.exe
	./main.exe