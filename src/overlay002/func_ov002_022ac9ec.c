typedef union { unsigned int w; unsigned short h[2]; } ent_t;
typedef struct {
    int f0, f4;
    char pad8[0x18];
    int f20, f24, f28;
    char pad2c[0x38];
    int f64;
    ent_t *f68, *f6c, *f70;
    char pad74[0x1c0];
    int f234;
} State;
struct S022abf88;
typedef struct { char pad[0x68]; ent_t *f_68, *f_6c; } state_ov002_022ac8f0_t;
extern int func_ov002_022abf88(struct S022abf88 *self, int idx);
extern void func_ov002_022ac8f0(state_ov002_022ac8f0_t *p, int lo, int hi);
extern unsigned short Card_GetSortOrder(int id);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_GetAttack(int unused0);
extern int Card_GetDefence(int unused0);
extern int Card_GetFrame(int unused0);
extern int Card_IsMonster(int x);
extern void Task_InvokeLocked(void *p);
extern void *Task_PostLocked(int size, int align, int flags);
extern void func_ov002_022a10fc(State *, int);
extern void func_ov002_022ac67c(State *);
void func_ov002_022ac9ec(State *p, int mode) {
    int i, id, value;
    p->f64 = mode;
    switch (-p->f4) { case 0x4b: case 0x4c: case 0x4d:
        if (mode == 0) mode = 1;
        p->f68 = p->f70;
    }
    switch (mode) {
    case 0:
        for (i = 0; i < p->f24; i++) p->f68[i].h[1] = p->f68[i].w;
        break;
    case 1:
        for (i = 0; i < p->f24; i++) p->f68[i].h[1] = Card_GetSortOrder(func_ov002_022abf88((struct S022abf88 *)p,i));
        break;
    case 2:
        for (i = 0; i < p->f24; i++) {
            id = func_ov002_022abf88((struct S022abf88 *)p,i);
            value = Card_GetAttack(id);
            p->f68[i].h[1] = 0xffff - value - Card_IsMonster(id);
        }
        break;
    case 3:
        for (i = 0; i < p->f24; i++) {
            id = func_ov002_022abf88((struct S022abf88 *)p,i);
            value = Card_GetDefence(id);
            p->f68[i].h[1] = 0xffff - value - Card_IsMonster(id);
        }
        break;
    case 4:
        for (i = 0; i < p->f24; i++) p->f68[i].h[1] = 0xffff - Card_GetLevel(func_ov002_022abf88((struct S022abf88 *)p,i));
        break;
    case 5:
        for (i = 0; i < p->f24; i++) p->f68[i].h[1] = Card_GetFrame(func_ov002_022abf88((struct S022abf88 *)p,i));
        break;
    case 6:
        for (i = 0; i < p->f24; i++) p->f68[i].h[1] = Card_GetAttribute(func_ov002_022abf88((struct S022abf88 *)p,i));
        break;
    case 7:
        for (i = 0; i < p->f24; i++) {
            id = func_ov002_022abf88((struct S022abf88 *)p,i);
            value = Card_GetType(id);
            p->f68[i].h[1] = (value << 4) + Card_GetIcon(id);
        }
        break;
    }
    p->f6c = Task_PostLocked(((p->f24 / 2 + 1) * 4),4,0);
    func_ov002_022ac8f0((state_ov002_022ac8f0_t *)p,0,p->f24-1);
    for (i = 0; i < p->f24; i++) p->f68[i].w = (unsigned short)p->f68[i].w;
    Task_InvokeLocked(p->f6c);
    switch (-p->f4) { case 0x4b: case 0x4c: case 0x4d: p->f68 = 0; break; }
    p->f28 = 0;
    p->f20 = 0;
    func_ov002_022a10fc(p,0);
    p->f234 = p->f28;
    func_ov002_022ac67c(p);
}


