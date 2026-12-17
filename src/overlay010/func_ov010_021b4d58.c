typedef struct { short left, top, right, bottom; } Rect;
typedef struct {
    int unk0, scroll; char pad08[0x10]; int active; char pad1c[0x18];
    Rect rect[5]; char pad5c[0x14]; unsigned dirty:1, disabled:1, rest:30;
    char pad74[0x18]; int hit[6];
} State;
typedef struct { char *pixels; unsigned short width, last; short rows[32]; short scroll, previous; } Cache;
typedef struct { char pad[0xd8]; void *scroll; } Context;
typedef struct { char pad[0x10]; char anim[0x1c]; State *scroll; } Global;
extern Cache data_ov010_021b93d0;
extern Context data_ov010_021b91b4;
extern Global data_ov010_021b9260;
extern int func_ov010_021b24f4(void *p);
extern int func_ov010_021b2630(State *p, void *arg1, char **dst);
extern int func_ov010_021b238c(void *arg0);
extern void *Vram_GetBankBaseCD(void);
extern void Copy32(const void *src, void *dst, unsigned int size);
#define ROW ((int)((unsigned int)i + (scroll >> 3)))
int func_ov010_021b4d58(char **dst) {
    Cache *c = &data_ov010_021b93d0;
    Global *g = &data_ov010_021b9260;
    int ret = 0;
    int old, i, scroll, slot;
    char *source;
    char *vram;
    *(volatile unsigned int *)0x04001010 = ((c->scroll - 0x24) << 16) & 0x01ff0000;
    if (func_ov010_021b24f4(data_ov010_021b91b4.scroll) == 1) {
        ret += func_ov010_021b2630(g->scroll, g->anim, dst);
        old = c->scroll;
        if (old != func_ov010_021b238c(g->scroll)) {
            c->previous = old;
            c->scroll = func_ov010_021b238c(g->scroll);
        }
    }
    scroll = c->scroll;
    if (c->previous != scroll) {
        for (i = 0; i < 20; i++) {
            if (ROW > c->last) break;
            slot = (unsigned int)ROW & 31;
            if (ROW != c->rows[slot]) {
                source = c->pixels;
                vram = Vram_GetBankBaseCD();
                Copy32(source + (c->width * ROW << 6), vram + ((c->width * (ROW & 31) << 6) + 0x40), c->width << 6);
                c->rows[slot] = ROW;
            }
        }
    }
    return ret;
}
