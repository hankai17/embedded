#make menuconfig
#Device Drivers
#HID Device
#USB Human Interface Device (full HID) support 改为空
#make menuconfig && make uImage
#cp /work/system/linux-2.6.22.6/arch/arm/boot/uImage /home/book/linux_embedded/drivers_and_test/6.0usb_drv
#nfs 30000000 192.168.1.101://home/book/linux_embedded/drivers_and_test/6.0usb_drv/uImage
#bootm 30000000



found usbmouse
bcdUSB 110
VID 248a
PID 8514
