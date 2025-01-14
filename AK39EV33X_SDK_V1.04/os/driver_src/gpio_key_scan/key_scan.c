#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/io.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/of.h>
#include <linux/of_gpio.h>
#include <linux/delay.h>

#define SCAN_KEY_NAME  "GpioScanKey"
#define SCAN_KEY_COUNT 1
#define KEY_MASK(x)    ((1 << (x)) - 1)

#define HIGH	1
#define LOW		0

static int scan_pin[8] = {-1,-1,-1,-1};
static int scan_pin_num = 0;
module_param_array(scan_pin , int , &scan_pin_num , S_IRUGO);

/* 设备结构体 */
struct newchrled_dev{
    struct cdev cdev;       /* 字符设备 */
    dev_t   devid;          /* 设备号 */
    struct class *class;    /* 类 */
    struct device *device;  /* 设备 */
    int major;              /* 主设备号 */
    int minor;              /* 次设备号 */

};

struct newchrled_dev GpioScanKey; /* led设备 */

static int scan_key_open(struct inode *inode, struct file *filp)
{
    return 0;
}

static int scan_key_release(struct inode *inode, struct file *filp)
{
    return 0;
}

static ssize_t scan_key_read(struct file *file, char __user *buf, size_t size, loff_t *offset)
{
    int  vol = 0,result = 0,i = 0,vol_temp = 0,detect_key_num = 0,traversal = 0;
    
    for(i = 0;i < scan_pin_num;i++)
    {
        gpio_direction_input(scan_pin[i]);
    }
	udelay(1000);
    for(i = scan_pin_num - 1;i >= 0;i--)
    {
        gpio_direction_input(scan_pin[i]);
        vol_temp = vol_temp << 1;
        vol_temp = (vol_temp|gpio_get_value(scan_pin[i]));
    }
    vol += vol_temp;
    
    for(traversal = 0;traversal < scan_pin_num;traversal ++)
    {
        detect_key_num = traversal == 0 ? scan_pin_num : scan_pin_num - 1;

        if((vol_temp&KEY_MASK(detect_key_num)) == (KEY_MASK(detect_key_num)))
        {
            vol_temp = 0;
            for(i = 0;i < scan_pin_num;i++)
            {
                if(traversal == i )
                    gpio_direction_output(scan_pin[i],LOW);
                else
                    gpio_direction_input(scan_pin[i]);
            }

	        udelay(1000);
            for(i = 0;i < scan_pin_num;i++)
            {
                if(traversal == i)   continue;

                gpio_direction_input(scan_pin[i]);
                vol_temp = vol_temp << 1;
                vol_temp = (vol_temp|gpio_get_value(scan_pin[i]));
            }
            vol += vol_temp;
        }
        else
        {
            break;
        }
    }

    result = vol;
	copy_to_user(buf, &vol, 1);
	return result == 16 ? 0 : 1;
}

/* 字符设备操作集 */
static const struct file_operations led_fops = {
   	.owner	= THIS_MODULE,
	.read	= scan_key_read,
	.open	= scan_key_open,
	.release= scan_key_release,
};

#define DEVICE_NODE_PATH "/alphaled"
/* 入口 */
static int __init scan_key_init(void)
{
    int i = 0;
    int ret = 0;
    printk("[%d]scan_pin_num:%d\n",__LINE__,scan_pin_num);
    for(i = 0;i < scan_pin_num;i ++)
    {
        printk("%d ",scan_pin[i]);
    }
    printk(" \n");

    /* 2，注册字符设备 */
    if(GpioScanKey.major){    /* 给定主设备号 */
        GpioScanKey.devid = MKDEV(GpioScanKey.major, 0);
        ret = register_chrdev_region(GpioScanKey.devid, SCAN_KEY_COUNT, SCAN_KEY_NAME);
    } else {                /* 没有给定主设备号 */
        ret = alloc_chrdev_region(&GpioScanKey.devid, 0, SCAN_KEY_COUNT, SCAN_KEY_NAME);
        GpioScanKey.major = MAJOR(GpioScanKey.devid);
        GpioScanKey.minor = MINOR(GpioScanKey.devid);
    }
    if(ret < 0) {
        printk("GpioScanKey chrdev_region err!\r\n");
        goto fail_devid;
    }
    printk("GpioScanKey major=%d, minor=%d\r\n", GpioScanKey.major, GpioScanKey.minor);

    /* 3,注册字符设备 */
    GpioScanKey.cdev.owner = THIS_MODULE;
    cdev_init(&GpioScanKey.cdev, &led_fops);
    ret = cdev_add(&GpioScanKey.cdev, GpioScanKey.devid, SCAN_KEY_COUNT);
    if(ret < 0) {
        goto fail_cdev;
    }

    /* 4,自动创建设备节点 */
    GpioScanKey.class = class_create(THIS_MODULE, SCAN_KEY_NAME);
	if (IS_ERR(GpioScanKey.class)) {
        ret = PTR_ERR(GpioScanKey.class);
		goto fail_class;
    }

    GpioScanKey.device = device_create(GpioScanKey.class, NULL,
			     GpioScanKey.devid, NULL, SCAN_KEY_NAME);
	if (IS_ERR(GpioScanKey.device)) {
        ret = PTR_ERR(GpioScanKey.device);
        goto fail_device;
    }
		
    return 0;

fail_device:
    class_destroy(GpioScanKey.class);
fail_class:
    cdev_del(&GpioScanKey.cdev);
fail_cdev:
    unregister_chrdev_region(GpioScanKey.devid, SCAN_KEY_COUNT);
fail_devid:

fail_findnd:
    return 0;
}

/* 出口 */
static void __exit scan_key_exit(void)
{
    /* 1,删除字符设备 */
    cdev_del(&GpioScanKey.cdev);

    /* 2,注销设备号 */
    unregister_chrdev_region(GpioScanKey.devid, SCAN_KEY_COUNT);

    /* 3,摧毁设备 */
    device_destroy(GpioScanKey.class, GpioScanKey.devid);

    /* 4,摧毁类 */
    class_destroy(GpioScanKey.class);
}

/*注册驱动加载和卸载*/
module_init(scan_key_init);
module_exit(scan_key_exit);

MODULE_LICENSE("GPL");
