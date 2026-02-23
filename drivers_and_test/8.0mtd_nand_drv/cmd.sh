make menuconfig 去掉MTD nand flash驱动
使用网络挂载根文件系统
    因为nand flash驱动没有了 也识别不出来片上的nand flash
    

OpenJTAG> print
bootcmd=nand read.jffs2 0x30007FC0 kernel; bootm 0x30007FC0
bootdelay=2
baudrate=115200
ethaddr=08:00:3e:26:0a:5b
netmask=255.255.255.0
mtdids=nand0=nandflash0
mtdparts=mtdparts=nandflash0:256k@0(bootloader),128k(params),2m(kernel),-(root)
bootargs=noinitrd root=/dev/mtdblock3 init=/linuxrc console=ttySAC0
ipaddr=192.168.100.150
serverip=192.168.100.100
stdin=serial
stdout=serial
stderr=serial
partition=nand0,0
mtddevnum=0
mtddevname=bootloader

Environment size: 449/131068 bytes


#set bootargs noinitrd root=/dev/nfs nfsroot=192.168.1.155:/work/nfs_root/fs_mini_mdev_new_digitpic ip=192.168.100.17:192.168.1.155:192.168.1.1:255.255.255.0::eth0:off init=/linuxrc console=ttySAC0

使用工具 
1.格式化nand flash 某块分区  默认yaffi2文件系统 
2.挂载某一目录

