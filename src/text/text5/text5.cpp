#include <stdio.h>
#include <stdlib.h>

#include "BiTree.h"
#include "ConsoleUtf8.h"

static BiTree ReadTree(Status *result) {
    int count;
    int *preorder;
    int *inorder;
    BiTree tree;
    int i;

    /* 读取结点数；空树是合法输入。 */
    printf("输入结点个数：");
    if (scanf("%d", &count) != 1 || count < 0) {
        *result = ERROR;
        return NULL;
    }

    if (count == 0) {
        *result = OK;
        return NULL;
    }

    preorder = (int *)malloc((size_t)count * sizeof(int));
    inorder = (int *)malloc((size_t)count * sizeof(int));
    if (!preorder || !inorder) {
        free(preorder);
        free(inorder);
        *result = ERROR;
        return NULL;
    }

    printf("输入%d个先序序列元素：\n", count);
    for (i = 0; i < count; ++i) {
        if (scanf("%d", &preorder[i]) != 1) {
            free(preorder);
            free(inorder);
            *result = ERROR;
            return NULL;
        }
    }

    printf("输入%d个中序序列元素：\n", count);
    for (i = 0; i < count; ++i) {
        if (scanf("%d", &inorder[i]) != 1) {
            free(preorder);
            free(inorder);
            *result = ERROR;
            return NULL;
        }
    }

    /* 根据先序和中序序列创建树；临时序列在创建后即可释放。 */
    tree = CreateTree(preorder, inorder, count, result);
    free(preorder);
    free(inorder);

    if (*result != OK) {
        FreeBiTree(tree);
        return NULL;
    }
    return tree;
}

static Status PrintValue(ElemType value) {
    /* 作为各类遍历函数的访问回调。 */
    printf("%d ", value);
    return OK;
}

static void UI(void) {
    /* 显示二叉树创建、查询、替换和遍历操作。 */
    printf("1. 从先序和中序序列创建二叉树\n");
    printf("2. 判断二叉树是否为空\n");
    printf("3. 获取二叉树深度\n");
    printf("4. 替换左子树并返回原左子树\n");
    printf("5. 替换右子树并返回原右子树\n");
    printf("6. 先序遍历\n");
    printf("7. 中序遍历\n");
    printf("8. 后序遍历\n");
    printf("9. 层序遍历\n");
    printf("0. 退出\n");
}

int main(void) {
    ConfigureConsoleUtf8();
    /* 初始化为空树，通过菜单循环执行二叉树操作。 */
    BiTree tree = InitBiTree();
    int operation;

    while (TRUE) {
        printf("========================================\n");
        UI();
        printf("输入操作代码：");
        if (scanf("%d", &operation) != 1) {
            break;
        }

        switch (operation) {
        case 1: {
            /* 新树创建成功后再替换旧树，失败时保留原树。 */
            Status result = OK;
            BiTree newTree;
            newTree = ReadTree(&result);
            if (result == OK) {
                tree = FreeBiTree(tree);
                tree = newTree;
                printf("二叉树创建成功\n");
            } else {
                FreeBiTree(newTree);
                printf("创建失败，原二叉树未修改\n");
                if (feof(stdin)) {
                    tree = FreeBiTree(tree);
                    return 1;
                }
            }
            break;
        }
        case 2:
            printf(BiTreeEmpty(tree) == TRUE ? "二叉树为空\n" : "二叉树不为空\n");
            break;
        case 3:
            printf("二叉树深度为：%d\n", BiTreeDepth(tree));
            break;
        case 4:
        case 5: {
            /* 先创建替换用子树，再替换左/右子树并释放被替换的旧子树。 */
            Status result = OK;
            BiTree newSubtree;
            BiTree oldSubtree;
            if (BiTreeEmpty(tree) == TRUE) {
                printf("二叉树为空\n");
                break;
            }

            newSubtree = ReadTree(&result);
            if (result != OK) {
                FreeBiTree(newSubtree);
                printf("创建失败，原子树未修改\n");
                if (feof(stdin)) {
                    tree = FreeBiTree(tree);
                    return 1;
                }
                break;
            }

            oldSubtree = operation == 4 ? ReplaceLeft(tree, newSubtree)
                                        : ReplaceRight(tree, newSubtree);
            FreeBiTree(oldSubtree);
            printf("子树替换成功\n");
            break;
        }
        case 6:
            /* 调用对应遍历接口，按访问顺序输出结点。 */
            PreOrderTrav(tree, PrintValue);
            printf("\n");
            break;
        case 7:
            InOrderTrav(tree, PrintValue);
            printf("\n");
            break;
        case 8:
            PostOrderTrav(tree, PrintValue);
            printf("\n");
            break;
        case 9:
            LevelOrderTrav(tree, PrintValue);
            printf("\n");
            break;
        case 0:
            tree = FreeBiTree(tree);
            printf("退出程序\n");
            return 0;
        default:
            printf("无效的操作代码\n");
            break;
        }
    }

    tree = FreeBiTree(tree);
    printf("\n输入结束，程序退出\n");
    return 0;
}
