CC = g++
all: calculator
addition: calculator.cpp
	$(CC) calculator.cpp -o calculator
clean:
	rm -rf calculator