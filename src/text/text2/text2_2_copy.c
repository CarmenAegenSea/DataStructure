#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Def.h"
#include "CharStack.h"

#define OPSetSize 7

/**
 * text2_2_copy.c
 * 上机作业2_2（变体）
 * 中缀表达式转后缀表达式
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

/* 用运算符栈将中缀表达式转换为后缀表达式并直接输出。 */
int InfixToPostfix(char *Expr) {
    CharStack operators = InitCharStack();
    if (!operators) {
        return 0;
    }
    if (PushChar(operators, '#') != OK) {
        FreeCharStack(&operators);
        return 0;
    }

    char *cursor = Expr;
    int hasOutput = 0;
    int ok = 1;

    while (*cursor != '\0') {
        /* 忽略空白字符；数字整体输出，避免多位数被拆成单个数位。 */
        while (isspace((unsigned char)*cursor)) cursor++;
        if (isdigit((unsigned char)*cursor) || *cursor == '.') {
            char *end = NULL;
            strtof(cursor, &end);
            if (end == cursor) {
                ok = 0;
                break;
            }
            if (hasOutput) putchar(' ');
            printf("%.*s", (int)(end - cursor), cursor);
            hasOutput = 1;
            cursor = end;
            continue;
        }

        char current = *cursor;
        if (!InOPset(current)) {
            ok = 0;
            break;
        }
        char relation = precede(GetCharTop(operators), current);
        if (relation == '<') {
            /* 栈顶运算符优先级较低，当前运算符或左括号入栈。 */
            if (PushChar(operators, current) != OK) {
                ok = 0;
                break;
            }
            if (current != '#') cursor++;
        } else if (relation == '=') {
            PopChar(operators);
            if (current != '#') cursor++;
            else break;
        } else if (relation == '>') {
            /* 栈顶运算符优先级较高，将其弹出并追加到后缀表达式。 */
            char op = PopChar(operators);
            if (op != '(' && op != '#') {
                if (hasOutput) putchar(' ');
                putchar(op);
                hasOutput = 1;
            }
        } else {
            ok = 0;
            break;
        }
    }

    FreeCharStack(&operators);
    return ok;
}

int main(void) {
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

    if (!InfixToPostfix(expression)) {
        printf("表达式格式无效\n");
        return 1;
    }
    putchar('\n');
    return 0;
}
