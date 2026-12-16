typedef struct { short left, top, right, bottom; } Rect;
typedef struct { int field0, offset; char pad8[0x10]; int active; char pad1c[0x18]; Rect rects[5]; char pad5c[0x14]; unsigned int flag0:1; unsigned int flag1:1; unsigned int other:30; int cells[6]; int hit[6]; } Widget;
extern char data_ov015_021b6828[];
extern char data_ov015_021b5e28[];
typedef struct { char pad0[0x848]; Widget *widget; char pad84c[0x1a0]; unsigned short width, last; short rows[32]; short scroll, previous; char pada34[4]; char *source; } State;
extern State data_ov015_021b5e44;
extern int func_ov015_021b24f4(void *p);
extern int func_ov015_021b2630(Widget *self, void *rng, char **dst);
extern int Ov015_UpdateScrollTarget(void *o);
extern void *Vram_GetBankBaseCD(void);
/* Copy32's assembly body consumes source, destination, and byte count. */
extern void Copy32(const void *src, void *dst, unsigned int size);
#define S(off) (*(short *)(g + (off)))
#define U(off) (*(unsigned short *)(g + (off)))
int func_ov015_021b4444(void *rng, char **dst) {
    State *g = &data_ov015_021b5e44;
    int ret = 0;
    int old, i, scroll, slot;
    char *source;
    char *vram;
    *(volatile unsigned int *)0x04001010 = ((*(short *)(data_ov015_021b6828 + 0x4c) - 0x24) << 16) & 0x01ff0000;
    if (func_ov015_021b24f4(*(void **)(data_ov015_021b5e28 + 0x864)) == 1) {
        ret += func_ov015_021b2630(g->widget, rng, dst);
        old = g->scroll;
        if (old != Ov015_UpdateScrollTarget(g->widget)) {
            g->previous = old;
            g->scroll = Ov015_UpdateScrollTarget(g->widget);
        }
    }
    scroll = g->scroll;
    if (g->previous != scroll) {
        i = 0;
        while (1) {

            if (((int)((unsigned int)i + (scroll >> 3))) > g->last) break;
            slot = (unsigned)((int)((unsigned int)i + (scroll >> 3))) & 31;
            if (((int)((unsigned int)i + (scroll >> 3))) != g->rows[slot]) {
                source = g->source;
                vram = Vram_GetBankBaseCD();
                Copy32(source + (g->width * ((int)((unsigned int)i + (scroll >> 3))) << 6), vram + ((g->width * (((int)((unsigned int)i + (scroll >> 3))) & 31) << 6) + 0x40), g->width << 6);
                g->rows[slot] = ((int)((unsigned int)i + (scroll >> 3)));
            }
            if (++i >= 20) break;
        }
    }
    return ret;
}
