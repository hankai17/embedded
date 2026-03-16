#include <linux/module.h>
#include <linux/errno.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/kernel.h>
#include <linux/types.h>
#include <linux/fcntl.h>
#include <linux/interrupt.h>
#include <linux/ioport.h>
#include <linux/in.h>
#include <linux/skbuff.h>
#include <linux/slab.h>
#include <linux/spinlock.h>
#include <linux/string.h>
#include <linux/init.h>
#include <linux/bitops.h>
#include <linux/delay.h>
#include <linux/ip.h>
#include <asm/system.h>
#include <asm/io.h>
#include <asm/irq.h>

static struct net_device *vnet_dev;

static void emulator_rx_packet(struct sk_buff *skb, struct net_device *dev) {   // 参考LDD3
    unsigned char *type;
    struct iphdr *ih;
    struct ethhdr *ethhdr;
    struct sk_buff *rx_skb;
    __be32 *saddr, *daddr, tmp;
    unsigned char    tmp_dev_addr[ETH_ALEN];

    ethhdr = (struct ethhdr *)skb->data;                            // 对调"源/目"mac地址
    memcpy(tmp_dev_addr, ethhdr->h_dest, ETH_ALEN);
    memcpy(ethhdr->h_dest, ethhdr->h_source, ETH_ALEN);
    memcpy(ethhdr->h_source, tmp_dev_addr, ETH_ALEN);
    ih = (struct iphdr *)(skb->data + sizeof(struct ethhdr));       // 对调"源/目"ip地址
    saddr = &ih->saddr;
    daddr = &ih->daddr;
    tmp = *saddr;
    *saddr = *daddr;
    *daddr = tmp;
    //((u8 *)saddr)[2] ^= 1;                                        // change the third octet (class C)
    //((u8 *)daddr)[2] ^= 1;
    type = skb->data + sizeof(struct ethhdr) + sizeof(struct iphdr);
    //printk("tx package type = %02x\n", *type);
    *type = 0;                                                      // 0表示reply 原来0x8表示ping
    ih->check = 0;                                                  // and rebuild the checksum (ip needs it)
    ih->check = ip_fast_csum((unsigned char *)ih,ih->ihl);
    
    rx_skb = dev_alloc_skb(skb->len + 2);                           // 构造一个sk_buff
    skb_reserve(rx_skb, 2);                                         // align IP on 16B boundary
    memcpy(skb_put(rx_skb, skb->len), skb->data, skb->len);

    rx_skb->dev = dev;                                              // Write metadata, and then pass to the receive level
    rx_skb->protocol = eth_type_trans(rx_skb, dev);
    rx_skb->ip_summed = CHECKSUM_UNNECESSARY;                       // don't check it
    dev->stats.rx_packets++;
    dev->stats.rx_bytes += skb->len;
    netif_rx(rx_skb);                                               // 往上层提交sk_buff
}

static int virt_net_send_packet(struct sk_buff *skb,
        struct net_device *dev) {
    static int cnt = 0;
    printk("virt_net_send_packet cnt = %d\n", ++cnt);
                                        // 对于真实的网卡, 把skb里的数据通过网卡发送出去
    netif_stop_queue(dev);              // 停止该网卡的队列
    // ...... 把skb的数据写入网卡
    emulator_rx_packet(skb, dev);       // 构造一个假的sk_buff上报
    dev_kfree_skb(skb);
    netif_wake_queue(dev);              // 数据全部发送出去后,唤醒网卡的队列
    dev->stats.tx_packets++;            // 更新统计信息
    dev->stats.tx_bytes += skb->len;
    return 0;
}

static int virt_net_init(void) {
    vnet_dev = alloc_netdev(0, "vnet%d", ether_setup);  // alloc_etherdev 1 分配一个net_device结构体
    vnet_dev->hard_start_xmit = virt_net_send_packet;   // 2 设置发送函数 // 不设置的话 直接给这个vnet配置ip 本机ping竟可以ping通(因为到不了这一层)
    vnet_dev->dev_addr[0] = 0x08;                       // 设置MAC地址
    vnet_dev->dev_addr[1] = 0x89;
    vnet_dev->dev_addr[2] = 0x89;
    vnet_dev->dev_addr[3] = 0x89;
    vnet_dev->dev_addr[4] = 0x89;
    vnet_dev->dev_addr[5] = 0x11;
    vnet_dev->flags           |= IFF_NOARP;             // 设置下面两项才能ping通
    vnet_dev->features        |= NETIF_F_NO_CSUM;    
    //register_netdevice(vnet_dev);                     // 3 注册
    register_netdev(vnet_dev);
    return 0;
}

static void virt_net_exit(void) {
    unregister_netdev(vnet_dev);
    free_netdev(vnet_dev);
}

module_init(virt_net_init);         // 参考 drivers\net\cs89x0.c
module_exit(virt_net_exit);

MODULE_AUTHOR("thisway.diy@163.com,17653039@qq.com");
MODULE_LICENSE("GPL");

