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
#include <linux/mutex.h>

static int I2C_SDA = -1;
static int I2C_SCL = -1;

module_param(I2C_SDA, int, 0664);
module_param(I2C_SCL, int, 0664);

static struct mutex mutex;

typedef struct
{
	unsigned char sla_addr;
	unsigned char raw_addr;
	unsigned char data[4];
	unsigned char data_len;
} i2c_data;

struct simulat_i2c_info
{
	int major;
	struct class *class;
	int scl;
	int sda;
};

struct simulat_i2c_info *simulat_i2c = NULL;
#if 0
struct i2c_gpio_private_data {
	struct i2c_adapter adap;
	struct i2c_algo_bit_data bit_data;
	struct i2c_gpio_platform_data pdata;
};

/* --- Defines for bit-adapters ---------------------------------------	*/
/*
 * 这个结构体中包含了对线的操作的函数，从名字上我们可以看出
 */
struct i2c_algo_bit_data {
	void *data;		/* private data for lowlevel routines */
	void (*setsda) (void *data, int state); /* 一些操作线的高低电平的函数 */
	void (*setscl) (void *data, int state);
	int  (*getsda) (void *data);
	int  (*getscl) (void *data);
	int  (*pre_xfer)  (struct i2c_adapter *);
	void (*post_xfer) (struct i2c_adapter *);
 
	/* local settings */
	int udelay;		/* half clock cycle time in us,
				   minimum 2 us for fast-mode I2C,
				   minimum 5 us for standard-mode I2C and SMBus,
				   maximum 50 us for SMBus */
	int timeout;		/* 单位 jiffies */
};

/**
 * struct i2c_gpio_platform_data - Platform-dependent data for i2c-gpio
 * @sda_pin: GPIO pin ID to use for SDA
 * @scl_pin: GPIO pin ID to use for SCL
 * @udelay: signal toggle delay. SCL frequency is (500 / udelay) kHz
 * @timeout: clock stretching timeout in jiffies. If the slave keeps
 *	SCL low for longer than this, the transfer will time out.
 * @sda_is_open_drain: SDA is configured as open drain, i.e. the pin
 *	isn't actively driven high when setting the output value high.
 *	gpio_get_value() must return the actual pin state even if the
 *	pin is configured as an output.
 * @scl_is_open_drain: SCL is set up as open drain. Same requirements
 *	as for sda_is_open_drain apply.
 * @scl_is_output_only: SCL output drivers cannot be turned off.
 */
struct i2c_gpio_platform_data {
	unsigned int	sda_pin; /* sda 对应的引脚 */
	unsigned int	scl_pin; /* scl 对应的引脚 */
	int		udelay;  /* 信号触发延时，直接决定SCL引脚的频率：(500/udelay)kHz */
	int		timeout; /* 如果从设备的SCL低电平保持大于timeout jiffies，传输过程认为超时 */
	unsigned int	sda_is_open_drain:1; /* 将SDA引脚设置成开漏输出，开漏的意思是，如果设置成开漏，引脚外部没有上拉，高电平输不出来 */
	unsigned int	scl_is_open_drain:1; /* 将SCL引脚设置成开漏输出 */
	unsigned int	scl_is_output_only:1;/*  */
};



/* 改变SDA引脚的方向 */
static void i2c_gpio_setsda_dir(void *data, int state)
{
	struct i2c_gpio_platform_data *pdata = data; /*  */
 
	if (state)
		gpio_direction_input(pdata->sda_pin);
	else
		gpio_direction_output(pdata->sda_pin, 0);
}

/*
 * 改变 SDA 引脚上的电平. 这只对配置为开漏的引脚有效(即设置高值有效地关闭输出驱动器))
 */
static void i2c_gpio_setsda_val(void *data, int state)
{
	struct i2c_gpio_platform_data *pdata = data;
 
	gpio_set_value(pdata->sda_pin, state);
}

/* 通过改变引脚方向来切换SCL.*/
static void i2c_gpio_setscl_dir(void *data, int state)
{
	struct i2c_gpio_platform_data *pdata = data;
 
	if (state)
		gpio_direction_input(pdata->scl_pin);
	else
		gpio_direction_output(pdata->scl_pin, 0);
}

/*
通过改变引脚的输出值来切换SCL。这用于配置为漏极的引脚和仅输出的引脚。后一种情况将破坏i2c协议，但在实践中通常是可行的。
 */
static void i2c_gpio_setscl_val(void *data, int state)
{
	struct i2c_gpio_platform_data *pdata = data;
 
	gpio_set_value(pdata->scl_pin, state);
}

static int i2c_gpio_getsda(void *data)
{
	struct i2c_gpio_platform_data *pdata = data;
 
	return gpio_get_value(pdata->sda_pin);
}
 
static int i2c_gpio_getscl(void *data)
{
	struct i2c_gpio_platform_data *pdata = data;
 
	return gpio_get_value(pdata->scl_pin);
}


static void of_i2c_gpio_get_props(struct device_node *np,
				  struct i2c_gpio_platform_data *pdata)
{
	unsigned long reg;

	of_property_read_u32(np, "i2c-gpio,delay-us", &pdata->udelay);

	if (!of_property_read_u32(np, "i2c-gpio,timeout-ms", &reg))
		pdata->timeout = msecs_to_jiffies(reg);

	pdata->sda_is_open_drain =
		of_property_read_bool(np, "i2c-gpio,sda-open-drain");
	pdata->scl_is_open_drain =
		of_property_read_bool(np, "i2c-gpio,scl-open-drain");
	pdata->scl_is_output_only =
		of_property_read_bool(np, "i2c-gpio,scl-output-only");
}
#endif
#define HIGH 1
#define LOW 0
#define UDELAY_2US 2
#define UDELAY_5US 5
static void i2c_start_signal(void)
{
	gpio_direction_output(simulat_i2c->sda, HIGH);
	gpio_direction_output(simulat_i2c->scl, HIGH);
	udelay(UDELAY_2US);
	gpio_set_value(simulat_i2c->sda, LOW);
	udelay(UDELAY_2US);
	gpio_set_value(simulat_i2c->scl, LOW);
	udelay(UDELAY_5US);
}

static void i2c_stop_signal(void)
{
	gpio_direction_output(simulat_i2c->sda, LOW);
	gpio_set_value(simulat_i2c->scl, LOW);
	gpio_set_value(simulat_i2c->sda, LOW);
	udelay(UDELAY_2US);
	gpio_set_value(simulat_i2c->scl, HIGH);
	udelay(UDELAY_2US);
	gpio_set_value(simulat_i2c->sda, HIGH);
	udelay(UDELAY_5US);
}

static void i2c_ack_signal(void)
{
	gpio_set_value(simulat_i2c->scl, LOW);
	gpio_direction_output(simulat_i2c->sda, LOW);
	udelay(UDELAY_2US);
	gpio_set_value(simulat_i2c->scl, HIGH);
	udelay(UDELAY_2US);
	gpio_set_value(simulat_i2c->scl, LOW);
	udelay(UDELAY_2US);
	// gpio_set_value(simulat_i2c->sda, HIGH);
}

static int i2c_wati_ack_signal(void)
{
	int Ack_sig = 0;
	// gpio_set_value(simulat_i2c->sda, HIGH);
	// udelay(UDELAY_2US);
	gpio_direction_input(simulat_i2c->sda);
	gpio_set_value(simulat_i2c->scl, HIGH);
	udelay(UDELAY_2US);
	Ack_sig = gpio_get_value(simulat_i2c->sda);
	gpio_set_value(simulat_i2c->scl, LOW);
	udelay(UDELAY_5US);
	return !Ack_sig;
}

static void i2c_no_ack_signal(void)
{
	gpio_set_value(simulat_i2c->scl, LOW);
	gpio_direction_output(simulat_i2c->sda, HIGH);
	udelay(UDELAY_2US);
	gpio_set_value(simulat_i2c->scl, HIGH);
	udelay(UDELAY_2US);
	gpio_set_value(simulat_i2c->scl, LOW);
}

static int i2c_wirte_byte(unsigned char data)
{
	int i;
	int sda = 0;
	unsigned char mask = 0x80;
	// sda = gpio_get_value(simulat_i2c->sda);

	// printk("%s  ,data:%x\n", __func__, data);
	gpio_direction_output(simulat_i2c->sda, LOW);

	for (i = 0; i < 8; i++)
	{
		gpio_set_value(simulat_i2c->scl, LOW);
		udelay(UDELAY_2US);
		gpio_set_value(simulat_i2c->sda, mask & data ? HIGH : LOW);
		data <<= 1;
		udelay(UDELAY_2US);
		gpio_set_value(simulat_i2c->scl, HIGH);
		udelay(UDELAY_2US);
	}
	gpio_set_value(simulat_i2c->scl, LOW);
	udelay(UDELAY_2US);
	return i2c_wati_ack_signal();
}

static void i2c_read_reg_byte(char *read_date, int byte)
{
	int i;
	int j;

	gpio_direction_input(simulat_i2c->sda);
	for (i = 0; i < byte; i++)
	{
		for (j = 0; j < 8; j++)
		{
			read_date[i] <<= 1;
			gpio_set_value(simulat_i2c->scl, HIGH);
			udelay(UDELAY_2US);
			read_date[i] |= gpio_get_value(simulat_i2c->sda);
			gpio_set_value(simulat_i2c->scl, LOW);
			udelay(UDELAY_2US);
		}
		if (i + 1 < byte)
		{
			i2c_ack_signal();
			gpio_direction_input(simulat_i2c->sda);
		}
	}
	i2c_no_ack_signal();

	return;
}

ssize_t I2C_Write(i2c_data *data)
{
	i2c_data from = *data;
	mutex_lock(&mutex); // 获取互斥锁
	// printk("%s  ,sla_addr:%02x,raw_addr:%02x,data:%02x\n", __func__, from.sla_addr, from.raw_addr, from.data[0]);
	i2c_start_signal();

	// printk("%s WIRTE sla_addr:0x%02x !!!\n",__func__,from.sla_addr);
	if (i2c_wirte_byte(from.sla_addr << 1) == 0)
	{
		printk("[%d]wirte sla_addr 0x%x no ack!!!\n", __LINE__, (from.sla_addr << 1));
		i2c_stop_signal();
		mutex_unlock(&mutex); // 释放互斥锁
		return -1;
	}
	if (from.raw_addr != 0)
	{
		// printk("%s WIRTE raw_addr:0x%02x !!!\n",__func__,from.raw_addr);
		if (i2c_wirte_byte(from.raw_addr) == 0)
		{
			printk("read reg no ack!!!\n");
			i2c_stop_signal();
			mutex_unlock(&mutex); // 释放互斥锁
			return -1;
		}
	}
	// printk("%s WIRTE data:0x%02x !!!\n",__func__,from.data[0]);
	if (i2c_wirte_byte(from.data[0]) == 0)
	{
		printk("read reg no ack!!!\n");
		i2c_stop_signal();
		mutex_unlock(&mutex); // 释放互斥锁
		return -1;
	}
	i2c_stop_signal();
	mutex_unlock(&mutex); // 释放互斥锁
	return from.data_len;
}

ssize_t I2C_Read(i2c_data *read_data)
{
	mutex_lock(&mutex); // 获取互斥锁
	i2c_start_signal();
	if (read_data->raw_addr != 0)
	{
		if (i2c_wirte_byte((read_data->sla_addr << 1)) == 0)
		{
			printk("[%d]wirte sla_addr 0x%x no ack!!!\n", __LINE__, (read_data->sla_addr << 1));
			i2c_stop_signal();
			mutex_unlock(&mutex); // 释放互斥锁
			return -1;
		}

		if (i2c_wirte_byte(read_data->raw_addr) == 0)
		{
			printk("wirte raw_addr 0x%x no ack!!!\n", read_data->raw_addr);
			i2c_stop_signal();
			mutex_unlock(&mutex); // 释放互斥锁
			return -1;
		}
		i2c_start_signal();
	}

	if (i2c_wirte_byte((read_data->sla_addr << 1) + 1) == 0) /* +1改为读命令 */
	{
		printk("[%d]read sla_addr 0x%x no ack!!!\n", __LINE__, (read_data->sla_addr << 1) + 1);
		i2c_stop_signal();
		mutex_unlock(&mutex); // 释放互斥锁
		return -1;
	}

	i2c_read_reg_byte(read_data->data, read_data->data_len);

	i2c_stop_signal();

	// printk("%s  ,sla_addr:%02x,raw_addr:%02x,data:%02x,len:%d \n", __func__, read_data->sla_addr, read_data->raw_addr, read_data->data[0], read_data->data_len);
	mutex_unlock(&mutex); // 释放互斥锁
	return read_data->data_len;
}

static ssize_t simulat_i2c_write(struct file *file, const char __user *buf, size_t size, loff_t *offset)
{
	i2c_data from;

	copy_from_user((char *)&from, buf, size);
#if 1
	I2C_Write(&from);
#else
	// printk("%s write len:%d,sla_addr:%x,raw_addr:%x,data:%x\n", __func__,size,from.sla_addr,from.raw_addr,from.data[0]);
	i2c_start_signal();

	if (i2c_wirte_byte(from.sla_addr) == 0)
	{
		printk("read reg no ack!!!\n");
		i2c_stop_signal();
		return -1;
	}
	if (from.raw_addr != 0)
	{
		if (i2c_wirte_byte(from.raw_addr) == 0)
		{
			printk("read reg no ack!!!\n");
			i2c_stop_signal();
			return -1;
		}
	}
	if (i2c_wirte_byte(from.data[0]) == 0)
	{
		printk("read reg no ack!!!\n");
		i2c_stop_signal();
		return -1;
	}
	i2c_stop_signal();
#endif
	return from.data_len;
}
static ssize_t simulat_i2c_read(struct file *file, char __user *buf, size_t size, loff_t *offset)
{
	i2c_data read_data;
	copy_from_user(&read_data, buf, size);
#if 1
	I2C_Read(&read_data);
#else
	i2c_start_signal();
	if (read_data.raw_addr != 0)
	{
		if (i2c_wirte_byte(read_data.sla_addr) == 0)
		{
			printk("read reg no ack!!!\n");
			i2c_stop_signal();
			return -1;
		}

		if (i2c_wirte_byte(read_data.raw_addr) == 0)
		{
			printk("read reg no ack!!!\n");
			i2c_stop_signal();
			return -1;
		}
		i2c_start_signal();
	}

	if (i2c_wirte_byte(read_data.sla_addr + 1) == 0) /* +1改为读命令 */
	{
		printk("read reg no ack!!!\n");
		i2c_stop_signal();
		return -1;
	}

	i2c_read_reg_byte(read_data.data, read_data.data_len);

	i2c_stop_signal();
// printk("%s read len:%d,sla_addr:%x,raw_addr:%x,data:%x\n", __func__,size,read_data.sla_addr,read_data.raw_addr,read_data.data[0]);
#endif
	copy_to_user(buf, &read_data, sizeof(read_data));
	return read_data.data_len;
}

/* 创建设备方法 */
static struct file_operations _simulat_i2c_fops = {
	.owner = THIS_MODULE,
	.write = simulat_i2c_write,
	.read = simulat_i2c_read,
};

/* probe函数的如参就是和之匹配的目标device的机构体指针，
 * 即上文有写到的g_sim_ipdev，在驱动里面就可以通过这个获取
 * 到设备里面所有的预定义信息 */
static int sim_idrv_probe(struct platform_device *pdev)
{
	/* 我们先加一个打印调试一下 */
	int sim_i2c_scl = -1;
	int sim_i2c_sda = -1;
	struct device_node *np = pdev->dev.of_node;

	// struct i2c_gpio_platform_data *pdata;

	/* 从platfrom_device获得引脚信息
	 * 1. pdev来自c文件
	 * 2. pdev来自设备树
	 */

	if (np)
	{
/* pdev来自设备树 : 示例
reg_usb_ltemodule: regulator@1 {
	compatible = "100ask,gpiodemo";
	gpios = <&gpio5 5 GPIO_ACTIVE_HIGH>, <&gpio5 3 GPIO_ACTIVE_HIGH>;
};
*/
#if 1
		if ((sim_i2c_scl = of_get_named_gpio(np, "gpio_scl", 0)) < 0 || (sim_i2c_sda = of_get_named_gpio(np, "gpio_sda", 0)) < 0)
		{
			printk("simulat i2c gpio setting failed\n");
		}
		else
		{
			printk("simulat i2c setting scl:gpio%d  sda:gpio%d\n", sim_i2c_scl, sim_i2c_sda);
			gpio_direction_output(sim_i2c_scl, 1);
			gpio_direction_output(sim_i2c_sda, 1);
		}
#else

		int ret = of_i2c_gpio_get_props(pdev->dev.of_node, pdata);
		if (ret)
			return ret;
#endif
	}
	else
	{
		printk("The device tree node is not found\n");
	}

	printk("Start %s probe I2C_SDA:%d,I2C_SCL:%d\n", pdev->name, sim_i2c_sda, sim_i2c_scl);
	if ((simulat_i2c = kzalloc(sizeof(struct simulat_i2c_info), GFP_KERNEL)) == NULL)
	{
		return -ENOMEM;
	}

	/*
	一般来说，在使用register_chrdev函数注册字符设备时，第二个参数（即字符设备名称）是必须指定的，而不能为NULL或空字符串。
	因为该名称将会被记录在内核中，并用于在设备驱动程序被加载时，自动创建对应的设备节点。
	该名称尽量与device_create最后一个参数一致，尽管设备节点访问时，是根据设备节点的命名其访问（device_create最后一个参数）的
	 */
	simulat_i2c->major = register_chrdev(0, "simulat_I2C", &_simulat_i2c_fops);

	/* [root@anyka /sys/class]$ ls
	simulat_i2c_class  input            net              video4linux
	*/

	simulat_i2c->class = class_create(THIS_MODULE, "simulat_i2c_class");
	if (IS_ERR(simulat_i2c->class))
	{
		printk("simulat_i2c class create failed\n");
		unregister_chrdev(simulat_i2c->major, "simulat_I2C");
		return PTR_ERR(simulat_i2c->class);
	}

	/* [root@anyka /dev]$ ls
	SIMULAT_I2C   loop7               mtdblock5
	akpcm_adc0          mem                 mtdblock6
 */
	/* [root@anyka /sys/class/simulat_i2c_class]$ ls
	SIMULAT_I2C
	*/
	device_create(simulat_i2c->class, NULL, MKDEV(simulat_i2c->major, 0), NULL, "SIMULAT_I2C");
	// 初始化互斥锁
	mutex_init(&mutex);

	simulat_i2c->scl = sim_i2c_scl;
	simulat_i2c->sda = sim_i2c_sda;
	return 0;
}

static int sim_idrv_remove(struct platform_device *pdev)
{
	printk("link:simulat_i2c driver remove\n");
	device_destroy(simulat_i2c->class, MKDEV(simulat_i2c->major, 0));
	class_destroy(simulat_i2c->class);
	unregister_chrdev(simulat_i2c->major, "simulat_I2C");
	kfree(simulat_i2c);
	return 0;
}

static const struct of_device_id i2c_gpio_dt_ids[] = {
	{
		.compatible = "simulate_I2C",
	},
	{/* sentinel */}};

/* 定义全局结构体变量 */
static struct platform_driver i2c_gpio_driver = {
	/* 这就是驱动里面有名的函数指针了，
	 * 将sim_idrv_probe函数赋给i2c_gpio_driver驱动，
	 * 当和device匹配到的时候就会执行probe函数 */
	.probe = sim_idrv_probe,
	/* remove函数指针就顾名思义了，在卸载driver的时候会调用，
	 * 做驱动相关的资源释放等 */
	.remove = sim_idrv_remove,
	/* 给这个driver附上owner和name，在没有设备树匹配
	 * 或者ACPI匹配的情况下会调用name字段匹配，即如果有
	 * name为"sim_i2c"的device就会触发执行probe */
	.driver = {
		.owner = THIS_MODULE,
		.name = "sim_i2c",
		.of_match_table = i2c_gpio_dt_ids,
	},
};

/* 这是一个宏定义，展开之后就是:
static int __init i2c_gpio_driver_init(void)
{
	return platform_driver_register(&(i2c_gpio_driver));
}
module_init(i2c_gpio_driver_init);
static void __exit i2c_gpio_driver_exit(void)
{
	platform_driver_unregister(&(i2c_gpio_driver));
}
module_exit(i2c_gpio_driver_exit);
和我们上文写的sim_idev类似，注册一个platform_driver和device匹配。
有兴趣可以阅读下内核对module_platform_driver的宏定义实现，还是比较有趣的。
 * */
module_platform_driver(i2c_gpio_driver);

EXPORT_SYMBOL_GPL(I2C_Write);
EXPORT_SYMBOL_GPL(I2C_Read);

MODULE_DESCRIPTION("Simulate the creation of I2C controller driver");
MODULE_LICENSE("GPL");
