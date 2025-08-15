obj-m += enigma_driver.o
enigma_driver-objs := driver.o enigma.o

KDIR := /lib/modules/$(shell uname -r)/build
PWD  := $(shell pwd)

DEVICE_NAME := enigma
DEVNODE := /dev/$(DEVICE_NAME)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

reload:
	@if lsmod | grep -q '^enigma_driver'; then \
		echo "Unloading enigma_driver..."; \
		if ! sudo rmmod enigma_driver 2>/dev/null; then \
			echo "Module enigma_driver is busy. Close apps using $(DEVNODE) (try: sudo fuser -v $(DEVNODE))"; \
			exit 1; \
		fi; \
	fi

install: all reload
	@echo "Loading enigma_driver..."
	@if ! sudo insmod ./enigma_driver.ko 2>/dev/null; then \
		echo "insmod failed (already loaded?). Current state:"; \
		lsmod | grep '^enigma_driver' || true; \
		exit 1; \
	fi
	- sudo chmod 666 $(DEVNODE) 2>/dev/null || true

uninstall:
	- sudo rmmod enigma_driver 2>/dev/null || true
