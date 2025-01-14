#!/bin/sh
###
 # @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 # @Date: 2023-07-07 08:06:43
 # @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 # @LastEditTime: 2024-04-15 16:05:58
 # @FilePath: /AK39EV33X_SDK_V1.04/rootfs/create_squashfs.sh
 # @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
### 

#	第一个参数指定要打包目录
#	第二个参数指定输出文件名
#	第三个参数指定打包方式
mkdir -p tmpfs
cp -af rootfs/* tmpfs
rm -rf tmpfs/usr/* tmpfs/etc/config/* tmpfs/app/* tmpfs/daemon/* 

./mksquashfs tmpfs/ root.sqsh4 -noappend -comp xz
./mksquashfs rootfs/usr usr.sqsh4 -noappend -comp xz
./mksquashfs rootfs/app app.sqsh4 -noappend -comp xz
./mksquashfs rootfs/daemon daemon.sqsh4 -noappend -comp xz

rm -rf tmpfs
