#include <nitro/mi.h>

typedef unsigned short u16;
typedef struct {
    u16 *data;
    void *size;
    int field8;
} Entry;

typedef struct {
    char pad0[0x1c];
    Entry *entries;
    char pad20[0x5c];
    unsigned int flags;
    char pad80[0x1f4];
    u16 *backup;
    int index;
    int busy;
} State; /* Copy32 is an assembly implementation with three argument registers. */
extern void *Task_PostLocked(int size, int alignment, int group);

int Object3d_AdjustPaletteBrightness(State *s, int index, int amount) {
    Entry *e;
    int magnitude;
    u16 *dest;
    int scale;
    unsigned int i;
    long offset;
    int bias;
    int red, green, blue;
    int rr, gg, bb;

    if (s->busy != 0) {
        return 0;
    }
    e = &s->entries[index];
    if (s->backup == 0) {
        s->backup = (u16 *)Task_PostLocked(e->size, 4, 0);
        Copy32(e->data, s->backup, (unsigned int)e->size);
        s->index = index;
    }
    if (amount == 0) {
        Copy32(s->backup, e->data, (unsigned int)e->size);
    } else {
        magnitude = amount >= 0 ? amount : -amount;
        scale = 16 - magnitude;
        i = 0;
        if ((unsigned int)e->size / 2 != 0) {
            offset = 0;
            bias = magnitude * 31;
            do {
                u16 color = *(u16 *)((char *)s->backup + offset);

                dest = e->data;
                red = color & 31;
                green = (color >> 5) & 31;
                blue = (color >> 10) & 31;
                if (amount > 0) {
                    rr = (red * scale + bias) / 16;
                    gg = (green * scale + bias) / 16;
                    bb = (blue * scale + bias) / 16;
                } else {
                    rr = (red * scale) / 16;
                    gg = (green * scale) / 16;
                    bb = (blue * scale) / 16;
                }
                *(u16 *)((char *)dest + offset) = rr | (gg << 5) | (bb << 10);
                i++;
                offset += 2;
            } while (i < (unsigned int)e->size / 2);
        }
    }
    s->flags |= 0x10000000;
    return 1;
}
