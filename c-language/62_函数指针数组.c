/* ============================================================
 * 第 62 课：函数指针数组
 * ------------------------------------------------------------
 * 本课重点：
 *   1. 函数名本身就是函数的入口地址，可以直接赋给同类型的函数指针。
 *   2. int (*arr[4])(int, int) 表示"有 4 个元素的数组，每个元素都是函数指针"。
 *   3. 用 arr[choice - 1](a, b) 按编号挑函数，省掉一长串 if / switch。
 * ============================================================ */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int add(int a, int b);
int sub(int a, int b);
int mul(int a, int b);
int divv(int a, int b);

int main()
{
    /* 知识点：int (*arr[4])(int, int) 要从里往外读：
     *   arr[4]           —— arr 是一个有 4 个元素的数组
     *   (*arr[4])        —— 每个元素是一个指针
     *   (*arr[4])(int,int) —— 这个指针指向"接收两个 int、返回 int"的函数
     * 函数名 add 在表达式里会自动转换成函数地址，所以花括号里直接写函数名即可，
     * 等价于写 &add。之后 arr[0](3, 5) 就等于调用 add(3, 5)。
     *
     * 易错点：函数指针数组要求返回值类型和参数列表完全一致。
     *   写成 int *arr[4](int, int); 是语法错误（[4] 和 (int,int) 抢位置）；
     *   想放一个"返回 double"的函数进来也会报错：
     *   incompatible pointer types assigning to 'int (*)(int, int)' from 'double (*)(int, int)'。
     */
    int (*arr[4])(int, int) = { add, sub, mul, divv };//创建函数指针数组
    //特性（补充）：不仅返回值类型要一致，参数的类型和个数也必须一致
    int a, b;
    int choice;
    printf("请输入两个数字：");
    /* 易错点：scanf 的变量参数必须取地址。
     * 写成 scanf("%d %d", a, b); 会在运行时崩溃（把 a、b 的值当成地址用）。
     * 格式串里的空格表示"跳过任意空白字符"，所以输入 "3 5" 和 "3   5" 都能正确读入。 */
    scanf("%d %d", &a, &b);
    printf("请选择运算方式1加 2减 3乘 4除:\n");
    scanf("%d", &choice);

    // 2. 边界检查
    /* 知识点：用户输入的编号是 1~4，而数组下标是 0~3，所以下面调用时要用
     * choice - 1。易错点：直接写 arr[choice] 当 choice=4 时就越界了，
     * 读到的是数组外面的垃圾值，调用它会直接崩溃。 */
    if (choice < 1 || choice > 4) {
        printf("选择无效！\n");
        return 1;
    }

    /* 易错点：整数除法里除数为 0 不会给出无穷大，而是让程序异常终止
     * （在 macOS/Linux 上是 SIGFPE 错误，运行时会直接挂掉）。
     * 所以选"除"且第二个数为 0 时要提前拦住。 */
    if (choice == 4 && b == 0) {
        printf("除数不能为 0！\n");
        return 1;
    }

    // 3. 通过函数指针数组调用函数
    /* 知识点：arr[choice - 1] 取出一个函数指针，后面的 (a, b) 才是真正调用它。
     * 这两步可以拆开写：
     *   int (*fp)(int, int) = arr[choice - 1];
     *   int result = fp(a, b);
     */
    int result = arr[choice - 1](a, b);
    printf("结果：%d\n", result);
    return 0;
}

int add(int a, int b)
{
    return a + b;
}

int sub(int a, int b)
{
    return a - b;
}

int mul(int a, int b)
{
    return a * b;
}

/* 知识点：两个 int 相除，结果仍是 int，小数部分被直接截断（5 / 2 得 2），
 * 并不是四舍五入。想得到小数结果，需要把至少一个操作数转成 double，
 * 例如 return (double)a / b; 同时函数返回类型也要改成 double。 */
int divv(int a, int b)
{
    return a / b;
}