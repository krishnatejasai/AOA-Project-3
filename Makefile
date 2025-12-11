# Makefile for AOA Project 2

CXX = g++
CXXFLAGS = -std=c++17 -O3 -Wall -Wextra
BIN_DIR = bin
SRC_DIR = src
RESULTS_DIR = results

# Targets
all: $(BIN_DIR)/problem1 $(BIN_DIR)/problem2

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(RESULTS_DIR):
	mkdir -p $(RESULTS_DIR)

$(BIN_DIR)/problem1: $(SRC_DIR)/problem1_maxflow.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN_DIR)/problem2: $(SRC_DIR)/problem2_steiner.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

run: all | $(RESULTS_DIR)
	@echo "Running Problem 1..."
	@./$(BIN_DIR)/problem1 > $(RESULTS_DIR)/problem1_output.txt
	@echo "Extracting Problem 1 data..."
	@grep -E '^[0-9]+,' $(RESULTS_DIR)/problem1_output.txt > $(RESULTS_DIR)/problem1_data.csv || true
	@echo ""
	@echo "Running Problem 2..."
	@./$(BIN_DIR)/problem2 > $(RESULTS_DIR)/problem2_output.txt
	@echo "Extracting Problem 2 data..."
	@grep -E '^[0-9]+,' $(RESULTS_DIR)/problem2_output.txt > $(RESULTS_DIR)/problem2_data.csv || true
	@echo ""
	@echo "Experiments complete! Results saved in $(RESULTS_DIR)/"

plot: run
	@echo "Generating plots..."
	@cd scripts && python3 plot_results.py
	@echo "Plots generated!"

clean:
	rm -rf $(BIN_DIR) $(RESULTS_DIR)/*.csv $(RESULTS_DIR)/*.png

.PHONY: all run plot clean
