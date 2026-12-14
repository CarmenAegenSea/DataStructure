#ifndef CHARSTACK_H
#define CHARSTACK_H

#include "Def.h"

#define CHARSTACK_INIT_SIZE 8      /* 字符栈初始容量 */

typedef struct CharStackNode
{
    char *elem;                    /* 存储空间基址 */
    int top;                       /* 栈顶指针（指向栈顶元素的下一个位置） */
    int size;                      /* 当前分配的容量 */
    int inc;                       /* 扩容增量 */
} CharStackNode, *CharStack;

CharStack InitCharStack(void);                      /* 初始化空栈 */
void FreeCharStack(CharStack *S);                   /* 释放栈 */
void ClearCharStack(CharStack S);                   /* 清空栈 */
int CharStackEmpty(CharStack S);                    /* 空返回TRUE，否则FALSE */
int CharStackLen(CharStack S);                      /* 返回栈中元素个数 */
char GetCharTop(CharStack S);                       /* 返回栈顶元素，栈空返回'\0' */
int PushChar(CharStack S, char e);                  /* 入栈：成功返回OK，失败返回ERROR */
char PopChar(CharStack S);                          /* 出栈：弹出并返回栈顶元素，栈空返回'\0' */
void CharStackTraverse(CharStack S, void (*F)(char)); /* 自栈底到栈顶对每个元素执行F */

#endif
