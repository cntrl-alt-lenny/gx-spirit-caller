typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 from, to, current;
} Area;
typedef struct {
    int index;
    Area slots;
    Area extra;
    u16 id;
    int active;
} State;
typedef unsigned char Bank[0x540];
extern Bank data_021a08f4[];

static inline u16 capacity(Area *a) {
    int valid;
    int to = a->to;
    u16 current = a->current;
    u16 count;
    valid = 0;
    if (current <= to + 1) {
        if (a->from <= (u32)to) valid = 1;
    }
    if (valid) count = to - current + 1;
    else count = 0;
    return count;
}

static inline u32 has_space(Area *a, u32 needed) {
    return capacity(a) >= needed ? 1u : 0u;
}

int func_0207ef90(State *s, int *values) {
    if (has_space(&s->extra, 1) == 0) return 0xfffe;
    {
        u32 base = s->index;
        u16 index;
        u16 *ptr;
        base *= 0x540;
        base += (u32)data_021a08f4;
        index = ((State *)s)->extra.current;
        base += 0x100;
        ptr = (u16 *)(base + index * 32);
        ptr[3] = values[0] >> 4;
        ptr[7] = values[1] >> 4;
        ptr[11] = values[2] >> 4;
        ptr[15] = values[3] >> 4;
        s->extra.current++;
        return index;
    }
}
