typedef struct {
    char pad0[0x68];
    short v[16];
} Obj;

typedef struct {
    void *base;
    int count;
} Pool;

extern Pool data_0219a8e4;
extern Pool data_0219a8e4_alias; /* Same address, second literal in the original. */
/* Fill32 takes the value, destination and byte count in r0-r2. */
extern void Fill32(int value, void *dest, int size);
extern int func_02024368(Obj *o);

void *func_02024024(void *arg0)
{
    Pool *p = &data_0219a8e4;
    int count = p->count;
    int i;

    p = &data_0219a8e4_alias;
    i = 0;
    if (count > 0) {
        char *scan = (char *)p->base;
        do {
            if (*(void **)scan == 0) {
                break;
            }
            i++;
            scan += 0x88;
        } while (i < data_0219a8e4.count);
    }
    if (i >= data_0219a8e4.count) {
        return 0;
    }
    {
        char *slot = (char *)p->base + i * 0x88;
        Fill32(0, slot, 0x88);
        *(void **)slot = arg0;
        func_02024368((Obj *)slot);
        return slot;
    }
}
