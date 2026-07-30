CXX = g++
MPICXX = mpic++
CXXFLAGS = -std=c++17 -O3

SRC_DIR = src
BIN_DIR = bin

all: $(BIN_DIR)/hashjoin_seq $(BIN_DIR)/hashjoin_mpi

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(BIN_DIR)/hashjoin_seq: $(SRC_DIR)/hashjoin_seq.cpp | $(BIN_DIR)
	$(CXX) $(SRC_DIR)/hashjoin_seq.cpp $(CXXFLAGS) -o $(BIN_DIR)/hashjoin_seq

$(BIN_DIR)/hashjoin_mpi: $(SRC_DIR)/hashjoin_mpi.cpp | $(BIN_DIR)
	$(MPICXX) $(SRC_DIR)/hashjoin_mpi.cpp $(CXXFLAGS) -o $(BIN_DIR)/hashjoin_mpi

clean:
	rm -f $(BIN_DIR)/hashjoin_seq $(BIN_DIR)/hashjoin_mpi
