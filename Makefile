CC      = gcc
CFLAGS  = -Wall -std=c11
LIBS    = -lraylib -lopengl32 -lgdi32 -lwinmm
SRC     = src/main.c src/game.c src/snake.c src/food.c src/serial.c
TARGET  = snake

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

run: all
	./$(TARGET) COM3

clean:
	rm -f $(TARGET).exe $(TARGET)
