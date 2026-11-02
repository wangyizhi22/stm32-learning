#define _CRT_SECURE_NO_WARNINGS   /* 放行 scanf 等函数的安全警告；Mac 的 clang 不管它，无副作用 */

#include <stdio.h>    /* 本文件用到了 printf、fopen、fputc、fputs、fwrite、fclose，都在这里声明 */
#include <stdlib.h>   /* 本文件没用到，保留 */
#include <time.h>     /* 本文件没用到，保留 */
#include <string.h>   /* 本文件没用到，保留 */
#include <math.h>     /* 本文件没用到，保留 */

/* ============================================================
 * 第 81 课：文件——三种写出文件的方式
 * ------------------------------------------------------------
 * 本课重点：
 *   1. fopen 用 "w" 打开（或新建）文件：只写、会覆盖原内容
 *   2. fputc：一次写一个字符
 *   3. fputs：一次写一个字符串
 *   4. fwrite：一次写一块二进制数据（每个元素多大 × 元素个数）
 *   5. 写完要 fclose 关文件，数据才会真正落盘
 * ============================================================ */

int main()
{
    /* 知识点：fopen(路径, "w") 以"只写"方式打开文件；
     *   文件不存在就新建，已存在就清空后从头写（覆盖）。
     * 易错点：打开失败会返回 NULL，这里老师先略过判断；
     *   路径最好写绝对路径，否则会在"当前工作目录"里找文件。 */
    FILE *file = fopen("/Users/macbook/Desktop/wyz/c code/文件学习.txt", "w");

    /* 知识点：fputc 一次只写一个字符，把 'H' 的 ASCII 码写进文件。
     *   返回值：成功返回写进去的那个字符，失败返回 EOF(-1)。 */
    int c = fputc('H', file);
    fputc('e', file);
    fputc('l', file);
    fputc('l', file);
    fputc('o', file);
    fputc(' ', file);
    fputc('W', file);
    fputc('o', file);
    fputc('r', file);
    fputc('l', file);
    fputc('d', file);

    /* 知识点：上面一堆 fputc 拼出 "Hello World"；
     *   c 存的是第一个字符 'H'，%c 打印出来就是 H。 */
    printf("%c\n", c);

    /* 知识点：fputs 一次写一个字符串，一句顶上面 11 个 fputc。
     *   注意：它不会自动在末尾加换行 \n。
     *   返回值：成功返回一个 >=0 的数，失败返回 EOF(-1)。 */
    int s = fputs("Hello World", file);
    printf("%d\n", s);

    /* 知识点：fwrite 一次写一整块二进制数据，参数顺序是
     *   fwrite(首地址, 每个元素多大, 元素个数, 文件指针)
     *   sizeof(int)=4，5 个 int 一共 4×5=20 字节，把内存里的原始字节照搬进文件。
     * 易错点：fwrite 写的是"内存里的原始字节"，不是文本，
     *   所以用记事本打开会看到乱码，要按十六进制看。 */
    int arr[] = { 1, 2, 3, 4, 5 };
    size_t w = fwrite(arr, sizeof(int), 5, file);

    /* 知识点：fwrite 返回"实际写进去的元素个数"，这里应为 5。
     * 易错点（本课踩过的坑）：
     *   原来写成 printf("%d\n", fwrite(arr, sizeof(int), 5, file));
     *   这个 printf 里的 fwrite 会真的再写一次文件，数组被写了两遍！
     *   正确做法：先存返回值再打印，fwrite 只执行一次。
     *   另外 fwrite 返回 size_t，要用 %zu 打印，%d 属于类型不匹配。 */
    printf("%zu\n", w);

    fclose(file);   /* 知识点：关文件，把缓冲区里的数据真正写到硬盘；不关可能丢数据。 */
    return 0;
}
