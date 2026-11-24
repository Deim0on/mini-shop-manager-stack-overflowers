CXX=g++
CXXFLAGS=-std=c++17 -Wall -Wextra

shop: $(wildcard src/*.cpp) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) -o shop src/*.cpp

clean:
	rm -f shop shop.exe
