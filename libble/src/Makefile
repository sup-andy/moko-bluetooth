#CFLAGS += -Wall -fPIC -g3 -gdwarf-2 -O2
CFLAGS += -Wall -fPIC
CFLAGS += -I./include

LIBS += -lpthread -lssl -lcrypto

# 搜索 driver 和 sys_lib 下的所有 .c 文件
OBJS := $(patsubst %.c,%.o,$(wildcard driver/*.c sys_lib/*.c))

all: libble.so

libble.so: $(OBJS)
	$(CC) $(OBJS) -shared -o libble.so $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) libble.so
