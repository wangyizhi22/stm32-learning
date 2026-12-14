/* ============================================================
 * 题目：1-2 字符串三件套
 * ------------------------------------------------------------
 * 考点：字符指针、'\0'、const、函数返回值
 * 思路：
 *   1. my_strlen：p 从 s 走到 '\0'，返回 p - s
 *   2. my_strcpy：逐字符复制，最后补 '\0'，返回 dest
 *   3. my_strcmp：逐字符比较，遇到不同就返回差值；都相同返回 0
 * 易错点：写完后回来补，印象最深
 * ============================================================ */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

/* 注意：本题不许包含 <string.h> */

size_t my_strlen(const char *s)
{
    /* TODO */
    const char *p = s;

    while (*p != '\0')
    {
        p++;
    }

    return p - s;
    
}


    char *my_strcpy(char *dest, const char *src)
{
    char *p = dest;

    while (*src != '\0')
    {
        *p = *src;   // 复制当前字符
        p++;   // 写指针后移
        src++;   // 读指针后移
    }

    *p = '\0';       // 补字符串结尾

    return dest;
}
   

int my_strcmp(const char *s1, const char *s2)
{
    /* TODO */
    
    while (*s1 != '\0' && *s2 != '\0'  && *s1 == *s2)
    {
        s1++;
        s2++;
    }

    return *s1 - *s2;
}


int main(void)
{
    char a[100], b[100];
    scanf("%99s", a);
    scanf("%99s", b);

    /* TODO:
     * 1. 输出两个字符串的长度，空格分隔
     * 2. 把 b 拷贝到一个新数组，输出 copy: ...
     * 3. 比较 a 和 b，把结果归一化成 -1 / 0 / 1 后输出
     */
    printf("%zu %zu\n", my_strlen(a), my_strlen(b));
    char copy[100];
    my_strcpy(copy, b);
    printf("copy: %s\n", copy);
    int c = my_strcmp(a, b);
    if (c < 0)
    {
        printf("-1\n");
    }
    else if (c > 0)
    {
        printf("1\n");
    }
    else
    {
        printf("0\n");
    }
    return 0;
}
