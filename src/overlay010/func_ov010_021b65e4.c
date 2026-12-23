/* func_ov010_021b65e4: walk the entry tree depth first. For each top-level
 * entry, set its bit in the global flags when every leaf below it has flag 1
 * and the entry's own bit is set, and clear it otherwise; then release the
 * screen's work. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { int key, prev, next, used, f10, f14, f18; } Entry;
typedef struct { Entry *cur, *next; int pad8; } Cursor;
typedef struct { int f0; int *info; Entry *entries; } State;
typedef struct { char pad[0x10]; u16 *table_10; } state_hw_t;
typedef struct { char pad0[0x28]; void *f_28, *f_2c; char pad30[0xc]; void *f_3c; char pad40[0x20]; void *f_60; } state_ov005_021abbfc_t;
typedef struct { char pad[0x1888]; u32 bits[14]; unsigned short flags:4; unsigned short rest:12; } Global;
extern Global data_02104f4c;
extern struct { char pad[0x128]; State *f128; } data_ov010_021b91b4;
typedef struct { char pad[0x7c]; void *f7c; void *f80; char pad84[0xe0]; void *f164; void *f168; void *f16c; } Work;
extern Work data_ov010_021b9260;
extern void *data_ov010_021b93b4, *data_ov010_021b93b8;
extern void *data_ov010_021b93bc, *data_ov010_021b93c0;
extern void func_ov010_021b35a4(void **a, void **b, void **c, void **d);
extern int func_ov005_021ab274(State *o, int idx, Entry **out);
extern int func_ov005_021ab260(void *obj, int idx);
extern unsigned short func_ov005_021ab384(state_hw_t *p, int idx, unsigned int mask);
extern int func_ov005_021ab2e0(int *o, int *p);
extern void func_ov005_021abbfc(state_ov005_021abbfc_t *p);
extern void func_ov005_021aaf40(int *o);
extern void Task_InvokeLocked(void *p);
static inline int hasbit(u32 *bits, int id) {
    return (bits[id >> 5] & (1 << (id & 31))) ? 1 : 0;
}
int func_ov010_021b65e4(void) {
    int index;
    int depth;
    Cursor stack[4];
    int h;
    int root;
    int valid;
    Work *work = &data_ov010_021b9260;
    func_ov010_021b35a4(&data_ov010_021b93b4, &data_ov010_021b93b8, &data_ov010_021b93bc, &data_ov010_021b93c0);
    index = 0;
    depth = 0;
    h = func_ov005_021ab274(data_ov010_021b91b4.f128, 0, &stack[0].cur);
    root = h;
    valid = 1;
    do {
        if (func_ov005_021ab260(data_ov010_021b9260.f7c, h) > 0) {
            depth++;
            h = func_ov005_021ab274(data_ov010_021b9260.f7c, h, &stack[depth].cur);
        } else {
            Global *g = &data_02104f4c;
            if (func_ov005_021ab384(data_ov010_021b9260.f7c, h, 1) == 0) {
                valid = 0;
            }
            h = func_ov005_021ab2e0(data_ov010_021b9260.f7c, (int *)&stack[depth]);
            while (h == 0) {
                if (--depth < 0) {
                    break;
                }
                h = func_ov005_021ab2e0(data_ov010_021b9260.f7c, (int *)&stack[depth]);
                if (depth == 0) {
                    if (valid == 1 && hasbit(g->bits, root) == 1) {
                        g->flags |= 1 << index;
                    } else {
                        g->flags &= ~(1 << index);
                    }
                    root = h;
                    index++;
                    valid = 1;
                }
            }
        }
    } while (depth >= 0);
    func_ov005_021abbfc(work->f80);
    func_ov005_021aaf40(work->f7c);
    Task_InvokeLocked(work->f164);
    Task_InvokeLocked(work->f16c);
    Task_InvokeLocked(work->f168);
    return 1;
}
