#include <linux/module.h>
#include <linux/types.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/ioport.h>
#include <linux/platform_device.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/slab.h>
#include <linux/clk.h>
#include <linux/mtd/mtd.h>
#include <linux/mtd/nand.h>
#include <linux/mtd/nand_ecc.h>
#include <linux/mtd/partitions.h>
#include <asm/io.h>
#include <asm/arch/regs-nand.h>
#include <asm/arch/nand.h>

struct s3c_nand_regs {
    unsigned long nfconf;
    unsigned long nfcont;
    unsigned long nfcmd;
    unsigned long nfaddr;
    unsigned long nfdata;
    unsigned long nfeccd0;
    unsigned long nfeccd1;
    unsigned long nfeccd;
    unsigned long nfstat;
    unsigned long nfestat0;
    unsigned long nfestat1;
    unsigned long nfmecc0;
    unsigned long nfmecc1;
    unsigned long nfsecc;
    unsigned long nfsblk;
    unsigned long nfeblk;
};

static struct nand_chip *s3c_nand;
static struct mtd_info *s3c_mtd;
static struct s3c_nand_regs *s3c_nand_regs;

static struct mtd_partition s3c_nand_parts[] = {
    [0] = {
        .name   = "bootloader",
        .size   = 0x00040000,
        .offset    = 0,
    },
    [1] = {
        .name   = "params",
        .offset = MTDPART_OFS_APPEND,
        .size   = 0x00020000,
    },
    [2] = {
        .name   = "kernel",
        .offset = MTDPART_OFS_APPEND,
        .size   = 0x00200000,
    },
    [3] = {
        .name   = "root",
        .offset = MTDPART_OFS_APPEND,           // 紧跟上一分区
        .size   = MTDPART_SIZ_FULL,             // 剩余所有空间
    }
};

static void s3c2440_select_chip(struct mtd_info *mtd,
        int chipnr) {
    if (chipnr == -1) {
        s3c_nand_regs->nfcont |= (1<<1);        // 取消选中: NFCONT[1]设置为1
    } else {
        s3c_nand_regs->nfcont &= ~(1<<1);       // 选中: NFCONT[1]设置为0
    }
}

static void s3c2440_cmd_ctrl(struct mtd_info *mtd,
        int dat, unsigned int ctrl) {
    if (ctrl & NAND_CLE) {
        s3c_nand_regs->nfcmd = dat;             // 发命令: NFCMMD=dat
    } else {
        s3c_nand_regs->nfaddr = dat;            // 发地址: NFADDR=dat
    }
}

static int s3c2440_dev_ready(struct mtd_info *mtd) {
    return (s3c_nand_regs->nfstat & (1<<0));
}

static int s3c_nand_init(void) {
    struct clk *clk;
    s3c_nand = kzalloc(sizeof(struct nand_chip), GFP_KERNEL);   // 1 分配一个nand_chip结构体
    s3c_nand_regs = ioremap(0x4E000000, sizeof(struct s3c_nand_regs));
    s3c_nand->select_chip = s3c2440_select_chip;                // 选中,发命令,发地址,发数据,读数据,判断状态的功能
    s3c_nand->cmd_ctrl    = s3c2440_cmd_ctrl;
    s3c_nand->IO_ADDR_R   = &s3c_nand_regs->nfdata;
    s3c_nand->IO_ADDR_W   = &s3c_nand_regs->nfdata;
    s3c_nand->dev_ready   = s3c2440_dev_ready;
    s3c_nand->ecc.mode    = NAND_ECC_SOFT;
                                                                // 3 硬件相关的设置: 根据NAND FLASH的手册设置时间参数
    clk = clk_get(NULL, "nand");                                // 使能NAND FLASH控制器的时钟
    clk_enable(clk);                                            // CLKCON'bit[4]
    /* HCLK=100MHz
     * TACLS:  发出CLE/ALE之后多长时间才发出nWE信号, 从NAND手册可知CLE/ALE和nWE可以同时发出,所以TACLS=0
     * TWRPH0: nWE的脉冲宽度, HCLK x ( TWRPH0 + 1 ), 从NAND手册可知它要>=12ns, 所以TWRPH0>=1
     * TWRPH1: nWE变为高电平后多长时间CLE/ALE才能变为低电平, 从NAND手册可知它要>=5ns, 所以TWRPH1>=0
     */
#define TACLS    0
#define TWRPH0   1
#define TWRPH1   0
    s3c_nand_regs->nfconf = (TACLS<<12) | (TWRPH0<<8) | (TWRPH1<<4);
    s3c_nand_regs->nfcont = (1<<1) | (1<<0);                    // NFCONT: BIT1-设置为1 取消片选 BIT0-设置为1 使能NAND FLASH控制器
    s3c_mtd = kzalloc(sizeof(struct mtd_info), GFP_KERNEL);     // 4 使用: nand_scan
    s3c_mtd->owner = THIS_MODULE;
    s3c_mtd->priv  = s3c_nand;
    nand_scan(s3c_mtd, 1);                                      // 识别NAND FLASH 构造mtd_info
    //add_mtd_device(s3c_mtd);                                  // 5 不分区
    add_mtd_partitions(s3c_mtd, s3c_nand_parts, 4);             // 5 4个分区
    return 0;
}

static void s3c_nand_exit(void) {
    del_mtd_partitions(s3c_mtd);
    kfree(s3c_mtd);
    iounmap(s3c_nand_regs);
    kfree(s3c_nand);
}

module_init(s3c_nand_init);         // drivers\mtd\nand\s3c2410.c drivers\mtd\nand\at91_nand.c
module_exit(s3c_nand_exit);

MODULE_LICENSE("GPL");

// chip结构体是内核(正确来说是mtd层)的给底层设备提供的骨架 是内核mtd层用于依靠回调实现nand协议("握手"|片选|读写|擦除等)的
// 内核mtd层 的上一层是 内核的块设备层(hankai3.4.2) 内核的块设备层是内核边界 对接的是vfs的输出
//
//
// nand(flash)的driver跟block的driver不同:
//       block驱动所依靠的内核骨架是 内核需要io所调度的驱动层设备的队列 以及 驱动层的消耗函数等
