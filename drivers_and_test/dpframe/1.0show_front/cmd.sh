cp 4.1lcd_drv_4.3/lcd.c /work/system/linux-2.6.22.6/drivers/video/
vim /work/system/linux-2.6.22.6/drivers/video/Makefile
#obj-$(CONFIG_FB_S3C2410)     += s3c2410fb.o
obj-$(CONFIG_FB_S3C2410)      += lcd.o

make menuconfig
[ ] Backlight & LCD device support  --->                                                                        | |  
  | |                                             Display device support  --->                                                                                | |  
  | |                                         <*> Support for frame buffer devices                                                                            | |  
  | |                                         [ ]   Enable firmware EDID                                                                                      | |  
  | |                                         [ ]   Enable Video Mode Handling Helpers                                                                        | |  
  | |                                         [ ]   Enable Tile Blitting Support                                                                              | |  
  | |                                         ---   Frame buffer hardware drivers                                                                             | |  
  | |                                         < >   Epson S1D13XXX framebuffer support                                                                        | |  
  | |                                         <*> S3C2410 LCD framebuffer support                                                                             | |  
  | |                                         [ ]   S3C2410 lcd debug messages                                                                                | |  
  | |                                         < > Virtual Frame Buffer support (ONLY FOR TESTING!)                                                            | |  
  | |                                             Console display driver support  --->                                                                        | |  
  | |                                         [*] Bootup logo  --->                      

cp /work/system/linux-2.6.22.6/arch/arm/boot/uImage /home/book/linux_embedded/drivers_and_test/dpframe/1.0show_front/
nfs 30000000 192.168.100.101:/home/book/linux_embedded/drivers_and_test/dpframe/1.0show_front/uImage
bootm 30000000
arm-linux-gcc -o show_front show_front.c
