CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -std=c99
TARGET  = snake

# ─── Detectare OS ─────────────────────────────────────────────────────────────
UNAME := $(shell uname 2>/dev/null || echo Windows)

ifeq ($(UNAME), Linux)
    LIBS = -lraylib -lm -lpthread -ldl -lrt -lX11
    RM   = rm -f
endif

ifeq ($(UNAME), Darwin)
    LIBS = -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
    RM   = rm -f
endif

ifeq ($(OS), Windows_NT)
    LIBS   = -lraylib -lopengl32 -lgdi32 -lwinmm
    TARGET = snake.exe
    RM     = del /Q
endif

SRCS = main.c snake.c
OBJS = $(SRCS:.c=.o)

# ─── Reguli ──────────────────────────────────────────────────────────────────
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

%.o: %.c snake.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(TARGET)

.PHONY: all clean
