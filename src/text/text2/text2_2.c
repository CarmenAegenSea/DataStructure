#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Def.h"
#include "CharStack.h"
#include "FloatStack.h"
#include "ConsoleUtf8.h"

#define OPSetSize 7

/**
 * text2_2.c
 * 上机作业2_2
 * 算术表达式求值
 */

char OPSet[OPSetSize] = {'+', '-', '*', '/', '(', ')', '#'};

/* 行表示栈顶运算符，列表示当前读入运算符；值表示优先级关系。 */
char Prior[7][7] = {
    {'>', '>', '<', '<', '<', '>', '>'},
    {'>', '>', '<', '<', '<', '>', '>'},
    {'>', '>', '>', '>', '<', '>', '>'},
    {'>', '>', '>', '>', '<', '>', '>'},
    {'<', '<', '<', '<', '<', '=', ' '},
    {'>', '>', '>', '>', ' ', '>', '>'},
    {'<', '<', '<', '<', '<', ' ', '='}
};

/* 根据运算符计算两个操作数的结果。 */
float Operate(float a, char theta, float b) {
    switch (theta) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        default : return 0.0f;
    }
}

/* 判断字符是否属于支持的运算符集合。 */
int InOPset(char c) {
    for (int i = 0; i < OPSetSize; i++) if (c == OPSet[i]) return TRUE;
    return FALSE;
}

/* 返回运算符在 OPSet 中的位置，用于索引优先级表。 */
int OpOrd(char op) {
    for (int i = 0; i < OPSetSize; i++) if (op == OPSet[i]) return i;
    return 0;
}

/* 查询栈顶运算符与当前运算符之间的优先级关系。 */
char precede(char Aop, char Bop) {
    return Prior[OpOrd(Aop)][OpOrd(Bop)];
}

/* 用运算符栈和操作数栈按优先级计算表达式，结果写入 *result。 */
int CalculateExpr(char *Expr, float *result) {
    CharStack operators = InitCharStack();
    FloatStack operands = InitFloatStack();
    if (!operators || !operands) {
        FreeCharStack(&operators);
        FreeFloatStack(&operands);
        return ERROR;
    }
    if (PushChar(operators, '#') != OK) {
        FreeCharStack(&operators);
        FreeFloatStack(&operands);
        return ERROR;
    }

    char *cursor = Expr;
    int status = OK;

    while (*cursor != '\0') {
        /* 忽略空白字符，数字（含小数）整体读入操作数栈。 */
        while (isspace((unsigned char)*cursor)) cursor++;
        if (isdigit((unsigned char)*cursor) || *cursor == '.') {
            char *end = NULL;
            float value = strtof(cursor, &end);
            if (end == cursor) {
                status = ERROR;
                break;
            }
            if (PushFloat(operands, value) != OK) {
                status = ERROR;
                break;
            }
            cursor = end;
            continue;
        }

        char current = *cursor;
        if (!InOPset(current)) {
            status = ERROR;
            break;
        }
        char relation = precede(GetCharTop(operators), current);
        if (relation == '<') {
            /* 栈顶优先级较低，当前运算符入栈并继续读表达式。 */
            if (PushChar(operators, current) != OK) {
                status = ERROR;
                break;
            }
            if (current != '#') cursor++;
        } else if (relation == '=') {
            PopChar(operators);
            if (current != '#') cursor++;
            else break;
        } else if (relation == '>') {
            /* 栈顶运算符优先级较高，取出两个操作数执行运算。 */
            if (FloatStackLen(operands) < 2) {
                status = ERROR;
                break;
            }
            char op = PopChar(operators);
            float right = PopFloat(operands);
            float left = PopFloat(operands);
            if (PushFloat(operands, Operate(left, op, right)) != OK) {
                status = ERROR;
                break;
            }
        } else {
            status = ERROR;
            break;
        }
    }

    if (status == OK) {
        if (FloatStackEmpty(operands)) {
            status = ERROR;
        } else {
            *result = GetFloatTop(operands);
        }
    }

    FreeCharStack(&operators);
    FreeFloatStack(&operands);
    return status;
}

int main(void) {
    ConfigureConsoleUtf8();
    char expression[512];
    /* 读取一行表达式，并去掉末尾的换行或空白字符。 */
    if (!fgets(expression, sizeof(expression), stdin)) return 1;

    size_t length = strlen(expression);
    while (length > 0 && isspace((unsigned char)expression[length - 1])) {
        expression[--length] = '\0';
    }
    if (length == 0) {
        printf("表达式不能为空\n");
        return 1;
    }
    if (expression[length - 1] != '#') {
        /* '#' 作为表达式结束标记参与优先级处理。 */
        expression[length++] = '#';
        expression[length] = '\0';
    }

    float result = 0.0f;
    if (CalculateExpr(expression, &result) != OK) {
        printf("表达式格式无效\n");
        return 1;
    }

    printf("%g\n", result);
    getchar();
    getchar();
    return 0;
}
