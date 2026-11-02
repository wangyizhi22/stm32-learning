/* ============================================================
 * 第 50 课：二分查找
 * ------------------------------------------------------------
 * 本课重点：
 *   1. 二分查找的前提：数组必须已经排好序（本例 1~8 是升序）。
 *   2. 用 min、max 两个下标框住"还没排除的范围"，每次取中间 mid，
 *      比较后扔掉一半，所以效率是 O(log n)。
 *   3. 循环条件是 min <= max；当 min > max 说明范围空了，返回 -1 表示没找到。
 * ============================================================ */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* 知识点：形参写成 int arr[] 时，它其实退化成指针（等价于 int *arr），
 * 所以函数内部用 sizeof(arr) 得到的是指针大小（8 字节），而不是整个数组大小。
 * 这就是为什么必须额外传一个 len 参数进来。 */
int erfenchazhao(int arr[],int len,int num)
{
    int min = 0;            /* 查找范围的下标左边界 */
    int max = len - 1;      /* 查找范围的下标右边界：最后一个元素是 len-1 */

    /* 易错点：写成 min < max 会漏查只剩一个元素的区间，导致找不到时返回 -1。
     * 必须写成 min <= max。 */
    while(min <= max)
    {
        /* 知识点：mid 是"当前范围的中点"。
         * 易错点：初学容易写成 mid = len / 2，那样每次循环 mid 都不变，会死循环。 */
        int mid = (min + max) / 2;
        /* 知识点：拿 arr[mid] 和目标 num 比较，三种情况各自缩小范围。
         * 易错点：min = mid 或 max = mid（而不是 mid±1）会让区间不再缩小，可能死循环。 */
        if (arr[mid] < num)
        {
            min = mid + 1;   /* 目标在右半边，左边界移到 mid 右边一格 */
        }
        else if (arr[mid] > num)
        {
            max = mid - 1;   /* 目标在左半边，右边界移到 mid 左边一格 */

        }
        else{
            return mid;      /* arr[mid] == num，找到了，直接返回下标 */

        }

    }
    /* 知识点：循环正常结束说明 min 已经超过了 max，范围里没有目标值。
     * 返回 -1 是一种约定：下标不可能是 -1，调用者据此判断"没找到"。 */
    return -1;
}



int main()
{
    /* 易错点：二分查找只能用于"有序"数组。如果把这里改成乱序，
     * 程序不一定报错，但结果会是错的——这是最容易踩的坑。 */
    int arr[] = {1,2,3,4,5,6,7,8};
    /* 知识点：sizeof(arr) 是整个数组的字节数，sizeof(int) 是一个元素的字节数，
     * 两者相除就是元素个数。这里必须在 main 里算，因为 arr 一旦传进函数就退化成指针了。
     * 易错点：写成 sizeof(arr) / sizeof(arr[0]) 更稳妥（换类型不用改），
     * 但千万别写成 sizeof(arr) / sizeof(arr) —— 那样永远是 1。 */
    int len = sizeof(arr) / sizeof(int);

    int num = 7;                        /* 要查找的目标值 */
    int index = erfenchazhao(arr, len ,num);
    /* 知识点：返回的是下标（从 0 开始），不是第几个元素。
     * 本例 7 在下标 6 的位置，输出 6 是正确的。 */
    printf("%d\n",index);

    return 0;
}