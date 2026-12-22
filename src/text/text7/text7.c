#include <stdio.h>

#include "ConsoleUtf8.h"

#define MAXSIZE 20

typedef struct {
    int r[MAXSIZE + 1];
    int length;
} SqList;

typedef struct {
    unsigned long long moves;
} SortStats;

static void Swap(SqList *list, int i, int j, SortStats *stats) {
    int temp = list->r[i];
    list->r[i] = list->r[j];
    list->r[j] = temp;
    stats->moves += 3;
}

static void InsertSort(SqList *list, SortStats *stats) {
    int i;

    for (i = 2; i <= list->length; ++i) {
        int j;
        list->r[0] = list->r[i];
        ++stats->moves;
        for (j = i - 1; j >= 1; --j) {
            if (list->r[0] >= list->r[j]) {
                break;
            }
            list->r[j + 1] = list->r[j];
            ++stats->moves;
        }
        list->r[j + 1] = list->r[0];
        ++stats->moves;
    }
}

static void BinInsertSort(SqList *list, SortStats *stats) {
    int i;

    for (i = 2; i <= list->length; ++i) {
        int low = 1;
        int high = i - 1;
        int mid;
        int j;

        list->r[0] = list->r[i];
        ++stats->moves;
        while (low <= high) {
            mid = low + (high - low) / 2;
            if (list->r[0] < list->r[mid]) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        for (j = i - 1; j >= low; --j) {
            list->r[j + 1] = list->r[j];
            ++stats->moves;
        }
        list->r[low] = list->r[0];
        ++stats->moves;
    }
}

static void BubbleSort(SqList *list, SortStats *stats) {
    int i;
    int flag = 1;

    for (i = 1; i < list->length && flag; ++i) {
        int j;
        flag = 0;
        for (j = 1; j <= list->length - i; ++j) {
            if (list->r[j] > list->r[j + 1]) {
                Swap(list, j, j + 1, stats);
                flag = 1;
            }
        }
    }
}

static int Partition(SqList *list, int low, int high, SortStats *stats) {
    int pivot;

    list->r[0] = list->r[low];
    pivot = list->r[0];
    ++stats->moves;

    while (low < high) {
        while (low < high) {
            if (list->r[high] < pivot) {
                break;
            }
            --high;
        }
        if (low < high) {
            list->r[low] = list->r[high];
            ++stats->moves;
            ++low;
        }

        while (low < high) {
            if (list->r[low] > pivot) {
                break;
            }
            ++low;
        }
        if (low < high) {
            list->r[high] = list->r[low];
            ++stats->moves;
            --high;
        }
    }

    list->r[low] = pivot;
    ++stats->moves;
    return low;
}

static void QuickSort(SqList *list, int low, int high, SortStats *stats) {
    if (low < high) {
        int pivot = Partition(list, low, high, stats);
        QuickSort(list, low, pivot - 1, stats);
        QuickSort(list, pivot + 1, high, stats);
    }
}

static void PrintList(const SqList *list) {
    int i;

    for (i = 1; i <= list->length; ++i) {
        printf("%d%s", list->r[i], i == list->length ? "" : " ");
    }
    if (list->length == 0) {
        printf("(空)");
    }
    printf("\n");
}

static void PrintResult(const char *name, const SqList *list,
                        const SortStats *stats) {
    printf("%s：移动次数 %llu，排序结果：", name, stats->moves);
    PrintList(list);
}

static void WaitForExit(void) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
    if (ch == EOF) {
        return;
    }

    printf("按回车键退出...");
    fflush(stdout);
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int main(void) {
    SqList original = {{0}, 0};
    SqList sorted[4];
    SortStats stats[4] = {{0}, {0}, {0}, {0}};
    const char *names[] = {
        "直接插入排序",
        "折半插入排序",
        "冒泡排序",
        "快速排序"
    };
    int count;
    int i;

    ConfigureConsoleUtf8();
    printf("请输入待排序元素个数：");
    fflush(stdout);
    if (scanf("%d", &count) != 1 || count < 0 || count > MAXSIZE) {
        printf("输入无效，元素个数必须在 0 到 %d 之间。\n", MAXSIZE);
        return 1;
    }

    original.length = count;
    if (count > 0) {
        printf("请输入 %d 个整数，以空格分隔：", count);
        fflush(stdout);
    }
    for (i = 1; i <= count; ++i) {
        if (scanf("%d", &original.r[i]) != 1) {
            printf("\n输入无效，请输入整数。\n");
            return 1;
        }
    }

    printf("\n原始序列：");
    PrintList(&original);

    for (i = 0; i < 4; ++i) {
        sorted[i] = original;
    }

    InsertSort(&sorted[0], &stats[0]);
    BinInsertSort(&sorted[1], &stats[1]);
    BubbleSort(&sorted[2], &stats[2]);
    QuickSort(&sorted[3], 1, sorted[3].length, &stats[3]);

    for (i = 0; i < 4; ++i) {
        PrintResult(names[i], &sorted[i], &stats[i]);
    }

    WaitForExit();
    return 0;
}
