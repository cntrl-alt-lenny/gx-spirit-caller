/* The queues of nodes that run every frame. Their state is one variable (Task_InitQueues clears all
 * 0x4f4 bytes of it) and is defined here, because the original loads its address twice there.
 * mwccarm 2.0 does that only in the file that defines the variable. */

typedef struct Node Node;
typedef int (*Handler)(Node *node, int id, int a, int b, int arg);
typedef struct {
    int id;
    Handler fn;
    int arg;
} Entry;
struct Node {
    Node *prev;
    Node *next;
    void (*on_run)(Node *);
    int (*check)(Node *);
    unsigned long long id;
    Node *first;                    /* of its own nodes */
    Node *before;                   /* the one whose list it is in, or the one before it there */
    Node *after;
    Entry *table;
    unsigned short f28;
    unsigned int flags;             /* the top byte is the order in the queue */
};
typedef struct {
    Node head;
    Node pending;
    unsigned int mask;
} Queue;
#define QUEUES 12
typedef struct {
    Node *cursor;
    unsigned int counter;
    unsigned int mask;
    void *(*fnptr_c)(int arg);
    void (*default_remove)(Node *);
    Queue queues[QUEUES];
    Node idle;
} State;

State gTaskSystem = {0};

extern const unsigned char gTaskQueueMasks[QUEUES];
extern void Task_ClearMemory(void *self, int size);
extern void OS_HaltForever(void);
void Task_NotifyChildren(Node *h, int id, int a, int b);
void Task_EndNode(Node *node);

/* An empty list. */
void Task_InitQueueHead(Node *p) {
    p->prev = p;
    p->next = p;
    p->flags = 0xff000000;
}

void Task_InitQueues(void) {
    int i;
    Queue *q = gTaskSystem.queues;
    const unsigned char *mask;
    Task_ClearMemory(&gTaskSystem, sizeof(State));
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
    gTaskSystem.fnptr_c = fn;
}

void Task_SetRemovalCallback(void (*fn)(void *node)) {
    gTaskSystem.default_remove = (void (*)(Node *))fn;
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

void Task_DispatchEvent(Node *o, int id, int a, int b) {
    int flags;
    Entry *e;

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

void Task_NotifyChildren(Node *h, int id, int a, int b) {
    Node *n;
    for (n = h->first; n != 0; n = n->after) {
        Task_DispatchEvent(n, id, a, b);
    }
}

/* Puts the node into the list by its order. */
void Task_InsertByPriority(Node *head, Node *n) {
    Node *p = head;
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
void Task_UnlinkNode(Node *node) {
    if (gTaskSystem.cursor == node) {
        gTaskSystem.cursor = node->next;
    }
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->next = 0;
    node->prev = 0;
}

void Task_QueuePendingNode(Queue *q, Node *node) {
    node->id = Task_MakeNodeId((unsigned int)node);
    q->pending.prev->next = node;
    node->next = &q->pending;
    node->prev = q->pending.prev;
    q->pending.prev = node;
}

void Task_QueueIdleNode(Node *node) {
    gTaskSystem.idle.prev->next = node;
    node->next = &gTaskSystem.idle;
    node->prev = gTaskSystem.idle.prev;
    gTaskSystem.idle.prev = node;
}

Node *Task_ProcessIdleNode(Node *n) {
    Node *next;
    Node *prev;
    unsigned int flags;
    int r;

    n->on_run = gTaskSystem.default_remove;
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

unsigned long long Task_ScheduleNode(Node *node, unsigned long long flags, void (*on_run)(Node *), int (*check)(Node *)) {
    unsigned int index;
    index = flags >> 56;
    if (index == 0)
        index = 6;
    else
        index--;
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

void Task_DetachChild(Node *node)
{
    unsigned int flags;
    Node *next;
    Node *prev;

    flags = node->flags;
    if (!(flags & 0x4))
        return;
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
        if (next != 0)
            node->after->before = prev;
    }
}

/* Moves the node to the idle list, after its own nodes. */
void Task_EndNode(Node *node) {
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

void *Task_AllocMemory(int arg, int unused1, int unused2) {
    return gTaskSystem.fnptr_c(arg);
}

/* Runs the nodes of all queues. */
void Task_RunQueues(void) {
    Queue *q2;
    Queue *q;
    Node *n;
    Node *next;
    int i;

    q2 = gTaskSystem.queues;
    q = q2;
    for (i = 0; i < QUEUES; i++, q++) {
        n = q->pending.next;
        while (n != &q->pending) {
            next = n->next;
            Task_InsertByPriority(&q->head, n);
            n = next;
        }
        Task_InitQueueHead(&q->pending);
    }

    for (i = 0; i < QUEUES; i++, q2++) {
        if (q2->mask & gTaskSystem.mask) {
            continue;
        }
        n = q2->head.next;
        while (n != &q2->head) {
            if (n->flags & 0x30) {
                n = n->next;
            } else {
                gTaskSystem.cursor = n->next;
                if (n->on_run != 0) {
                    n->on_run(n);
                }
                n = gTaskSystem.cursor;
            }
        }
    }

    n = gTaskSystem.idle.next;
    while (n != &gTaskSystem.idle) {
        n = Task_ProcessIdleNode(n);
    }
}
