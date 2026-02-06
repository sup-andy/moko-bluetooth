#
# Makefile for the GoAhead web server reference source base
#  for the uClinux OS
#
# Copyright (c) GoAhead Software, Inc. 1995-2000
#
# $Id: Makefile,v 1.67 2010-03-31 13:05:57 chhung Exp $
#


CC=gcc
WFLAGS=-Wall
CFLAGS= -Wall -g3 -gdwarf-2 -O0
CFLAGS += -DWEBS -DUEMF -DOS="LINUX" -DLINUX $(UMSW) $(DASW) $(SSLSW) $(IFMODSW)
INCLUDES=-Iinclude
LIBNAME=goahead

all: $(LIBNAME)

LIBNL_OBJ = asp.o balloc.o base64.o cgi.o default.o  \
			ejlex.o ejparse.o form.o \
			h.o handler.o mime.o misc.o page.o \
			ringq.o rom.o \
			sock.o sockGen.o\
			security.o sym.o uemf.o url.o value.o \
			md5c.o um.o umui.o websda.o emfdb.o \
			webrom.o webs.o websuemf.o \
			wireless.o network.o\
			management.o  systatus.o goahead.o\
			ntp.o util_common.o saveconfig.o services.o

$(LIBNAME): $(LIBNL_OBJ)
	$(CC) -s -o $@ $^ $(LIBS)


%.o: %.c
	#$(CC) $(WFLAGS) -c -o $@ $(INCLUDES) $(CFLAGS) $<
	$(CC) -c $< $(INCLUDES) -o $@ $(CFLAGS)
#gcc -Wall -c -o 目标文件 -Iinclude -O2 第一个依赖的文件因为%.c是与%.o的一个名字相同的源文件，


#gcc -o gohead 所有依赖文件
