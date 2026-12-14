#include "CharStack.h"
#include <stdlib.h>

CharStack InitCharStack(void) {
    CharStack S = (CharStack)malloc(sizeof(CharStackNode));
    if (!S) {
        return NULL;
    }

    S->elem = (char *)malloc(CHARSTACK_INIT_SIZE * sizeof(char));
    if (!S->elem) {
        free(S);
        return NULL;
    }

    S->top = 0;
    S->size = CHARSTACK_INIT_SIZE;
    S->inc = CHARSTACK_INIT_SIZE;
    return S;
}

void FreeCharStack(CharStack *S) {
    if (S && *S) {
        free((*S)->elem);
        (*S)->elem = NULL;
        free(*S);
        *S = NULL;
    }
}

void ClearCharStack(CharStack S) {
    if (S) {
        S->top = 0;
    }
}

int CharStackEmpty(CharStack S) {
    if (!S) {
        return WARNING;
    }
    return S->top == 0 ? TRUE : FALSE;
}

int CharStackLen(CharStack S) {
    if (!S) {
        return WARNING;
    }
    return S->top;
}

char GetCharTop(CharStack S) {
    if (!S || S->top == 0) {
        return '\0';
    }
    return S->elem[S->top - 1];
}

int PushChar(CharStack S, char e) {
    if (!S) {
        return WARNING;
    }

    if (S->top >= S->size) {
        int newSize = S->size + S->inc;
        char *newElem = (char *)malloc(sizeof(char) * newSize);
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

char PopChar(CharStack S) {
    if (!S || S->top == 0) {
        return '\0';
    }

    return S->elem[--S->top];
}

void CharStackTraverse(CharStack S, void (*F)(char)) {
    if (!S || !F) {
        return;
    }

    for (int i = 0; i < S->top; i++) {
        F(S->elem[i]);
    }
}
