#make menuconfig && make uImage
#cp /work/system/linux-2.6.22.6/arch/arm/boot/uImage /home/book/linux_embedded/drivers_and_test/5.0ts_drv
#nfs 30000000 192.168.1.101://home/book/linux_embedded/drivers_and_test/5.0ts_drv/uImage
#bootm 30000000

# 复用input子系统  主设备号是13 次设备号是128? ts0 还是没有?
# hexdump /dev/event0
            s              ms      type code   value
00000000  06 03 00 00 e0 7b 08 00  03 00 00 00 f5 01 00 00  |.....{..........|
00000010  06 03 00 00 f4 7b 08 00  03 00 01 00 d7 01 00 00  |.....{..........|
00000020  06 03 00 00 f7 7b 08 00  03 00 18 00 01 00 00 00  |.....{..........|
00000030  06 03 00 00 fb 7b 08 00  01 00 4a 01 01 00 00 00  |.....{....J.....|
00000040  06 03 00 00 ff 7b 08 00  00 00 00 00 00 00 00 00  |.....{..........|
00000050  06 03 00 00 5f c8 08 00  03 00 00 00 f1 01 00 00  |...._...........|
00000060  06 03 00 00 7b c8 08 00  00 00 00 00 00 00 00 00  |....{...........|
00000070  06 03 00 00 75 16 09 00  03 00 01 00 d6 01 00 00  |....u...........|
00000080  06 03 00 00 89 16 09 00  00 00 00 00 00 00 00 00  |................|
00000090  06 03 00 00 95 64 09 00  03 00 00 00 f0 01 00 00  |.....d..........|
000000a0  06 03 00 00 ab 64 09 00  00 00 00 00 00 00 00 00  |.....d..........|



# 应用层使用
按装lcd中的那3个驱动 + lcd.ko

./autogen.sh
echo "ac_cv_func_malloc_0_nonnull=yes" >arm-linux.cache
./configure --host=arm-linux --cache-file=arm-linux.cache --prefix=/home/book/linux_embedded/drivers_and_test/5.0ts_drv/tslib/tmp
make && make install

cp * / -rfd

# ls /dev/event0 
/dev/event0
# ls /dev/fb0 
/dev/fb0

vi /etc/ts.con 
module_raw input 

export TSLIB_TSDEVICE=/dev/event0
export TSLIB_CALIBFILE=/etc/pointercal
export TSLIB_CONFFILE=/etc/ts.conf
export TSLIB_PLUGINDIR=/lib/ts
export TSLIB_CONSOLEDEVICE=none
export TSLIB_FBDEVICE=/dev/fb0

ts_calibrate

cat /etc/pointercal 
-177 34708 -1891244 23098 -128 -2566376 65536# 

ts_test
