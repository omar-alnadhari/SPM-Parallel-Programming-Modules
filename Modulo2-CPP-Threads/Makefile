CXX := g++
CXXFLAGS := -O3 -std=c++20 -Wall -Wextra
THREAD_FLAGS := -pthread

SRC_DIR := src
BIN_DIR := bin

SEQ_SRC := $(SRC_DIR)/hashjoin_seq.cpp
PAR_SRC := $(SRC_DIR)/hashjoin_par.cpp

SEQ_BIN := $(BIN_DIR)/hashjoin_seq
PAR_BIN := $(BIN_DIR)/hashjoin_par

.PHONY: all seq par clean run-small run-strong

all: seq par

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

seq: $(SEQ_BIN)

par: $(PAR_BIN)

$(SEQ_BIN): $(SEQ_SRC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(SEQ_SRC) -o $(SEQ_BIN)

$(PAR_BIN): $(PAR_SRC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(THREAD_FLAGS) $(PAR_SRC) -o $(PAR_BIN)

run-small: all
	./$(SEQ_BIN) -nr 5 -ns 8 -seed 13 -max-key 8 -p 4
	./$(PAR_BIN) -nr 5 -ns 8 -seed 13 -max-key 8 -p 4 -t 2

run-strong: all
	./$(SEQ_BIN) -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256
	./$(PAR_BIN) -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 1
	./$(PAR_BIN) -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 2
	./$(PAR_BIN) -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 4
	./$(PAR_BIN) -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 8

clean:
	rm -rf $(BIN_DIR)
