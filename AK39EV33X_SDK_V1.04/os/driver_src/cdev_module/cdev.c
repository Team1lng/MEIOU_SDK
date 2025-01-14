/*头文件引用*/
#include <linux/module.h>
#include <linux/init.h>
#include <linux/vmalloc.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <asm/uaccess.h>
#include<linux/device.h>

MODULE_LICENSE("GPL");

/*宏定义及全局变量定义*/
#define MEM_MALLOC_SIZE    4096                       //缓冲区大小
#define MEM_MAJOR       245                           //主设备号
#define MEM_MINOR          0                          //次设备号
struct class *cdev_class = NULL;                             //设备类指针
// static dev_t devno;

typedef struct 
{
    char *mem_spvm;   
    struct cdev *cdev; 
    dev_t devno;
    char *name;
    struct file_operations mem_fops;
}cdev_node;


static int  __init  cdev_add_del_init(void);          //模块加载函数声明
static void  __exit  cdev_add_del_exit(void);         //模块卸载函数声明
static int mem_open(struct inode *ind, struct file *filp);     //设备打开函数声明
static int mem_release(struct inode *ind, struct file *filp); //设备关闭函数声明

/*设备读函数声明*/
static ssize_t mem_read(struct file *filp, char __user *buf, size_t size, loff_t *fpos);

/*设备写函数声明*/
static ssize_t mem_write(struct file *filp, const char __user *buf, size_t size,loff_t *fpos);

/*设备读函数声明*/
static ssize_t mem_read2(struct file *filp, char __user *buf, size_t size, loff_t *fpos);

/*设备写函数声明*/
static ssize_t mem_write2(struct file *filp, const char __user *buf, size_t size,loff_t *fpos);

cdev_node node1 = {.mem_spvm = NULL,.cdev = NULL,.devno = 0,.name = "cdev",
                                            .mem_fops = 
                                            {
                                                .open = mem_open,                               //打开设备函数
                                                .release = mem_release,                         //关闭设备函数
                                                .read = mem_read,                               //读设备数据函数
                                                .write = mem_write,                             //向设备写数据函数
                                            }
};

cdev_node node2 = {.mem_spvm = NULL,.cdev = NULL,.devno = 0,.name = "cdev2",
                                            .mem_fops = 
                                            {
                                                .open = mem_open,                               //打开设备函数
                                                .release = mem_release,                         //关闭设备函数
                                                .read = mem_read2,                               //读设备数据函数
                                                .write = mem_write2,                             //向设备写数据函数
                                            }
};
// /*定义设备驱动文件结构体*/
// struct file_operations mem_fops =
// {
//     .open = mem_open,                               //打开设备函数
//     .release = mem_release,                         //关闭设备函数
//     .read = mem_read,                               //读设备数据函数
//     .write = mem_write,                             //向设备写数据函数
// };

static int create_cdev_node(cdev_node * node)
{

    int res;

    if(cdev_class == NULL)
    {
        return -1;
    }

    if(node->devno != 0)
    {
        #if 1 //static //静态注册设备
        register_chrdev_region(node->devno,1,node->name);//注册设备大小为1 的设备区域，该驱动只支持当前区域
        #endif        
    }
    else
    {
        #if 1 //dynamic 动态注册设备
        alloc_chrdev_region(&node->devno , 0, 1,node->name);//注册设备大小为1 的设备区域        
    }




    #endif
    printk("into the cdev_add_del_init\n");
    node->mem_spvm = (char *)vmalloc(MEM_MALLOC_SIZE); //开辟内存缓冲区
    if (node->mem_spvm == NULL)
        printk("vmalloc failed! \n");
    else
        printk("vmalloc successfully! addr=0x%x\n", (unsigned int)(node->mem_spvm));
    node->cdev = cdev_alloc();                       //动态分配一个新的字符设备对象
    if (node->cdev == NULL)
    {
        printk("cdev_alloc failed! \n");
        return 0;
    }
    cdev_init(node->cdev, &node->mem_fops);                 //初始化字符设备对象
    node->cdev->owner = THIS_MODULE;                  //初始化设备持有者
    res = cdev_add(node->cdev, node->devno, 1);             //将字符设备加入内核系统
    if (res)
    {
        cdev_del(node->cdev);                         //添加失败，删除设备驱动
        node->cdev = NULL;                            //添加失败，释放缓冲区
        printk("cdev add Error\n");
    }
    else
    {
        printk("cdev add OK\n");
    }

    // device_create(cdev_class,NULL,node->devno,NULL,node->name);/* sys/class/创建节点   节点名依据node->devno */    /* /dev/创建节点，节点名依据node->name */
    return node->devno;
}

static void destroy_cdev_node(cdev_node * node)
{
    // device_destroy(cdev_class,node->devno);//销毁设备节点

    printk("into cdev_add_del_exit\n");
    if (node->cdev != NULL)
        cdev_del(node->cdev);                         //从内核中将设备删除
    printk("cdev del OK\n");
    if (node->mem_spvm != NULL)
        vfree(node->mem_spvm);                            //释放缓冲区空间


    unregister_chrdev_region(node->devno,1);//删除设备区域
}

int __init cdev_add_del_init (void)
{

    cdev_class = class_create(THIS_MODULE,"cdev_class");
	if(IS_ERR(cdev_class)){
		printk("rfid class create failed\n");
		// unregister_chrdev(MAJOR(devno),"rfid_control");
		return PTR_ERR(cdev_class);
	}


    /* 必须要静态或者动态注册成功，才能在/proc/devices下看到设备 */

    /* register_chrdev 函数会占用主设备号下的所有次设备号，可用下列函数实现对指定次设备号的引用 */
    create_cdev_node(&node1);
    create_cdev_node(&node2);
    printk("out the cdev_add_del_init\n");
    return 0;
}

void __exit cdev_add_del_exit (void)
{

    destroy_cdev_node(&node1);
    destroy_cdev_node(&node2);
    class_destroy(cdev_class);//销毁类
    printk("vfree ok! \n");
    printk("out cdev_add_del_exit\n");
}

/*设备打开函数定义*/
int mem_open(struct inode *ind, struct file *filp)
{
    printk("open vmalloc space\n");
    try_module_get(THIS_MODULE);                  //模块引用计数器自加
    printk("open vmalloc space success\n");
    return 0;
}

/*设备读函数定义*/
ssize_t mem_read(struct file *filp, char *buf, size_t size, loff_t *lofp)
{
    int res = -1;
    char *tmp;
    printk("copy NODE1 data to the user space\n");
    tmp = node1.mem_spvm;
    if (size > MEM_MALLOC_SIZE)                   //判断读取数据的大小
        size = MEM_MALLOC_SIZE;
    if (tmp != NULL)
        res = copy_to_user(buf, tmp, size);       //将内核输入写入用户空间
    if (res == 0)
    {
        printk("copy data success and the data is:%s\n", tmp);    //显示读取的数据
        return size;
    }
    else
    {
        printk("copy data fail to the user space\n");
        return 0;
    }
}

/*设备写函数定义*/
ssize_t mem_write(struct file *filp, const char *buf, size_t size, loff_t *lofp)
{
    int res = -1;
    char *tmp;
    printk("read NODE1 data from the user space\n");
    tmp = node1.mem_spvm;
    if (size > MEM_MALLOC_SIZE)                    //判断输入数据的大小
        size = MEM_MALLOC_SIZE;
    if (tmp != NULL)
        res = copy_from_user(tmp, buf, size);      //将用户输入数据写入内核空间
    if (res == 0)
    {
        printk("read data success and the data is:%s\n", tmp);    //显示写入的数据
        return size;
    }
    else
    {
        printk("read data from user space fail\n");
        return 0;
    }
}


/*设备读函数定义*/
ssize_t mem_read2(struct file *filp, char *buf, size_t size, loff_t *lofp)
{
    int res = -1;
    char *tmp;
    printk("copy NODE2 data to the user space\n");
    tmp = node2.mem_spvm;
    if (size > MEM_MALLOC_SIZE)                   //判断读取数据的大小
        size = MEM_MALLOC_SIZE;
    if (tmp != NULL)
        res = copy_to_user(buf, tmp, size);       //将内核输入写入用户空间
    if (res == 0)
    {
        printk("copy data success and the data is:%s\n", tmp);    //显示读取的数据
        return size;
    }
    else
    {
        printk("copy data fail to the user space\n");
        return 0;
    }
}

/*设备写函数定义*/
ssize_t mem_write2(struct file *filp, const char *buf, size_t size, loff_t *lofp)
{
    int res = -1;
    char *tmp;
    printk("read NODE2 data from the user space\n");
    tmp = node2.mem_spvm;
    if (size > MEM_MALLOC_SIZE)                    //判断输入数据的大小
        size = MEM_MALLOC_SIZE;
    if (tmp != NULL)
        res = copy_from_user(tmp, buf, size);      //将用户输入数据写入内核空间
    if (res == 0)
    {
        printk("read data success and the data is:%s\n", tmp);    //显示写入的数据
        return size;
    }
    else
    {
        printk("read data from user space fail\n");
        return 0;
    }
}

/*设备关闭函数定义*/
int mem_release(struct inode *ind, struct file *filp)
{
    printk("close vmalloc space\n");
    module_put(THIS_MODULE);                       //模块引用计数器自减
    printk("close vmalloc space success\n");
    return 0;
}

module_init(cdev_add_del_init);                   //模块加载
module_exit(cdev_add_del_exit);                   //模块卸载