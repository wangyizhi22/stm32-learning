/* ============================================================
 * 第 49 课：打乱数组
 * ------------------------------------------------------------
 * 本课重点：
 *   1. 用 rand() 生成随机数，用 srand(time(NULL)) 设置随机种子
 *   2. 用 sizeof(arr) / sizeof(arr[0]) 求数组元素个数
 *   3. 通过"交换"两个元素来打乱数组（借助临时变量 temp）
 * ============================================================ */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>



int main()
{
    int arr[] = {1,2,3,4,5};
    /* 知识点：sizeof(arr) 是整个数组占的字节数，sizeof(int) 是一个元素占的字节数，
     * 两者相除就得到元素个数。用 sizeof(arr) / sizeof(arr[0]) 更稳妥，
     * 因为以后就算把 int 换成别的类型也不用改这里。 */
    /* 易错点：不要把 len 直接写成 5。数组一改长度，写死的数字就对不上了，
     * 后面的 rand() % len 就可能越界访问。 */
    int len = sizeof(arr) / sizeof(int);
    /* 知识点：rand() 产生的是"伪随机数"，如果不调用 srand 播种，
     * 每次运行程序都会得到完全相同的序列。
     * time(NULL) 取当前时间，让每次运行的时间不同，种子也就不同。 */
    /* 易错点：漏写这一行不会报错，但每次运行打乱的结果都一样，
     * 看起来就像"随机失效"了。srand 在程序里只需调用一次。 */
    srand(time(NULL));

    
    for(int i = 0; i < len; i++)              // for循环用分号分隔，i初始化为0，去掉末尾分号
    {
        /* 知识点：rand() % len 的结果一定落在 0 ~ len-1 之间，
         * 正好是数组下标的合法范围，所以不会越界。 */
        /* 易错点：如果写成 rand() % (len + 1)，就可能取到 len，
         * 而 arr[len] 已经越界了，程序可能输出乱码甚至崩溃。 */
        int index = rand() % len;
        /* 知识点：交换两个变量必须借助临时变量 temp，顺序是
         * 先保存 arr[i] -> 把 arr[index] 写入 arr[i] -> 再把 temp 写入 arr[index]。
         * 少了 temp 直接 arr[i] = arr[index]，arr[i] 原来的值就被覆盖丢了。 */
        int temp = arr[i];
        arr[i] = arr[index];
        arr[index] = temp;
    }
    /* 知识点：上面这种写法叫"朴素洗牌"——每个位置都和全数组中的随机位置交换。
     * 它能打乱数组，但各种排列出现的概率并不完全相等。
     * 想要严格均匀的乱序，应使用 Fisher-Yates 算法：
     *     for (int i = len - 1; i > 0; i--) {
     *         int index = rand() % (i + 1);
     *         // 交换 arr[i] 与 arr[index]
     *     }
     * 初学阶段先用当前写法理解"交换"即可。 */

    

    
    /* 知识点：打乱是在原数组上直接交换完成的（原地修改），
     * 所以这里再遍历一遍，打印的就是乱序后的结果。 */
    for(int i = 0; i < len; i++)
    {
        printf("%d\n",arr[i]);
    }




    return 0;
}