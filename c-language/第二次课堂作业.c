#define _CRT_SECURE_NO_WARNINGS   

#include <stdio.h>
#include <stdlib.h>   /* 本文件用到了 rand() 和 srand()，它们在这里声明 */
#include <time.h>     /* 本文件用到了 time()，它在这里声明 */
#include <string.h>   /* 本文件没用到，保留 */
#include <math.h>

double pow(double x, double y)
{
    double result = 1.0;
    for (int i = 0; i < y; i++)
    {
        result *= x;
    }
    return result;
}
int main()
{
    double p;
    double r;
    double n;
    n = 10;
    r = 0.07;
    p = pow((1 + r), n);
    printf("p = %.2f%% \n", p * 100);


    

    return 0;
}
