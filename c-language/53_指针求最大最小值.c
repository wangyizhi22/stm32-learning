/* ============================================================
 * 第 53 课：指针求最大最小值
 * ------------------------------------------------------------
 * 本课重点：
 *   1. C 函数只能 return 一个值；想"带回"多个结果，就把变量的
 *      地址传给函数，让函数通过指针写回去（这叫输出参数）。
 *   2. 调用时传 &max、&min，函数形参用 int* max、int* min 接收，
 *      函数体内用 *max、*min 读写 main 里的那个变量。
 *   3. 数组名作为实参时，传的是首元素地址；形参 int arr[]
 *      本质上等价于 int* arr，函数里拿不到数组长度，必须另传 len。
 * ============================================================ */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 1. 函数声明（末尾必须有分号）
void qiuzuidazuixiao(int arr[], int len, int* max, int* min);

int main()
{
    int arr[] = {1, 2, 3, 4, 5};
    /* 知识点：sizeof(arr) 是整个数组占的字节数，除以 sizeof(int)
     * 得到元素个数。但这一步只能写在"数组还在自己作用域"的地方；
     * 数组一旦传给函数，形参会退化成指针，函数里再 sizeof 就只剩
     * 一个指针的大小（8 字节），算不出元素个数，所以才要另传 len。 */
    int len = sizeof(arr) / sizeof(int);

    // 2. 定义普通int变量，并初始化为数组第一个元素
    int max = arr[0];
    int min = arr[0];

    // 3. 函数调用（不要写void，arr不要加[]，传变量的地址）
    /* 知识点：这里的 &max、&min 就是"输出参数"。函数内部没法用
     * return 一次交回两个值，但它拿到了变量的地址，就可以用
     * *max = ... 直接改 main 里的 max。变量地址和变量本身是
     * 两样东西：&max 是地址，max 是里面存的值。 */
    /* 易错点：漏写 & 写成 qiuzuidazuixiao(arr, len, max, min)，
     * 就会把 1 当成地址传进去，函数里一执行 *max = ... 就访问非法
     * 内存，程序直接崩溃（Segmentation fault）。 */
    /* 易错点：写成 &arr 也不对。数组名 arr 本身已经是首元素地址，
     * 再加 & 类型会变成"整个数组的指针"，和 int* 形参对不上。
     * 正确写法就是 arr，不加 & 也不加 []。 */
    qiuzuidazuixiao(arr, len, &max, &min);
    
    // 4. 输出结果
    printf("数组最大值为: %d\n", max);
    printf("数组最小值为: %d\n", min);

    return 0;
}

// 5. 函数定义
/* 知识点：形参 int arr[] 只是"看起来像数组"，编译器实际把它当成
 * int* arr（首元素地址）。所以函数里能用 arr[i]，但 sizeof(arr)
 * 得到的是指针大小，不是整个数组的大小。
 * 知识点：int* max 表示"max 是一个指针，里面存的是某个 int 的地址"；
 * *max 则是"顺着这个地址找到那个 int"，两者别混。 */
void qiuzuidazuixiao(int arr[], int len, int* max, int* min)
{
    // 先初始化为第一个元素
    /* 知识点：*max = arr[0] 写的是 main 里的 max，不是这里的局部变量。
     * 这正是"用指针带回结果"的关键：函数没有返回 max，但 main 里的
     * max 已经被改了。 */
    *max = arr[0];
    *min = arr[0];

    /* 易错点：循环从 1 开始是安全的，因为 0 号元素已经作为初值用过。
     * 若数组长度 len 为 0，上面的 arr[0] 就数组越界了；本程序数组
     * 非空所以没问题，但通用函数最好先判断 if (len <= 0) return; */
    for(int i = 1; i < len; i++)  // 从1开始即可，0已经用过了
    {
        if(arr[i] > *max)
        {
            *max = arr[i];   // 把更大的值赋给max
        }
        if(arr[i] < *min)
        {
            *min = arr[i];   // 把更小的值赋给min
        }
    }
}