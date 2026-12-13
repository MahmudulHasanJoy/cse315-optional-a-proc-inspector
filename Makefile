# Optional Problem A: Linux Kernel /proc Process Inspector Module
# Build: make
# Clean: make clean

obj-m += proc_inspector.o

KDIR := /lib/modules/$(shell uname -r)/build
PWD  := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean