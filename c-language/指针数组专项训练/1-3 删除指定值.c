/* ============================================================
 * 题目：1-3 删除数组中的指定值
 * ------------------------------------------------------------
 * 考点：读写双指针、原地修改、返回新长度
 * 思路：先用中文写 3~5 步，再动手写代码
 * 易错点：写完后回来补，印象最深
 * ============================================================ */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    /* -------------------- 1. 读入 -------------------- */
    int n;
    scanf("%d", &n);

    int a[100];
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    int val;
    scanf("%d", &val);

    /* -------------------- 2. 核心逻辑 -------------------- */
    /* TODO: 用 read / write 双指针原地删除等于 val 的元素 */
    int *read = a;
    int *write = a;
    for (int i = 0; i < n; i++)
    {
        if (*read != val)
        {
            *write = *read;
            write++;
        }
        read++;
    }  
    /* -------------------- 3. 输出 -------------------- */
    /* TODO: 第一行输出新长度；第二行输出剩余元素（空格分隔） */
    int new_length = write - a;
    printf("%d\n", new_length);
    for (int i = 0; i < new_length; i++)
    {
        printf("%d ", a[i]);
    }
    printf("\n");
    /* -------------------- 4. 自测 -------------------- */
    /* 编译：clang -std=c11 -Wall -Wextra -Wpedantic \
     *       -fsanitize=address,undefined "1-3 删除指定值.c" -o test
     * 运行：./test
     */

    return 0;
}
