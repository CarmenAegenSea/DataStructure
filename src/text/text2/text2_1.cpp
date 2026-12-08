#include <stdio.h>

/**
 * text2_1.cpp
 * 上机作业2_1
 * 数制转换
 */

int main() {
	int number;
	int base;
	/* 读取十进制整数和目标进制，并检查进制是否在 2 到 16 的范围内。 */
	if (scanf("%d %d", &number, &base) != 2 || base < 2 || base > 16) {
		printf("输入错误：进制范围为 2 到 16\n");
		return 1;
	}

	/* 低位到高位对应的数位字符，适用于 10 到 15 分别用 A 到 F 表示。 */
	const char digits[] = "0123456789ABCDEF";
	int value = number;

	char result[64];
	int count = 0;
	/* 重复除以目标进制，将余数逆序保存到结果数组中。 */
	do {
		result[count++] = digits[value % base];
		value /= base;
	} while (value > 0);

	/* 从结果数组末尾开始输出，即得到转换后的正序数位。 */
	while (count > 0) printf("%c", result[--count]);

	return 0;
}
