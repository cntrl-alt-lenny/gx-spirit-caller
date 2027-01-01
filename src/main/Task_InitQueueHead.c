/* The queues of nodes that run every frame. Their state is one variable (Task_InitQueues clears
 * all 0x4f4 bytes of it) and is defined here, because the original loads its address twice there.
 * mwccarm 2.0 does that only in the file that defines the variable. */
#include "game/system_values.h"

#include "game/task_node.h"

typedef struct TaskQueue {
    TaskNode head;
    TaskNode pending;
    unsigned int mask;
} TaskQueue;
#define QUEUES 12
typedef struct {
    TaskNode *cursor;
    unsigned int counter;
    unsigned int mask;
    void *(*allocate)(int arg);
    void (*defaultRemove)(TaskNode *);
    TaskQueue queues[QUEUES];
    TaskNode idle;
} TaskSystem;

TaskSystem gTaskSystem = {0};

extern void OS_HaltForever(void);
void Task_NotifyChildren(TaskNode *h, int id, int a, int b);

/* An empty list. */
void Task_InitQueueHead(TaskNode *p) {
    p->prev = p;
    p->next = p;
    p->flags = 0xff000000;
}

void Task_InitQueues(void) {
    int i;
    TaskQueue *q = gTaskSystem.queues;
    const unsigned char *mask;

    Task_ClearMemory(&gTaskSystem, sizeof(TaskSystem));
    mask = gTaskQueueMasks;
    for (i = 0; i < QUEUES; i++) {
        Task_InitQueueHead(&q->head);
        Task_InitQueueHead(&q->pending);
        q->mask = *mask++;
        q++;
    }
    Task_InitQueueHead(&gTaskSystem.idle);
    gTaskSystem.counter = 1;
}

void Task_SetAllocator(void *(*fn)(int arg)) {
    gTaskSystem.allocate = fn;
}

void Task_SetRemovalCallback(void (*fn)(void *node)) {
    gTaskSystem.defaultRemove = (void (*)(TaskNode *))fn;
}

unsigned long long Task_MakeNodeId(unsigned int x) {
    unsigned long long r;

    if (((unsigned long long)x & 0xffffffff00000000ull) != 0) {
        OS_HaltForever();
    }
    r = ((unsigned long long)gTaskSystem.counter << 28) | (x >> 4);
    gTaskSystem.counter++;
    return r;
}

void Task_DispatchEvent(TaskNode *o, int id, int a, int b) {
    int flags;
    TaskEntry *e;

    e = o->table;
    flags = 0;

    if (e != 0 && e->fn != 0) {
        do {
            if ((id != (int)0xffff0000 && e->id == -1) || e->id == id) {
                flags |= e->fn(o, id, a, b, e->arg);
                if (flags & 2) {
                    break;
                }
            }
            e++;
        } while (e->fn != 0);
    }
    if (flags & 4) {
        return;
    }
    if (id == (int)0xffff0000) {
        Task_EndNode(o);
    } else {
        Task_NotifyChildren(o, id, a, b);
    }
}

void Task_NotifyChildren(TaskNode *h, int id, int a, int b) {
    TaskNode *n;

    for (n = h->first; n != 0; n = n->after) {
        Task_DispatchEvent(n, id, a, b);
    }
}

/* Puts the node into the list by its order. */
void Task_InsertByPriority(TaskNode *head, TaskNode *n) {
    TaskNode *p = head;
    unsigned int flags = n->flags;

    do {
        p = p->next;
        if ((p->flags >> 24) >= (flags >> 24)) {
            p->prev->next = n;
            n->next = p;
            n->prev = p->prev;
            p->prev = n;
            return;
        }
    } while (p != head);
    OS_HaltForever();
}

/* Unlinks the node. */
void Task_UnlinkNode(TaskNode *node) {
    if (gTaskSystem.cursor == node) {
        gTaskSystem.cursor = node->next;
    }
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->next = 0;
    node->prev = 0;
}

void Task_QueuePendingNode(TaskQueue *q, TaskNode *node) {
    node->id = Task_MakeNodeId((unsigned int)node);
    q->pending.prev->next = node;
    node->next = &q->pending;
    node->prev = q->pending.prev;
    q->pending.prev = node;
}

void Task_QueueIdleNode(TaskNode *node) {
    gTaskSystem.idle.prev->next = node;
    node->next = &gTaskSystem.idle;
    node->prev = gTaskSystem.idle.prev;
    gTaskSystem.idle.prev = node;
}

TaskNode *Task_ProcessIdleNode(TaskNode *n) {
    TaskNode *next;
    TaskNode *prev;
    unsigned int flags;
    int r;

    n->on_run = gTaskSystem.defaultRemove;
    r = 0;
    next = n->next;
    prev = n->prev;
    flags = n->flags;
    if (n->check != 0) {
        r = n->check(n);
    }
    if ((flags & 0x8000) && r == 1) {
        return next;
    }
    prev->next = next;
    next->prev = prev;
    if (!(flags & 0x4000) && n->on_run != 0) {
        n->on_run(n);
    }
    return next;
}

/* flags: bits 56 up the queue, 1 to 12 (0: queue 7); bit 32: put in at once, else at the next
 * run; the low word becomes TaskNode.flags. Returns node->id, which only the second way sets. */
unsigned long long Task_ScheduleNode(TaskNode *node, unsigned long long flags,
    void (*on_run)(TaskNode *), int (*check)(TaskNode *)) {
    unsigned int index;

    index = flags >> 56;
    if (index == 0) {
        index = 6;
    } else {
        index--;
    }
    node->flags = (unsigned int)flags;
    node->on_run = on_run;
    node->check = check;
    if (flags & 0x100000000ull) {
        Task_InsertByPriority(&gTaskSystem.queues[index].head, node);
    } else {
        Task_QueuePendingNode(&gTaskSystem.queues[index], node);
    }
    return node->id;
}

/* Takes the node out of its parent's list of children. */
void Task_DetachChild(TaskNode *node) {
    unsigned int flags;
    TaskNode *next;
    TaskNode *prev;

    flags = node->flags;
    if (!(flags & 0x4)) {
        return;
    }
    flags &= ~0x4u;
    node->flags = flags;
    if (flags & 0x2) {
        next = node->after;
        prev = node->before;
        prev->first = next;
        if (next != 0) {
            node->after->before = prev;
            node->after->flags |= 0x2;
        } else {
            prev->flags &= ~0x1u;
        }
    } else {
        next = node->after;
        prev = node->before;
        prev->after = next;
        prev = node->before;
        next = prev->after;
        if (next != 0) {
            node->after->before = prev;
        }
    }
}

/* Moves the node to the idle list, after its own nodes. */
void Task_EndNode(TaskNode *node) {
    if (node->flags & 0x1) {
        Task_NotifyChildren(node, 0xffff0000, 0, 0);
    }
    if (node->flags & 0x4) {
        Task_DetachChild(node);
    }
    if (node->first != 0) {
        node->on_run = Task_EndNode;
        return;
    }
    Task_UnlinkNode(node);
    Task_QueueIdleNode(node);
    node->id = 0;
}

void *Task_AllocMemory(int size, int unused1, int unused2) {
    return gTaskSystem.allocate(size);
}

/* Runs the nodes of all queues. */
void Task_RunQueues(void) {
    TaskQueue *runQueue;
    TaskQueue *pendingQueue;
    TaskNode *node;
    TaskNode *next;
    int i;

    runQueue = gTaskSystem.queues;
    pendingQueue = runQueue;
    for (i = 0; i < QUEUES; i++, pendingQueue++) {
        node = pendingQueue->pending.next;
        while (node != &pendingQueue->pending) {
            next = node->next;
            Task_InsertByPriority(&pendingQueue->head, node);
            node = next;
        }
        Task_InitQueueHead(&pendingQueue->pending);
    }

    for (i = 0; i < QUEUES; i++, runQueue++) {
        if (runQueue->mask & gTaskSystem.mask) {
            continue;
        }
        node = runQueue->head.next;
        while (node != &runQueue->head) {
            if (node->flags & 0x30) {
                node = node->next;
            } else {
                gTaskSystem.cursor = node->next;
                if (node->on_run != 0) {
                    node->on_run(node);
                }
                node = gTaskSystem.cursor;
            }
        }
    }

    node = gTaskSystem.idle.next;
    while (node != &gTaskSystem.idle) {
        node = Task_ProcessIdleNode(node);
    }
}
