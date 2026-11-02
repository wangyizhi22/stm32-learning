/* ============================================================
 * 第 69 课：结构体数组
 * ------------------------------------------------------------
 * 本课重点：
 *   1. 结构体是"自定义类型"，先定义类型，再用它造变量
 *   2. 结构体数组：同一个结构体类型连续存放多个元素
 *   3. 用下标 stuarr[i] 取出一个结构体，再用 . 访问成员
 *   4. 结构体之间可以直接整体赋值（值拷贝，不是共用内存）
 * ============================================================ */

#define _CRT_SECURE_NO_WARNINGS   /* 易错点：这是 Visual Studio 专用的宏，用来关掉 scanf/strcpy 的"不安全"警告；在 clang/gcc 下写不写都不影响编译，但保留它不影响可移植性 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

/* 知识点：struct student 是"类型定义"，编译器只是记下"一个学生长什么样"，
 * 这一步并不会分配任何内存；真正分配内存是在 main 里定义变量的时候。
 * 易错点：结尾的分号不能丢——`};` 少写分号会报
 *         error: expected ';' after struct definition
 */
struct student
{
    /* 知识点：字符串用字符数组存，100 表示最多放 99 个字符 + 1 个结束符 '\0'
     * 易错点：写成 char name[5]; 再存 "zhangsan"（8 个字符）就会越界，
     *         至少要有 strlen(内容) + 1 个字节，否则 '\0' 放不下，
     *         printf("%s") 会一直往后读到乱码甚至崩溃。
     */
    char name[100];
    int age;
};


int main()
{
    /* 知识点：花括号里的初始化顺序必须和成员声明顺序一致：
     * 先 name（char 数组），后 age（int）。
     * 易错点：写成 {18, "zhangsan"} 顺序反了，编译器会报类型不匹配，
     *         例如 error: incompatible pointer to integer conversion。
     */
    struct student stu1 = {"zhangsan", 18};
    struct student stu2 = {"lisi", 18};
    struct student stu3 = {"wangwu", 18};

    /* 知识点：struct student stuarr[3] 是"结构体数组"——内存里连着放 3 个
     * struct student，每个元素都同时含 name 和 age。
     * 这里用已有变量初始化，本质是把 stu1/stu2/stu3 的内容各拷贝一份进数组。
     * 易错点：数组初始化只能在定义时写。先定义 `struct student stuarr[3];`
     *         再写 `stuarr = {stu1, stu2, stu3};` 是错的：
     *         error: array type 'struct student[3]' is not assignable
     *         定义之后只能一个个元素赋值：stuarr[0] = stu1;
     */
    struct student stuarr[3] = {stu1, stu2, stu3};
    /* 易错点：i 必须 < 3，写成 i <= 3 会访问 stuarr[3]，
     *         越界读取（数组只有下标 0、1、2），结果不可预测。
     */
    for (int i = 0; i < 3; i++)
    {
        /* 知识点：stuarr[i] 取出来的是"一个完整的结构体"，不是指针。
         * 用 temp 接住它，是一次整体值拷贝；之后改 temp 不会影响数组元素。
         * 易错点：不能直接 printf("%s", stuarr[i])——结构体不能整体当字符串打印，
         *         必须具体到成员：stuarr[i].name。
         *         另外，数组名 stuarr 是首元素地址，写 stuarr.name 是错的，
         *         因为 stuarr 本身不是结构体；要写 stuarr[i].name 或 (*stuarr).name。
         */
        struct student temp = stuarr[i];
        /* 知识点：%s 对应 char 数组（字符串），%d 对应 int。
         * 易错点：把 %s 用在 age 上、或把 %d 用在 name 上，clang -Wall 会报
         *         warning: format specifies type 'char *' but the argument has type 'int'，
         *         运行时输出也会错乱。
         */
        printf("学生姓名%s  学生年龄%d\n", temp.name, temp.age);
    }


    return 0;
}

