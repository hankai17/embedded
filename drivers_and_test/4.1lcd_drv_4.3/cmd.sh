#make menuconfig && make uImage && make modules
#cp /work/system/linux-2.6.22.6/arch/arm/boot/uImage /home/book/linux_embedded/drivers_and_test/4.1lcd_drv_4.3
#cp /work/system/linux-2.6.22.6/drivers/video/cfb*.ko /home/book/linux_embedded/drivers_and_test/4.1lcd_drv_4.3/
#nfs 30000000 192.168.1.101://home/book/linux_embedded/drivers_and_test/4.1lcd_drv_4.3/uImage
#bootm 30000000
echo hello > /dev/tty1
cat lcd.ko > /dev/fb0

tty1::askfirst:-/bin/sh     # 输入为tty1 输出为shell 
                            # tty1 源码fbcon.c 里面有与fbi交互细节
                            # 流程是: 按键驱动触发tty1 然后 tty1输出到shell
