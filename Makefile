CXX=g++
CXXFLAGS=-std=c++17 -Wall -Wextra

shop: $(wildcard src/*.cpp) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) -o shop src/*.cpp

clean:
	rm -f shop shop.exe

asan:
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -o shop src/*.cpp

test:
	bash tests/run_tests.sh
