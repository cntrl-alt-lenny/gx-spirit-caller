typedef struct {
    unsigned short kind:8;
    unsigned short rest:8;
    unsigned short time;
    unsigned short a:1;
    unsigned short b:1;
    unsigned short c:1;
    unsigned short value:7;
    unsigned short unused:6;
} Entry;
struct Save {
    char pad0[0x18c4];
    Entry entries[0x50];
    unsigned short count;
    unsigned short index;
    unsigned int flags[4];
};
typedef struct {
    char pad0[0x10];
    struct Save save;
} State;
extern State data_02104f3c;
extern void func_02009758(int n);
extern int func_020097a4(int n);
extern unsigned short func_02019034(void);

void func_0200a014(int id, int value) {
    struct Save *state = &data_02104f3c.save;
    Entry *e = &data_02104f3c.save.entries[data_02104f3c.save.index];
    int i, empty;
    if (!(data_02104f3c.save.flags[id >> 5] & (1 << (id & 31)))) return;
    e->kind = (unsigned short)id;
    e->time = func_02019034();
    e->rest = 0;
    if (id != 0x79) {
        e->a = 1;
        e->b = 0;
        e->c = 0;
    } else {
        e->a = 0;
        e->b = 1;
        e->c = 1;
    }
    e->value = (unsigned short)value;
    if (state->count < 0x50)
        state->count++;
    state->index = (state->index + 1) % 0x50;
    state->flags[id >> 5] &= ~(1 << (id & 31));
    if (func_020097a4(10) != 0) return;
    empty = 1;
    for (i = 0; i < 4; i++) {
        if (state->flags[i] != 0) {
            empty = 0;
            break;
        }
    }
    if (empty == 1) func_02009758(10);
}
