typedef struct { int a, b, count, value; } Input;
typedef struct { int state, b, count, value, selection; int pad[4]; int previous; } Menu;
typedef struct { char data[0x54]; } Entry;
typedef struct { int idx, f4; char pad[0x3c]; Entry entries[60]; } Table;
extern Table data_ov016_021b9740;
extern Entry data_ov016_021b9784[];
extern char data_ov016_021ba740[];
extern char data_ov016_021bac8c[];
extern char data_ov016_021baca4[];
typedef union { int words[128]; short halves[256]; } Display;
extern Display data_ov016_021bb2c4;
extern Display data_ov016_021bb3c4;
extern int func_02037208(int a0, int r1, int r2, int r3);
extern int func_0208e0a0(void);
extern void func_02094504(int value, int dst, int size);
extern void func_020945f4(void *dst, int value, int size);
extern void func_02094688(void *src, void *dst, int size);
/* No parameter list: the callee's C definition spells its buffer and text
 * addresses as int, but this caller passes them as pointers (an int cast here
 * changes the order in which they are loaded). */
extern void func_ov016_021b7504();
extern int func_ov016_021b75c8(Input *arg);

void func_ov016_021b700c(Menu *arg) {
    Table *table = &data_ov016_021b9740;
    Entry *p;
    int i;
    i = arg->value + arg->selection;
    p = &data_ov016_021b9784[i];
    *(int *)(data_ov016_021ba740 + 0x3f4) = 1;
    for (; i < arg->count; i++, p++) {
        if (i == arg->count - 1) func_020945f4(p, 0, 0x54);
        else func_02094688(p + 1, p, 0x54);
    }
    if (--arg->count == 0) {
        unsigned v = (*(volatile unsigned *)0x04001000 & 0x1f00) >> 8;
        *(volatile unsigned *)0x04001000 = (*(volatile unsigned *)0x04001000 & ~0x1f00) | ((v & ~0x10) << 8);
        func_02037208(0x42, -1, 0, 1);
        arg->state = 2;
    } else {
        int n;
        arg->selection = 0;
        arg->value = 0;
        func_ov016_021b75c8((Input *)arg);
        n = arg->count;
        if (n > 6) {
            p = table->entries;
            for (i = 0; i < (arg->count > 6 ? 6 : arg->count) + 1; p++, i++)
                func_ov016_021b7504(arg, p, i, data_ov016_021baca4, data_ov016_021bac8c);
        } else {
            if (n < 6)
                func_02094504(0, func_0208e0a0() + ((n * 3 + 1) << 6), 0xc0);
            p = table->entries;
            for (i = 0; i < (arg->count > 6 ? 6 : arg->count); p++, i++)
                func_ov016_021b7504(arg, p, i, data_ov016_021baca4, data_ov016_021bac8c);
        }
        data_ov016_021bb2c4.words[119] = arg->value + arg->selection;
        data_ov016_021bb3c4.halves[108] = 1;
        data_ov016_021bb2c4.words[120] = -128;
        data_ov016_021bb2c4.words[122] = -184;
    }
    arg->previous = arg->selection;
}
