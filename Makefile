CC      := gcc
CFLAGS  := -Wall -Wextra -pedantic -std=c11
AR      := ar
ARFLAGS := rcs

BIN     := txt2gtxt.exe
LIB     := libgtxt.a
OBJS    := main.o

.PHONY: all clean debug

all: CFLAGS += -O3 -s
all: $(BIN)

debug: CFLAGS += -g -O0
debug: $(BIN)

$(BIN): $(OBJS) $(LIB)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LIB)

$(LIB): libgtxt.o
	$(AR) $(ARFLAGS) $@ $^

main.o: main.c libgtxt.h

libgtxt.o: libgtxt.c libgtxt.h

clean:
	$(RM) $(BIN) $(OBJS) libgtxt.o $(LIB)
