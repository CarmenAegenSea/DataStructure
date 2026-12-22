#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ConsoleUtf8.h"

#define MAXVEX 20
#define INPUT_SIZE 128

typedef struct {
    char vexs[MAXVEX];
    int arcs[MAXVEX][MAXVEX];
    int vexNum;
    int arcNum;
} MGraph;

typedef struct ArcNode {
    int adjvex;
    struct ArcNode *next;
} ArcNode;

typedef struct {
    char data;
    ArcNode *first;
} VNode;

typedef struct {
    VNode vertices[MAXVEX];
    int vexNum;
    int arcNum;
} ALGraph;

static int ReadLine(char line[INPUT_SIZE]) {
    size_t length;

    if (!fgets(line, INPUT_SIZE, stdin)) {
        return 0;
    }

    length = strlen(line);
    if (length > 0 && line[length - 1] == '\n') {
        line[length - 1] = '\0';
    } else if (!feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return 0;
    }

    return 1;
}

static int ReadInteger(const char *prompt, int *value) {
    char line[INPUT_SIZE];
    char extra;

    printf("%s", prompt);
    fflush(stdout);
    if (!ReadLine(line) || sscanf(line, "%d %c", value, &extra) != 1) {
        printf("输入无效，请输入一个整数。\n");
        return 0;
    }
    return 1;
}

static int ReadVertex(const char *prompt, char *vertex) {
    char line[INPUT_SIZE];
    char extra;

    printf("%s", prompt);
    fflush(stdout);
    if (!ReadLine(line) || sscanf(line, " %c %c", vertex, &extra) != 1) {
        printf("输入无效，请输入一个字符顶点。\n");
        return 0;
    }
    return 1;
}

static int ReadEdge(char *from, char *to) {
    char line[INPUT_SIZE];
    char extra;

    printf("输入边的两个顶点（例如 A B）：");
    fflush(stdout);
    if (!ReadLine(line) || sscanf(line, " %c %c %c", from, to, &extra) != 2) {
        printf("输入无效，请按“顶点1 顶点2”输入。\n");
        return 0;
    }
    return 1;
}

static int LocateVertex(const MGraph *graph, char vertex) {
    int i;

    for (i = 0; i < graph->vexNum; ++i) {
        if (graph->vexs[i] == vertex) {
            return i;
        }
    }
    return -1;
}

static void DestroyAdjList(ALGraph *graph) {
    int i;

    for (i = 0; i < graph->vexNum; ++i) {
        ArcNode *arc = graph->vertices[i].first;
        while (arc) {
            ArcNode *next = arc->next;
            free(arc);
            arc = next;
        }
        graph->vertices[i].first = NULL;
    }
    graph->vexNum = 0;
    graph->arcNum = 0;
}

static int BuildAdjList(const MGraph *matrix, ALGraph *list) {
    ArcNode *tails[MAXVEX] = {0};
    int i;
    int j;

    memset(list, 0, sizeof(*list));
    list->vexNum = matrix->vexNum;
    list->arcNum = matrix->arcNum;
    for (i = 0; i < matrix->vexNum; ++i) {
        list->vertices[i].data = matrix->vexs[i];
    }

    for (i = 0; i < matrix->vexNum; ++i) {
        for (j = 0; j < matrix->vexNum; ++j) {
            ArcNode *arc;
            if (!matrix->arcs[i][j]) {
                continue;
            }

            arc = (ArcNode *)malloc(sizeof(*arc));
            if (!arc) {
                DestroyAdjList(list);
                return 0;
            }
            arc->adjvex = j;
            arc->next = NULL;
            if (tails[i]) {
                tails[i]->next = arc;
            } else {
                list->vertices[i].first = arc;
            }
            tails[i] = arc;
        }
    }
    return 1;
}

static int CreateGraph(MGraph *graph, ALGraph *list) {
    MGraph newGraph = {0};
    ALGraph newList = {0};
    int edgeLimit;
    int i;
    int edgesEntered = 0;

    if (!ReadInteger("输入顶点数（1-20）：", &newGraph.vexNum) ||
        newGraph.vexNum < 1 || newGraph.vexNum > MAXVEX) {
        printf("顶点数必须在 1 到 %d 之间。\n", MAXVEX);
        return 0;
    }

    edgeLimit = newGraph.vexNum * (newGraph.vexNum - 1) / 2;
    if (!ReadInteger("输入边数：", &newGraph.arcNum) ||
        newGraph.arcNum < 0 || newGraph.arcNum > edgeLimit) {
        printf("边数必须在 0 到 %d 之间。\n", edgeLimit);
        return 0;
    }

    printf("请逐行输入顶点标签（单个字符，不能重复）。\n");
    for (i = 0; i < newGraph.vexNum; ++i) {
        char prompt[64];
        int j;
        (void)snprintf(prompt, sizeof(prompt), "第 %d 个顶点：", i + 1);
        if (!ReadVertex(prompt, &newGraph.vexs[i])) {
            return 0;
        }
        for (j = 0; j < i; ++j) {
            if (newGraph.vexs[j] == newGraph.vexs[i]) {
                printf("顶点标签不能重复，请重新创建图。\n");
                return 0;
            }
        }
    }

    printf("请逐行输入每条无向边的两个顶点。\n");
    while (edgesEntered < newGraph.arcNum) {
        char from;
        char to;
        int fromIndex;
        int toIndex;

        if (!ReadEdge(&from, &to)) {
            return 0;
        }
        fromIndex = LocateVertex(&newGraph, from);
        toIndex = LocateVertex(&newGraph, to);
        if (fromIndex < 0 || toIndex < 0) {
            printf("边中包含未定义的顶点，请重新输入。\n");
            continue;
        }
        if (fromIndex == toIndex) {
            printf("不接受自环，请重新输入。\n");
            continue;
        }
        if (newGraph.arcs[fromIndex][toIndex]) {
            printf("这条边已输入，请重新输入。\n");
            continue;
        }

        newGraph.arcs[fromIndex][toIndex] = 1;
        newGraph.arcs[toIndex][fromIndex] = 1;
        ++edgesEntered;
    }

    if (!BuildAdjList(&newGraph, &newList)) {
        printf("邻接表内存分配失败，原图未修改。\n");
        return 0;
    }

    DestroyAdjList(list);
    *graph = newGraph;
    *list = newList;
    printf("无向图创建成功。\n");
    return 1;
}

static void DisplayMatrix(const MGraph *graph) {
    int i;
    int j;

    printf("邻接矩阵（顶点顺序：");
    for (i = 0; i < graph->vexNum; ++i) {
        printf("%c%s", graph->vexs[i], i + 1 == graph->vexNum ? "" : " ");
    }
    printf("）\n    ");
    for (i = 0; i < graph->vexNum; ++i) {
        printf("%c ", graph->vexs[i]);
    }
    printf("\n");
    for (i = 0; i < graph->vexNum; ++i) {
        printf("%c | ", graph->vexs[i]);
        for (j = 0; j < graph->vexNum; ++j) {
            printf("%d ", graph->arcs[i][j]);
        }
        printf("\n");
    }
}

static void DisplayAdjList(const ALGraph *graph) {
    int i;

    printf("邻接表：\n");
    for (i = 0; i < graph->vexNum; ++i) {
        const ArcNode *arc;
        printf("%c -> ", graph->vertices[i].data);
        for (arc = graph->vertices[i].first; arc; arc = arc->next) {
            printf("%c -> ", graph->vertices[arc->adjvex].data);
        }
        printf("NULL\n");
    }
}

static void DFSMatrixVisit(const MGraph *graph, int vertex, int visited[]) {
    int i;

    visited[vertex] = 1;
    printf("%c ", graph->vexs[vertex]);
    for (i = 0; i < graph->vexNum; ++i) {
        if (graph->arcs[vertex][i] && !visited[i]) {
            DFSMatrixVisit(graph, i, visited);
        }
    }
}

static void DFSMatrix(const MGraph *graph) {
    int visited[MAXVEX] = {0};
    int i;

    printf("邻接矩阵 DFS：");
    for (i = 0; i < graph->vexNum; ++i) {
        if (!visited[i]) {
            DFSMatrixVisit(graph, i, visited);
        }
    }
    printf("\n");
}

static void BFSMatrix(const MGraph *graph) {
    int visited[MAXVEX] = {0};
    int queue[MAXVEX];
    int start;

    printf("邻接矩阵 BFS：");
    for (start = 0; start < graph->vexNum; ++start) {
        int front = 0;
        int rear = 0;
        if (visited[start]) {
            continue;
        }
        visited[start] = 1;
        queue[rear++] = start;
        while (front < rear) {
            int vertex = queue[front++];
            int i;
            printf("%c ", graph->vexs[vertex]);
            for (i = 0; i < graph->vexNum; ++i) {
                if (graph->arcs[vertex][i] && !visited[i]) {
                    visited[i] = 1;
                    queue[rear++] = i;
                }
            }
        }
    }
    printf("\n");
}

static void DFSListVisit(const ALGraph *graph, int vertex, int visited[]) {
    const ArcNode *arc;

    visited[vertex] = 1;
    printf("%c ", graph->vertices[vertex].data);
    for (arc = graph->vertices[vertex].first; arc; arc = arc->next) {
        if (!visited[arc->adjvex]) {
            DFSListVisit(graph, arc->adjvex, visited);
        }
    }
}

static void DFSList(const ALGraph *graph) {
    int visited[MAXVEX] = {0};
    int i;

    printf("邻接表 DFS：");
    for (i = 0; i < graph->vexNum; ++i) {
        if (!visited[i]) {
            DFSListVisit(graph, i, visited);
        }
    }
    printf("\n");
}

static void BFSList(const ALGraph *graph) {
    int visited[MAXVEX] = {0};
    int queue[MAXVEX];
    int start;

    printf("邻接表 BFS：");
    for (start = 0; start < graph->vexNum; ++start) {
        int front = 0;
        int rear = 0;
        if (visited[start]) {
            continue;
        }
        visited[start] = 1;
        queue[rear++] = start;
        while (front < rear) {
            int vertex = queue[front++];
            const ArcNode *arc;
            printf("%c ", graph->vertices[vertex].data);
            for (arc = graph->vertices[vertex].first; arc; arc = arc->next) {
                if (!visited[arc->adjvex]) {
                    visited[arc->adjvex] = 1;
                    queue[rear++] = arc->adjvex;
                }
            }
        }
    }
    printf("\n");
}

static void DisplayMenu(void) {
    printf("========================================\n");
    printf("1. 输入或重新创建无向图\n");
    printf("2. 显示邻接矩阵\n");
    printf("3. 邻接矩阵深度优先遍历（DFS）\n");
    printf("4. 邻接矩阵广度优先遍历（BFS）\n");
    printf("5. 显示邻接表\n");
    printf("6. 邻接表深度优先遍历（DFS）\n");
    printf("7. 邻接表广度优先遍历（BFS）\n");
    printf("0. 退出\n");
}

int main(void) {
    MGraph matrix = {0};
    ALGraph list = {0};
    int hasGraph = 0;
    int operation;

    ConfigureConsoleUtf8();
    for (;;) {
        DisplayMenu();
        if (!ReadInteger("输入操作代码：", &operation)) {
            if (feof(stdin)) {
                break;
            }
            continue;
        }

        switch (operation) {
        case 1:
            hasGraph = CreateGraph(&matrix, &list);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (!hasGraph) {
                printf("请先输入或创建无向图。\n");
                break;
            }
            switch (operation) {
            case 2:
                DisplayMatrix(&matrix);
                break;
            case 3:
                DFSMatrix(&matrix);
                break;
            case 4:
                BFSMatrix(&matrix);
                break;
            case 5:
                DisplayAdjList(&list);
                break;
            case 6:
                DFSList(&list);
                break;
            case 7:
                BFSList(&list);
                break;
            }
            break;
        case 0:
            DestroyAdjList(&list);
            printf("退出程序\n");
            return 0;
        default:
            printf("无效的操作代码。\n");
            break;
        }
    }

    DestroyAdjList(&list);
    printf("输入结束，程序退出。\n");
    return 0;
}
