typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8:8; unsigned int :24; };
    unsigned char _pad20[4];
    struct { unsigned int :17; unsigned int mid4:4; unsigned int :11; };
} state_t;
typedef union {
    unsigned int word;
    struct { unsigned int lo:17, f_a:4, f_b:4, hi:7; } b;
} bitfield_24_t;
typedef struct { char _pad0[0x24]; bitfield_24_t f_24; } obj_t;
typedef struct { char pad[0x24]; unsigned int f24; } Arg_02005188;

extern void *Vram_GetBankBaseCD(void);
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02094410(int value, void *dest, int size);
extern void func_02001cb0(obj_t *p, unsigned int a, unsigned int b);
extern int func_0202b0ac(int a0);
extern void func_0200516c(Arg_02005188 *a0, int a1, int a2, int a3, int a4, int a5);
extern void *func_0208e118(void);
extern unsigned int data_02102bb0[];
extern struct { int f0; unsigned int :3; unsigned int mode:2; unsigned int :27; } data_02104e6c;

void func_ov002_022aaf68(int *self, unsigned int value) {
    int band;
    unsigned short colour;
    char *base;
    unsigned short *dest;
    int y, x, tile;
    int offset, limit;

    band = (int)data_02104e6c.mode / 2 ? 22 : 0;
    if (value && value != self[0]) {
        colour = (unsigned short)(value >> 16);
        self[0] = value;
        value = (unsigned short)value;
        base = Vram_GetBankBaseCD();
        func_02001cec((state_t *)data_02102bb0, 62, 2);
        func_02094410(0, base + 64, 0x1f00);
        func_02001cb0((obj_t *)data_02102bb0, 15 - colour, 0);
        func_0200516c((Arg_02005188 *)data_02102bb0, func_0202b0ac(value), (int)(base + 64), 1, 3, 12);
        dest = (unsigned short *)((char *)func_0208e118() + band * 64);
        tile = 1;
        for (y = 0; y < 2; y++) {
            for (x = 0; x < 32; x++)
                *dest++ = tile++;
            tile += 30;
        }
        self[4] = (data_02102bb0[2] + 7) / 8;
        self[6] = 0;
        self[5] = 0;
    } else if (value) {
        unsigned short *dest;
        int y, x, tile;

        self[5] = (self[5] + 1) % (self[4] * 8 + 96);
        offset = self[5] / 8 - self[7];
        limit = self[4] - self[7];
        if (offset <= limit)
            limit = offset;
        if (limit <= 0)
            limit = 0;
        if (self[6] == limit)
            return;
        self[6] = limit;
        dest = (unsigned short *)((char *)func_0208e118() + band * 64);
        tile = limit + 1;
        for (y = 0; y < 2; y++) {
            for (x = 0; x < 32; x++)
                *dest++ = tile++;
            tile += 30;
        }
    } else {
        self[0] = 0;
        func_02094410(0, (char *)func_0208e118() + band * 64, 0x80);
    }
}
