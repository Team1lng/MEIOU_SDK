cmd_arch/arm/boot/compressed/piggy.xzkern.o := arm-anykav500-linux-uclibcgnueabi-gcc -Wp,-MD,arch/arm/boot/compressed/.piggy.xzkern.o.d  -nostdinc -isystem /opt/arm-anykav500-linux-uclibcgnueabi/bin/../lib/gcc/arm-anykav500-linux-uclibcgnueabi/4.9.4/include -I/home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/include -Iarch/arm/include/generated/uapi -Iarch/arm/include/generated  -I/home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/include -Iinclude -I/home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/include/uapi -Iarch/arm/include/generated/uapi -I/home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/include/uapi -Iinclude/generated/uapi -include /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/include/linux/kconfig.h -D__KERNEL__ -mlittle-endian   -I/home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/mach-anycloud/include -D__ASSEMBLY__ -fno-PIE -mabi=aapcs-linux -mno-thumb-interwork -mfpu=vfp -marm -D__LINUX_ARM_ARCH__=5 -march=armv5te -mtune=arm9tdmi -include asm/unified.h -msoft-float -DCC_HAVE_ASM_GOTO -DZIMAGE   -c -o arch/arm/boot/compressed/piggy.xzkern.o /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/compressed/piggy.xzkern.S

source_arch/arm/boot/compressed/piggy.xzkern.o := /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/compressed/piggy.xzkern.S

deps_arch/arm/boot/compressed/piggy.xzkern.o := \
  /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/include/asm/unified.h \
    $(wildcard include/config/arm/asm/unified.h) \
    $(wildcard include/config/cpu/v7m.h) \
    $(wildcard include/config/thumb2/kernel.h) \

arch/arm/boot/compressed/piggy.xzkern.o: $(deps_arch/arm/boot/compressed/piggy.xzkern.o)

$(deps_arch/arm/boot/compressed/piggy.xzkern.o):
