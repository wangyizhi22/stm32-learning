/* ============================================================
 * 第 55 课：void 类型指针
 * ------------------------------------------------------------
 * 本课重点：
 *   1. void * 是"无类型指针"：任何类型的地址都能装进去，
 *      但它自己不知道自己指向什么，所以不能直接解引用（*p），
 *      也不能做 p+1 这种指针运算，必须先强制类型转换。
 *   2. 只要告诉我们"从哪个地址开始、占多少字节"，就能用
 *      memcpy 按字节搬运内存，从而写出一个"万能交换"函数，
 *      int / double / char / 结构体都共用同一个 swap。
 *   3. sizeof 的结果类型是 size_t（无符号整数），要打印它用
 *      %zu；用 %d 打印属于格式符与参数类型不匹配。
 * ============================================================ */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

// 通用交换函数：能交换任意类型
/* 知识点：为什么参数是 void*？
 *   如果写成 int*，这个函数就只能交换 int。
 *   void* 是 C 里的"通用指针"，任何类型的地址都能隐式转成
 *   它，函数内部再按字节（char*）去操作，就与具体类型无关了。
 *   注意：void* 不能直接 *a 取值，因为它不知道要取几个字节；
 *   这里交给 memcpy 用 size 指定字节数，绕开了这个问题。 */
void swap(void* a, void* b, size_t size) {
    // 用 temp 做中转，逐字节交换
    /* 易错点：char temp[size]; 是变长数组（VLA），size 在运行时
     *   才确定，C99 起才支持；MSVC 不支持 VLA，在 Windows 的
     *   Visual Studio 里这样写会报错，可改用 malloc/free。
     *   另外 size 很大时它开在栈上，可能栈溢出。 */
    char temp[size];          // 或者用 malloc

    /* 知识点：memcpy(目的地址, 源地址, 字节数) 只认字节，不认类型，
     *   所以 void* 和 char* 都能直接传给它。三步走：
     *   a -> temp，b -> a，temp -> b，就完成了交换。 */
    memcpy(temp, a, size);    // 把 a 的内容拷贝到 temp
    memcpy(a, b, size);       // 把 b 的内容拷贝到 a
    /* 易错点：这里原来写成了 memcpy(temp, b, size)，
     *   等于又把 b 复制了一遍到 temp，b 始终没被改写，
     *   结果就是"没换成功"。正确的源是 temp，目的是 b。 */
    memcpy(b, temp, size);    // 把 temp（原来的 a）的内容拷贝到 b
}

int main() {
    /* 知识点：调用时传的是 &x、&y，也就是地址，而不是 x、y 的值。
     *   因为 void* 只能接地址；而且只有拿到地址，函数才能改到
     *   调用者这边真正的变量（传值调用是改不了的）。
     *   sizeof(int) 告诉 swap 要搬 4 个字节。 */
    // 交换 int
    int x = 10, y = 20;
    printf("交换前: x=%d, y=%d\n", x, y);
    swap(&x, &y, sizeof(int));
    printf("交换后: x=%d, y=%d\n\n", x, y);

    // 交换 double
    double d1 = 1.5, d2 = 9.8;
    printf("交换前: d1=%.2f, d2=%.2f\n", d1, d2);
    swap(&d1, &d2, sizeof(double));
    printf("交换后: d1=%.2f, d2=%.2f\n\n", d1, d2);

    // 交换 char
    char c1 = 'A', c2 = 'Z';
    printf("交换前: c1=%c, c2=%c\n", c1, c2);
    swap(&c1, &c2, sizeof(char));
    printf("交换后: c1=%c, c2=%c\n\n", c1, c2);

    /* 知识点：同一个 swap 不用改一行代码，就能交换 double、char、
     *   结构体，因为"交换"的本质只是把两块内存的字节对调。
     *   只要 sizeof 算对字节数，类型是什么都无所谓。 */
    // 交换结构体
    typedef struct {
        int age;
        char name[20];
    } Person;

    Person p1 = {18, "Alice"};
    Person p2 = {25, "Bob"};

    printf("交换前: p1=%d/%s, p2=%d/%s\n", p1.age, p1.name, p2.age, p2.name);
    swap(&p1, &p2, sizeof(Person));
    printf("交换后: p1=%d/%s, p2=%d/%s\n", p1.age, p1.name, p2.age, p2.name);

    /* 知识点：sizeof(Person) 可能比 4 + 20 大，因为编译器会插入
     *   "填充字节"做内存对齐；不过 memcpy 按 sizeof 整块搬运，连
     *   填充字节一起换，所以结果依然正确。
     * 易错点：想打印 sizeof 的结果要用 %zu（类型是 size_t），
     *   写 printf("%d", sizeof(int)) 在 64 位下是类型不匹配。 */

    return 0;
}