#!/bin/bash
###
 # @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 # @Date: 2023-07-07 08:07:27
 # @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 # @LastEditTime: 2024-09-15 17:13:10
 # @FilePath: /AK39EV33X_SDK_V1.04/auto_build.sh
 # @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
### 

#选择编译型号
SelectCompiledModel()
{

    echo "What is your Compile Model?"
    select Model in "2CD-ME2K-M" "Other"; 
        do echo "You have selected $Model"
        break
    done
}

# 选择wifi型号
SelectWifiModel()
{
    CONFIG_MK="config.mk"

    echo "Please select wifi model?"
    select Wifi in "NO_WIFI" "atbm6031" "atbm6032" "rtl8188ftv" "rtl8189ftv" "ssv6x5x"; 
        do echo "You have selected $Wifi"
        break
    done
    

    if [ "$Wifi" = "NO_WIFI" ]; then
        sed -i 's/^WIFI_TYPE.*/WIFI_TYPE    =NO_WIFI/' $CONFIG_MK
    else
        sed -i 's/^WIFI_TYPE.*/WIFI_TYPE    ='"${Wifi}"'/' $CONFIG_MK
    fi

    
}


#编译功能配置
CompiledFunctionConfig()
{
    DTS="os/kernel/arch/arm/boot/dts/C500_SQ38_AK3918EV330_GC2063_MIPI_V1.0.0.dts"

    pwd_dir=$(dirname $0)

    if [ "$Model" = "2CD-ME2K-M" ]; then
        RFID_PIN=33
    else
        RFID_PIN=0
    fi
    
    sed -i -e "s/^.*#define RFID_PIN.*/#define RFID_PIN $RFID_PIN /" $DTS

    SelectWifiModel

}

# 编译模块
SelectCompiledModules()
{
    cd os
    echo -n "Compiled Uboot $CompiledUboot? [y/n]"
    read -n 2 CompiledUboot
    if [ "$CompiledUboot" = "y" ]; then
        # ./build_uboot.sh -c
        ./build_uboot.sh 
        if test $? -ne 0 ; then
            echo "Uboot build failed!"
            cd -
            exit
        fi
    fi

    echo -n "Compiled Kernel $CompiledKernel? [y/n]"
    read -n 2 CompiledKernel
    if [ "$CompiledKernel" = "y" ]; then
        # ./build_kernel.sh  -c
        ./build_kernel.sh 
        if test $? -ne 0 ; then
            echo "Kernel build failed!"
            cd -
            exit
        fi
        # 制作文件系统
        cd -
        ./make_image.sh
        cd -
    fi
    cd -

}

clear
SelectCompiledModel
CompiledFunctionConfig
SelectCompiledModules

