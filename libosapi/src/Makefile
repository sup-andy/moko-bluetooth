#
# osapi Makefile
# 
# 2019-3-6 
#

CFLAGS += -Wall -fPIC -g3 -gdwarf-2 -O0
CFLAGS += -I./include

LIBS += -lm
LIBS += -lcrypt -lpthread -lssl -lcrypto -lcurl

OBJS += common/common.o
OBJS += uci/uci_cmd.o
OBJS += json/json_api.o
OBJS += wifi/wifi.o
OBJS += iface/iface.o
OBJS += system/system.o
OBJS += dbg/dbg.o
OBJS += msg/msg.o
OBJS += shm/shm.o
#OBJS += beacon/beacon.o
OBJS += hash/hash.o
OBJS += serve/serve.o

all: libosapi.so

libosapi.so: $(OBJS)
	$(CC) $(OBJS) -shared -o -fPIC -o libosapi.so $(LIBS)
		
%.o: .%.depend
.%.depend: %.c
	$(CC) $(CFLAGS) -M $< > $@

