CXX = g++
CXXFLAGS = -std=c++17 -O3
SRC_PLAIN = src/main.cpp
SRC_AVX2 = src/avx2.cpp

all: plain baseline autovec avx2

plain: $(SRC_PLAIN)
	mkdir -p bin
	$(CXX) $(SRC_PLAIN) $(CXXFLAGS) -o bin/plain

baseline: $(SRC_PLAIN)
	mkdir -p bin
	$(CXX) $(SRC_PLAIN) $(CXXFLAGS) -fno-tree-vectorize -o bin/baseline

autovec: $(SRC_PLAIN)
	mkdir -p bin build
	$(CXX) $(SRC_PLAIN) $(CXXFLAGS) -march=native -fopt-info-vec-all=build/autovec_report.txt -o bin/autovec

avx2: $(SRC_AVX2)
	mkdir -p bin
	$(CXX) $(SRC_AVX2) $(CXXFLAGS) -mavx2 -o bin/avx2

clean:
	rm -f bin/plain bin/baseline bin/autovec bin/avx2 build/autovec_report.txt
