#include <stdio.h>
#include "CharStack.h"
#include "ConsoleUtf8.h"

/**
 * text2_1.c
 * 上机作业2_1
 * 数制转换
 */

int main(void) {
    ConfigureConsoleUtf8();
    int number;
    int base;

    /* 读取十进制整数和目标进制，并检查进制是否在 2 到 16 的范围内。 */
    if (scanf("%d %d", &number, &base) != 2 || base < 2 || base > 16) {
        printf("输入错误：进制范围为 2 到 16\n");
        return 1;
    }

    /* 低位到高位对应的数位字符，适用于 10 到 15 分别用 A 到 F 表示。 */
    const char digits[] = "0123456789ABCDEF";

    CharStack S = InitCharStack();
    if (!S) {
        printf("内存分配失败\n");
        return 1;
    }

    /* 处理负数：先输出负号，再对绝对值做进制转换。 */
    int negative = (number < 0) ? 1 : 0;
    unsigned int value = negative ? (unsigned int)(-(long long)number) : (unsigned int)number;
    unsigned int radix = (unsigned int)base;

    /* 重复除以目标进制，将余数对应的数位字符压入栈。 */
    do {
        if (PushChar(S, digits[value % radix]) != OK) {
            FreeCharStack(&S);
            printf("内存分配失败\n");
            return 1;
        }
        value /= radix;
    } while (value > 0);

    if (negative) {
        putchar('-');
    }

    /* 出栈即得到从高位到低位的正序数位。 */
    while (!CharStackEmpty(S)) {
        putchar(PopChar(S));
    }
    putchar('\n');

    FreeCharStack(&S);
    getchar();
    getchar();
    return 0;
}
