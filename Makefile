
---

# ✅ `Makefile`

```makefile
CC = gcc
CFLAGS = -O2 -Wall
LDFLAGS = -lsctp

TARGET = fake_upstream
SRC = main.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)
