#
# product Makefile
# 
# 2016-8-22 
#

CFLAGS += -Wall -Werror 
LDFLAGS = -losapi -luci -ljson-c -liw

# product program executables. 
PRODUCT_NAME = product
PRODUCT_OBJS += product.o


all: $(PRODUCT_NAME)

$(PRODUCT_NAME): $(PRODUCT_OBJS)
	$(CC) $(PRODUCT_OBJS) $(LDFLAGS) -o $(PRODUCT_NAME)

%.o: %.c
	$(CC) -c $^ $(CFLAGS) $(INS)

clean:
	rm *.o $(PRODUCT_NAME) -f
