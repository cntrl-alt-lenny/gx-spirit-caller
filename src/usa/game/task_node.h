#ifndef GAME_TASK_NODE_H_
#define GAME_TASK_NODE_H_

#include "../game/task_memory.h"
typedef struct TaskNode TaskNode;
typedef int (*TaskHandler)(TaskNode *node, int id, int a, int b, int arg);
typedef struct {
    int id;
    TaskHandler fn;
    int arg;
} TaskEntry;
struct TaskNode {
    TaskNode *prev;
    TaskNode *next;
    void (*on_run)(TaskNode *);
    int (*check)(TaskNode *);
    unsigned long long id;
    TaskNode *first;                    /* of its own nodes */
    TaskNode *before;                   /* the one whose list it is in, or the one before it there */
    TaskNode *after;
    TaskEntry *table;
    unsigned short f28;
    unsigned int flags;             /* the top byte is the order in the queue */
};

unsigned long long Task_ScheduleNode(TaskNode *node, unsigned long long flags,
    void (*on_run)(TaskNode *), int (*check)(TaskNode *));
void Task_EndNode(TaskNode *node);

extern void Task_InitQueues(void);
extern void Task_RunQueues(void);
extern void Task_SetAllocator(void *(*fn)(int arg));
extern void Task_SetRemovalCallback(void (*fn)(void *node));

#endif
