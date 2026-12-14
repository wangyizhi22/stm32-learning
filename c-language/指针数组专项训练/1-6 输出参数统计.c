/* ============================================================
 * 题目：1-6 输出参数统计
 * ------------------------------------------------------------
 * 考点：多输出参数、double *、整数除法
 * 本课重点：
 *   1. C 函数 return 只能带回一个值；要一次带回多个结果，
 *      就把变量的"地址"传进去，让函数通过指针往回写
 *   2. 函数里的 *max / *min / *avg 解引用后，改的就是 main 里的变量
 *   3. 平均值要 (double)sum / n：先转 double，再做除法
 *   4. 访问 arr[0] 之前先判断 n <= 0
 * 思路：
 *   1. stats：if (n <= 0) return
 *   2. 用 arr[0] 初始化 *max、*min、sum
 *   3. p 从 arr + 1 扫到 arr + n，边比较更新、边累加
 *   4. 循环结束算 *avg
 *   5. main：定义 mx / mn / av，传 &mx、&mn、&av 调用，最后 printf
 * 易错点：
 *   1. (double)sum / n 对；(double)(sum / n) 错——先整数除再转
 *   2. 用 int *p = arr 接收 const int * 会丢 const 警告
 *   3. 题目要求 stats 里不能 printf，计算和输出分开
 * ============================================================ */

#define _CRT_SECURE_NO_WARNINGS   /* 放行 scanf；Mac 的 clang 不管它，无副作用 */

#include <stdio.h>    /* printf、scanf */
#include <stdlib.h>   /* 本文件没用到，保留（跟模板一致） */

/* 知识点：三个输出参数 max / min / avg 都是指针——
 *   函数不 return 结果，而是通过 *max = ... 直接写进调用者的变量。
 *   所以 main 里必须传地址：stats(arr, n, &mx, &mn, &av)。
 *
 *   内存示意：
 *      main 的变量                  stats 的形参
 *      ┌───────────────┐          ┌──────────────────┐
 *      │ mx   (int)    │◄─────────│ max  (int *)     │  *max = ... 改的是 mx
 *      ├───────────────┤          ├──────────────────┤
 *      │ mn   (int)    │◄─────────│ min  (int *)     │  *min = ... 改的是 mn
 *      ├───────────────┤          ├──────────────────┤
 *      │ av   (double) │◄─────────│ avg  (double *)  │  *avg = ... 改的是 av
 *      └───────────────┘          └──────────────────┘
 *
 * 知识点：arr 前面有 const，表示函数"只读"数组，不能改元素。
 * 易错点：写成 int *p = arr; 会警告丢掉 const：
 *   initializing 'int *' with an expression of type 'const int *' discards qualifiers
 *   要写 const int *p = arr; */
void stats(const int *arr, int n, int *max, int *min, double *avg)
{
    /* 知识点：先挡 n <= 0，避免下面读 arr[0] 越界。
     *   空数组没有最大值/最小值，直接返回即可。 */
    if (n <= 0) return;

    /* 知识点："假设法"：先拿第一个元素当目前的 max、min，
     *   总和也先放 arr[0]；后面从第二个元素开始比较、累加。 */
    *max = arr[0];                    /* 先拿第一个元素当"目前最大" */
    *min = arr[0];                    /* 也当"目前最小" */
    int sum = arr[0];                 /* 总和也先放第一个元素 */

    /* 知识点：指针遍历：p 从 arr + 1 走到 arr + n（尾后指针），
     *   *p 就是当前元素。 */
    const int *p = arr + 1;           /* 从第二个元素开始扫（arr[0] 已经用过了） */
    for (; p < arr + n; p++)
    {
        /* 知识点：更新时写 *max / *min（带星号），
         *   改的就是 main 里的 mx / mn。 */
        if (*p > *max) *max = *p;     /* 有更大的 → 更新最大 */
        if (*p < *min) *min = *p;     /* 有更小的 → 更新最小 */
        sum += *p;                    /* 累加 */
    }

    /* 知识点：平均值要先转 double 再做除法。
     *   样例：sum = 14，n = 5
     *     正确：(double)14 / 5 = 2.80
     *     错算：14 / 5 = 2（整数除法把小数砍掉），转 double 变 2.00
     *     错算：(double)(sum / n) 也一样是 2.00（先除后转，晚了）
     * 易错点：强制转换要加在 sum 上，不是加在整个除法外面。 */
    *avg = (double)sum / n;           /* 先转 double 再除！ */
}

int main(void)
{
    /* 知识点：先读 n，再开数组。arr 开固定大小 100，n ≤ 100 一定够。
     * 易错点：写成 int arr[n]; 且在 scanf 之前——n 还没读入，
     *   数组大小是个不定的值，这会出错。 */
    int arr[100];
    int n;
    scanf("%d", &n);

    /* 知识点：读入数组元素，用 &arr[i] 传地址（也可以写 arr + i）。 */
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    /* 知识点：准备三个"接收变量"。
     *   mx、mn 是 int，av 是 double（用 int 接平均值会丢掉小数）。
     *   它们的初始值无所谓，stats 会通过地址把结果写进来。 */
    int mx, mn;
    double av;

    /* 知识点：传地址！&mx、&mn、&av 让 stats 有东西可写。
     * 易错点：写成 stats(arr, n, mx, mn, av) 传的是值，
     *   函数改的只是副本，mx、mn、av 原样不动。 */
    stats(arr, n, &mx, &mn, &av);

    /* 知识点：输出放在 main 里，stats 只负责算（题目不许在函数里 printf）。
     * 格式严格：逗号 + 空格，avg 用 %.2f 保留两位小数。 */
    printf("max=%d, min=%d, avg=%.2f\n", mx, mn, av);

    return 0;
}
