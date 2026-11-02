#define _CRT_SECURE_NO_WARNINGS   /* 让 VS 放行 scanf 等"不安全"函数；Mac 的 clang 不管这行，留着无副作用 */

#include <stdio.h>
#include <stdlib.h>   /* 本文件没用到，保留 */
#include <time.h>     /* 本文件没用到，保留 */
#include <string.h>   /* strcpy 需要它 */

/* ============================================================
 * 第 75 课：共用体 union（附：和结构体的区别）
 * ------------------------------------------------------------
 * 本课重点：
 *   1. 共用体所有成员共用同一块内存，同一时刻只能存一个成员的值
 *   2. 后写入的成员会覆盖掉先写入的成员
 *   3. 共用体大小 = 最大成员的大小（再按最大对齐补齐）
 *   4. typedef 起的别名是"类型"，要先用它声明变量才能用
 *   5. 对比：struct 成员"排排坐"（各占一块），union 成员"重叠放"（共用一块）
 * ============================================================ */

typedef union money
{
    /* 知识点：共用体里所有成员都从偏移 0 开始，重叠放在同一块内存上：
     *   偏移 0        4        8                    20       24
     *        ├────────┼────────┼─────────────────────┼────────┤
     *        │ moneyi 4字节    │                      │        │
     *        │ moneyf 4字节    │                      │        │
     *        │ moneyd     8字节                       │        │
     *        │ moneyc[0]…moneyc[19]  共 20 字节       │ 空白4  │
     *        └────────────────────────────────────────┴────────┘
     *         （四个成员首地址相同，都从偏移 0 开始，重叠在一起）
     *  所以任一时刻只有一个成员是有效的，写 moneyc 后 moneyi 等就废了。
     *  最大成员 moneyc[20] 占 20 字节；但 double 要求 8 字节对齐，
     *  20 要往上凑成 8 的倍数 → sizeof(union money) = 24。
     * 易错点：别把大小算成 20！对齐会补到 24（打印 sizeof 验证一下）。 */
    int  moneyi;
    float moneyf;
    double moneyd;
    char moneyc[20];
} m;


/* 用于对比的 struct：4 个成员和上面的 union money 一模一样 */
typedef struct money2
{
    /* 知识点：struct 是"排排坐"，每个成员各占一块内存，互不重叠：
     *   偏移 0    4    8             16                    36    40
     *        ├────┼────┼──────────────┼──────────────────────┼─────┤
     *        │moneyi│moneyf│ moneyd      │ moneyc[20]           │空白4│
     *        │  4  │  4  │     8       │         20           │     │
     *        └──────────────────────────────────────────────────────┘
     *  int 占偏移 0~3，float 占 4~7，double 占 8~15，char[20] 占 16~35；
     *  总长 36，再对齐到 8 的倍数 → sizeof(struct money2) = 40。
     * 易错点：别算成 4+4+8+20=36！末尾补了 4 字节空白，对齐到 40。 */
    int  moneyi;
    float moneyf;
    double moneyd;
    char moneyc[20];
} ms;


int main()
{
    /* 知识点：typedef 里的 m 是"类型"（等价于 union money），不是变量。
     *  要用它得先声明一个变量，这里声明 u 作为 m 类型的变量。
     * 易错点：直接写 m.moneyc 会报错，clang 报：
     *   error: unexpected type name 'm': expected expression
     *   （m 是类型不是变量，编译器不认识这种写法） */
    m u;

    strcpy(u.moneyc, "100万");   /* 通过变量 u 访问成员 moneyc */
    /* 知识点：char 数组存中文，一个汉字在 UTF-8 下占 3 字节，
     *   "万" 是 3 字节，"100万" 共 6 字节 + 结尾 '\0' = 7 字节，
     *   moneyc[20] 装得下（剩 13 字节空着）。
     * 易错点：数组名不能整体赋值（moneyc = "100万" 会报错），要用 strcpy。 */
    printf("moneyc = %s\n", u.moneyc);

    printf("\n========== union 和 struct 的区别 ==========\n");

    /* 对比①：大小。同样 4 个成员，
     *   struct 排排坐，大小 = 所有成员之和 36 对齐到 8 → 40；
     *   union  重叠放，大小 = 最大成员 20 对齐到 8 → 24。 */
    ms s;
    printf("sizeof(union)  = %zu\n", sizeof(m));
    printf("sizeof(struct) = %zu\n", sizeof(ms));

    /* 对比②：成员地址。union 的成员地址完全相同（都指向偏移 0），
     *   struct 的成员地址各不一样（0、4、8、16 往后排）。 */
    printf("\nunion  成员地址: %p %p %p %p\n",
           (void*)&u.moneyi, (void*)&u.moneyf, (void*)&u.moneyd, (void*)&u.moneyc);
    printf("struct 成员地址: %p %p %p %p\n",
           (void*)&s.moneyi, (void*)&s.moneyf, (void*)&s.moneyd, (void*)&s.moneyc);

    /* 对比③：写一个成员，会不会影响另一个？
     *   struct 各存各的，互不影响；union 共用一个坑，后写的覆盖先写的。 */
    s.moneyi = 100;
    s.moneyc[0] = 'A';
    printf("\nstruct: 先写 moneyi=100，再写 moneyc[0]='A'\n");
    printf("        moneyi=%d（没变）, moneyc[0]=%c\n", s.moneyi, s.moneyc[0]);

    u.moneyi = 100;
    printf("union:  先写 moneyi=100，moneyi=%d\n", u.moneyi);
    strcpy(u.moneyc, "ABC");
    /* 知识点：union 写 moneyc，会把 moneyi 也一起冲掉——
     *   moneyi 那 4 字节现在装的是 "ABC\0" 这 4 个字节拼出来的整数，
     *   不再是 100。具体值跟字符串字节有关，不用记，记住"被覆盖"即可。 */
    printf("        再写 moneyc=\"ABC\"，moneyi=%d（被覆盖！）\n", u.moneyi);

    return 0;
}
