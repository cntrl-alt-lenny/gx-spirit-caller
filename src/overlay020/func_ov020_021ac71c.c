typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { int index; u16 first, last, previous, start, end, saved; int pad10; int active; } State;
typedef struct { u16 a, b, flags, d; } Entry;
typedef struct { State state; int pad18; Entry entries[128]; } Screen;
typedef struct { int x, y, active; char pad0c[0x48]; } Animation;
typedef struct {
    int phase;
    char pad04[0x3c];
    Screen screens[2];
    int duration, timer, limit, remaining;
    int moveTime, moving, lines, page, cursor, previous;
    char pad8a0[0x20];
    int period, pulse, round;
    u16 sizes[10];
    char pad8e0[0x4c];
    Animation animations[2];
    u16 questions[10], answers[10][4], selected[10];
    int padA4c;
    unsigned pressed : 1, unused : 1, advance : 1, pages : 1, next : 1, visible : 1;
    unsigned pageTouch : 1, answerTouch : 1, ticking : 1;
} Quiz;
typedef struct { char pad[0x8c0]; int duration, timer, limit, remaining; } Timers;
typedef struct { char pad[0xa64]; u32 language; char padA68[0x1050]; u32 seen[10], correct[10]; } Results;
typedef struct { char pad[0x52]; u16 repeat, pressed; } Input;
typedef struct { char pad[0x88]; u16 level; } Options;

extern Quiz data_ov020_021ae0a8;
extern Timers data_ov020_021ae060;
extern char data_ov020_021ae0e8[];
extern const int data_ov020_021addd0[2];
extern Input data_02104bac;
extern Results data_02104f4c;
extern Options data_0210594c;

extern unsigned int func_02006164(void);
extern unsigned int func_0200617c(void);
extern void *func_020061ac(void);
extern int func_02036590(unsigned int id, int arg);
extern int func_02037208(int a0, int r1, int r2, int r3);
extern void func_0207ec68(State *s);
extern void func_0207ed94(State *s);
extern int func_0207f05c(State *s, void *p, u16 count);
extern int func_0207fd28(void *p, int unused1);
extern int func_020a991c(void);
/* Division returns quotient in r0 and remainder in r1. */
extern long long func_020b3870(int numerator, int denominator);
extern int func_ov020_021aa7ac(int rx, int ry, int w, int h);
extern int func_ov020_021aa80c(void);
extern void func_ov020_021aaa80(int index);
extern void func_ov020_021aabf0(int sel);
extern void func_ov020_021aac78(int sel);
extern void func_ov020_021aad10(void);
extern void func_ov020_021aae0c(void);
extern void func_ov020_021aae48(); /* No argument is set up by this caller. */
extern void func_ov020_021aae64(void);
extern void func_ov020_021aaeac(int question);
extern void func_ov020_021ab06c(void);
extern void func_ov020_021ab0ac(void);
extern int func_ov020_021ab0d8(int page);
extern void func_ov020_021ab1dc(int page, int idx, int sub);
extern void func_ov020_021ab364(int page, int idx);
extern void func_ov020_021ab3c8(int page, int idx);
extern void func_ov020_021ab418(int page, int idx);
extern void func_ov020_021ab43c(int page, int idx);
extern void func_ov020_021ab4a0(int idx);
extern int func_ov020_021ab5c4(int count, void *a, Entry **out);
extern int func_ov020_021ab81c(int a0, int *a1);
/* These return the entry count of the 021aa8f0 call they end with. */
extern int func_ov020_021ab8f8(int idx, int a1, int a2);
extern int func_ov020_021ab964(int idx, int a1, int a2);
extern int func_ov020_021ab9d0(int a0, int a1);
extern int func_ov020_021aba54(int idx, int a1, int a2);
extern int func_ov020_021abac0(int idx, int a1, int a2);
extern int func_ov020_021abb2c(int idx, int a1, int a2);
extern int func_ov020_021abb94(void *a, Entry **out);

static inline int getPlanes(void) {
    return (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
}

static inline void setPlanes(int planes) {
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | (planes << 8);
}

static inline void setTime(int time) {
    data_ov020_021ae060.duration = time;
    data_ov020_021ae060.timer = time;
}

int func_ov020_021ac71c(void) {
    Quiz *q = &data_ov020_021ae0a8;
    int handled = 0;
    int done = 0;
    int out[2];
    int counts[2] = {0, 0};
    int i;
    char *state = data_ov020_021ae0e8;

    for (i = 0; i < 2; i++) {
        func_0207ed94((State *)state);
        func_0207ec68((State *)state);
        state += 0x41c;
    }
    q->next = 0;
    if (func_02006164()) {
        if (q->pages == 1 && q->answerTouch == 0 && func_ov020_021aa7ac(216, 0, 35, 25) == 1) {
            q->pageTouch = 1;
            q->pressed = 1;
            q->next = 1;
            handled = 1;
        }
    } else if (func_020061ac()) {
        if (q->pageTouch == 1)
            q->pressed = func_ov020_021aa7ac(216, 0, 35, 25) == 1 ? 1 : 0;
    } else if (func_0200617c()) {
        if (q->pageTouch == 1) {
            q->pageTouch = 0;
            q->pressed = 0;
        }
        handled = 1;
    }
    if (q->phase == 6) {
        if (func_02006164()) {
            if (q->pageTouch == 0 && q->answerTouch == 0) {
                int index = func_ov020_021aa80c();
                if (index != -1) {
                    q->previous = q->cursor;
                    q->cursor = index;
                    q->moveTime = 0xa000;
                    q->moving = 0xa000;
                    q->answerTouch = 1;
                    handled = 1;
                    func_02037208(0x38, -1, 0, 1);
                }
            }
        } else if (func_020061ac()) {
            handled = 1;
            if (q->answerTouch == 1) {
                int index = func_ov020_021aa80c();
                if (index != -1 && index != q->cursor) {
                    q->previous = q->cursor;
                    q->cursor = index;
                    q->moveTime = 0xa000;
                    q->moving = 0xa000;
                    q->answerTouch = 1;
                    func_02037208(0x38, -1, 0, 1);
                }
            }
        } else if (func_0200617c()) {
            if (q->answerTouch == 1) {
                q->answerTouch = 0;
                q->advance = 1;
            }
            handled = 1;
        }
    }
    if (!handled) {
        if (q->phase == 6) {
            if (data_02104bac.pressed & 1) {
                q->answerTouch = 0;
                q->advance = 1;
            } else if (q->moving == 0) {
                int last = q->sizes[q->round - 1] - 1;
                if ((data_02104bac.repeat & 0x80) && q->cursor < last) {
                    q->previous = q->cursor;
                    q->cursor++;
                    q->moveTime = 0xa000;
                    q->moving = 0xa000;
                    func_02037208(0x38, -1, 0, 1);
                } else if ((data_02104bac.repeat & 0x40) && q->cursor > 0) {
                    q->previous = q->cursor;
                    q->cursor--;
                    q->moveTime = 0xa000;
                    q->moving = 0xa000;
                    func_02037208(0x38, -1, 0, 1);
                }
            }
        }
        if (q->pageTouch == 0 && q->pages == 1 && (data_02104bac.pressed & 0x800))
            q->next = 1;
    }
    if (q->next == 1) {
        func_ov020_021ab06c();
        q->page = func_ov020_021ab0d8(q->page + 1);
        func_02037208(0x35, -1, 0, 1);
    }

    out[0] = (int)q->screens[0].entries;
    out[1] = (int)q->screens[1].entries;
    switch (q->phase) {
    case 1:
        func_ov020_021aae0c();
        func_ov020_021aae48();
        func_ov020_021ab06c();
        func_ov020_021ab0ac();
        for (i = 0; i < q->sizes[q->round - 1]; i++) {
            func_ov020_021ab3c8(q->sizes[q->round - 1], i);
            func_ov020_021ab418(q->sizes[q->round - 1], i);
        }
        q->page = 0;
        q->pages = 0;
        q->visible = 0;
        q->cursor = 0;
        q->moving = 0;
        q->moveTime = 1;
        q->ticking = 0;
        q->advance = 1;
        break;
    case 2:
        if (q->timer == q->duration) {
            func_ov020_021aad10();
            func_ov020_021aae64();
        }
        q->timer -= 0x1000;
        if (q->timer <= 0) {
            q->advance = 1;
            func_02037208(0x94, -1, 0, 1);
        }
        break;
    case 3:
        q->remaining += 0x1000;
        if (q->remaining >= q->limit) {
            q->remaining = q->limit;
            q->timer -= 0x1000;
            if (q->timer <= 0) {
                func_02037208(0x95, -1, 0, 1);
                q->advance = 1;
            }
        }
        break;
    case 4:
        if (q->timer == q->duration) {
            func_ov020_021aaeac(q->questions[q->round - 1]);
            func_ov020_021ab0d8(q->page);
            q->pages = q->lines > 18 ? 1 : 0;
        }
        q->timer -= 0x1000;
        if (q->timer <= 0) {
            q->advance = 1;
            if (q->sizes[q->round - 1] == 3) {
                func_ov020_021aabf0(3);
                func_ov020_021aac78(3);
            }
        }
        break;
    case 5: {
        int question = q->questions[q->round - 1];
        for (i = 0; i < q->sizes[q->round - 1]; i++) {
            func_ov020_021ab1dc(i, question, q->answers[q->round - 1][i]);
            func_ov020_021ab364(q->sizes[q->round - 1], i);
        }
        q->advance = 1;
        break;
    }
    case 6: {
        int old = func_020b3870(q->remaining << 4, q->limit);
        int now;
        q->remaining -= 0x1000;
        now = func_020b3870(q->remaining << 4, q->limit);
        if (now < 5) q->ticking = 1;
        if (old != now && q->ticking == 1) func_02037208(0x96, -1, 0, 1);
        if (q->remaining < 0) q->advance = 1;
        break;
    }
    case 7:
        if (q->moving > 0) {
            func_ov020_021aaa80(q->cursor);
        } else {
            int selection = q->selected[q->round - 1];
            q->visible = 0;
            if (selection != 0xffff) {
                if (q->timer < (q->duration >> 1) || !(q->timer & 0x2000))
                    counts[0] += func_ov020_021abb2c(selection, (int)&q->screens[0], (int)&out[0]);
            } else {
                q->timer = 0;
            }
            q->timer -= 0x1000;
            if (q->timer < 0) q->advance = 1;
        }
        break;
    case 8:
        if (q->timer == q->duration) {
            for (i = 0; i < q->sizes[q->round - 1]; i++) {
                if (q->answers[q->round - 1][i] > 1) {
                    func_ov020_021ab43c(q->sizes[q->round - 1], i);
                    if (i == q->selected[q->round - 1]) func_02037208(0xbe, -1, 0, 1);
                } else if (i == q->selected[q->round - 1]) {
                    func_02037208(0xbd, -1, 0, 1);
                }
            }
            if (q->selected[q->round - 1] == 0xffff) func_02037208(0xbe, -1, 0, 1);
        }
        for (i = 0; i < q->sizes[q->round - 1]; i++) {
            if (q->answers[q->round - 1][i] <= 1) {
                counts[0] += func_ov020_021aba54(i, (int)&q->screens[0], (int)&out[0]);
                counts[0] += func_ov020_021ab8f8(i, (int)&q->screens[0], (int)&out[0]);
            } else {
                counts[0] += func_ov020_021abac0(i, (int)&q->screens[0], (int)&out[0]);
                if (i == q->selected[q->round - 1])
                    counts[0] += func_ov020_021ab964(i, (int)&q->screens[0], (int)&out[0]);
            }
        }
        if (q->selected[q->round - 1] != 0xffff)
            counts[0] += func_ov020_021abb2c(q->selected[q->round - 1], (int)&q->screens[0], (int)&out[0]);
        q->timer -= 0x1000;
        if (q->timer < 0) {
            q->remaining = 0;
            func_ov020_021aabf0(4);
            func_ov020_021aac78(4);
            q->advance = 1;
        }
        break;
    case 9:
        if (q->timer == q->duration) {
            Results *results;
            func_ov020_021aae0c();
            func_ov020_021aae48();
            func_ov020_021ab06c();
            func_ov020_021ab0ac();
            for (i = 0; i < q->sizes[q->round - 1]; i++) {
                func_ov020_021ab3c8(q->sizes[q->round - 1], i);
                func_ov020_021ab418(q->sizes[q->round - 1], i);
            }
            q->page = 0;
            q->pages = 0;
            q->visible = 0;
            q->cursor = 0;
            q->moving = 0;
            q->moveTime = 1;
            func_ov020_021ab4a0(-1);
            results = &data_02104f4c;
            for (i = 0; i < 10; i++) {
                int id = q->questions[i];
                results->seen[id >> 5] |= 1 << (id & 31);
                if (q->answers[i][q->selected[i]] <= 1) results->correct[id >> 5] |= 1 << (id & 31);
            }
            q->round++;
            func_ov020_021aad10();
            func_ov020_021aae64();
            func_ov020_021ab4a0(0);
            q->timer -= 0x1000;
        } else {
            int timer, old, now;
            old = (int)func_020b3870(q->timer * 20, q->duration) - 10;
            timer = q->timer - 0x1000;
            q->timer = timer;
            now = (int)func_020b3870(timer * 20, q->duration) - 10;
            if (timer < 0) {
                counts[1] += func_ov020_021ab5c4(9, &q->screens[1], (Entry **)&out[1]);
                q->advance = 1;
            } else {
                int last = 9 - old;
                int current = 9 - now;
                if (last >= 10) last = 9;
                if (current >= 10) current = 9;
                if (current != last) {
                    for (i = last + 1; i <= current; i++) func_ov020_021ab4a0(i);
                }
                counts[1] += func_ov020_021ab5c4(current, &q->screens[1], (Entry **)&out[1]);
            }
        }
        break;
    }

    counts[0] += func_ov020_021ab81c((int)&q->screens[0], &out[0]);
    if (q->visible == 1) {
        setPlanes(getPlanes() | 4);
        func_ov020_021aaa80(q->cursor);
    } else {
        setPlanes(getPlanes() & ~4);
    }
    if (q->pages == 1) {
        counts[0] += func_ov020_021ab9d0((int)&q->screens[0], (int)&out[0]);
        counts[1] += func_ov020_021abb94(&q->screens[1], (Entry **)&out[1]);
    }
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) func_0207f05c(&q->screens[i].state, q->screens[i].entries, (u16)counts[i]);
    }
    {
        Animation *animation;
        int n, k, j;
        for (k = 0; k < 2; k++) {
            n = data_ov020_021addd0[k];
            j = 0;
            if (j < n) {
                animation = &q->animations[k];
                do {
                    func_0207fd28(animation, 0x1000);
                    j++;
                    animation++;
                } while (j < n);
            }
        }
    }
    if (q->advance == 1) {
        q->advance = 0;
        switch (q->phase) {
        case 1:
            q->round++;
            setTime(0x28000);
            q->phase = 2;
            break;
        case 2:
            q->limit = 0x1e000;
            q->remaining = 0;
            setTime(0x1e000);
            q->phase = 3;
            break;
        case 3:
            setTime(0x3c000);
            q->phase = 4;
            break;
        case 4:
            if (q->sizes[q->round - 1] != 0) {
                int round = q->round - 1;
                for (i = 0; i < 100; i++) {
                    int a = func_020b3870(func_020a991c(), q->sizes[q->round - 1]) >> 32;
                    int b = func_020b3870(func_020a991c(), q->sizes[q->round - 1]) >> 32;
                    u16 tmp = q->answers[round][a];
                    q->answers[round][a] = q->answers[round][b];
                    q->answers[round][b] = tmp;
                }
            }
            q->phase = 5;
            break;
        case 5: {
            int extra;
            q->visible = 1;
            if (((data_02104f4c.language & 0x1f00000) >> 20) != 2) {
                extra = 0;
            } else {
                u16 level = data_0210594c.level;
                if (level != 1) {
                    extra = level != 2 ? 180 : 720;
                } else {
                    extra = 360;
                }
            }
            data_ov020_021ae060.limit = (extra + 720) << 12;
            data_ov020_021ae060.remaining = (extra + 720) << 12;
            q->pulse = 0x1e000;
            q->period = 0x1e000;
            q->phase = 6;
            break;
        }
        case 6:
            if (q->remaining < 0) {
                q->selected[q->round - 1] = 0xffff;
                q->visible = 0;
            } else {
                q->selected[q->round - 1] = q->cursor;
                func_02037208(0x3a, -1, 0, 1);
            }
            setTime(0x5a000);
            q->phase = 7;
            break;
        case 7:
            setTime(0xb4000);
            q->phase = 8;
            break;
        case 8:
            if (q->round != 10) {
                q->phase = 1;
            } else {
                setTime(0x258000);
                q->phase = 9;
            }
            break;
        case 9:
            q->phase = 10;
            setTime(0x3c000);
            func_02036590(0x08f00000, 60);
            func_02036590(0x08f00003, 60);
            done = 1;
            break;
        }
    }
    return done;
}
