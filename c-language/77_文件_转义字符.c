#define _CRT_SECURE_NO_WARNINGS   /* 让 VS 放行 scanf 等"不安全"函数；Mac 的 clang 不管这行，留着无副作用 */

#include <stdio.h>
#include <stdlib.h>   /* malloc、calloc、realloc、free 四个函数都声明在这里 */
#include <time.h>     /* 本文件没用到，保留 */
#include <string.h>   

int main()
{ 
    char* file = "C:\\Users\\Administrator\\Desktop\\test.txt";  /* 文件路径 */
    //.   \为转义字符
    //    知识点：C 里字符串是 char 数组，\ 是转义字符，\n 是换行，\\ 才表示一个 \。
    //     所以路径里的 \ 都要写成 \\，否则编译器会当成转义字符，报错或路径不对。
    //eg：  "shi字符串的开头
    //.        \"才是引号
    
    return 0;
}
