/* ============================================================
 * 第 66 课：字符串小作业（登录账户）
 * ------------------------------------------------------------
 * 本课重点：
 *   1. strcmp 比较两个字符串，返回 0 才表示"相等"
 *   2. scanf("%s", 数组名) 读字符串，数组名本身就是地址，不用加 &
 *   3. 用 for 循环 + break 实现"最多输错 3 次就锁定账户"
 * ============================================================ */

#define _CRT_SECURE_NO_WARNINGS   /* 微软编译器下用来关闭 scanf 的"不安全"警告，clang/gcc 下可有可无 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>




int main()
{
    /* 知识点：C 语言没有专门的"字符串类型"，字符串本质是"以 '\0' 结尾的 char 数组"。
       "van" 这种字符串字面量本身就是一个 char 数组，把它的首地址赋给指针即可。
       更规范的写法是 const char *rightusername，表示"我只会读、不会改它"。 */
    char *rightusername = "van";
    char *rightpassword = "123456";

    /* 知识点：char username[100] 最多存 99 个字符，最后 1 个字节留给字符串结束标志 '\0'。
       数组名 username 在表达式中会自动转换成首元素地址，所以下面 scanf 不用加 &。 */
    char username[100];
    char password[100];
   
    for(int i = 1; i<=3; i++)
    {


        printf("请输入用户名：");
        /* 知识点：数组名 username 就是首元素地址，scanf("%s", username) 正好符合 char* 参数。
           易错点：
             1) 写成 scanf("%s", &username); —— &username 的类型是 char(*)[100]，
                类型不匹配，clang 会警告（运行结果碰巧一样，但不要这么写）。
             2) 写成 scanf("%s", username); 且不限制长度时，输入超过 99 个字符
                就会越界写坏内存。这里用 %99s 限制最多读 99 个字符，
                给结尾的 '\0' 留出位置。 */
        scanf("%99s", username);
        printf("请输入密码：");
        scanf("%99s", password);

        /* 知识点：strcmp(a, b) 会逐字符比较两个字符串：
             相等   -> 返回 0
             不相等 -> 返回一个非 0 值（正负取决于大小关系）
           所以"两个都相等"要写成 strcmp(...) == 0 && strcmp(...) == 0。
           这里反过来判错：!= 0 表示不相等，两者用 || 连接——任意一个不对就算登录失败。

           易错点：原代码写的是
               if (strcmp(username, rightusername) && strcmp(password, rightpassword))
           strcmp 返回非 0 才代表"不相等"，两个都非 0 才进 if，
           结果变成"只有用户名和密码同时错"才提示错误；只要有一个碰巧对了，
           就会走 else 打印"登录成功"。这是真正的逻辑 bug。 */
        if (strcmp(username, rightusername) != 0 || strcmp(password, rightpassword) != 0)
        {
            if (i < 3)   /* 第 3 次输错时不再显示"还有 0 次机会"，直接走下面的锁定提示 */
            {
                printf("用户名或密码错误,你还有%d次机会\n", 3 - i);
            }
        }
        else
        {
            /* 用户名和密码都正确，提前结束循环 */
            printf("登录成功\n");
            break;
        }

        /* 知识点：i == 3 说明这已经是最后一次机会，循环马上就要结束。
           这里再写 break 其实多余，但保留不影响结果，也更直观地表达"锁定后退出"。 */
        if (i == 3)
        {
            /* 易错点：printf 里的 \n 要放在整句话的末尾。原代码把 \n 放在
               "已被锁定"前面，会先换行再打印后半句，输出格式不对。 */
            printf("登录失败,可惜，账户：%s已被锁定\n", rightusername);
            break;
        }
    }
    

    return 0;
}

