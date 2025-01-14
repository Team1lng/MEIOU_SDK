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

struct _74hc595d__info
{
	int major;
	struct class *_74hc595d_class;
	int _74hc595d_si;
	int _74hc595d_rck;
	int _74hc595d_sck;
};
struct _74hc595d__info *p__74hc595d = NULL;

static int _74hc595d26_data_write(char data)
{
	int i = 0;
	if (p__74hc595d == NULL)
	{
		return -1;
	}

	for (i = 8; i >= 1; i--)
	{

		gpio_set_value(p__74hc595d->_74hc595d_si, (data & 0x80) ? 1 : 0);
		data <<= 1;
		udelay(1);
		gpio_set_value(p__74hc595d->_74hc595d_sck, 0);
		udelay(1);
		gpio_set_value(p__74hc595d->_74hc595d_sck, 1);
	}
	udelay(1);
	gpio_set_value(p__74hc595d->_74hc595d_rck, 0);
	udelay(1);
	gpio_set_value(p__74hc595d->_74hc595d_rck, 1);
	return 0;
}

static ssize_t _74hc595d_write(struct file *file, const char __user *buf, size_t size, loff_t *offset)
{

	char from = {0};

	if (size != 1)
	{
		printk("write data size error:%d\n", size);
		return -1;
	}
	copy_from_user(&from, buf, size);

	_74hc595d26_data_write(from);
	return size;
}
/* 创建设备方法 */
static struct file_operations _74hc595d_control_fops = {
	.owner = THIS_MODULE,
	.write = _74hc595d_write,
};

static int _74hc595d_probe(struct platform_device *pdev)
{
	int _74hc595d_si = -1;
	int _74hc595d_rck = -1;
	int _74hc595d_sck = -1;

	struct device_node *np = pdev->dev.of_node;
	printk("Leo:_74hc595d probe success \n");
	printk("Modify Date:%s \n", "2024-09-18");
	_74hc595d_si = of_get_named_gpio(np, "gpio_si", 0);	  // 32; //
	_74hc595d_rck = of_get_named_gpio(np, "gpio_rck", 0); // 33; //
	_74hc595d_sck = of_get_named_gpio(np, "gpio_sck", 0); // 33; //
	if ((_74hc595d_si < 0) || (_74hc595d_rck < 0) || (_74hc595d_sck < 0))
	{
		printk("_74hc595d gpio setting failed\n");
	}
	else
	{
		printk("_74hc595d setting si:gpio%d  rck:gpio%d sck:gpio%d\n", _74hc595d_si, _74hc595d_rck, _74hc595d_sck);
		gpio_direction_output(_74hc595d_si, 0);
		gpio_direction_output(_74hc595d_rck, 0);
		gpio_direction_output(_74hc595d_sck, 0);
	}

	p__74hc595d = kzalloc(sizeof(struct _74hc595d__info), GFP_KERNEL);
	if (p__74hc595d == NULL)
	{
		return -ENOMEM;
	}

	// 创建设备类
	p__74hc595d->_74hc595d_class = class_create(THIS_MODULE, "_74hc595d_class");
	if (IS_ERR(p__74hc595d->_74hc595d_class))
	{
		printk("_74hc595d class create failed\n");
		return PTR_ERR(p__74hc595d->_74hc595d_class);
	}
	// 注册主字符设备号
	p__74hc595d->major = register_chrdev(0, "_74hc595d_control", &_74hc595d_control_fops);
	device_create(p__74hc595d->_74hc595d_class, NULL, MKDEV(p__74hc595d->major, 0), NULL, "_74hc595d_control");
	p__74hc595d->_74hc595d_si = _74hc595d_si;
	p__74hc595d->_74hc595d_rck = _74hc595d_rck;
	p__74hc595d->_74hc595d_sck = _74hc595d_sck;
	return 0;
}

static int _74hc595d_remove(struct platform_device *pdev)
{
	printk("leo:_74hc595d driver remove\n");
	device_destroy(p__74hc595d->_74hc595d_class, MKDEV(p__74hc595d->major, 0));
	class_destroy(p__74hc595d->_74hc595d_class);
	unregister_chrdev(p__74hc595d->major, "_74hc595d_control");
	kfree(p__74hc595d);
	return 0;
}

static const struct of_device_id _74hc595d_board_control[] = {
	{.compatible = "leo__74hc595d_control"},
	{}};

static struct platform_driver _74hc595d_platform_drv = {

	.probe = _74hc595d_probe,
	.remove = _74hc595d_remove,
	.driver = {
		.name = "_74hc595d_control",
		.of_match_table = _74hc595d_board_control,
	},
};

static int __init _74hc595d_drv_init(void)
{

	return platform_driver_register(&_74hc595d_platform_drv);
}

static void __exit _74hc595d_drv_exit(void)
{

	platform_driver_unregister(&_74hc595d_platform_drv);
}

/*
 * ko创建
 */
module_init(_74hc595d_drv_init);
module_exit(_74hc595d_drv_exit);

MODULE_LICENSE("GPL");
