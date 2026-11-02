#define _CRT_SECURE_NO_WARNINGS   /* 让 VS 放行 scanf 等"不安全"函数；Mac 的 clang 不管这行，留着无副作用 */

#include <stdio.h>
#include <stdlib.h>   /* 本文件没用到，保留 */
#include <time.h>     /* 本文件没用到，保留 */
#include <string.h>   /* strcpy 需要它 */

/* ============================================================
 * 第 72 课：结构体的嵌套
 * ------------------------------------------------------------
 * 本课重点：
 *   1. 结构体可以嵌套：把一个结构体当成另一个结构体的成员
 *   2. 被嵌套的结构体必须"先完整定义"，再拿来当成员
 *   3. 访问嵌套成员：外层.内层.成员，例如 stu1.msg.phone
 *   4. 嵌套结构体的初始化：花括号也要嵌套，顺序和声明一致
 * ============================================================ */

/* 易错点①：message 必须写在 student 前面。
 * 如果反过来，编译器不知道 msg 占多少字节，会报：
 *   error: field has incomplete type 'struct message'
 * 原因：结构体当成员时，编译器必须知道它的完整大小。
 * （如果只是指针 struct message *p; 则可以先声明后定义） */
struct message
{
    char phone[12];   /* 易错点②：数组长度要 >= 字符个数 + 1（末尾的 '\0'） */
    char mail[100];
};

struct student
{
    char name[20];
    int age;
    char sex;           /* 易错点③：char 只占 1 个字节，存不下中文 '男' */
    struct message msg; /* 知识点：嵌套成员，msg 是 struct message 类型的成员 */
};


int main()
{
    struct student stu1;

    /* 易错点④：数组名代表地址，不能直接赋值。
     *   stu1.name = "张三";   // 错误写法
     * 必须用 strcpy 把字符一个个拷进去。 */
    strcpy(stu1.name, "张三");
    stu1.age = 18;

    /* 易错点③（续）：'男' 在 UTF-8 里占 3 个字节，
     * 单引号里写多个字节叫"多字符常量"，不能赋给 char，clang 会报：
     *   error: character too large for enclosing character literal type
     * 所以单字符练习里用 'M'（male）/ 'F'（female）表示性别。
     * 想存中文的话，要把字段改成 char sex[8]; 再 strcpy(stu1.sex, "男"); */
    stu1.sex = 'M';

    /* 知识点：访问嵌套成员要"点两次"。
     *   stu1.msg        → 取出内层结构体
     *   stu1.msg.phone  → 再取内层结构体里的 phone 成员 */
    strcpy(stu1.msg.phone, "12345678901");
    strcpy(stu1.msg.mail, "114514@qq.com");


    //.......................................


    /* 易错点⑤：变量在同一个作用域里只能定义一次。
     *   struct student stu2;                  // 第一次定义
     *   struct student stu2 = {...};          // 第二次定义 → 报错 redefinition
     * 直接写带初始化的这一行就够了。 */
    struct student stu2 = {"lisi", 18, 'F', {"114514", "1919810@qq.com"}};
    /* 知识点：初始化顺序必须和成员声明顺序完全一致：
     *   name, age, sex, msg{ phone, mail }
     * 外层 {} 对应 student，内层 {} 对应 message。 */

    /* 打印验证：%c 输出单个字符，%s 输出字符串 */
    printf("姓名：%s  年龄：%d  性别：%c  电话：%s  邮箱：%s\n",
           stu1.name, stu1.age, stu1.sex, stu1.msg.phone, stu1.msg.mail);
    printf("姓名：%s  年龄：%d  性别：%c  电话：%s  邮箱：%s\n",
           stu2.name, stu2.age, stu2.sex, stu2.msg.phone, stu2.msg.mail);

    return 0;
}
