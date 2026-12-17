/* Fill32's assembly entry takes value, destination and byte count. */
extern void Fill32(unsigned value, void *dest, unsigned size);
extern void Task_InvokeLocked(void *p);
/* This caller passes a byte size and uses the returned buffer. */
extern void *Task_PostLocked(int size, int align, int flags);

typedef struct { short x, y; } point_t;

typedef struct {
    unsigned cost : 20;
    unsigned open : 1;
    unsigned closed : 1;
    unsigned reserved : 10;
    unsigned distance : 20;
    signed parent : 12;
} NodeState;

typedef struct {
    point_t pos;
    NodeState state;
} Node;

typedef struct {
    Node *nodes;
    char pad04[0x14];
    point_t *path;
    int used;
    int capacity;
} State;

static inline void setPoint(point_t *dest, point_t pos) {
    dest->x = pos.x;
    dest->y = pos.y;
}

void func_ov000_021b53a0(State *state, Node *node) {
    Node *cur = node;
    int count = 1;
    int i = 0;

    while (cur->state.parent != -1) {
        cur = &state->nodes[cur->state.parent];
        count++;
    }
    if (state->path != 0) {
        Task_InvokeLocked(state->path);
        state->path = 0;
    }
    state->path = Task_PostLocked(count * sizeof(point_t), 4, 0);
    state->capacity = count;
    state->used = 0;
    if (state->path != 0) {
        Fill32(0, state->path, state->capacity * sizeof(point_t));
        state->used = 0;
    }
    state->used = count;
    setPoint(&state->path[count - 1], node->pos);
    i++;
    while (node->state.parent != -1) {
        Node *next = &state->nodes[node->state.parent];
        i++;
        setPoint(&state->path[count - i], next->pos);
        node = next;
    }
}
