/* ============================================================
 * 第 42 课：math 函数
 * ------------------------------------------------------------
 * 本课重点：
 *   1. math.h 里装着一批数学函数，用之前必须 #include <math.h>
 *   2. pow / sqrt / ceil / floor / fabs 的参数和返回值都是 double
 *   3. 浮点数的绝对值用 fabs，整数的绝对值才是 abs（在 stdlib.h）
 * ============================================================ */
#include <stdio.h>
#include <math.h>   /* 知识点：pow、sqrt、ceil、floor、fabs 的函数声明都在这里 */

int main()
{
    /* 知识点：pow(x, y) 求 x 的 y 次方，两个参数都是 double，
       返回值也是 double。这里 2 会被自动转换成 2.0。
       易错点：C 语言里没有“乘方运算符”，^ 是按位异或，不是次方！
       写 2 ^ 3 得到的是 1，不是 8，必须用 pow(2, 3)。 */
    double result = pow(2, 1.2);
    printf("2的1.2次方是：%.1f\n", result);   /* 易错点：double 要用 %f/%lf，用 %d 打印会得到乱码 */


    /* 知识点：sqrt 求平方根，返回 double，所以用 %.2f 打印保留两位小数。
       易错点：sqrt(-1) 不会报错，而是返回 nan（not a number），
       所以调用前要自己保证参数不为负。 */
    double sqrt_result = sqrt(16);
    printf("16的平方根是：%.2f\n", sqrt_result);


    /* 知识点：ceil 是“向上取整”，3.7 变成 4.0；floor 是“向下取整”，3.7 变成 3.0。
       注意它们的返回值仍然是 double，不是 int。
       易错点：用 %.0f 打印只是“不显示小数”，变量的类型并没有变成整数；
       如果想得到 int，要显式写 (int)ceil(3.7)。 */
    double ceil_result = ceil(3.7);
    printf("3.7向上取整是：%.0f\n", ceil_result);

    double floor_result = floor(3.7);
    printf("3.7向下取整是：%.0f\n", floor_result);


    /* 知识点：fabs 是浮点数的绝对值函数（f 代表 float/double）。
       易错点：原来这里写的是 abs(-5)。abs 是整数版绝对值，
       声明在 <stdlib.h> 里，math.h 中并没有它，所以编译会报：
         error: call to undeclared library function 'abs'
       而且就算补上 stdlib.h，abs 也会把小数截断成整数，
       例如 abs(-5.8) 得到 5 而不是 5.8。处理 double 一律用 fabs。 */
    double abs_result = fabs(-5.0);   /* 写成 -5.0 明确告诉编译器这是 double，避免 -Wabsolute-value 警告 */
    printf("-5的绝对值是：%.0f\n", abs_result);


    


    return 0;
}