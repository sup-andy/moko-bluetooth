#
# Makefile for the GoAhead web server reference source base
#  for the uClinux OS
#
# Copyright (c) GoAhead Software, Inc. 1995-2000
#
# $Id: Makefile,v 1.29 2009-12-14 03:45:48 winfred Exp $
#

-include $(LINUX_CONFIG)
-include $(CONFIG_CONFIG)
-include $(BUSYBOX_CONFIG)
-include $(ARCH_CONFIG)
-include $(MODULES_CONFIG)

CFLAGS += -DUPGRADE_COMPATIBLE

ZLIB_H = $(STAGING_DIR)/usr/include

#
#  As you can see, RRDTool(traffic graphic) is obsoleted.
#
UPLOAD_CGI = upload.cgi 
UPLOAD_FILE_CGI = upload_file.cgi 
FTP_UPLOAD_CGI = ftp_upgrade.cgi
UPLOAD_BOOTLOADER_CGI = upload_bootloader.cgi
UPLOAD_SETTINGS = upload_settings.cgi
USB_UPGRADE_CGI = usb_upgrade.cgi
UPLOAD_USB_CGI = upload_usb.cgi
#UPLOAD_CA_CLIENT_CERT_CGI = upload_caclcert.cgi
#UPLOAD_KEY_CERT_CGI = upload_keycert.cgi
#UPLOAD_WAPI_AS_CERT_CGI = upload_wapi_as_cert.cgi
#UPLOAD_WAPI_USER_CERT_CGI = upload_wapi_user_cert.cgi

ALL_EXE = $(UPLOAD_CGI) $(FTP_UPLOAD_CGI) $(UPLOAD_BOOTLOADER_CGI) $(UPLOAD_SETTINGS) $(UPLOAD_FILE_CGI)
ALL_EXE += $(USB_UPGRADE_CGI)
ALL_EXE += $(UPLOAD_USB_CGI)


all:	$(ALL_EXE)

$(UPLOAD_FILE_CGI): crc32.o upload_msg.o upload_file.cgi.o
	$(CC) $(CFLAGS) $(LDLIBS) crc32.o upload_file.cgi.o upload_msg.o -o $@
	$(STRIP) --remove-section=.note --remove-section=.comment $@
$(UPLOAD_CGI): crc32.o upload_msg.o upload.cgi.o
	$(CC) $(CFLAGS) $(LDLIBS) crc32.o upload.cgi.o upload_msg.o -o $@
	$(STRIP) --remove-section=.note --remove-section=.comment $@

$(FTP_UPLOAD_CGI): ftp_upgrade.cgi.o crc32.o upload_msg.o
	$(CC) $(CFLAGS) $(LDLIBS) crc32.o ftp_upgrade.cgi.o upload_msg.o -o $@
	$(STRIP) --remove-section=.note --remove-section=.comment $@

$(UPLOAD_BOOTLOADER_CGI): upload_bootloader.cgi.o upload_msg.o 
	$(CC) $(CFLAGS) $(LDLIBS) upload_bootloader.cgi.o upload_msg.o  -o $@
	$(STRIP) --remove-section=.note --remove-section=.comment $@

$(UPLOAD_SETTINGS): upload_settings.cgi.o upload_msg.o
	$(CC) $(CFLAGS) $(LDLIBS) upload_settings.cgi.o upload_msg.o -o $@
	$(STRIP) --remove-section=.note --remove-section=.comment $@

$(USB_UPGRADE_CGI): usb_upgrade.cgi.o crc32.o
	$(CC) $(CFLAGS) crc32.o usb_upgrade.cgi.o -o $@
	$(STRIP) --remove-section=.note --remove-section=.comment $@

$(UPLOAD_USB_CGI): upload_usb.cgi.o 
	$(CC) $(CFLAGS)  upload_usb.cgi.o -o $@ 
	$(STRIP) --remove-section=.note --remove-section=.comment $@

	
clean:
	#rm -f $(ALL_EXE) $(ARCH) $(USB_UPGRADE_CGI) $(UPLOAD_CA_CLIENT_CERT_CGI) $(UPLOAD_KEY_CERT_CGI) $(UPLOAD_WAPI_AS_CERT_CGI) $(UPLOAD_WAPI_USER_CERT_CGI) *.o
	rm -f $(ALL_EXE) $(ARCH) *.o

#
#	Dependencies
#
upload_msg.o: upload_msg.c
	$(CC) $(CFLAGS) -DUPLOAD_FIRMWARE_SUPPORT -c upload_msg.c -o $@
	
upload.cgi.o: upload.cgi.c
	$(CC) $(CFLAGS) -DUPLOAD_FIRMWARE_SUPPORT -c upload.cgi.c -o $@
upload_file.cgi.o: upload_file.cgi.c
	$(CC) $(CFLAGS) -DUPLOAD_FIRMWARE_SUPPORT -c upload_file.cgi.c -o $@

ftp_upgrade.cgi.o: ftp_upgrade.cgi.c
	$(CC) $(CFLAGS) -DUPLOAD_FIRMWARE_SUPPORT -c ftp_upgrade.cgi.c -o $@

crc32.o: crc32.c
	$(CC) $(CFLAGS) -DUSE_HOSTCC -I$(ZLIB_H) -c crc32.c -o $@

upload_bootloader.cgi.o: upload.cgi.c
	$(CC) $(CFLAGS) -DUPLOAD_BOOTLOADER_SUPPORT -c upload.cgi.c -o $@

upload_settings.cgi.o: upload_settings.cgi.c
	$(CC) $(CFLAGS) -c upload_settings.cgi.c -o $@

usb_upgrade.cgi.o: usb_upgrade.cgi.c
	$(CC) $(CFLAGS) -c usb_upgrade.cgi.c -o $@

#rrdtool_cgiwrapper.o: rrdtool_cgiwrapper.c
#	$(CC) -c rrdtool_cgiwrapper.c -o $@
#
#cpu_mem_updater.o: cpu_mem_updater.c
#	$(CC) -c cpu_mem_updater.c -o $@
#
#network_updater.o: network_updater.c
#	$(CC) -c network_updater.c -o $@

