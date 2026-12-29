#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* 歌曲字段最大长度（包含字符串结束符） */
#define MAX_NAME_LEN 100
#define MAX_ARTIST_LEN 100
#define MAX_ALBUM_LEN 100

/* ========================= 数据结构定义 ========================= */

/* 歌曲信息结构体 */
typedef struct
{
    char name[MAX_NAME_LEN];       /* 歌曲名称 */
    char artist[MAX_ARTIST_LEN];   /* 歌手 */
    char album[MAX_ALBUM_LEN];     /* 专辑 */
} Song;

/* 链表节点（用于存储歌曲列表） */
typedef struct ListNode
{
    Song song;
    struct ListNode *next;
} ListNode;

/* 队列节点（用于播放队列） */
typedef struct QueueNode
{
    Song song;
    struct QueueNode *next;
} QueueNode;

/* 队列结构（先进先出） */
typedef struct Queue
{
    QueueNode *front; /* 队头：出队位置 */
    QueueNode *rear;  /* 队尾：入队位置 */
    int size;         /* 队列中的歌曲数量 */
} Queue;

/* 栈节点（用于播放历史） */
typedef struct StackNode
{
    Song song;
    struct StackNode *next;
} StackNode;

/* 栈结构（后进先出） */
typedef struct Stack
{
    StackNode *top; /* 栈顶：最近播放的歌曲 */
    int size;       /* 历史记录数量 */
} Stack;

/* ========================= 输入辅助函数 ========================= */

/*
 * 读取一行文本并移除行尾换行符。
 * 返回值：1 成功；0 遇到 EOF；-1 输入过长（该行已被丢弃）。
 */
static int readLine(char *buffer, size_t size)
{
    size_t length;

    if (buffer == NULL || size < 2)
    {
        return -1;
    }

    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        return 0;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';
    }
    else
    {
        int ch = getchar();
        if (ch != '\n' && ch != EOF)
        {
            /* 丢弃本行剩余字符，避免溢出，也避免污染下一次输入。 */
            while (ch != '\n' && ch != EOF)
            {
                ch = getchar();
            }
            buffer[0] = '\0';
            return -1;
        }
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\r')
    {
        buffer[length - 1] = '\0';
    }
    return 1;
}

/* 判断字符串是否只包含空白字符。 */
static int isBlankString(const char *text)
{
    if (text == NULL)
    {
        return 1;
    }

    while (*text != '\0')
    {
        if (!isspace((unsigned char)*text))
        {
            return 0;
        }
        text++;
    }
    return 1;
}

/*
 * 读取一个整数。
 * 返回值：1 成功；0 遇到 EOF；-1 输入无效。
 */
static int readInt(int *value)
{
    char line[64];
    char *endPointer = NULL;
    char *startPointer = NULL;
    long parsedValue;
    int status;

    if (value == NULL)
    {
        return -1;
    }

    status = readLine(line, sizeof(line));
    if (status != 1)
    {
        return status;
    }

    startPointer = line;
    while (isspace((unsigned char)*startPointer))
    {
        startPointer++;
    }
    if (*startPointer == '\0')
    {
        return -1;
    }

    errno = 0;
    parsedValue = strtol(startPointer, &endPointer, 10);
    if (startPointer == endPointer || errno == ERANGE ||
        parsedValue < INT_MIN || parsedValue > INT_MAX)
    {
        return -1;
    }

    while (isspace((unsigned char)*endPointer))
    {
        endPointer++;
    }
    if (*endPointer != '\0')
    {
        return -1;
    }

    *value = (int)parsedValue;
    return 1;
}

/*
 * 读取必填文本字段。
 * 返回值：1 成功；0 遇到 EOF；-1 输入过长。
 */
static int readRequiredField(const char *prompt, char *destination, size_t size)
{
    int status;

    while (1)
    {
        printf("%s", prompt);
        fflush(stdout);
        status = readLine(destination, size);
        if (status == 0)
        {
            return 0;
        }
        if (status == -1)
        {
            printf("输入内容过长，最多允许 %d 个字节，请重新输入！\n",
                   (int)size - 1);
            continue;
        }
        if (isBlankString(destination))
        {
            printf("输入不能为空，请重新输入！\n");
            continue;
        }
        return 1;
    }
}

/* ========================= 链表操作（歌曲管理） ========================= */

/* 创建链表节点 */
ListNode *createListNode(Song song)
{
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));
    if (node == NULL)
    {
        printf("内存分配失败！\n");
        return NULL;
    }

    node->song = song;
    node->next = NULL;
    return node;
}

/* 在链表末尾添加歌曲 */
void addSongToList(ListNode **head, Song song)
{
    ListNode *newNode;
    ListNode *current;

    if (head == NULL)
    {
        printf("歌曲列表参数无效！\n");
        return;
    }

    newNode = createListNode(song);
    if (newNode == NULL)
    {
        return;
    }

    if (*head == NULL)
    {
        *head = newNode;
    }
    else
    {
        current = *head;
        while (current->next != NULL)
        {
            current = current->next;
        }
        current->next = newNode;
    }

    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

/* 根据名称查找歌曲 */
ListNode *findSongInList(ListNode *head, const char *name)
{
    ListNode *current = head;

    if (name == NULL)
    {
        return NULL;
    }

    while (current != NULL)
    {
        if (strcmp(current->song.name, name) == 0)
        {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/* 根据名称删除歌曲。返回 0 表示失败，返回 1 表示成功。 */
int deleteSongFromList(ListNode **head, const char *name)
{
    ListNode *current;
    ListNode *previous = NULL;

    if (head == NULL || name == NULL)
    {
        printf("删除参数无效！\n");
        return 0;
    }
    if (*head == NULL)
    {
        printf("歌曲列表为空！\n");
        return 0;
    }

    current = *head;

    /* 要删除的是头节点 */
    if (strcmp(current->song.name, name) == 0)
    {
        *head = current->next;
        free(current);
        printf("歌曲 \"%s\" 删除成功！\n", name);
        return 1;
    }

    /* 查找要删除的节点，同时记录它的前驱节点 */
    while (current != NULL && strcmp(current->song.name, name) != 0)
    {
        previous = current;
        current = current->next;
    }
    if (current == NULL)
    {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    previous->next = current->next;
    free(current);
    printf("歌曲 \"%s\" 删除成功！\n", name);
    return 1;
}

/* 修改歌曲信息，直接回车可保留原值 */
int modifySongInList(ListNode *head, const char *name)
{
    ListNode *node;
    ListNode *conflict;
    Song updatedSong;
    char buffer[MAX_NAME_LEN];
    int status;

    if (name == NULL)
    {
        printf("修改参数无效！\n");
        return 0;
    }

    node = findSongInList(head, name);
    if (node == NULL)
    {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    updatedSong = node->song;
    printf("当前歌曲信息：\n");
    printf("  名称：%s\n", node->song.name);
    printf("  歌手：%s\n", node->song.artist);
    printf("  专辑：%s\n", node->song.album);
    printf("\n请输入新的信息（直接回车保持原值，输入 0 取消修改）：\n");
    printf("新名称：");
    fflush(stdout);
    status = readLine(buffer, sizeof(buffer));
    if (status == 0 || (status == 1 && strcmp(buffer, "0") == 0))
    {
        printf("已取消修改。\n");
        return 0;
    }
    if (status == -1)
    {
        printf("输入内容过长，修改已取消。\n");
        return 0;
    }
    if (buffer[0] != '\0')
    {
        if (isBlankString(buffer))
        {
            printf("歌曲名称不能为空，修改已取消。\n");
            return 0;
        }
        conflict = findSongInList(head, buffer);
        if (conflict != NULL && conflict != node)
        {
            printf("歌曲 \"%s\" 已存在，不能使用重复名称，修改已取消。\n", buffer);
            return 0;
        }
        strcpy(updatedSong.name, buffer);
    }

    printf("新歌手：");
    fflush(stdout);
    status = readLine(buffer, sizeof(buffer));
    if (status == 0 || (status == 1 && strcmp(buffer, "0") == 0))
    {
        printf("已取消修改。\n");
        return 0;
    }
    if (status == -1)
    {
        printf("输入内容过长，修改已取消。\n");
        return 0;
    }
    if (buffer[0] != '\0')
    {
        if (isBlankString(buffer))
        {
            printf("歌手不能为空，修改已取消。\n");
            return 0;
        }
        strcpy(updatedSong.artist, buffer);
    }

    printf("新专辑：");
    fflush(stdout);
    status = readLine(buffer, sizeof(buffer));
    if (status == 0 || (status == 1 && strcmp(buffer, "0") == 0))
    {
        printf("已取消修改。\n");
        return 0;
    }
    if (status == -1)
    {
        printf("输入内容过长，修改已取消。\n");
        return 0;
    }
    if (buffer[0] != '\0')
    {
        if (isBlankString(buffer))
        {
            printf("专辑不能为空，修改已取消。\n");
            return 0;
        }
        strcpy(updatedSong.album, buffer);
    }

    node->song = updatedSong;
    printf("歌曲信息修改成功！\n");
    return 1;
}

/* 显示所有歌曲 */
void displayAllSongs(ListNode *head)
{
    int index = 1;
    ListNode *current = head;

    if (head == NULL)
    {
        printf("歌曲列表为空！\n");
        return;
    }

    printf("\n==================== 歌曲列表 ====================\n");
    printf("%-6s %-24s %-18s %-24s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("--------------------------------------------------\n");
    while (current != NULL)
    {
        printf("%-6d %-24s %-18s %-24s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("==================================================\n\n");
}

/* 按歌曲名称升序排序（冒泡排序，交换节点中的数据） */
void sortSongsByName(ListNode **head)
{
    int swapped;
    ListNode *current;
    ListNode *sortedBoundary = NULL;

    if (head == NULL || *head == NULL || (*head)->next == NULL)
    {
        printf("歌曲数量不足两首，无需排序！\n");
        return;
    }

    do
    {
        swapped = 0;
        current = *head;
        while (current->next != sortedBoundary)
        {
            if (strcmp(current->song.name, current->next->song.name) > 0)
            {
                Song temporary = current->song;
                current->song = current->next->song;
                current->next->song = temporary;
                swapped = 1;
            }
            current = current->next;
        }
        sortedBoundary = current;
    } while (swapped);

    printf("歌曲列表已按名称排序！\n");
}

/* 获取链表长度 */
int getListLength(ListNode *head)
{
    int count = 0;
    ListNode *current = head;

    while (current != NULL)
    {
        count++;
        current = current->next;
    }
    return count;
}

/* 从歌曲列表中随机选择一首歌曲并返回其地址 */
Song *getRandomSong(ListNode *head)
{
    int length = getListLength(head);
    int targetIndex;
    ListNode *current = head;
    int index = 0;

    if (length <= 0)
    {
        return NULL;
    }

    targetIndex = rand() % length;
    while (current != NULL && index < targetIndex)
    {
        current = current->next;
        index++;
    }
    return current == NULL ? NULL : &current->song;
}

/* 释放整个歌曲链表 */
void clearSongList(ListNode **head)
{
    ListNode *current;

    if (head == NULL)
    {
        return;
    }

    current = *head;
    while (current != NULL)
    {
        ListNode *temporary = current;
        current = current->next;
        free(temporary);
    }
    *head = NULL;
}

/* ========================= 队列操作（播放队列） ========================= */

/* 初始化队列 */
void initQueue(Queue *queue)
{
    if (queue == NULL)
    {
        return;
    }
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

/* 入队（添加歌曲到播放队列） */
void enqueue(Queue *queue, Song song)
{
    QueueNode *newNode;

    if (queue == NULL)
    {
        printf("播放队列参数无效！\n");
        return;
    }

    newNode = (QueueNode *)malloc(sizeof(QueueNode));
    if (newNode == NULL)
    {
        printf("内存分配失败！\n");
        return;
    }
    newNode->song = song;
    newNode->next = NULL;

    if (queue->rear == NULL)
    {
        /* 队列为空时，新节点既是队头也是队尾 */
        queue->front = newNode;
        queue->rear = newNode;
    }
    else
    {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    queue->size++;
    printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
}

/* 出队（播放下一首）。返回 0 表示失败，返回 1 表示成功。 */
int dequeue(Queue *queue, Song *song)
{
    QueueNode *temporary;

    if (queue == NULL || song == NULL)
    {
        printf("出队参数无效！\n");
        return 0;
    }
    if (queue->front == NULL)
    {
        printf("播放队列为空，没有可播放的歌曲！\n");
        return 0;
    }

    temporary = queue->front;
    *song = temporary->song;
    queue->front = queue->front->next;
    if (queue->front == NULL)
    {
        queue->rear = NULL;
    }
    free(temporary);
    queue->size--;
    return 1;
}

/* 显示播放队列（从队头到队尾） */
void displayQueue(Queue *queue)
{
    int index = 1;
    QueueNode *current;

    if (queue == NULL)
    {
        printf("播放队列参数无效！\n");
        return;
    }
    if (queue->front == NULL)
    {
        printf("播放队列为空！\n");
        return;
    }

    printf("\n================== 播放队列 ==================\n");
    printf("%-6s %-24s %-18s %-24s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("----------------------------------------------\n");
    current = queue->front;
    while (current != NULL)
    {
        printf("%-6d %-24s %-18s %-24s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("==============================================\n");
    printf("队列中共有 %d 首歌曲\n\n", queue->size);
}

/* 清空队列并释放全部节点 */
void clearQueue(Queue *queue)
{
    if (queue == NULL)
    {
        return;
    }

    while (queue->front != NULL)
    {
        QueueNode *temporary = queue->front;
        queue->front = queue->front->next;
        free(temporary);
    }
    queue->rear = NULL;
    queue->size = 0;
}

/*
 * 使用 Fisher-Yates 算法随机打乱播放队列。
 * 先构建并验证新队列，成功后再替换原队列，避免分配失败时丢失队列。
 */
void shuffleQueue(Queue *queue)
{
    int size;
    Song *songs;
    QueueNode *current;
    QueueNode *newFront = NULL;
    QueueNode *newRear = NULL;
    int i;

    if (queue == NULL)
    {
        printf("播放队列参数无效！\n");
        return;
    }
    if (queue->front == NULL || queue->size <= 1)
    {
        printf("播放队列为空或只有一首歌曲，无需打乱！\n");
        return;
    }

    size = queue->size;
    songs = (Song *)malloc((size_t)size * sizeof(Song));
    if (songs == NULL)
    {
        printf("内存分配失败！\n");
        return;
    }

    current = queue->front;
    for (i = 0; i < size; i++)
    {
        songs[i] = current->song;
        current = current->next;
    }

    for (i = size - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        Song temporary = songs[i];
        songs[i] = songs[j];
        songs[j] = temporary;
    }

    for (i = 0; i < size; i++)
    {
        QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
        if (newNode == NULL)
        {
            while (newFront != NULL)
            {
                QueueNode *temporary = newFront;
                newFront = newFront->next;
                free(temporary);
            }
            free(songs);
            printf("内存分配失败，播放队列保持不变！\n");
            return;
        }
        newNode->song = songs[i];
        newNode->next = NULL;
        if (newRear == NULL)
        {
            newFront = newNode;
            newRear = newNode;
        }
        else
        {
            newRear->next = newNode;
            newRear = newNode;
        }
    }

    free(songs);
    clearQueue(queue);
    queue->front = newFront;
    queue->rear = newRear;
    queue->size = size;
    printf("播放队列已随机打乱！\n");
}

/* ========================= 栈操作（播放历史） ========================= */

/* 初始化栈 */
void initStack(Stack *stack)
{
    if (stack == NULL)
    {
        return;
    }
    stack->top = NULL;
    stack->size = 0;
}

/* 入栈（记录播放历史） */
void push(Stack *stack, Song song)
{
    StackNode *newNode;

    if (stack == NULL)
    {
        printf("播放历史参数无效！\n");
        return;
    }

    newNode = (StackNode *)malloc(sizeof(StackNode));
    if (newNode == NULL)
    {
        printf("内存分配失败，播放历史未能保存！\n");
        return;
    }
    newNode->song = song;
    newNode->next = stack->top;
    stack->top = newNode;
    stack->size++;
}

/* 出栈（取出最近播放记录）。返回 0 表示失败，返回 1 表示成功。 */
int pop(Stack *stack, Song *song)
{
    StackNode *temporary;

    if (stack == NULL || song == NULL)
    {
        printf("出栈参数无效！\n");
        return 0;
    }
    if (stack->top == NULL)
    {
        printf("播放历史为空！\n");
        return 0;
    }

    temporary = stack->top;
    *song = temporary->song;
    stack->top = stack->top->next;
    free(temporary);
    stack->size--;
    return 1;
}

/* 显示播放历史（不删除记录，最近播放的排在最前） */
void displayStack(Stack *stack)
{
    int index = 1;
    StackNode *current;

    if (stack == NULL)
    {
        printf("播放历史参数无效！\n");
        return;
    }
    if (stack->top == NULL)
    {
        printf("播放历史为空！\n");
        return;
    }

    printf("\n================== 播放历史 ==================\n");
    printf("%-6s %-24s %-18s %-24s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("----------------------------------------------\n");
    current = stack->top;
    while (current != NULL)
    {
        printf("%-6d %-24s %-18s %-24s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("==============================================\n");
    printf("历史记录中共有 %d 条记录\n\n", stack->size);
}

/* 清空栈并释放全部节点 */
void clearStack(Stack *stack)
{
    if (stack == NULL)
    {
        return;
    }

    while (stack->top != NULL)
    {
        StackNode *temporary = stack->top;
        stack->top = stack->top->next;
        free(temporary);
    }
    stack->size = 0;
}

/* ========================= 交互与菜单 ========================= */

/* 输入歌曲信息；遇到 EOF 时返回全空歌曲，由调用方判断是否取消。 */
Song inputSong(void)
{
    Song song;
    memset(&song, 0, sizeof(song));

    if (!readRequiredField("请输入歌曲名称：", song.name, sizeof(song.name)))
    {
        return song;
    }
    if (!readRequiredField("请输入歌手：", song.artist, sizeof(song.artist)))
    {
        song.name[0] = '\0';
        return song;
    }
    if (!readRequiredField("请输入专辑：", song.album, sizeof(song.album)))
    {
        song.name[0] = '\0';
        return song;
    }
    return song;
}

/* 播放一首歌曲并记录到播放历史。 */
static void playAndRecord(const Song *song, Stack *history)
{
    printf("\n正在播放：\n");
    printf("  名称：%s\n", song->name);
    printf("  歌手：%s\n", song->artist);
    printf("  专辑：%s\n", song->album);
    printf("播放完成！\n");
    push(history, *song);
}

/* 主菜单 */
void showMainMenu(void)
{
    printf("\n========== 音乐播放器 ==========\n");
    printf("1. 歌曲管理\n");
    printf("2. 播放队列管理\n");
    printf("3. 播放历史查看\n");
    printf("4. 播放歌曲（从队列中播放）\n");
    printf("5. 随机播放（从歌曲列表中随机选择）\n");
    printf("0. 退出程序\n");
    printf("================================\n");
    printf("请选择操作：");
    fflush(stdout);
}

/* 歌曲管理子菜单 */
void showSongMenu(void)
{
    printf("\n========== 歌曲管理 ==========\n");
    printf("1. 添加歌曲\n");
    printf("2. 删除歌曲\n");
    printf("3. 修改歌曲\n");
    printf("4. 查询歌曲\n");
    printf("5. 显示所有歌曲\n");
    printf("6. 按名称排序\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
    printf("请选择操作：");
    fflush(stdout);
}

/* 播放队列管理子菜单 */
void showQueueMenu(void)
{
    printf("\n========== 播放队列管理 ==========\n");
    printf("1. 添加歌曲到播放队列\n");
    printf("2. 显示播放队列\n");
    printf("3. 清空播放队列\n");
    printf("4. 随机打乱播放队列\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
    printf("请选择操作：");
    fflush(stdout);
}

/*
 * 歌曲管理循环。
 * 返回值：1 返回主菜单；0 输入流结束，应退出程序。
 */
static int handleSongManagement(ListNode **songList)
{
    int subChoice;
    int status;
    char name[MAX_NAME_LEN];
    Song song;
    ListNode *found;

    while (1)
    {
        showSongMenu();
        status = readInt(&subChoice);
        if (status == 0)
        {
            printf("\n输入结束，正在退出程序...\n");
            return 0;
        }
        if (status == -1)
        {
            printf("无效的选择，请输入菜单前面的数字！\n");
            continue;
        }

        switch (subChoice)
        {
        case 1:
            song = inputSong();
            if (song.name[0] == '\0')
            {
                printf("输入结束，已取消添加歌曲。\n");
                return 0;
            }
            if (findSongInList(*songList, song.name) != NULL)
            {
                printf("歌曲 \"%s\" 已存在，请勿重复添加！\n", song.name);
            }
            else
            {
                addSongToList(songList, song);
            }
            break;

        case 2:
            if (!readRequiredField("请输入要删除的歌曲名称：", name, sizeof(name)))
            {
                printf("\n输入结束，正在退出程序...\n");
                return 0;
            }
            deleteSongFromList(songList, name);
            break;

        case 3:
            if (!readRequiredField("请输入要修改的歌曲名称：", name, sizeof(name)))
            {
                printf("\n输入结束，正在退出程序...\n");
                return 0;
            }
            modifySongInList(*songList, name);
            break;

        case 4:
            if (!readRequiredField("请输入要查询的歌曲名称：", name, sizeof(name)))
            {
                printf("\n输入结束，正在退出程序...\n");
                return 0;
            }
            found = findSongInList(*songList, name);
            if (found != NULL)
            {
                printf("\n找到歌曲：\n");
                printf("  名称：%s\n", found->song.name);
                printf("  歌手：%s\n", found->song.artist);
                printf("  专辑：%s\n", found->song.album);
            }
            else
            {
                printf("未找到歌曲 \"%s\"！\n", name);
            }
            break;

        case 5:
            displayAllSongs(*songList);
            break;

        case 6:
            sortSongsByName(songList);
            break;

        case 0:
            return 1;

        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }
}

/*
 * 播放队列管理循环。
 * 返回值：1 返回主菜单；0 输入流结束，应退出程序。
 */
static int handleQueueManagement(ListNode *songList, Queue *playQueue)
{
    int subChoice;
    int status;
    char name[MAX_NAME_LEN];
    ListNode *found;

    while (1)
    {
        showQueueMenu();
        status = readInt(&subChoice);
        if (status == 0)
        {
            printf("\n输入结束，正在退出程序...\n");
            return 0;
        }
        if (status == -1)
        {
            printf("无效的选择，请输入菜单前面的数字！\n");
            continue;
        }

        switch (subChoice)
        {
        case 1:
            if (!readRequiredField("请输入要添加到播放队列的歌曲名称：",
                                   name, sizeof(name)))
            {
                printf("\n输入结束，正在退出程序...\n");
                return 0;
            }
            found = findSongInList(songList, name);
            if (found != NULL)
            {
                enqueue(playQueue, found->song);
            }
            else
            {
                printf("未找到歌曲 \"%s\"！请先在歌曲管理中添加该歌曲。\n", name);
            }
            break;

        case 2:
            displayQueue(playQueue);
            break;

        case 3:
            clearQueue(playQueue);
            printf("播放队列已清空！\n");
            break;

        case 4:
            shuffleQueue(playQueue);
            break;

        case 0:
            return 1;

        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }
}

/* ========================= 主程序 ========================= */

int main(void)
{
    ListNode *songList = NULL; /* 歌曲列表（链表） */
    Queue playQueue;           /* 播放队列（队列） */
    Stack playHistory;         /* 播放历史（栈） */
    int choice;
    int status;
    int running = 1;
    Song song;
    Song *randomSong;

    initQueue(&playQueue);
    initStack(&playHistory);
    srand((unsigned int)time(NULL));

    printf("欢迎使用音乐播放器！\n");
    printf("说明：菜单输入数字后按回车；歌曲字段不能为空。\n");

    while (running)
    {
        showMainMenu();
        status = readInt(&choice);
        if (status == 0)
        {
            printf("\n输入结束，正在退出程序...\n");
            break;
        }
        if (status == -1)
        {
            printf("无效的选择，请输入菜单前面的数字！\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            if (!handleSongManagement(&songList))
            {
                running = 0;
            }
            break;

        case 2:
            if (!handleQueueManagement(songList, &playQueue))
            {
                running = 0;
            }
            break;

        case 3:
            displayStack(&playHistory);
            break;

        case 4:
            if (dequeue(&playQueue, &song))
            {
                playAndRecord(&song, &playHistory);
            }
            break;

        case 5:
            if (songList == NULL)
            {
                printf("歌曲列表为空，无法随机播放！\n");
            }
            else
            {
                randomSong = getRandomSong(songList);
                if (randomSong != NULL)
                {
                    printf("\n随机选择了一首歌曲：\n");
                    playAndRecord(randomSong, &playHistory);
                }
            }
            break;

        case 0:
            printf("感谢使用，再见！\n");
            running = 0;
            break;

        default:
            printf("无效的选择，请重新输入！\n");
            break;
        }
    }

    clearSongList(&songList);
    clearQueue(&playQueue);
    clearStack(&playHistory);
    return 0;
}
