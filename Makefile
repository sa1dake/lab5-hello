# SPDX-License-Identifier: GPL-2.0
ifneq ($(KERNELRELEASE),)
# Kbuild part: read by the kernel build system
ccflags-y := -I$(src)/inc
obj-m := hello1.o hello2.o
else
# Normal part: run by the user
KDIR ?= $(HOME)/repos/linux-stable

default:
	$(MAKE) -C $(KDIR) M=$$PWD modules

clean:
	$(MAKE) -C $(KDIR) M=$$PWD clean

checkpatch:
	$(KDIR)/scripts/checkpatch.pl -f hello1.c hello2.c inc/hello1.h
endif
