.EXPORT_ALL_VARIABLES:

DIRS = src src/cgi-src

all:
	for i in $(DIRS) ; do make -C $$i $@ || exit $?; done


clean:
	for i in $(DIRS) ; do make -C $$i clean ; done

