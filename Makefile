ifneq ($(KERNELRELEASE),)
obj-m := hello.o
ccflags-y += -g
else

KDIR := /lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- modules
	cp hello.ko hello.ko.unstripped
	arm-linux-gnueabihf-strip -g hello.ko

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- clean
	rm -f hello.ko.unstripped

endif
