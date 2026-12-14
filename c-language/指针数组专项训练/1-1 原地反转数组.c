/* ============================================================
 * 题目：在这里写题号 + 题目名称
 * ------------------------------------------------------------
 * 考点：这道题在练什么（指针算术 / 指针数组 / 二维数组 / 动态内存）
 * 思路：先用中文写 3~5 步，再动手写代码
 * 易错点：写完后回来补，印象最深
 * ============================================================ */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* 如果题目需要，可以在这里加函数声明，例如：
 * void reverse(int *left, int *right);
 */
void reverse(int *left, int *right)
{
    while (left < right)
    {
        int temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    } 
}

int main(void)
{
    /* -------------------- 1. 读入 -------------------- */
    /* 提示：scanf 读数组元素时可以直接传地址：scanf("%d", a + i); */
    int n;
    scanf("%d", &n);
    int arr[n];
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    int *left = &arr[0];
    int *right = &arr[n - 1];
    reverse(left, right);
    printf("反转后的数组为：");
    for (int *p = arr; p < arr + n; p++)
    {
        printf("%d ", *p);
    }
    printf("\n");
    /* -------------------- 2. 核心逻辑 -------------------- */
    /* TODO: 先写注释步骤，再写代码。不要一边想一边敲。 */


    /* -------------------- 3. 输出 -------------------- */


    /* -------------------- 4. 自测 -------------------- */
    /* 编译：clang -std=c11 -Wall -Wextra -Wpedantic \
     *       -fsanitize=address,undefined 00_模板.c -o test
     * 运行：./test
     */

    return 0;
}
