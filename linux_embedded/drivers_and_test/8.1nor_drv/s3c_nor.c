#include <linux/module.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/device.h>
#include <linux/platform_device.h>
#include <linux/mtd/mtd.h>
#include <linux/mtd/map.h>
#include <linux/mtd/partitions.h>
#include <asm/io.h>

static struct map_info *s3c_nor_map;
static struct mtd_info *s3c_nor_mtd;

static struct mtd_partition s3c_nor_parts[] = {
    [0] = {
        .name   = "bootloader_nor",
        .size   = 0x00040000,
        .offset    = 0,
    },
    [1] = {
        .name   = "root_nor",
        .offset = MTDPART_OFS_APPEND,
        .size   = MTDPART_SIZ_FULL,
    }
};

static int s3c_nor_init(void) {
    s3c_nor_map = kzalloc(sizeof(struct map_info), GFP_KERNEL);;            // 1 分配map_info结构体
    s3c_nor_map->name = "s3c_nor";                                          // 2 设置: 物理基地址(phys), 大小(size), 位宽(bankwidth), 虚拟基地址(virt)
    s3c_nor_map->phys = 0;
    s3c_nor_map->size = 0x1000000; /* >= NOR的真正大小 */
    s3c_nor_map->bankwidth = 2;
    s3c_nor_map->virt = ioremap(s3c_nor_map->phys, s3c_nor_map->size);
    simple_map_init(s3c_nor_map);
    printk("use cfi_probe\n");
    s3c_nor_mtd = do_map_probe("cfi_probe", s3c_nor_map);                   // 3 使用: 调用NOR FLASH协议层提供的函数来识别 // 跟 nand_scan差不多
    if (!s3c_nor_mtd) {
        printk("use jedec_probe\n");
        s3c_nor_mtd = do_map_probe("jedec_probe", s3c_nor_map);
    }
    if (!s3c_nor_mtd) {        
        iounmap(s3c_nor_map->virt);
        kfree(s3c_nor_map);
        return -EIO;
    }
    add_mtd_partitions(s3c_nor_mtd, s3c_nor_parts, 2);                      // 4 add_mtd_partitions
    return 0;
}

static void s3c_nor_exit(void) {
    del_mtd_partitions(s3c_nor_mtd);
    iounmap(s3c_nor_map->virt);
    kfree(s3c_nor_map);
}

module_init(s3c_nor_init);          // 参考 drivers\mtd\maps\physmap.c
module_exit(s3c_nor_exit);

MODULE_LICENSE("GPL");

// chip结构体是内核(正确来说是mtd层)的给底层设备提供的骨架 是内核mtd层用于依靠回调实现nand协议("握手"|片选|读写|擦除等)的
// 内核mtd层 的上一层是 内核的块设备层(hankai3.4.2) 内核的块设备层是内核边界 对接的是vfs的输出

// 同理 内核mtd层不仅仅实现了nand的协议 还有nor协议(cfi jedec)
// 为何不需要设置回调函数? 难道大家都遵守nor flash的协议？
