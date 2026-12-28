typedef unsigned int u32;
typedef unsigned short u16;
typedef signed short s16;
typedef struct {
    int x, y;
} Vec;

typedef struct {
    int a, b, c, d;
} Mtx;

typedef union {
    u32 word;
    u16 h[4];
} Oam;

typedef struct {
    u16 h[3];
} Entry;

typedef struct {
    u16 count, pad;
    Entry *entries;
} Cell;

extern const u16 gObjShapeWidths[][4];
extern const u16 gObjShapeHeights[][4];

static inline int getX(const Oam *p) {
    s16 x = (p->word & 0x01ff0000) >> 16;

    if (x > 255) {
        x |= 0xff00;
    }
    return x;
}

static inline int getY(const Oam *p) {
    s16 y = p->word & 255;

    if (y > 127) {
        y |= 0xff00;
    }
    return y;
}

static inline u32 effect(const Oam *p) {
    u32 v = p->word & 0x300;

    if (v == 0x100 || v == 0x300) {
        return v;
    }
    return v | (p->word & 0x30000000);
}

static inline void addHalfSize(const Oam *p, Vec *pos) {
    int v = p->word & 0xc000c000;
    int shape = (v & 0xc000) >> 14;
    u32 sz = (v & 0xc0000000) >> 30;

    pos->x += gObjShapeWidths[shape][sz] << 11;
    pos->y += gObjShapeHeights[shape][sz] << 11;
}

static inline void correct(const Oam *p, Vec *pos, const Mtx *m, int dbl) {
    int v = p->word & 0xc000c000;
    int shape = (v & 0xc000) >> 14;
    u32 sz = (v & 0xc0000000) >> 30;
    int hw = gObjShapeWidths[shape][sz] >> 1;
    int hh = gObjShapeHeights[shape][sz] >> 1;

    pos->x = pos->x + ((int) -(u32)(hw << 12) + m->a * hw + m->c * hh);
    pos->y = pos->y + ((int) -(u32)(hh << 12) + m->b * hw + m->d * hh);
    if (dbl) {
        pos->x -= (hw << 12);
        pos->y -= (hh << 12);
    }
}

static inline void transform(const Vec *v, const Mtx *m, Vec *out) {
    Vec temp;
    Vec *p = out;

    if (v == out) {
        p = &temp;
    }
    p->x = (int)(((long long) m->c * v->y + 0x1000 + (long long) m->a * v->x) >> 12);
    p->y = (int)(((long long) m->d * v->y + 0x1000 + (long long) m->b * v->x) >> 12);
    if (p == &temp) {
        *out = temp;
    }
}

static inline void setEffect(Oam *p, u32 e, u16 idx) {
    if (e != 0x100 && e != 0x300) {
        p->word = (p->word & 0xc1fffcff) | e;
    } else {
        p->word = (p->word & 0xc1fffcff) | e | (idx << 25);
    }
}

static inline void copyOam(Oam *d, const Entry *s) {
    d->h[0] = s->h[0];
    d->h[1] = s->h[1];
    d->h[2] = s->h[2];
}

u32 NNS_G2dMakeCellToOams(Oam *out, u32 count, const Cell *cell, const Mtx *m, const Vec *offset,
    u16 idx, int dbl) {
    u16 i;

    if (count >= cell->count) {
        count = cell->count;
    }
    for (i = 0; i < count; i++) {
        Oam *p = &out[i];

        copyOam(p, &cell->entries[i]);
        if (m || offset) {
            Vec pos;

            pos.x = getX(p) << 12;
            pos.y = getY(p) << 12;
            if (m) {
                u32 e = effect(p);
                int isdouble;

                if (e == 0x300) {
                    addHalfSize(p, &pos);
                }
                e = dbl ? 0x300 : 0x100;
                isdouble = e == 0x300;
                transform(&pos, m, &pos);
                setEffect(p, e, idx);
                correct(p, &pos, m, isdouble);
            }
            if (offset) {
                pos.x += offset->x;
                pos.y += offset->y;
            }
            p->word = (p->word & 0xfe00ff00) | (((pos.y + 0x800) >> 12) & 255) | ((((pos.x +
                0x800) >> 12) & 0x1ff) << 16);
        }
    }
    return count;
}
