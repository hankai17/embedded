开发机(win7):
    netsh interface portproxy add v4tov4 listenaddress=192.168.0.114 listenport=1046 connectaddress=192.168.100.101 connectport=22

编译机(win7-ubuntu):
    /home/book/linux_embedded/linux-2.6.22.6/drivers_and_test/ *(rw,sync,no_root_squash)
    exportfs -r

git机(win10):
    vim ~/.ssh/config 
    host 192.168.0.114
        HostKeyAlgorithms +ssh-rsa
        PubkeyAcceptedKeyTypes +ssh-rsa
        KexAlgorithms +diffie-hellman-group1-sha1
        Ciphers +aes256-cbc
    sshfs -o HostKeyAlgorithms=+ssh-rsa,PubkeyAcceptedKeyTypes=+ssh-rsa,reconnect,uid=0,gid=0,allow_other -p 1046 book@192.168.0.114:/home/book/linux_embedded /root/linux_embedded/

arm板:
    400MHZ主频    ARM920T内核  NandFlash_256MB_8bit NorFlash_2M SDRAM_32*2MB_133MHZ_32bit LCD_4.3
    umount /root/CLionProjects/linux_embedded/
    ip addr flush dev eth0 && ip addr add 192.168.100.17/24 dev eth0 && mount -t nfs -o nolock,vers=2 192.168.100.101:/home/book/linux_embedded/drivers_and_test/ /mnt


#make menuconfig && make uImage && make modules
#cp arch/arm/boot/uImage /home/book/linux_embedded/drivers_and_test/4.1lcd_drv_4.3
#cp drivers/video/cfb*.ko /home/book/linux_embedded/drivers_and_test/4.1lcd_drv_4.3/
#nfs 30000000 192.168.100.101://home/book/linux_embedded/drivers_and_test/4.1lcd_drv_4.3/uImage
#bootm 30000000
