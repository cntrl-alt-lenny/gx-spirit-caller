struct Settings {
    char pad[0x28];
    unsigned mode:4, time:8, rest:20;
    unsigned unused[2];
    unsigned active:8;
};
struct State {
    char pad[0x18];
    int value;
    unsigned scroll;
    unsigned mode:4, time:8, a:8, b:8, unused:4;
    unsigned c:5, nextA:8, nextB:8, nextC:5, effect:4, reserved:2;
    unsigned other;
    unsigned fade:8, pattern:4, reverse:1;
};
extern struct Settings data_ov000_021c758c;
extern struct State data_ov000_021c7594;
extern short data_020bef80[];
extern int func_0201d4b4(int);
extern void func_ov000_021ab4ec(int, int);
extern void func_ov000_021ab520(int, int);
extern void func_ov000_021ab564(int, int);
extern void func_ov000_021ab5ac(int, int);
extern void func_ov000_021af720(void);
extern void func_ov000_021afadc(int, int, int, int);
extern void func_ov000_021afb10(void);
extern void func_ov000_021afce8(void);
extern void func_ov000_021b0b04(void);

#define POS(x) ((x) > 0 ? (x) : 0)
#define TILE(x) (POS(x) < 8 ? POS(x) : 8)
#define SIN(a) data_020bef80[((a) >> 4) * 2]
#define BG ((unsigned *)0x04001010)

static inline int IsFilled(int d, int reverse) {
    int draw = 0;
    if (reverse > 0) {
        if (d <= 0)
            draw = 1;
    } else {
        if (POS(d) > 0)
            draw = 1;
    }
    return draw;
}

static inline void DrawDiagonal(unsigned short *map, int limit, int reverse, int tile, int rows) {
    int x, y, last, draw;
    for (y = 0; y < rows; y++) {
        for (x = 0, last = (23 - y) * 32 + 31; x < 32; x++) {
            draw = 0;
            if (reverse > 0) {
                if (limit - x - y <= 0)
                    draw = 1;
            } else {
                if (POS(limit - x - y) > 0)
                    draw = 1;
            }
            if (draw) {
                map[y * 32 + x] = tile | 0x6000;
                map[last - x] = tile | 0x6000;
            }
        }
    }
}

void func_ov000_021afd10(void) {
    struct State *s = &data_ov000_021c7594;
    int mode = data_ov000_021c758c.mode;
    int time = data_ov000_021c758c.time;

    if (data_ov000_021c758c.active) {
        int fade = s->fade - 4;
        int level;
        unsigned short *map;
        if (fade < 0)
            fade = 0;
        switch (s->reverse) {
        case 0: break;
        case 1:
            if (fade == 0)
                func_ov000_021ab4ec(1, 4);
            break;
        }
        level = data_020bef80[(((fade << 14) / 255) >> 4) * 2 + 1] * 255 >> 12;
        if (s->reverse)
            level = 255 - level;
        map = (unsigned short *)func_0201d4b4(7);
        switch (s->pattern) {
        case 0: {
            int y, x;
            int limit = level * 40 / 255;
            for (y = 0; y < 24; y++) {
                for (x = 0; x < 32; x++) {
                    *map++ = TILE(limit - x) | 0x6000;
                }
            }
            break;
        }
        case 1: {
            int x, y;
            int limit = level * 20 / 255;
            for (y = 0; y < 12; y++) {
                for (x = 0; x < 32; x++) {
                    map[y * 32 + x] = TILE(limit - y) | 0x6800;
                    map[(23 - y) * 32 + x] = TILE(limit - y) | 0x6000;
                }
            }
            break;
        }
        case 2: {
            int x, y;
            int limit = level * 20 / 255;
            for (y = 0; y < 12; y++) {
                for (x = 0; x < 32; x++) {
                    map[(11 - y) * 32 + x] = TILE(limit - y) | 0x6000;
                    map[(12 + y) * 32 + x] = TILE(limit - y) | 0x6000;
                }
            }
            break;
        }
        case 3: {
            int limit;
            int reverse = s->reverse;
            int tile;
            if (level < 128) {
                tile = 1 - (reverse > 0 ? 1 : 0);
                limit = level / 2;
            } else {
                tile = 2 - (reverse > 0 ? 1 : 0);
                limit = (level - 128) / 2;
            }
            DrawDiagonal(map, limit, reverse, tile, 24);
            break;
        }
        case 4: {
            int limit;
            int reverse = s->reverse;
            int tile;
            if (level < 128) {
                tile = 1 - (reverse > 0 ? 1 : 0);
                limit = level / 2;
            } else {
                tile = 2 - (reverse > 0 ? 1 : 0);
                limit = (level - 128) / 2;
            }
            DrawDiagonal(map, limit, reverse, tile, 12);
            break;
        }
        }
        s->fade = fade;
    }
    switch (s->mode) {
    case 1: {
        int t = s->time + 4;
        if (t > 255)
            t = 255;
        if (t < 32) {
            int v = SIN((t << 14) / 32);
            BG[1] = BG[0] = (-32 * v >> 12) & 511;
            func_ov000_021ab564(1, 31);
            func_ov000_021ab520(1, 35);
            func_ov000_021ab5ac(1, -(16 * v >> 12));
        } else if (t == 32) {
            func_ov000_021b0b04();
            func_ov000_021ab5ac(1, -16);
        } else if (t <= 64) {
            short w = SIN(0x4000 - ((t - 32) << 14) / 32);
            int scroll = (w * 32 >> 12) & 511;
            BG[0] = scroll;
            BG[1] = scroll;
            func_ov000_021ab5ac(1, -(w * 16 >> 12));
        } else {
            func_ov000_021afce8();
            mode = 0;
        }
        s->time = t;
        break;
    }
    case 2:
        if (++time > 255)
            time = 255;
        if (time == 1) {
            func_ov000_021af720();
            s->value = 0;
        }
        if (time == 32) {
            switch (s->effect) {
            case 1: s->c = 4; break;
            case 2: s->c = 5; break;
            }
            func_ov000_021b0b04();
        }
        if (time <= 32) {
            func_ov000_021ab564(1, 63);
            func_ov000_021ab520(1, 35);
            func_ov000_021ab5ac(1, ((time << 12) / 32 * 16) >> 12);
        } else if (time <= 96) {
            func_ov000_021ab564(1, 63);
            func_ov000_021ab520(1, 35);
            func_ov000_021ab5ac(1, (4096 - SIN(((time - 32) << 14) / 64)) * 16 >> 12);
        } else {
            mode = 0;
        }
        break;
    }
    switch (s->effect) {
    case 5:
        func_ov000_021afadc(1, 0, -0xc000, 0x10000);
        break;
    case 6:
        BG[0] = ((s->scroll >> 4) << 16) & 0x1ff0000;
        s->scroll++;
        func_ov000_021afadc(1, 0, 0, -0x1e000);
        break;
    case 2:
        func_ov000_021afadc(0, 0, 0x12000, -0x48000);
    case 1:
        *(unsigned *)0x04001014 = (-s->scroll >> 3) & 511;
        s->scroll++;
        break;
    case 3:
        func_ov000_021afb10();
        break;
    }
    s->mode = (unsigned char)mode;
    if (!s->mode && s->nextB) {
        if (s->nextB != s->b || s->nextA != s->a || s->nextC != s->c) {
            s->a = s->nextA;
            s->b = s->nextB;
            s->c = s->nextC;
            s->time = 0;
            s->mode = 1;
        }
        s->nextA = 0;
        s->nextB = 0;
        s->nextC = 0;
    }
}
