#ifndef FLOATSTACK_H
#define FLOATSTACK_H

#include "Def.h"

#define FLOATSTACK_INIT_SIZE 8     /* 浮点栈初始容量 */

typedef struct FloatStackNode
{
    float *elem;                   /* 存储空间基址 */
    int top;                       /* 栈顶指针（指向栈顶元素的下一个位置） */
    int size;                      /* 当前分配的容量 */
    int inc;                       /* 扩容增量 */
} FloatStackNode, *FloatStack;

FloatStack InitFloatStack(void);                     /* 初始化空栈 */
void FreeFloatStack(FloatStack *S);                  /* 释放栈 */
void ClearFloatStack(FloatStack S);                  /* 清空栈 */
int FloatStackEmpty(FloatStack S);                   /* 空返回TRUE，否则FALSE */
int FloatStackLen(FloatStack S);                     /* 返回栈中元素个数 */
float GetFloatTop(FloatStack S);                     /* 返回栈顶元素，栈空返回0.0f */
int PushFloat(FloatStack S, float e);                /* 入栈：成功返回OK，失败返回ERROR */
float PopFloat(FloatStack S);                        /* 出栈：弹出并返回栈顶元素，栈空返回0.0f */
void FloatStackTraverse(FloatStack S, void (*F)(float)); /* 自栈底到栈顶对每个元素执行F */

#endif
