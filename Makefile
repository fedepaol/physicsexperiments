CC = g++
CFLAGS = -Wall -Wextra -O2
LIBS = -lSDL2 -lbox2d -lm

TARGET = ball_simulator
SRC = ball_simulator.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LIBS)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
