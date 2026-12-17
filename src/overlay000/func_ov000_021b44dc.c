typedef struct {
    int data[2];
    signed int key:20;
    signed int index:12;
} Entry;

typedef struct {
    int *indices;
    int count;
    int capacity;
} List;

typedef struct {
    int *lo, *hi;
} Range;

typedef struct {
    unsigned char flag;
} Order;

/* The allocator receives a byte count and returns the new buffer. */
extern void *Task_PostLocked(unsigned size, int alignment, int flags);
extern void Task_InvokeLocked(void *p);
extern void Fill32(unsigned value, void *dest, unsigned size);
extern void Copy32(const void *src, void *dest, unsigned size);

static inline unsigned int before(Entry *entries, int a, int b) {
    int result;
    if (entries[a].key > entries[b].key)
        result = 1;
    else
        result = 0;
    return result;
}

void func_ov000_021b44dc(Entry **table, List *list, Entry *entry) {
    int index = ((unsigned)entry - (unsigned)*table) / sizeof(Entry);

    if (list->count >= list->capacity) {
        int *old = list->indices;
        int capacity = list->capacity * 2;
        list->indices = Task_PostLocked(capacity * sizeof(int), 4, 0);
        Fill32(0, list->indices, capacity * sizeof(int));
        Copy32(old, list->indices, list->capacity * sizeof(int));
        Task_InvokeLocked(old);
        list->capacity = capacity;
    }
    list->indices[list->count] = index;
    list->count++;
    {
        Order order = {0};
        int *first = list->indices;
        Entry *entries = *table;
        Range stack[16];
        int top = 0;

        stack[top].lo = first;
        stack[top].hi = first + list->count - 1;
        top++;
        do {
            int *lo, *hi;
            int n;
            --top;
            lo = stack[top].lo;
            hi = stack[top].hi;
            if (lo >= hi)
                continue;
            n = ((unsigned)hi - (unsigned)lo) / sizeof(int);
            if (n < 10) {
                int gap, i, j;
                ++n;
                for (gap = 4; gap > 0; gap /= 3) {
                    for (i = gap; i < n; i++) {
                        for (j = i - gap; j >= 0; j -= gap) {
                            int tmp;
                            if (before(entries, lo[j], lo[j + gap]))
                                break;
                            tmp = lo[j];
                            lo[j] = lo[j + gap];
                            lo[j + gap] = tmp;
                        }
                    }
                }
            } else {
                int *pivot = lo + (n >> 1);
                int *right, *left;
                left = lo - 1;
                right = hi + 1;
                for (;;) {
                    int tmp;
                    while (before(entries, *++left, *pivot))
                        ;
                    while (before(entries, *pivot, *--right))
                        ;
                    if (left >= right)
                        break;
                    tmp = *left;
                    *left = *right;
                    *right = tmp;
                }
                stack[top].lo = lo;
                stack[top].hi = left - 1;
                stack[top + 1].lo = right + 1;
                stack[top + 1].hi = hi;
                top += 2;
            }
        } while (top);
    }
}
