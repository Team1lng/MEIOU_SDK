clear;
make clean;
###
 # @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 # @Date: 2023-11-11 17:24:33
 # @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 # @LastEditTime: 2024-06-05 08:00:53
 # @FilePath: /AK39EV33X_SDK_V1.04/os/driver_src/simulate_i2cdrv/build.sh
 # @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
### 
make
# arm-anykav500-linux-uclibcgnueabi-gcc Rc522_demo.c -o Rc522_demo
cp -rf 74HC595D.ko ../../../rootfs/rootfs/usr/modules