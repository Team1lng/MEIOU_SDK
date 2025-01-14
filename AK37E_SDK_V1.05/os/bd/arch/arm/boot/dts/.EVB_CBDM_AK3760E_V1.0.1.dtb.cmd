cmd_arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1.dtb := mkdir -p arch/arm/boot/dts/ ; arm-anykav500-linux-uclibcgnueabi-gcc -E -Wp,-MD,arch/arm/boot/dts/.EVB_CBDM_AK3760E_V1.0.1.dtb.d.pre.tmp -nostdinc -I/home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts -I/home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/include -I/home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/drivers/of/testcase-data -undef -D__DTS__ -x assembler-with-cpp -o arch/arm/boot/dts/.EVB_CBDM_AK3760E_V1.0.1.dtb.dts.tmp /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1.dts ; ./scripts/dtc/dtc -O dtb -o arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1.dtb -b 0 -i /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/  -d arch/arm/boot/dts/.EVB_CBDM_AK3760E_V1.0.1.dtb.d.dtc.tmp arch/arm/boot/dts/.EVB_CBDM_AK3760E_V1.0.1.dtb.dts.tmp ; cat arch/arm/boot/dts/.EVB_CBDM_AK3760E_V1.0.1.dtb.d.pre.tmp arch/arm/boot/dts/.EVB_CBDM_AK3760E_V1.0.1.dtb.d.dtc.tmp > arch/arm/boot/dts/.EVB_CBDM_AK3760E_V1.0.1.dtb.d

source_arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1.dtb := /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1.dts

deps_arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1.dtb := \
  /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/anycloud_ak37e.dtsi \
  /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/anycloud_ak37e_common.dtsi \
  /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/include/dt-bindings/gpio/gpio.h \
  /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/include/dt-bindings/clock/ak37e-clock.h \
  /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/anycloud_ak37e_pinctrl.dtsi \
  /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/include/dt-bindings/pinctrl/ak_37e_pinctrl.h \
  /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/anycloud_norflash.dtsi \
  /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/anycloud_nandflash.dtsi \
  /home/share/two_wire_project/MEIOU/SDK/AK37E_SDK_V1.05/os/kernel/arch/arm/boot/dts/anycloud_lcd.dtsi \

arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1.dtb: $(deps_arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1.dtb)

$(deps_arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1.dtb):
