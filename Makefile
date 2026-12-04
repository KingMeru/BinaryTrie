CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

btrie: BinaryTrie.o main.o
	$(CXX) $(CXXFLAGS) -o btrie BinaryTrie.o main.o

BinaryTrie.o: BinaryTrie.cc BinaryTrie.h
	$(CXX) $(CXXFLAGS) -c BinaryTrie.cc

main.o: main.cc BinaryTrie.h
	$(CXX) $(CXXFLAGS) -c main.cc

clean:
	rm -f btrie *.o

