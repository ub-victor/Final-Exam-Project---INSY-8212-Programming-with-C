CC = gcc
CFLAGS = `pkg-config --cflags gtk+-3.0` -g -Wall -Wextra -std=c11 -Wno-deprecated-declarations -Wno-format-truncation
LDFLAGS = `pkg-config --libs gtk+-3.0`
TARGET = restaurant_system

# With sample data (uncomment init.c):
# SRC = src/main.c src/menu.c src/order.c src/billing.c src/callbacks.c src/init.c

# Without sample data (fully dynamic):
SRC = src/main.c src/menu.c src/order.c src/billing.c src/callbacks.c

# Create data directory if it doesn't exist
DATA_DIR = data

all: $(TARGET) | $(DATA_DIR)

$(DATA_DIR):
	mkdir -p $(DATA_DIR)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)
	@echo "✅ Build successful! Run ./$(TARGET) to start."

clean:
	rm -f $(TARGET) *.o
	rm -rf $(DATA_DIR)/*.dat

run: $(TARGET)
	./$(TARGET)

debug: $(TARGET)
	gdb ./$(TARGET)

reset: clean
	rm -rf $(DATA_DIR)
	@echo "✅ All data cleared. Next run will start with empty menu."

.PHONY: all clean run debug reset