/*************************************************************************
    > File Name: sim_idev.c
    > Author: gohi
    > Mail:
    > Created Time:
 ************************************************************************/
#include <linux/init.h>
#include <linux/module.h>
/* 平台设备头文件，包含平台设备注册注销等操作接口定义 */
#include <linux/platform_device.h>
#include <linux/uaccess.h> //  copy_to_user() & copy_from_user

#include <linux/of_gpio.h>
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/delay.h>
#include <linux/cdev.h>
#include "RC522.h"

#define RC522_RESET_ENABLE (gpio_set_value(rc522->reset_gpio, 1))
#define RC522_RESET_DISABLE (gpio_set_value(rc522->reset_gpio, 0))

typedef struct
{
    unsigned char sla_addr;
    unsigned char raw_addr;
    unsigned char data[4];
    unsigned char data_len;
} i2c_data;

/* RC522设备结构体 */
struct rc522_dev
{
    struct cdev cdev;      /* 字符设备 */
    dev_t devid;           /* 设备号 */
    struct class *class;   /* 类 */
    struct device *device; /* 设备 */
    int major;             /* 主设备号 */
    int minor;             /* 次设备号 */
    int reset_gpio;
    char addr;
};

struct rc522_dev *rc522; /* RC522设备 */
extern void I2C_Write(i2c_data *data);
extern void I2C_Read(i2c_data *data);

void WriteRawRC(unsigned char raw, unsigned char value)
{
    i2c_data data = {.sla_addr = rc522->addr, .raw_addr = raw, .data[0] = value};
    I2C_Write(&data);
}

void ReadRawRC(unsigned char raw, unsigned char *value)
{
    i2c_data data = {.sla_addr = rc522->addr, .raw_addr = raw, .data_len = 1};
    I2C_Read(&data);
    *value = data.data[0];
}

void SetBitMask(unsigned char reg, unsigned char mask)
{
    unsigned char tmp = 0x0;
    ReadRawRC(reg, &tmp);
    WriteRawRC(reg, tmp | mask); // set bit mask
}

void ClearBitMask(unsigned char reg, unsigned char mask)
{
    unsigned char tmp = 0x0;
    ReadRawRC(reg, &tmp);
    WriteRawRC(reg, tmp & ~mask); // clear bit mask
}

void PcdReset(void)
{
    RC522_RESET_ENABLE;
    mdelay(10);
    RC522_RESET_DISABLE;
    mdelay(10);
    RC522_RESET_ENABLE;

    WriteRawRC(CommandReg, PCD_RESETPHASE);
    mdelay(10);

    WriteRawRC(ModeReg, 0x3D);
    WriteRawRC(TReloadRegL, 30);
    WriteRawRC(TReloadRegH, 0);
    WriteRawRC(TModeReg, 0x8D);
    WriteRawRC(TPrescalerReg, 0x3E);
    WriteRawRC(TxAutoReg, 0x40);
}

void PcdAntennaOff(void)
{
    ClearBitMask(TxControlReg, 0x03);
}

void PcdAntennaOn(void)
{
    unsigned char i;
    ReadRawRC(TxControlReg, &i);
    if (!(i & 0x03))
    {
        SetBitMask(TxControlReg, 0x03);
    }
}

void M500PcdConfigISOType(unsigned char type)
{
    if (type == 'A')
    {
        ClearBitMask(Status2Reg, 0x08);
        WriteRawRC(ModeReg, 0x3D);   // 3F
        WriteRawRC(RxSelReg, 0x86);  // 84
        WriteRawRC(RFCfgReg, 0x7F);  // 4F
        WriteRawRC(TReloadRegL, 30); // tmoLength);// TReloadVal = 'h6a =tmoLength(dec)
        WriteRawRC(TReloadRegH, 0);
        WriteRawRC(TModeReg, 0x8D);
        WriteRawRC(TPrescalerReg, 0x3E);

        mdelay(10);
        PcdAntennaOn();
    }
}

/**
 * @brief  ：通过RC522和ISO14443卡通讯
 * @param  ：ucCommand：RC522命令字
 *          pInData：通过RC522发送到卡片的数据
 *          ucInLenByte：发送数据的字节长度
 *          pOutData：接收到的卡片返回数据
 *          pOutLenBit：返回数据的位长度
 * @retval ：状态值MI_OK，成功
 */
signed char PcdComMF522(unsigned char ucCommand, unsigned char *pInData, unsigned char ucInLenByte, unsigned char *pOutData, unsigned int *pOutLenBit)
{
    signed char cStatus = MI_ERR;
    unsigned char ucIrqEn = 0x00;
    unsigned char ucWaitFor = 0x00;
    unsigned char ucLastBits;
    unsigned char ucN;
    unsigned int ul;

    switch (ucCommand)
    {
    case PCD_AUTHENT:     // Mifare认证
        ucIrqEn = 0x12;   // 允许错误中断请求ErrIEn  允许空闲中断IdleIEn
        ucWaitFor = 0x10; // 认证寻卡等待时候 查询空闲中断标志位
        break;

    case PCD_TRANSCEIVE:  // 接收发送 发送接收
        ucIrqEn = 0x77;   // 允许TxIEn RxIEn IdleIEn LoAlertIEn ErrIEn TimerIEn
        ucWaitFor = 0x30; // 寻卡等待时候 查询接收中断标志位与 空闲中断标志位
        break;

    default:
        break;
    }

    WriteRawRC(ComIEnReg, ucIrqEn | 0x80); // IRqInv置位管脚IRQ与Status1Reg的IRq位的值相反
    ClearBitMask(ComIrqReg, 0x80);         // Set1该位清零时，CommIRqReg的屏蔽位清零
    WriteRawRC(CommandReg, PCD_IDLE);      // 写空闲命令
    SetBitMask(FIFOLevelReg, 0x80);        // 置位FlushBuffer清除内部FIFO的读和写指针以及ErrReg的BufferOvfl标志位被清除

    for (ul = 0; ul < ucInLenByte; ul++)
        WriteRawRC(FIFODataReg, pInData[ul]); // 写数据进FIFOdata

    WriteRawRC(CommandReg, ucCommand); // 写命令

    if (ucCommand == PCD_TRANSCEIVE)
        SetBitMask(BitFramingReg, 0x80); // StartSend置位启动数据发送 该位与收发命令使用时才有效

    ul = 1000; // 根据时钟频率调整，操作M1卡最大等待时间25ms

    do // 认证 与寻卡等待时间
    {
        ReadRawRC(ComIrqReg, &ucN); // 查询事件中断
        ul--;
    } while ((ul != 0) && (!(ucN & 0x01)) && (!(ucN & ucWaitFor))); // 退出条件i=0,定时器中断，与写空闲命令

    ClearBitMask(BitFramingReg, 0x80); // 清理允许StartSend位

    if (ul != 0)
    {
        unsigned char vol;
        ReadRawRC(ErrorReg, &vol);
        if (!(vol & 0x1B)) // 读错误标志寄存器BufferOfI CollErr ParityErr ProtocolErr
        {
            cStatus = MI_OK;

            if (ucN & ucIrqEn & 0x01) // 是否发生定时器中断
                cStatus = MI_NOTAGERR;

            if (ucCommand == PCD_TRANSCEIVE)
            {
                ReadRawRC(FIFOLevelReg, &ucN); // 读FIFO中保存的字节数

                ReadRawRC(ControlReg, &ucLastBits);
                ucLastBits = ucLastBits & 0x07; // 最后接收到得字节的有效位数

                if (ucLastBits)
                    *pOutLenBit = (ucN - 1) * 8 + ucLastBits; // N个字节数减去1（最后一个字节）+最后一位的位数 读取到的数据总位数
                else
                    *pOutLenBit = ucN * 8; // 最后接收到的字节整个字节有效

                if (ucN == 0)
                    ucN = 1;

                if (ucN > MAXRLEN)
                    ucN = MAXRLEN;

                for (ul = 0; ul < ucN; ul++)
                    ReadRawRC(FIFODataReg, &pOutData[ul]);
            }
        }
        else
            cStatus = MI_ERR;
    }

    SetBitMask(ControlReg, 0x80); // stop timer now
    WriteRawRC(CommandReg, PCD_IDLE);

    return cStatus;
}

/**
 * @brief  ：寻卡
 * @param  ucReq_code，寻卡方式
 *                      = 0x52：寻感应区内所有符合14443A标准的卡
 *                     = 0x26：寻未进入休眠状态的卡
 *         pTagType，卡片类型代码
 *                   = 0x4400：Mifare_UltraLight
 *                   = 0x0400：Mifare_One(S50)
 *                   = 0x0200：Mifare_One(S70)
 *                   = 0x0800：Mifare_Pro(X))
 *                   = 0x4403：Mifare_DESFire
 * @retval ：状态值MI_OK，成功
 */
signed char PcdRequest(unsigned char ucReq_code, unsigned char *pTagType)
{
    signed char cStatus;
    unsigned char ucComMF522Buf[MAXRLEN];
    unsigned int ulLen;

    ClearBitMask(Status2Reg, 0x08);  // 清理指示MIFARECyptol单元接通以及所有卡的数据通信被加密的情况
    WriteRawRC(BitFramingReg, 0x07); //	发送的最后一个字节的 七位
    SetBitMask(TxControlReg, 0x03);  // TX1,TX2管脚的输出信号传递经发送调制的13.56的能量载波信号

    ucComMF522Buf[0] = ucReq_code; // 存入寻卡方式
    /* PCD_TRANSCEIVE：发送并接收数据的命令，RC522向卡片发送寻卡命令，卡片返回卡的型号代码到ucComMF522Buf中 */
    cStatus = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 1, ucComMF522Buf, &ulLen); // 寻卡

    if ((cStatus == MI_OK) && (ulLen == 0x10)) // 寻卡成功返回卡类型
    {
        /* 接收卡片的型号代码 */
        *pTagType = ucComMF522Buf[0];
        *(pTagType + 1) = ucComMF522Buf[1];
    }

    return cStatus;
}

/*
 * 函数名：PcdAnticoll
 * 描述  ：防冲撞
 * 输入  ：pSnr，卡片序列号，4字节
 * 返回  : 状态值
 *         = MI_OK，成功
 * 调用  ：外部调用
 */
signed char PcdAnticoll(unsigned char *pSnr)
{
    signed char cStatus;
    unsigned char uc, ucSnr_check = 0;
    unsigned char ucComMF522Buf[MAXRLEN];
    unsigned int ulLen;

    ClearBitMask(Status2Reg, 0x08);  // 清MFCryptol On位 只有成功执行MFAuthent命令后，该位才能置位
    WriteRawRC(BitFramingReg, 0x00); // 清理寄存器 停止收发
    ClearBitMask(CollReg, 0x80);     // 清ValuesAfterColl所有接收的位在冲突后被清除

    ucComMF522Buf[0] = 0x93; // 卡片防冲突命令
    ucComMF522Buf[1] = 0x20;

    cStatus = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 2, ucComMF522Buf, &ulLen); // 与卡片通信

    if (cStatus == MI_OK) // 通信成功
    {
        for (uc = 0; uc < 4; uc++)
        {
            *(pSnr + uc) = ucComMF522Buf[uc]; // 读出UID
            ucSnr_check ^= ucComMF522Buf[uc];
        }
        if (ucSnr_check != ucComMF522Buf[uc])
            cStatus = MI_ERR;
    }
    SetBitMask(CollReg, 0x80);
    return cStatus;
}

/*
 * 函数名：CalulateCRC
 * 描述  ：用RC522计算CRC16
 * 输入  ：pIndata，计算CRC16的数组
 *         ucLen，计算CRC16的数组字节长度
 *         pOutData，存放计算结果存放的首地址
 * 返回  : 无
 * 调用  ：内部调用
 */
void CalulateCRC(unsigned char *pIndata, unsigned char ucLen, unsigned char *pOutData)
{
    unsigned char uc, ucN;

    ClearBitMask(DivIrqReg, 0x04);

    WriteRawRC(CommandReg, PCD_IDLE);

    SetBitMask(FIFOLevelReg, 0x80);

    for (uc = 0; uc < ucLen; uc++)
        WriteRawRC(FIFODataReg, *(pIndata + uc));

    WriteRawRC(CommandReg, PCD_CALCCRC);

    uc = 0xFF;

    do
    {
        ReadRawRC(DivIrqReg, &ucN);
        uc--;
    } while ((uc != 0) && !(ucN & 0x04));

    ReadRawRC(CRCResultRegL, &pOutData[0]);
    ReadRawRC(CRCResultRegM, &pOutData[1]);
}

/*
 * 函数名：PcdSelect
 * 描述  ：选定卡片
 * 输入  ：pSnr，卡片序列号，4字节
 * 返回  : 状态值
 *         = MI_OK，成功
 * 调用  ：外部调用
 */
char PcdSelect(unsigned char *pSnr)
{
    char ucN;
    unsigned char uc;
    unsigned char ucComMF522Buf[MAXRLEN];
    unsigned int ulLen;

    ucComMF522Buf[0] = PICC_ANTICOLL1;
    ucComMF522Buf[1] = 0x70;
    ucComMF522Buf[6] = 0;

    for (uc = 0; uc < 4; uc++)
    {
        ucComMF522Buf[uc + 2] = *(pSnr + uc);
        ucComMF522Buf[6] ^= *(pSnr + uc);
    }

    CalulateCRC(ucComMF522Buf, 7, &ucComMF522Buf[7]);

    ClearBitMask(Status2Reg, 0x08);

    ucN = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 9, ucComMF522Buf, &ulLen);

    if ((ucN == MI_OK) && (ulLen == 0x18))
        ucN = MI_OK;
    else
        ucN = MI_ERR;

    return ucN;
}
/*
 * 函数名：PcdAuthState
 * 描述  ：验证卡片密码
 * 输入  ：ucAuth_mode，密码验证模式
 *                     = 0x60，验证A密钥
 *                     = 0x61，验证B密钥
 *         unsigned char ucAddr，块地址
 *         pKey，密码
 *         pSnr，卡片序列号，4字节
 * 返回  : 状态值
 *         = MI_OK，成功
 * 调用  ：外部调用
 */
char PcdAuthState(unsigned char ucAuth_mode, unsigned char ucAddr, unsigned char *pKey, unsigned char *pSnr)
{
    char ucN;
    char cStatus;
    unsigned char uc, ucComMF522Buf[MAXRLEN];
    unsigned int ulLen;

    ucComMF522Buf[0] = ucAuth_mode;
    ucComMF522Buf[1] = ucAddr;

    for (uc = 0; uc < 6; uc++)
        ucComMF522Buf[uc + 2] = *(pKey + uc);

    for (uc = 0; uc < 6; uc++)
        ucComMF522Buf[uc + 8] = *(pSnr + uc);

    cStatus = PcdComMF522(PCD_AUTHENT, ucComMF522Buf, 12, ucComMF522Buf, &ulLen);

    if ((cStatus == MI_OK))
    {
        return cStatus;
    }
    else
    {
        ReadRawRC(Status2Reg, &ucN);
        if (!(ucN & 0x08))
        {
            cStatus = MI_ERR;
        }
    }

    return cStatus;
}

static ssize_t rc522_read(struct file *file, char __user *buf, size_t size, loff_t *offset)
{
    unsigned char CT[2]; // 卡类型
    unsigned char SN[4]; // 卡号（低字节在前，高字节在后）
    signed char status;
    status = PcdRequest(PICC_REQALL, CT);
    if (status == MI_OK)
    {
        // printk("\r\n寻卡成功\r\n");
        status = PcdAnticoll(SN); // 防冲撞
        if (status == MI_OK)
        {
            status = PcdSelect(SN);
            if (status != MI_OK)
            {
                printk("[PcdSelect] Error!!!!!\n");
            }
            // printk("[%02x,%02x,%02x,%02x]\n", SN[0], SN[1], SN[2], SN[3]); // 在这里打印出来卡号
        }
    }
    copy_to_user(buf, SN, sizeof(SN));
    return status == MI_OK ? size : status == MI_NOTAGERR ? 0
                                                          : -1;
}
// 复位操作的处理函数
static long rc522_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
#define DEVICE_RESET_CMD 0xABCD
    switch (cmd)
    {
    case DEVICE_RESET_CMD:
        // 执行设备复位操作
        // 你可以在这里添加实际的设备复位代码
        /* 复位RC522 */
        PcdReset();
        /* 关闭天线 */
        PcdAntennaOff();
        /* 开启天线 */
        PcdAntennaOn();
        printk(KERN_INFO "Device reset command received.!!!!\n");
        break;
    default:
        return -ENOTTY; // 返回错误代码，表示不支持该命令
    }
    return 0; // 返回成功
}

/* 创建设备方法 */
static struct file_operations _rc522_fops = {
    .owner = THIS_MODULE,
    .read = rc522_read,
    .unlocked_ioctl = rc522_ioctl,
};

/* probe函数的如参就是和之匹配的目标device的机构体指针，
 * 即上文有写到的g_sim_ipdev，在驱动里面就可以通过这个获取
 * 到设备里面所有的预定义信息 */
static int rc522_idrv_probe(struct platform_device *pdev)
{
    int ret;
    unsigned int addr;
    unsigned char reset_gpio;
    struct device_node *np = pdev->dev.of_node;
    if (np)
    {
/* pdev来自设备树 : 示例
reg_usb_ltemodule: regulator@1 {
    compatible = "100ask,gpiodemo";
    gpios = <&gpio5 5 GPIO_ACTIVE_HIGH>, <&gpio5 3 GPIO_ACTIVE_HIGH>;
};
*/
#if 1
        if ((reset_gpio = of_get_named_gpio(np, "gpio_rst", 0)) < 0)
        {
            printk("RC522  Reset gpio failed\n");
        }
        else
        {
            printk("RC522  Reset gpio : %d \n", reset_gpio);
        }
        /* 读取数字属性值 */
        if ((ret = of_property_read_u32(np, "reg", &addr)) < 0)
        {
            printk("of_property_read_u32 fail\n");
        }
        else
        {
            printk("reg = <0x%x>\n", addr);
        }
#else

#endif
    }
    else
    {
        printk("The device tree node is not found\n");
    }

    printk("Start %s probe Reset Gpio:0x%02x,Addr:0x%02x\n", pdev->name, reset_gpio, addr);
    if ((rc522 = kzalloc(sizeof(struct rc522_dev), GFP_KERNEL)) == NULL)
    {
        return -ENOMEM;
    }

    /*
    一般来说，在使用register_chrdev函数注册字符设备时，第二个参数（即字符设备名称）是必须指定的，而不能为NULL或空字符串。
    因为该名称将会被记录在内核中，并用于在设备驱动程序被加载时，自动创建对应的设备节点。
    该名称尽量与device_create最后一个参数一致，尽管设备节点访问时，是根据设备节点的命名其访问（device_create最后一个参数）的
     */
    rc522->major = register_chrdev(0, "Rc522_chrdev", &_rc522_fops);
    rc522->reset_gpio = reset_gpio;
    rc522->addr = addr;
    /* [root@anyka /sys/class]$ ls
    Rc522_Class  input            net              video4linux
    */

    rc522->class = class_create(THIS_MODULE, "Rc522_Class");
    if (IS_ERR(rc522->class))
    {
        printk("rc522 class create failed\n");
        unregister_chrdev(rc522->major, "Rc522_chrdev");
        return PTR_ERR(rc522->class);
    }

    /* [root@anyka /dev]$ ls
    RC522   loop7               mtdblock5
    akpcm_adc0          mem                 mtdblock6
 */
    /* [root@anyka /sys/class/Rc522_Class]$ ls
    RC522
    */
    device_create(rc522->class, NULL, MKDEV(rc522->major, 0), NULL, "RC522");

    /* 复位RC522 */
    PcdReset();
    /* 关闭天线 */
    PcdAntennaOff();
    /* 开启天线 */
    PcdAntennaOn();
    return 0;
}

static int rc522_idrv_remove(struct platform_device *pdev)
{
    printk("link:rc522 driver remove\n");
    device_destroy(rc522->class, MKDEV(rc522->major, 0));
    class_destroy(rc522->class);
    unregister_chrdev(rc522->major, "Rc522_chrdev");
    kfree(rc522);
    return 0;
}

static const struct of_device_id rc522_dt_ids[] = {
    {
        .compatible = "RFID_RC522",
    },
    {/* sentinel */}};

/* 定义全局结构体变量 */
static struct platform_driver rc522_driver = {
    /* 这就是驱动里面有名的函数指针了，
     * 将sim_idrv_probe函数赋给i2c_gpio_driver驱动，
     * 当和device匹配到的时候就会执行probe函数 */
    .probe = rc522_idrv_probe,
    /* remove函数指针就顾名思义了，在卸载driver的时候会调用，
     * 做驱动相关的资源释放等 */
    .remove = rc522_idrv_remove,
    /* 给这个driver附上owner和name，在没有设备树匹配
     * 或者ACPI匹配的情况下会调用name字段匹配，即如果有
     * name为"sim_i2c"的device就会触发执行probe */
    .driver = {
        .owner = THIS_MODULE,
        .name = "RFID_RC522",
        .of_match_table = rc522_dt_ids,
    },
};

/* 这是一个宏定义，展开之后就是:
static int __init i2c_gpio_driver_init(void)
{
    return platform_driver_register(&(rc522_driver));
}
module_init(i2c_gpio_driver_init);
static void __exit i2c_gpio_driver_exit(void)
{
    platform_driver_unregister(&(rc522_driver));
}
module_exit(i2c_gpio_driver_exit);
和我们上文写的sim_idev类似，注册一个platform_driver和device匹配。
有兴趣可以阅读下内核对module_platform_driver的宏定义实现，还是比较有趣的。
 * */
module_platform_driver(rc522_driver);

MODULE_DESCRIPTION("Simulate the creation of I2C controller driver");
MODULE_LICENSE("GPL");
