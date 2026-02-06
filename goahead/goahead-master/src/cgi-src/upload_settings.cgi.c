#include <unistd.h>	
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <linux/reboot.h>


#include "upload_msg.h"

#define cprintf(fmt, args...) do { \
	FILE *fp = fopen("/dev/console", "w"); \
	if (fp) { \
		fprintf(fp, fmt , ## args); \
		fclose(fp); \
	} \
} while (0)

#define US_DEBUG 1 

#ifdef US_DEBUG
#define uprintf(fmt, args...) cprintf("(%s:%d)=> " fmt, __FUNCTION__, __LINE__, ## args)
#else
#define uprintf(fmt, args...)
#endif /* DEBUG */


#define RFC_ERROR "RFC1867 ...."
#define REFRESH_TIMEOUT		"80000"		/* Modiy by zhengshan at 20110301 60000 = 60 secs*/

int main (int argc, char *argv[])
{
    
}

