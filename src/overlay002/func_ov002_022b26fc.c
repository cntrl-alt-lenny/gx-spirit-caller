/* Draw one page of the menu with sprites: the player's level and the points still
 * missing for the next one, the same for the partner if there is one, the money,
 * the scroll arrows and bar, and the labels. Numbers are drawn from the right,
 * one digit at a time. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 from, to, current; } Area;
typedef struct { int index; Area slots, extra; u16 id; int active; } State;
typedef struct { u32 attr; u16 tile; } Sprite;
typedef struct {
    char pad0[0x20];
    int held;               /* 1 up, 2 down, 3 the bar */
    int rows, scroll;
    char pad2c[0xc];
    int timer, scrollable;
    char pad40[0x1c];
    int width;              /* of the heading */
} Menu;
typedef struct { char pad0[0xbac]; int unkbac; } Work;
typedef struct {
    int unk0;
    u32 language : 3; u32 : 29;
    char pad8[0xa58];
    int money;
    u32 partner;            /* its number is bits 20 to 24; 0 for none */
} Save;
typedef struct { u16 level, unk2; int points; } Partner;

extern Work data_021040ac;
extern Save data_02104f4c[];
extern u16 data_0210599e, data_021059a4;    /* the level, and a second one */
extern int data_021059a0, data_021059a8;    /* the points of each */
extern Partner data_021059cc[];
extern struct { int points, next; } data_021059d0[];  /* the .points of each partner */
extern u16 data_ov002_022cc822[][4];        /* points needed, by partner and level */
extern State data_ov002_022d0f98;
extern int func_020117ac(int i);
extern int func_02034784(void);
extern int func_020b3870(int numerator, int denominator);
extern int func_0207f05c(State *s, void *values, int count);
extern void func_ov002_022b2660(int x, int y, int z, int s);

#define PARTNER ((data_02104f4c->partner & 0x1f00000) >> 20)
#define DRAW func_0207f05c(&data_ov002_022d0f98, &sprite, 1)

static inline void setPos(Sprite *p, int x, int y) {
    p->attr = (p->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}
static inline void setTile(Sprite *p, int offset) {
    p->tile = (p->tile & ~0x3ff) | (offset / 128);
}

void func_ov002_022b26fc(Menu *self) {
    Sprite sprite;
    u16 *level;
    int *base;
    u16 index;
    int x, n;
    int shift;
    if (self->timer < 8) return;
    sprite.attr = 0x40000000;
    sprite.tile = 0x8000;
    level = (func_02034784() == 2 && data_021040ac.unkbac < 0) ? &data_021059a4 : &data_0210599e;
    base = (func_02034784() == 2 && data_021040ac.unkbac < 0) ? &data_021059a8 : &data_021059a0;
    n = *level;
    if ((u32)n > 99) n = 99;
    x = 0x66;
    do {
        setPos(&sprite, x, 0x7b);
        setTile(&sprite, 0x10900 + (n % 10) * 128);
        DRAW;
        x -= 10;
        n /= 10;
    } while (n != 0);
    {
        int cursor, value;
        value = func_020117ac(*level) - *base;
        if (value < 0) value = 0;
        cursor = 0xc0;
        do {
            setPos(&sprite, cursor, 0x7b);
            setTile(&sprite, 0x10900 + (value % 10) * 128);
            DRAW;
            value /= 10;
            cursor -= 10;
        } while (value != 0);
    }
    if (PARTNER) {
        /* The rows are reached by byte offset; indexing them does not match. */
        u32 rank;
        int *points;
        index = (u16)PARTNER;
        rank = *(u16 *)((char *)data_021059cc + (index - 1) * 8);
        if (rank > 2) rank = 2;
        points = (int *)((char *)data_021059d0 + (index - 1) * 8);
        n = rank + 1;
        x = 0x66;
        do {
            setPos(&sprite, x, 0x8b);
            setTile(&sprite, 0x10900 + (n % 10) * 128);
            DRAW;
            x -= 10;
            n /= 10;
        } while (n != 0);
        rank = *(u16 *)((char *)data_021059cc + (index - 1) * 8);
        n = *points;
        {
            int cursor, value;
            value = *(u16 *)((char *)data_ov002_022cc822 + index * 8 + rank * 2) - n;
            if (value < 0) value = 0;
            cursor = 0xc0;
            do {
                setPos(&sprite, cursor, 0x8b);
                setTile(&sprite, 0x10900 + (value % 10) * 128);
                DRAW;
                value /= 10;
                cursor -= 10;
            } while (value != 0);
        }
    }
    sprite.attr &= ~0xc00;
    sprite.tile = (sprite.tile & ~0xf000) | 0x9000;
    n = data_02104f4c->money;
    x = 0xc0;
    do {
        setPos(&sprite, x, 0x9b);
        setTile(&sprite, 0x10900 + (n % 10) * 128);
        DRAW;
        n /= 10;
        x -= 10;
    } while (n != 0);
    sprite.attr &= ~0xc00;
    sprite.tile = (sprite.tile & ~0xf000) | 0xb000;
    if (self->scroll > 0 || self->scrollable) {
        setPos(&sprite, 0xe0, 0x10);
        setTile(&sprite, 0x10300 + (self->held == 1) * 128);
        DRAW;
    }
    if (self->scroll + 0x68 < (self->rows << 4) || self->scrollable) {
        setPos(&sprite, 0xe0, 0x69);
        setTile(&sprite, 0x10300 + (self->held == 2) * 128);
        sprite.attr = (sprite.attr & 0xc1fffcff) | 0x20000000;
        DRAW;
    }
    if (self->scrollable) {
        setPos(&sprite, 0xe0, func_020b3870(0x39 * self->scroll, (self->rows << 4) - 0x68) + 0x20);
        setTile(&sprite, 0x10300 + ((self->held == 3) + 2) * 128);
        DRAW;
    }
    self->held = 0;
    sprite.attr = 0x40004000;
    shift = 0;
    sprite.tile = 0xa000;
    if (data_02104f4c->language > 1) shift = 1;
    setPos(&sprite, 0x7a, shift + 0x78);
    setTile(&sprite, 0xf980);
    DRAW;
    setPos(&sprite, 0x7a, shift + 0x80);
    setTile(&sprite, 0xfa00);
    DRAW;
    setPos(&sprite, 0xcc, 0x80);
    setTile(&sprite, 0xfa80);
    DRAW;
    if (PARTNER) {
        setPos(&sprite, 0x7a, shift + 0x88);
        setTile(&sprite, 0xf980);
        DRAW;
        setPos(&sprite, 0x7a, shift + 0x90);
        setTile(&sprite, 0xfa00);
        DRAW;
        setPos(&sprite, 0xcc, 0x90);
        setTile(&sprite, 0xfa80);
        DRAW;
    }
    func_ov002_022b2660(0x80 - self->width / 2, 0, 0x10500, 7);
    func_ov002_022b2660(0x1e, (data_02104f4c->language != 0) + 0x7c, 0x10e00, 8);
    func_ov002_022b2660(0x1e, 0x9b, 0x11200, 9);
    if (PARTNER) func_ov002_022b2660(0x1e, (data_02104f4c->language != 0) + 0x8c, 0x11600, 8);
}
