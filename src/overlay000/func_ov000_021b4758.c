typedef struct { short x, y; } point_t;

typedef struct {
    point_t pos;
    unsigned cost : 20;
    unsigned open : 1;
    unsigned closed : 1;
    unsigned reserved : 10;
    signed distance : 20;
    signed parent : 12;
} Entry;

typedef struct {
    Entry *data;
    int count;
    int capacity;
} Entries;

typedef struct {
    int *data;
    int count;
    int capacity;
} Stack;

typedef struct { int *first, *last; } Range;
typedef struct { unsigned char ascending; } Order;

static inline unsigned int equal(const Entry *data, const int *index, point_t b) {
    const point_t *a = &data[*index].pos;
    return a->x == b.x && a->y == b.y;
}

static inline unsigned int before(Entry *data, int a, int b) {
    return data[a].distance > data[b].distance;
}

static inline void shellSort(Entry *data, int *lo, int n) {
    int gap, j, k;
    for (gap = 4; gap > 0; gap /= 3) {
        for (j = gap; j < n; j++) {
            for (k = j - gap; k >= 0; k -= gap) {
                int tmp;
                if (before(data, lo[k], lo[k + gap])) break;
                tmp = lo[k];
                lo[k] = lo[k + gap];
                lo[k + gap] = tmp;
            }
        }
    }
}

static inline void sort(Entry *data, int *first, int *end, Order order) {
    Range ranges[16];
    int top = 0;

    ranges[top].first = first;
    ranges[top].last = end - 1;
    top++;
    do {
        int *left, *right;
        int *lo, *hi;
        int n;

        top--;
        lo = ranges[top].first;
        hi = ranges[top].last;
        if (lo >= hi) continue;
        n = ((unsigned)hi - (unsigned)lo) / sizeof(int);
        if (n < 10) {
            shellSort(data, lo, n + 1);
        } else {
            int *pivot = lo + (n >> 1);
            left = lo - 1;
            right = hi + 1;
            for (;;) {
                int tmp;
                while (before(data, *++left, *pivot)) {}
                while (before(data, *pivot, *--right)) {}
                if (left >= right) break;
                tmp = *left;
                *left = *right;
                *right = tmp;
            }
            ranges[top].first = lo;
            ranges[top].last = left - 1;
            ranges[top + 1].first = right + 1;
            ranges[top + 1].last = hi;
            top += 2;
        }
    } while (top != 0);
}

void func_ov000_021b4758(Entries *entries, Stack *stack, const Entry *entry) {
    int i;
    int *index;
    for (i = 0; i < stack->count; i++) {
        point_t pos = entry->pos;
        index = stack->data + i;
        if (equal(entries->data, index, pos)) {
            Order order = {0};
            sort(entries->data, stack->data + i, stack->data + stack->count, order);
            return;
        }
    }
}
