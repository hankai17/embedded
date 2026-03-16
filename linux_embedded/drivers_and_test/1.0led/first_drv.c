#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/delay.h>
#include <asm/uaccess.h>
#include <asm/irq.h>
#include <asm/io.h>
#include <asm/arch/regs-gpio.h>
#include <asm/hardware.h>

static struct class *firstdrv_class;
static struct class_device	*firstdrv_class_dev;
volatile unsigned long *gpfcon = NULL;
volatile unsigned long *gpfdat = NULL;
int major;

static int first_drv_open(struct inode *inode, struct file *file) {
    //printk("first_drv_open\n");
    // 配置GPF4,5,6为输出
    *gpfcon &= ~((0x3<<(4*2)) | (0x3<<(5*2)) | (0x3<<(6*2)));
    *gpfcon |= ((0x1<<(4*2)) | (0x1<<(5*2)) | (0x1<<(6*2)));
    return 0;
}

static ssize_t first_drv_write(struct file *file,
        const char __user *buf, size_t count, loff_t * ppos) {
    int val;
    copy_from_user(&val, buf, count);
    if (val == 1) {
    	*gpfdat &= ~((1<<4) | (1<<5) | (1<<6)); // 点灯
    } else {
    	*gpfdat |= (1<<4) | (1<<5) | (1<<6);    // 灭灯
    }
    return 0;
}

static struct file_operations first_drv_fops = {
    .owner  =   THIS_MODULE,                    //宏 推向编译模块时自动创建的__this_module变量
    .open   =   first_drv_open,
    .write  =   first_drv_write,
};

static int first_drv_init(void) {
	major = register_chrdev(0, "first_drv", &first_drv_fops);   // 注册字符设备以及设备名称 cat /proc/devices 
                                                                // 早期的 Linux 驱动中，驱动注册字符设备后，需要 mknod /dev/xxx c 主设备号 次设备号 才能生成 /dev 下的设备文件（应用层才能通过 open ("/dev/xxx") 访问驱动）
                                                                // class_create + class_device_create 是 Linux 2.6 内核引入的机制，目的是让内核自动通知 udev（用户态设备管理工具）创建 /dev 下的设备节点，无需手动 mknod
	firstdrv_class = class_create(THIS_MODULE, "firstdrv");     // 创建设备类：/sys/class/firstdrv（udev依赖这个目录自动创建设备节点）
	firstdrv_class_dev = class_device_create(firstdrv_class,
            NULL, MKDEV(major, 0), NULL, "xyz");                // 创建类设备：基于上面创建的 “设备类”，在 /sys/class/firstdrv/ 下创建具体的设备文件（比如 xyz），并通知 udev 自动在 /dev/ 目录下生成对应的设备节点 /dev/xyz
	gpfcon = (volatile unsigned long *)ioremap(0x56000050, 16);
	gpfdat = gpfcon + 1;
	return 0;
}

static void first_drv_exit(void) {
    unregister_chrdev(major, "first_drv");
    class_device_unregister(firstdrv_class_dev);
    class_destroy(firstdrv_class);
    iounmap(gpfcon);
}

module_init(first_drv_init);
module_exit(first_drv_exit);

MODULE_LICENSE("GPL");

