################################################################################
# Main Makefile for 3881 linux
# History
# Author     Date          Version
# hisilion   2020-3-29     V1.0
################################################################################
KDIR=/home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/bd/
HISILICON_PLATFORM?=

CURDIR := $(shell if [ "$$PWD" != "" ]; then echo $$PWD; else pwd; fi)
SYSDIR ?= $(CURDIR)
PRJ_ROOT=$(CURDIR)
COMPLIE_ROOT := $(CURDIR)
WIFI_DRIVER_DIR=$(PRJ_ROOT)/driver

export PRJ_ROOT
export SYSDIR
export WIFI_DRIVER_DIR
export COMPLIE_ROOT

MAKE = make

TAGETS_BUILD :=
TAGETS_CLEAN :=

.PHONY: all linux_driver tools sample clean_prepare clean linux_driver_clean

all: linux_driver sample

clean:clean_prepare linux_driver_clean sample_clean tools_clean

clean_prepare:
	$(RM) -rf $(SYSDIR)/build/build_tmp
	$(RM) -rf $(SYSDIR)/output

linux_driver:
	make -C ${WIFI_DRIVER_DIR} WIFI_DRIVER_DIR=${WIFI_DRIVER_DIR} CROSS_COMPILE=arm-anykav500-linux-uclibcgnueabi- HISILICON_PLATFORM=$(HISILICON_PLATFORM) KDIR=${KDIR} clean; \
	make -C ${WIFI_DRIVER_DIR} WIFI_DRIVER_DIR=${WIFI_DRIVER_DIR} CROSS_COMPILE=arm-anykav500-linux-uclibcgnueabi- HISILICON_PLATFORM=$(HISILICON_PLATFORM) KDIR=${KDIR} -j16

sample:
	$(MAKE) -C app/demo_linux HISILICON_PLATFORM=$(HISILICON_PLATFORM) all

tools:
	$(MAKE) -C components/linux HISILICON_PLATFORM=$(HISILICON_PLATFORM) tools

sample_clean:
	$(MAKE) -C app/demo_linux HISILICON_PLATFORM=$(HISILICON_PLATFORM) clean

linux_driver_clean:
	$(MAKE) -C ${WIFI_DRIVER_DIR} WIFI_DRIVER_DIR=${WIFI_DRIVER_DIR} CROSS_COMPILE=arm-anykav500-linux-uclibcgnueabi-  HISILICON_PLATFORM=$(HISILICON_PLATFORM) KDIR=${KDIR} clean

tools_clean:
	$(MAKE) -C components/linux HISILICON_PLATFORM=$(HISILICON_PLATFORM) clean
