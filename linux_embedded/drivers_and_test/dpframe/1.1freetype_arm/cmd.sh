./configure --host=arm-linux
make
make DESTDIR=$PWD/tmp install

基本上都是拷贝到交叉编译工具链的 /work/tools/gcc-3.4.5-glibc-2.3.6/arm-linux/
cp /home/book/linux_embedded/drivers_and_test/dpframe/1.1freetype_arm/freetype-2.4.10/tmp/usr/local/include/* . -d -rf
cp /home/book/linux_embedded/drivers_and_test/dpframe/1.1freetype_arm/freetype-2.4.10/tmp/usr/local/lib/libfreetype.* -d .
库文件也拷贝到 开发板/lib/目录下

arm-linux-gcc  -o example1 1.0show_front.c  -lfreetype -lm
