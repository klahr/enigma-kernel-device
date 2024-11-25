obj-m += enigma_driver.o
enigma_driver-objs := driver.o enigma.o

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules ARCH=$(shell uname -m)

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean ARCH=$(shell uname -m)

install: all
	sudo rmmod enigma_driver || true
	sudo insmod enigma_driver.ko
	sudo chmod 666 /dev/enigma

uninstall:
	sudo rmmod enigma_driver
