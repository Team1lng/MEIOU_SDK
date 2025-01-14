#include <linux/module.h>
#include <linux/poll.h>
#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/miscdevice.h>
#include <linux/kernel.h>
#include <linux/major.h>
#include <linux/mutex.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/stat.h>
#include <linux/init.h>
#include <linux/device.h>
#include <linux/tty.h>
#include <linux/kmod.h>
#include <linux/gfp.h>
#include <linux/gpio/consumer.h>
#include <linux/platform_device.h>
#include <linux/of_gpio.h>
#include <linux/of_irq.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/slab.h>
#include <linux/fcntl.h>
#include <linux/timer.h>
#include <linux/workqueue.h>
#include <asm/current.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/uaccess.h>
#include <linux/delay.h>

struct wiegan_data_info
{
	int major;
	struct class *wiegan_class;
	int wiegan_data0;
	int wiegan_data1;
};
struct wiegan_data_info *p_wiegan = NULL;
static u32 wiegan_data_adjust(char *buf, int size)
{
	u32 data = 0;
	u16 data_13bytelow = 0;
	u16 data_13bytehigh = 0;
	int num = 0;
	int i = 0;
	if (size != 3)
	{
		printk("write data size error:%d\n", size);
		return 0xFFFFFFFF;
	}

	data = ((buf[2] << 16) & 0xFF0000) | ((buf[1] << 8) & 0x00FF00) | ((buf[0] << 0) & 0x0000FF);
	printk("form data:%04x \n",data);
	// 低12位的偶校验
	for (i = 0; i < 12; i++)
	{
		if (data & (0x01 << i))
		{
			num++;
		}
	}
	data_13bytelow = (data << 1) | ((num % 2) ? 1 : 0);

	// 高12的奇校验
	num = 0;
	for (i = 12; i < 24; i++)
	{
		if (data & (0x01 << i))
		{
			num++;
		}
	}
	data_13bytehigh = ((((num % 2) ? 0 : 1) << 13) & 0x1000) | (data >> 12);
	printk("ADJUCT:%04x \n",(data_13bytehigh << 13 | data_13bytelow));
	return (data_13bytehigh << 13 | data_13bytelow);
}

static int wiegan26_data_write(u32 data)
{
	int i = 0;
	if (p_wiegan == NULL)
	{
		return -1;
	}
	mdelay(2);
	for (i = 0; i < 26; i++)
	{
		if (data & (0x01 << (25 - i)))
		{
			gpio_set_value(p_wiegan->wiegan_data1,0);
		}
		else
		{
			gpio_set_value(p_wiegan->wiegan_data0,0);
		}
		udelay(100);
		gpio_set_value(p_wiegan->wiegan_data0,1);
		gpio_set_value(p_wiegan->wiegan_data1,1);
		mdelay(1);
		udelay(500);
	}
	return 0;
}

static ssize_t wiegan_write(struct file *file, const char __user *buf, size_t size, loff_t *offset)
{
	u32 data = 0;
	u32 mask = 0x2000001;
	char from[3] = { 0 };

	if (size != 3)
	{
		printk("write data size error:%d\n", size);
		return -1;
	}
	copy_from_user(from, buf, size);

	data = wiegan_data_adjust(from, size);


	data ^= mask;
	wiegan26_data_write(data);

	return size;
}
/* 创建设备方法 */
static struct file_operations wiegan_control_fops = {
    .owner = THIS_MODULE,
    .write = wiegan_write,
};

static int wiegan_probe(struct platform_device *pdev)
{
	int irq;
	int wiegan_data0 = -1;
	int wiegan_data1 = -1;

	char from[3] = {0x7E,0xa5,0x97};
	u32 data = 0;

	struct device_node *np = pdev->dev.of_node;
	printk("leo:wiegan probe success \n");
	wiegan_data0 =  of_get_named_gpio(np, "gpio_d0", 0); //32; //
	wiegan_data1 = of_get_named_gpio(np, "gpio_d1", 0); // 33; // 
	if ((wiegan_data0 < 0) || (wiegan_data1 < 0))
	{
		printk("wiegan gpio setting failed\n");
	}
	else
	{
		printk("wiegan setting data0:gpio%d data1:gpio%d\n", wiegan_data0, wiegan_data1);
		gpio_direction_output(wiegan_data0, 1);
		gpio_direction_output(wiegan_data1, 1);
	}

	p_wiegan = kzalloc(sizeof(struct wiegan_data_info), GFP_KERNEL);
	if (p_wiegan == NULL)
	{
		return -ENOMEM;
	}

	// 创建设备类
	p_wiegan->wiegan_class = class_create(THIS_MODULE, "wiegan_class");
	if (IS_ERR(p_wiegan->wiegan_class))
	{
		printk("wiegan class create failed\n");
		unregister_chrdev(p_wiegan->major, "wiegan_control");
		return PTR_ERR(p_wiegan->wiegan_class);
	}
	// 注册主字符设备号
	p_wiegan->major = register_chrdev(0, "wiegan_control", &wiegan_control_fops);
	device_create(p_wiegan->wiegan_class, NULL, MKDEV(p_wiegan->major, 0), NULL, "wiegan_control");
	p_wiegan->wiegan_data0 = wiegan_data0;
	p_wiegan->wiegan_data1 = wiegan_data1;
	return 0;
}

static int wiegan_remove(struct platform_device *pdev)
{
	printk("leo:wiegan driver remove\n");
	device_destroy(p_wiegan->wiegan_class, MKDEV(p_wiegan->major, 0));
	class_destroy(p_wiegan->wiegan_class);
	unregister_chrdev(p_wiegan->major, "wiegan_control");
	kfree(p_wiegan);
	return 0;
}

static const struct of_device_id wiegan_board_control[] = {
    {.compatible = "leo_wiegan_control"},
    {}};

static struct platform_driver wiegan_platform_drv = {

    .probe = wiegan_probe,
    .remove = wiegan_remove,
    .driver = {
	.name = "wiegan_control",
	.of_match_table = wiegan_board_control,
    },
};

static int __init wiegan_drv_init(void)
{

	return platform_driver_register(&wiegan_platform_drv);
}

static void __exit wiegan_drv_exit(void)
{

	platform_driver_unregister(&wiegan_platform_drv);
}

/*
 * ko创建
 */
module_init(wiegan_drv_init);
module_exit(wiegan_drv_exit);

MODULE_LICENSE("GPL");
