typedef struct { int state; unsigned int mode; int timer, offset, selected, count, drag, saved; unsigned char choices[64]; int previous, confirm, choice; } Menu;
typedef struct { int state, offset, a, b, c, held, event; } Scroll;
typedef struct { unsigned short x,y; unsigned char w,h; } Rect;
extern Scroll data_ov005_021b1d4c;
extern int data_ov017_021b8894[];
extern unsigned short data_02104bac[];
typedef struct { unsigned short value; unsigned short pad[3]; } Entry;
typedef struct { unsigned char pad[0xa78]; Entry entries[256]; } Settings;
extern Entry data_021059cc[];
extern Settings data_02104f4c;
extern Rect data_ov017_021b816c, data_ov017_021b8176;
extern char *func_0202c0c0(int id);
extern int func_02037208(int a0,int r1,int r2,int r3);
extern signed long OS_SPrintf(signed char *buffer, const signed char *format, ...);
extern int func_ov005_021aa4d0(Scroll *p);
extern int func_ov017_021b2d5c(Rect *p);
extern void func_ov017_021b4334(int tile,char *buf,char *text,int size,int flags);
extern int func_ov017_021b5de8(Menu *p);
extern void func_ov017_021b5f24(Menu *p);
/* The original caller passes the menu in r0, which the callee ignores. */
extern void func_ov017_021b611c(Menu *p);
extern char *func_ov017_021b6264(Menu *p,int index);
extern int func_ov017_021b63ec(int *arg);
extern int func_ov017_021b646c(Menu *p);
extern int func_ov017_021b66a8(int *arg);
/* Runtime signed divide: quotient in the low word, remainder in the high word. */
extern long long func_020b3870(int numerator, int denominator);

static inline void DrawRow(Menu *p, char *buf, char *text,int slot, int item) {
    int index = (int)(func_020b3870(item, p->count) >> 32);
    long long wrapped = slot % 7;
    int row = (int)wrapped;
    if (p->mode != 2) {
        func_ov017_021b4334((unsigned short)(row * 14 + 0x288), buf, func_ov017_021b6264(p, index), 0x700, 1);
    } else {
        func_ov017_021b4334((unsigned short)(row * 14 + 0x288), buf, func_ov017_021b6264(p, index), 0x600, 0);
        OS_SPrintf((signed char *)text,(const signed char *)func_0202c0c0(0x6ca), data_021059cc[p->choices[index] - 1].value + 1);
        func_ov017_021b4334((unsigned short)(row * 12 + 0x2ea), buf, text, 0x200, 0);
    }
}

static inline void DrawLoopRow(Menu *p, char *buf, char *text, int slot, int item) {
    long long divided = func_020b3870(item, p->count);
    int row = slot % 7;
    if (p->mode != 2) {
        func_ov017_021b4334((unsigned short)(row * 14 + 0x288), buf, func_ov017_021b6264(p, (int)(divided >> 32)), 0x700, 1);
    } else {
        func_ov017_021b4334((unsigned short)(row * 14 + 0x288), buf, func_ov017_021b6264(p, (int)(divided >> 32)), 0x600, 0);
        OS_SPrintf((signed char *)text, (const signed char *)func_0202c0c0(0x6ca), data_02104f4c.entries[p->choices[(unsigned long long)divided >> 32]].value + 1);
        func_ov017_021b4334((unsigned short)(row * 12 + 0x2ea), buf, text, 0x200, 0);
    }
}

int func_ov017_021b5130(Menu *p) {
    char buf[0x700];
    char text[32];
    Scroll *scroll = &data_ov005_021b1d4c;
    int start, i, hit;
    switch (p->state) {
    case 0:
        switch (p->mode) {
        case 0:
        case 1:
            p->timer++;
            data_ov017_021b8894[0x79] = 0x80;
            *(volatile unsigned int *)0x04000014 = (-p->timer * 16) & 0x1ff;
            *(volatile unsigned int *)0x04000018 = (-p->timer * 16) & 0x1ff;
            if (p->timer >= 10) {
                p->state = 1;
                p->timer = 0;
            }
            break;
        case 2:
            p->timer++;
            data_ov017_021b8894[0x79] = -128;
            data_ov017_021b8894[0x7d] = 128;
            *(volatile unsigned int *)0x04000014 = (-p->timer * 16) & 0x1ff;
            *(volatile unsigned int *)0x04000018 = (-p->timer * 16) & 0x1ff;
            if (p->timer >= 10) {
                p->state = 1;
                p->timer = 0;
                func_ov017_021b5f24(p);
            }
            break;
        case 3:
            p->state = 1;
            break;
        }
        break;
    case 1:
        if (data_02104bac[0x29]) {
            if (p->confirm) {
                if (data_02104bac[0x2a] & 1) {
                    func_ov017_021b5de8(p);
                } else if (data_02104bac[0x2a] & 2) {
                    p->confirm = 0;
                    func_02037208(0x42, -1, 0, 1);
                } else if (data_02104bac[0x2a] & 0x30) {
                    p->choice = 1 - p->choice;
                    func_02037208(0x38, -1, 0, 1);
                }
            } else if (data_02104bac[0x2b] & 0x80) {
                if (p->selected < (p->count > 5 ? 5 : p->count) - 1) {
                    p->selected++;
                    func_ov017_021b646c(p);
                } else if (p->offset + 5 < p->count) {
                    start = ++p->offset;
                    DrawRow(p, buf, text, start + 6, start + 5);
                    func_ov017_021b66a8((int *)p);
                    func_ov017_021b646c(p);
                }
            } else if (data_02104bac[0x2b] & 0x40) {
                if (p->selected > 0) {
                    p->selected--;
                    func_ov017_021b646c(p);
                } else if (p->offset > 0) {
                    start = --p->offset;
                    if (start - 1 >= 0)
                        DrawRow(p, buf, text, start + 7, start - 1);
                    func_ov017_021b66a8((int *)p);
                    func_ov017_021b646c(p);
                }
            } else if (data_02104bac[0x2a] & 2) {
                p->choice = 1;
                func_ov017_021b5de8(p);
            } else if (data_02104bac[0x2a] & 1) {
                p->confirm = 1;
                p->choice = 0;
                func_02037208(0x3a, -1, 0, 1);
            }
        } else {
            if (p->count > 5) {
                func_ov005_021aa4d0(scroll);
                p->offset = scroll->offset;
                if (scroll->event == 0) {
                    if (p->drag) {
                        p->drag = 0;
                        func_ov017_021b646c(p);
                        return 0;
                    }
                } else {
                    p->drag = scroll->event;
                    switch (scroll->event) {
                    case 0:
                        break;
                    case 2:
                        start = p->offset;
                        if (start - 1 >= 0)
                            DrawRow(p, buf, text, start + 7, start - 1);
                        break;
                    case 4:
                        for (i = 0; i < 5; i++) {
                            start = p->offset;
                            if (start - 1 + i >= 0)
                                DrawLoopRow(p, buf, text, start + i + 7, start - 1 + i);
                        }
                        break;
                    case 3:
                        start = p->offset;
                        DrawRow(p, buf, text, start + 6, start + 5);
                        break;
                    case 5: {
                        int i;
                        for (i = 0; i < 5; i++) {
                            int start = p->offset;
                            DrawLoopRow(p, buf, text, start + i + 2, start + 1 + i);
                        }
                        break;
                    }
                    case 1: {
                        int i;
                        for (i = 0; i < 7; i++) {
                            int start = p->offset;
                            if (start - 1 + i >= 0)
                                DrawLoopRow(p, buf, text, start + i + 7, start - 1 + i);
                        }
                        break;
                    }
                    }
                }
            }
            hit = func_ov017_021b63ec((int *)p);
            if (hit >= 0 && hit != p->selected) {
                p->selected = hit;
                func_ov017_021b646c(p);
                return 0;
            }
            if (func_ov017_021b2d5c(&data_ov017_021b816c))
                func_ov017_021b5de8(p);
            else if (func_ov017_021b2d5c(&data_ov017_021b8176))
                func_ov017_021b5de8(p);
        }
        break;
    case 2:
        switch (p->mode) {
        case 0:
        case 1:
            p->timer++;
            data_ov017_021b8894[0x79] = 0x50;
            *(volatile unsigned int *)0x04000014 = ((p->timer - 10) * 16) & 0x1ff;
            *(volatile unsigned int *)0x04000018 = ((p->timer - 10) * 16) & 0x1ff;
            if (p->timer >= 10) {
                p->timer = 0;
                return 1;
            }
            break;
        case 2:
            if (p->timer == 0)
                func_ov017_021b611c(p);
            p->timer++;
            data_ov017_021b8894[0x79] = 0x50;
            data_ov017_021b8894[0x7d] = 0x18;
            *(volatile unsigned int *)0x04000014 = ((p->timer - 10) * 16) & 0x1ff;
            *(volatile unsigned int *)0x04000018 = ((p->timer - 10) * 16) & 0x1ff;
            if (p->timer >= 10) {
                p->timer = 0;
                return 1;
            }
            break;
        case 3:
            p->state = 1;
            return 1;
        }
        break;
    }
    return 0;
}
