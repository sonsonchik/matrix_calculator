CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET_APP = matrix_app
TARGET_TEST = test_app
SRC_DIR = src

all: $(TARGET_APP) $(TARGET_TEST)

$(TARGET_APP): $(SRC_DIR)/main.cpp $(SRC_DIR)/matrix.cpp $(SRC_DIR)/matrix.h
	$(CXX) $(CXXFLAGS) -o $(TARGET_APP) $(SRC_DIR)/main.cpp $(SRC_DIR)/matrix.cpp

$(TARGET_TEST): $(SRC_DIR)/test.cpp $(SRC_DIR)/matrix.cpp $(SRC_DIR)/matrix.h
	$(CXX) $(CXXFLAGS) -o $(TARGET_TEST) $(SRC_DIR)/test.cpp $(SRC_DIR)/matrix.cpp

run: $(TARGET_APP)
	./$(TARGET_APP)

test: $(TARGET_TEST)
	./$(TARGET_TEST)

clean:
	rm -f $(TARGET_APP) $(TARGET_TEST)

.PHONY: all run test clean