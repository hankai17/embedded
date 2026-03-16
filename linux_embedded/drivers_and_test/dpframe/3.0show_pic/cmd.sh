./configure --prefix=/home/book/linux_embedded/drivers_and_test/dpframe/3.0show_pic/libjpeg-turbo-1.2.1/tmp --host=arm-linux

cp include/* /work/tools/gcc-3.4.5-glibc-2.3.6/arm-linux/include/ -d -rf
cp lib/* /work/tools/gcc-3.4.5-glibc-2.3.6/arm-linux/lib/ -d 

arm-linux-gcc jpg2rgb.c -ljpeg

奇怪的现象: 不用把库拷贝到arm板子上 可以直接运行 
可能不奇怪 只要把a.out的代码 加载到arm内存就行了

