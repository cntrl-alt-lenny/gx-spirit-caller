typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 x, y; unsigned char w, h; } Rect;
typedef struct { int phase, frame, count, top, row, selection, unk18, unk1c, action, previous; } Input;
typedef struct { int a, pos, b, c, d, e, event; } Scroll;
typedef struct {
    void *file;
    int a, b, dst;
    short idx, pad;
    u16 engine:4, enabled:1, rest:11;
    u16 :15, flag:1;
    u32 :14, mode:3, :15;
    u32 a8:8, b8:8;
    unsigned char tail[8];
} Obj;
typedef struct { unsigned char header[16], palette; char name[63]; unsigned char stats[4]; } Card;

extern char data_ov016_021bb2c4[], data_ov016_021baca4[], data_ov016_021bac8c[], data_ov016_021b93a4[];
extern char data_ov016_021b9784[];
extern Rect data_ov016_021b9374, data_ov016_021b937e;
extern Scroll data_ov005_021b1d4c;
extern u16 data_02104bac[];
extern int func_ov016_021b82e4(void *arg0);
extern int func_ov016_021b6f08(int *p, int state);
extern int func_ov016_021b7230(int *p);
extern void func_ov016_021b7504(int a0, void *a1, int a2, void *a3, void *a4);
extern int func_ov016_021b75c8(Input *arg);
extern int func_ov016_021b7694(void *arg);
extern int func_ov016_021b28f4(Rect *rect);
extern int func_ov005_021aa4d0(void *state);
extern int func_02037208(int a0, int r1, int r2, int r3);
extern int func_0208e0a0(void);
extern void func_02094504(int value, int dst, unsigned int size);
extern int func_0201d47c(Obj *o);
extern void *func_02006c0c(void *name, int heap, int mode);
extern int func_0201e5b8(Obj *p);
extern void Task_Invoke(void *p);
/* Signed divmod runtime: quotient in the low word, remainder in the high word. */
extern long long func_020b3870(int, int);

static inline int getMainPlanes(void) { return (*(volatile u32 *)0x04000000 & 0x1f00) >> 8; }
static inline void setMainPlanes(int planes) { *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | (planes << 8); }
static inline int getSubPlanes(void) { return (*(volatile u32 *)0x04001000 & 0x1f00) >> 8; }
static inline void setSubPlanes(int planes) { *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | (planes << 8); }

#define SOUND() func_02037208(0x38, -1, 0, 1)
static inline void drawCard(Input *p, char *table, int index, int row) {
    char *card = table + (int)(func_020b3870(index, p->count) >> 32) * 0x54;
    int slot = row % 8;
    func_ov016_021b7504((int)p, card, slot, data_ov016_021baca4, data_ov016_021bac8c);
}
#define DRAW(n, k) drawCard(p, table, (n), (k))
#define UPDATE() func_ov016_021b75c8(p)
#define CHANGE() func_ov016_021b6f08((int *)p, 2)

int func_ov016_021b6688(void *arg) {
    int ret = 0;
    char *table = data_ov016_021b9784;
    Input *p = arg;
    Scroll *s = &data_ov005_021b1d4c;
    int i, n, m;

    func_ov016_021b82e4(data_ov016_021bb2c4);
    switch (p->phase) {
    case 0:
        if (p->frame == 0) {
            func_ov016_021b7230((int *)p);
            setSubPlanes(getSubPlanes() | 0x14);
        }
        p->frame++;
        *(volatile u32 *)0x04000014 = ((p->frame - 10) << 4) & 0x1ff;
        *(volatile u32 *)0x04000018 = ((p->frame - 10) << 4) & 0x1ff;
        if (p->frame >= 10) {
            p->phase = 1;
            p->frame = 0;
        }
        break;
    case 1:
        setMainPlanes(getMainPlanes() | 6);
        if (data_02104bac[0x29]) {
            if (data_02104bac[0x29] & 0x300) {
                setMainPlanes(getMainPlanes() & ~6);
            }
            if (data_02104bac[0x2a] & 0x400) {
                func_ov016_021b6f08((int *)p, 1);
            } else if (data_02104bac[0x2a] & 2) {
                func_ov016_021b6f08((int *)p, 0);
            } else if (data_02104bac[0x2b] & 0x40) {
                if (p->row > 0) {
                    p->row--; p->previous = p->row; CHANGE(); SOUND();
                } else if (p->top > 0) {
                    p->top--;
                    n = p->top;
                    if (n - 1 >= 0) { DRAW(n - 1, n + 7); }
                    UPDATE(); CHANGE(); SOUND();
                }
            } else if (data_02104bac[0x2b] & 0x80) {
                if (p->row < (p->count > 6 ? 6 : p->count) - 1) {
                    p->row++; p->previous = p->row; CHANGE(); SOUND();
                } else if (p->top + 6 < p->count) {
                    p->top++;
                    n = p->top + 6;
                    DRAW(n, n);
                    UPDATE(); CHANGE(); SOUND();
                }
            } else if (data_02104bac[0x2b] & 0x10) {
                if (p->top + 6 < p->count) {
                    p->top += 6;
                    if (p->top + 6 >= p->count) p->top = p->count - 6;
                    for (i = 0; i < 6; i++) { n = p->top + i; DRAW(n - 1, n + 1); }
                    UPDATE(); CHANGE(); SOUND();
                }
            } else if (data_02104bac[0x2b] & 0x20) {
                if (p->top > 0) {
                    int i;
                    p->top -= 6;
                    if (p->top < 0) p->top = 0;
                    for (i = 0; i < 6; i++) { n = p->top; if (n - 1 + i >= 0) { DRAW(n - 1 + i, n + i + 7); } }
                    UPDATE(); CHANGE(); SOUND();
                }
            }
        } else {
            int hit;
            if (p->count > 6) {
                func_ov005_021aa4d0(s);
                p->top = s->pos;
                switch (s->event) {
                case 0:
                    if (p->action) {
                        p->action = 0;
                        if (p->selection != p->top + p->row) { SOUND(); CHANGE(); }
                        return 0;
                    }
                    p->selection = p->top + p->row;
                    break;
                case 2:
                    m = p->top;
                    if (m - 1 >= 0) { DRAW(m - 1, m + 7); }
                    p->action = 2;
                    return 0;
                case 3:
                    m = p->top + 6;
                    DRAW(m, m);
                    p->action = 3;
                    return 0;
                case 4:
                    for (i = 0; i < 6; i++) { m = p->top; if (m - 1 + i >= 0) { DRAW(m - 1 + i, m + i + 7); } }
                    p->action = 4;
                    return 0;
                case 5:
                    for (i = 0; i < 6; i++) { m = p->top + i + 1; DRAW(m, m); }
                    p->action = 5;
                    return 0;
                case 1:
                    for (i = 0; i < 8; i++) { m = p->top; if (m - 1 + i >= 0) { DRAW(m - 1 + i, m + i + 7); } }
                    p->action = 1;
                    return 0;
                }
            }
            hit = func_ov016_021b7694(p);
            if (hit >= 0 && hit != p->row) { p->row = hit; SOUND(); CHANGE(); }
            if (func_ov016_021b28f4(&data_ov016_021b9374)) return func_ov016_021b6f08((int *)p, 0);
            if (func_ov016_021b28f4(&data_ov016_021b937e)) return func_ov016_021b6f08((int *)p, 1);
        }
        break;
    case 2:
        if (p->frame == 0) {
            Obj resource;
            func_02094504(0, func_0208e0a0(), 0x800);
            func_0201d47c(&resource);
            resource.file = func_02006c0c(data_ov016_021b93a4, 4, 0);
            resource.engine = 8;
            resource.flag = 1;
            resource.enabled = 1;
            resource.dst = 0x40;
            resource.idx = 0;
            resource.mode = 7;
            func_0201e5b8(&resource);
            Task_Invoke(resource.file);
        }
        p->frame++;
        *(volatile u32 *)0x04000014 = (-p->frame << 4) & 0x1ff;
        *(volatile u32 *)0x04000018 = (-p->frame << 4) & 0x1ff;
        if (p->frame >= 10) ret = 1;
        break;
    }
    return ret;
}
