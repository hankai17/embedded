insmod ko
格式化: mkdosfs /dev/ramblock
挂接:  mount /dev/ramblock /tmp
[分区]: fdisk /dev/ramblock
    柱面: (1(2(3(4(5.....(30(31(32)31)30)......5)4)3)2)1)
    m(help)
    n(添加新分区) p(主分区) 1(第一个主分区) 1(第一个柱面 默认1~32 这里写1即从外1环作为第一个柱面开始) 5(即第五个柱面结束 即第一个柱面是1~5)
    p(查看创建好的第一个分区)
    n(添加新分区) p(主分区) 2(第一个主分区) 6(第一个柱面 默认1~32 这里写6即从外6环作为第一个柱面开始) 32(即第五个柱面结束 即第一个柱面是6~32)
    p(查看创建好的第一个分区和第二个分区)
    w(保存)
    ls /dev/ramblock* 出现两个块设备
    分别格式化 mkdosfs /dev/ramblock1
    分别挂接 mount /dev/ramblock1 /tmp1
读写文件: vim /tmp/1.txt
sync 或者 umount 可以强制落盘
取消: umount /tmp       可以看到文件都没有了
挂接:  mount /dev/ramblock /tmp     可以看到又有文件了
cat /dev/ramblock > /mnt/1.bin
sudo mount -o loop 1.bin /mnt


p
Partition number (1-4): 1
First cylinder (1-32, default 1): 1
Last cylinder or +size or +sizeM or +sizeK (1-32, default 32): 5

Command (m for help): p

Disk /dev/ramblock: 1 MB, 1048576 bytes
2 heads, 32 sectors/track, 32 cylinders
Units = cylinders of 64 * 512 = 32768 bytes

        Device Boot      Start         End      Blocks  Id System
/dev/ramblock1               1           5         144  83 Linux

Command (m for help): n
Command action
   e   extended
   p   primary partition (1-4)
p
Partition number (1-4): 2
First cylinder (6-32, default 6): Using default value 6
Last cylinder or +size or +sizeM or +sizeK (6-32, default 32): Using default value 32

Command (m for help): p

Disk /dev/ramblock: 1 MB, 1048576 bytes
2 heads, 32 sectors/track, 32 cylinders
Units = cylinders of 64 * 512 = 32768 bytes

        Device Boot      Start         End      Blocks  Id System
/dev/ramblock1               1           5         144  83 Linux
/dev/ramblock2               6          32         864  83 Linux

