#include "FloatStack.h"
#include <stdlib.h>

FloatStack InitFloatStack(void) {
    FloatStack S = (FloatStack)malloc(sizeof(FloatStackNode));
    if (!S) {
        return NULL;
    }

    S->elem = (float *)malloc(FLOATSTACK_INIT_SIZE * sizeof(float));
    if (!S->elem) {
        free(S);
        return NULL;
    }

    S->top = 0;
    S->size = FLOATSTACK_INIT_SIZE;
    S->inc = FLOATSTACK_INIT_SIZE;
    return S;
}

void FreeFloatStack(FloatStack *S) {
    if (S && *S) {
        free((*S)->elem);
        (*S)->elem = NULL;
        free(*S);
        *S = NULL;
    }
}

void ClearFloatStack(FloatStack S) {
    if (S) {
        S->top = 0;
    }
}

int FloatStackEmpty(FloatStack S) {
    if (!S) {
        return WARNING;
    }
    return S->top == 0 ? TRUE : FALSE;
}

int FloatStackLen(FloatStack S) {
    if (!S) {
        return WARNING;
    }
    return S->top;
}

float GetFloatTop(FloatStack S) {
    if (!S || S->top == 0) {
        return 0.0f;
    }
    return S->elem[S->top - 1];
}

int PushFloat(FloatStack S, float e) {
    if (!S) {
        return WARNING;
    }

    if (S->top >= S->size) {
        int newSize = S->size + S->inc;
        float *newElem = (float *)malloc(sizeof(float) * newSize);
        if (!newElem) {
            return ERROR;
        }

        for (int i = 0; i < S->top; i++) {
            newElem[i] = S->elem[i];
        }

        S->size = newSize;
        free(S->elem);
        S->elem = newElem;
    }
    S->elem[S->top++] = e;
    return OK;
}

float PopFloat(FloatStack S) {
    if (!S || S->top == 0) {
        return 0.0f;
    }

    return S->elem[--S->top];
}

void FloatStackTraverse(FloatStack S, void (*F)(float)) {
    if (!S || !F) {
        return;
    }

    for (int i = 0; i < S->top; i++) {
        F(S->elem[i]);
    }
}
