#
# led Makefile
# 
# 2016-8-22 
#

CFLAGS += -Wall -Werror 
LDFLAGS = -losapi -luci -ljson-c -liw -lssl -lcrypto -lcurl

# led program executables. 
LED_NAME = led
LED_OBJS += led.o

# led program executables. 
#LEDCLI_NAME = ledcli
#LEDCLI_OBJS += ledcli.o

.PHONY: clean

#all: $(LED_NAME) $(LEDCLI_NAME)
all: $(LED_NAME)

$(LED_NAME): $(LED_OBJS)
	$(CC) $(LED_OBJS) $(LDFLAGS) -o $(LED_NAME)

#$(LEDCLI_NAME): $(LEDCLI_OBJS)
#	$(CC) $(LEDCLI_OBJS) $(LDFLAGS) -o $(LEDCLI_NAME)

%.o: %.c
	$(CC) -c $^ $(CFLAGS) $(INS)

clean:
#	rm *.o $(LED_NAME) $(LEDCLI_NAME) -f
	rm *.o $(LED_NAME) -f
