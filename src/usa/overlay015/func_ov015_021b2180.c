/* Draw one item of the list: at its rectangle, or for item 5 at the first rectangle moved by the
 * scroll offset. The next cell shows it touched. Answers how many sprites it took. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { short left, top, right, bottom; } Rect;
typedef struct { u16 attr[4]; } Oam;
typedef struct {
    int field0, offset;
    char pad8[0x10];
    int active;
    char pad1c[0x18];
    Rect rects[5];
    char pad5c[0x14];
    unsigned int flag0:1;
    unsigned int flag1:1;
    unsigned int other:30;
    void *cells[6];
    int hit[6];
} Widget;
extern u32 NNS_G2dMakeCellToOams(void *out, u32 count, void *cell, void *matrix, int *offset, int index, int mode);

int func_ov015_021b2180(Widget *self, int item, int cell, Oam **oam, int *room) {
    int offset[2];
    int count;

    if (item < 5) {
        offset[0] = self->rects[item].left << 12;
        offset[1] = self->rects[item].top << 12;
    } else {
        offset[0] = self->rects[0].left << 12;
        offset[1] = (self->rects[0].top + self->offset) << 12;
    }
    if (self->hit[item] == 1) cell++;
    count = NNS_G2dMakeCellToOams(*oam, (u16)*room, self->cells[cell], 0, offset, 0, 0);
    *oam += count;
    *room -= count;
    return count;
}
