dir_y :=
dir_y += ts_gsl
dir_y += ts_icnt

INSTALL := 
#KSRC := $(shell pwd)/../bd
export KSRC
export INSTALL

all:
	@for i in $(dir_y); \
	do \
		$(MAKE) -C $$i; \
		if [ $$? -ne 0 ];then exit 1; fi \
	done

strip:
	@for i in $(dir_y); \
	do \
		$(MAKE) -C $$i strip; \
	done

clean:
	@for i in $(dir_y); \
	do \
		$(MAKE) -C $$i clean; \
	done

install:
	@rm -rf $(INSTALL)
	@mkdir $(INSTALL)
	@find . -name *.ko | xargs -i cp {} $(INSTALL)

help:
	@echo "Compile :"
	@echo "    --KSRC : Kernel Build Directory(Only Support Absolute Path)"
	@echo "    --examples : "
	@echo "           make KSRC=/home/test/linux/bd"
	@echo "Install :"
	@echo "    --INSTALL : Modules Intall Directory(Only Support Absolute Path)"
	@echo "    --examples : "
	@echo "           make install INSTALL=/home/test/linux/modules"

.PHONY: all clean help
