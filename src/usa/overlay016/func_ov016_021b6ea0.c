typedef struct { int a, b, count, value; } Input;
typedef struct { int state, b, count, value, selection; int pad[4]; int previous; } Menu;
typedef struct { char data[0x54]; } Entry;
typedef struct { int idx, f4; char pad[0x3c]; Entry entries[60]; } Table;
extern Table data_ov016_021b95e0;
extern Entry data_ov016_021b9624[];
extern char data_ov016_021ba5e0[];
extern char data_ov016_021bab2c[];
extern char data_ov016_021bab44[];
typedef union { int words[128]; short halves[256]; } Display;
extern Display data_ov016_021bb164;
extern Display data_ov016_021bb264;
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern int func_0208dfb8(void);
extern void func_02094410(int value, int dst, int size);
extern void func_02094500(void *dst, int value, int size);
extern void func_02094688(void *src, void *dst, int size);
extern void func_ov016_021b7398(void *a0, void *a1, int a2, char *a3, char *a4);
extern int func_ov016_021b745c(Input *arg);

void func_ov016_021b6ea0(Menu *arg) {
    Table *table = &data_ov016_021b95e0;
    Entry *p;
    int i;
    i = arg->value + arg->selection;
    p = &data_ov016_021b9624[i];
    *(int *)(data_ov016_021ba5e0 + 0x3f4) = 1;
    for (; i < arg->count; i++, p++) {
        if (i == arg->count - 1) func_02094500(p, 0, 0x54);
        else func_02094688(p + 1, p, 0x54);
    }
    if (--arg->count == 0) {
        unsigned v = (*(volatile unsigned *)0x04001000 & 0x1f00) >> 8;
        *(volatile unsigned *)0x04001000 = (*(volatile unsigned *)0x04001000 & ~0x1f00) | ((v & ~0x10) << 8);
        func_020371b8(0x42, -1, 0, 1);
        arg->state = 2;
    } else {
        int n;
        arg->selection = 0;
        arg->value = 0;
        func_ov016_021b745c((Input *)arg);
        n = arg->count;
        if (n > 6) {
            p = table->entries;
            for (i = 0; i < (arg->count > 6 ? 6 : arg->count) + 1; p++, i++)
                func_ov016_021b7398(arg, p, i, data_ov016_021bab44, data_ov016_021bab2c);
        } else {
            if (n < 6)
                func_02094410(0, func_0208dfb8() + ((n * 3 + 1) << 6), 0xc0);
            p = table->entries;
            for (i = 0; i < (arg->count > 6 ? 6 : arg->count); p++, i++)
                func_ov016_021b7398(arg, p, i, data_ov016_021bab44, data_ov016_021bab2c);
        }
        data_ov016_021bb164.words[119] = arg->value + arg->selection;
        data_ov016_021bb264.halves[108] = 1;
        data_ov016_021bb164.words[120] = -128;
        data_ov016_021bb164.words[122] = -184;
    }
    arg->previous = arg->selection;
}
