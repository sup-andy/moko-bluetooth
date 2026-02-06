PROGRAM := bletools

SOURCES := $(wildcard *.c)                 
OBJS    := $(patsubst %.c,%.o,$(SOURCES))  

#CFLAGS  := -Wall -O2

.PHONY: all clean

all: $(PROGRAM)

$(PROGRAM): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) $(INS) -c $< -o $@

clean:
	rm -f *.o $(PROGRAM)
