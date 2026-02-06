PROGRAM := bleserve

# 递归收集所有源码
SOURCES := $(shell find . -name "*.c")
OBJS    := $(patsubst %.c,%.o,$(SOURCES))

# 自动收集所有子目录作为头文件搜索路径
INCLUDES := $(shell find . -type d)
CFLAGS  += $(patsubst %,-I%,$(INCLUDES)) $(CXXFLAGS)

.PHONY: all clean

all: $(PROGRAM)

$(PROGRAM): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS) $(LIBS)

%.o: %.c
	$(CC) -c $< -o $@ $(CFLAGS) $(INS)

clean:
	rm -f $(OBJS) $(PROGRAM)
