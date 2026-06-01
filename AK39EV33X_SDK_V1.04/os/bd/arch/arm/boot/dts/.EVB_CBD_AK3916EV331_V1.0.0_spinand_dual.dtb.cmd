cmd_arch/arm/boot/dts/EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb := mkdir -p arch/arm/boot/dts/ ; /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/../compilat_tool/arm-anykav500-linux-uclibcgnueabi/bin/arm-anykav500-linux-uclibcgnueabi-gcc -E -Wp,-MD,arch/arm/boot/dts/.EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb.d.pre.tmp -nostdinc -I/home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts -I/home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/include -I/home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/drivers/of/testcase-data -undef -D__DTS__ -x assembler-with-cpp -o arch/arm/boot/dts/.EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb.dts.tmp /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dts ; ./scripts/dtc/dtc -O dtb -o arch/arm/boot/dts/EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb -b 0 -i /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/  -d arch/arm/boot/dts/.EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb.d.dtc.tmp arch/arm/boot/dts/.EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb.dts.tmp ; cat arch/arm/boot/dts/.EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb.d.pre.tmp arch/arm/boot/dts/.EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb.d.dtc.tmp > arch/arm/boot/dts/.EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb.d

source_arch/arm/boot/dts/EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb := /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dts

deps_arch/arm/boot/dts/EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb := \
  /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/anycloud_ak39ev331.dtsi \
  /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/anycloud_ak39ev330_common.dtsi \
  /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/include/dt-bindings/gpio/gpio.h \
  /home/leo/workspace/MEIOU/SDK/AK39EV33X_SDK_V1.04/os/kernel/arch/arm/boot/dts/anycloud_ak39ev330_nandflash0.dtsi \

arch/arm/boot/dts/EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb: $(deps_arch/arm/boot/dts/EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb)

$(deps_arch/arm/boot/dts/EVB_CBD_AK3916EV331_V1.0.0_spinand_dual.dtb):
