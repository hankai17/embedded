./configure && make
gcc -o example1 1.c -I /home/book/linux_embedded/drivers_and_test/dpframe/1.1freetype/freetype-2.4.10/include/   -lfreetype -lm
gcc -o example1 example1.c -finput-charset=GBK -fexec-charset=UTF-8  -I /home/book/linux_embedded/drivers_and_test/dpframe/1.1freetype/freetype-2.4.10/include/   -lfreetype -lm

宽字符（wchar_t）存储的是Unicode 码点（0x97e6/4e1c/5c71），而ce a4/b6 ab/c9 bd是 “韦东山” 的GBK 字节编码，编译器会自动完成 GBK→Unicode 的转换
-finput-charset=gbk 的核心是解决 “源码编码识别错误”，避免编译报错，不负责编码转换
wchar_t的本质是 “字符的唯一标识（码点）所以存储为unicod码 全球通用 即使指定了-fexec-charset=UTF-8 宽字符不受影响

