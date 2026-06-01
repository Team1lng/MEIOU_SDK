cmd_arch/arm/boot/dts/C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb := mkdir -p arch/arm/boot/dts/ ; /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/../compilat_tool/arm-anykav500-linux-uclibcgnueabi/bin/arm-anykav500-linux-uclibcgnueabi-gcc -E -Wp,-MD,arch/arm/boot/dts/.C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb.d.pre.tmp -nostdinc -I/home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts -I/home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/include -I/home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/drivers/of/testcase-data -undef -D__DTS__ -x assembler-with-cpp -o arch/arm/boot/dts/.C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb.dts.tmp /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dts ; ./scripts/dtc/dtc -O dtb -o arch/arm/boot/dts/C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb -b 0 -i /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/  -d arch/arm/boot/dts/.C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb.d.dtc.tmp arch/arm/boot/dts/.C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb.dts.tmp ; cat arch/arm/boot/dts/.C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb.d.pre.tmp arch/arm/boot/dts/.C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb.d.dtc.tmp > arch/arm/boot/dts/.C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb.d

source_arch/arm/boot/dts/C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb := /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dts

deps_arch/arm/boot/dts/C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb := \
  /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/anycloud_ak39ev330.dtsi \
  /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/anycloud_ak39ev330_common.dtsi \
  /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/include/dt-bindings/gpio/gpio.h \
  /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/anycloud_ak39ev330_norflash.dtsi \

arch/arm/boot/dts/C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb: $(deps_arch/arm/boot/dts/C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb)

$(deps_arch/arm/boot/dts/C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dtb):
