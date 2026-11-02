/* ============================================================
 * 第 68 课：结构体
 * ------------------------------------------------------------
 * 本课重点：
 *   1. 用 struct 把不同类型的数据（姓名、年龄、身高）打包成一个整体
 *   2. 先定义结构体类型，再用它声明变量；C 语言里类型名要带 struct 关键字
 *   3. 用点号 . 访问成员，字符数组成员要用 strcpy 赋值
 * ============================================================ */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

/* 知识点：struct 只是"定义一个类型"，就像 int 一样，此时并没有分配内存。
 * 真正分配内存是在下面写 struct girlfriend gf1; 的时候。
 * 成员按声明顺序依次存放，name 占 100 字节，age 占 4 字节，height 占 4 字节。
 * 易错点：右花括号后面这个分号不能丢，写成 } 会报
 *         "expected ';' after struct definition"。 */
struct girlfriend
{
    /* 知识点：姓名是字符串，必须用字符数组来存，不能写成 char *name;
     * 100 表示最多放 99 个字符，最后 1 个字节留给字符串结束符 '\0'。
     * 易错点：如果只写 char name[3]; 再 strcpy 进去 "jz"，看似刚够，
     *         其实加上 '\0' 需要 4 字节，会越界破坏后面的成员。 */
    char name[100];
    int age;
    float height;
};


int main()
{
    /* 知识点：声明一个 struct girlfriend 类型的变量，此时才真正在栈上分配内存。
     * 易错点：C 语言里不能只写 girlfriend gf1;，必须带上 struct 关键字
     *         （除非用 typedef 起了别名），否则编译器会报 "unknown type name"。
     * 另外，局部变量不初始化时成员里是随机值，所以下面要逐个赋值。 */
    struct girlfriend gf1;
    /* 知识点：name 是数组，数组名可以理解成地址常量，不能被整体赋值。
     * 易错点：写成 gf1.name = "jz"; 会报
     *         "array type 'char[100]' is not assignable"，
     *         必须用 strcpy 把字符一个个拷进数组里。 */
    strcpy(gf1.name, "jz");
    /* 知识点：普通成员用"变量名.成员名"来访问，点号相当于"打开盒子取出这一格"。 */
    gf1.age = 18;
    gf1.height = 1.7;
    /* 知识点：height 是 float，printf 用 %f；age 是 int，用 %d。
     * 易错点：把 %f 和 %d 写反了，输出会变成乱码或 0，编译时通常不会报错，很难查。 */
    printf("name:%s\n", gf1.name);
    printf("age:%d\n", gf1.age);
    printf("height:%f\n", gf1.height);



    /* 知识点：同一个结构体类型可以声明任意多个变量，gf2 和 gf1 各自有一份独立的成员，
     * 改 gf2.age 不会影响 gf1.age。
     * 另一种更简洁的写法是在声明时用初始化列表一步到位：
     *     struct girlfriend gf2 = {"jz2", 18, 1.7f};
     * 大括号里的值和成员声明顺序必须一一对应。 */
    struct girlfriend gf2;
    strcpy(gf2.name, "jz2");
    gf2.age = 18;
    gf2.height = 1.7;
    printf("name:%s\n", gf2.name);
    printf("age:%d\n", gf2.age);
    printf("height:%f\n", gf2.height);



   

    return 0;
}

