CXX = g++
CXXFLAGS = -std=c++17 -O3

SRC_DIR = src
BIN_DIR = bin

all: $(BIN_DIR)/hashjoin_seq $(BIN_DIR)/hashjoin_par $(BIN_DIR)/hashjoin_omp_loop $(BIN_DIR)/hashjoin_omp_task

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(BIN_DIR)/hashjoin_seq: $(SRC_DIR)/hashjoin_seq.cpp | $(BIN_DIR)
	$(CXX) $(SRC_DIR)/hashjoin_seq.cpp $(CXXFLAGS) -o $(BIN_DIR)/hashjoin_seq

$(BIN_DIR)/hashjoin_par: $(SRC_DIR)/hashjoin_par.cpp | $(BIN_DIR)
	$(CXX) $(SRC_DIR)/hashjoin_par.cpp $(CXXFLAGS) -pthread -o $(BIN_DIR)/hashjoin_par

$(BIN_DIR)/hashjoin_omp_loop: $(SRC_DIR)/hashjoin_omp_loop.cpp | $(BIN_DIR)
	$(CXX) $(SRC_DIR)/hashjoin_omp_loop.cpp $(CXXFLAGS) -fopenmp -o $(BIN_DIR)/hashjoin_omp_loop

$(BIN_DIR)/hashjoin_omp_task: $(SRC_DIR)/hashjoin_omp_task.cpp | $(BIN_DIR)
	$(CXX) $(SRC_DIR)/hashjoin_omp_task.cpp $(CXXFLAGS) -fopenmp -o $(BIN_DIR)/hashjoin_omp_task

clean:
	rm -f $(BIN_DIR)/hashjoin_seq \
	      $(BIN_DIR)/hashjoin_par \
	      $(BIN_DIR)/hashjoin_omp_loop \
	      $(BIN_DIR)/hashjoin_omp_task
