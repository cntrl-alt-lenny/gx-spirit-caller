typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { char pad[6]; u16 mode; char pad8[176]; int active; } State;
typedef union { u32 raw; struct { u32 low:2; u32 rest:30; } bits; } Flags;
typedef struct { char pad[56]; Flags flags; } Row;
extern char data_ov008_021b2660[];
extern State data_ov008_021b2cc4;
extern int func_ov008_021aecd8(int thr);
extern int func_ov008_021af3a0(int arg);
extern int func_ov008_021af464(int index, int *out, int flags);
extern int func_020221e0(unsigned int idx, unsigned int v);
extern int func_0202bacc(int a);
extern int Ov008_Rand(void);
void func_ov008_021af5f8(u16 *out, int arg) {
    int normal[60], rare[60];
    int row = func_ov008_021aecd8(arg);
    u8 mode = func_ov008_021af3a0(arg);
    u8 specials = 0;
    u16 nr, nn;
    int i, j;
    int retry, choose;
    u8 counter;
    Row *p;
    if (data_ov008_021b2cc4.active == 0) func_020221e0(2, mode);
    nr = func_ov008_021af464(row, rare, 17);
    nn = func_ov008_021af464(row, normal, 1);
    p = (Row *)(data_ov008_021b2660 + row * 52);
    for (i = 0; i < 5; i++) {
        retry = 1;
        choose = 0;
        switch (i) {
        case 4:
            nr = (1 << mode) | 16;
            nr = func_ov008_021af464(row, rare, nr);
            nn = 1 << mode;
            nn = func_ov008_021af464(row, normal, nn);
            counter = (p->flags.raw >> (mode * 2)) & 3;
            if (nr != 0 && counter >= 2) {
                choose = 1;
                p->flags.raw &= ~(3 << (mode * 2));
            }
            if (choose) out[i] = rare[Ov008_Rand() % nr];
            else {
                out[i] = normal[Ov008_Rand() % nn];
                if (func_0202bacc(out[i])) {
                    p->flags.raw &= ~(3 << (mode * 2));
                    counter++;
                    p->flags.raw |= (counter & 3) << (mode * 2);
                } else p->flags.raw &= ~(3 << (mode * 2));
            }
            break;
        case 3:
            if (specials == 3) {
                if (nr) {
                    counter = p->flags.raw & 3;
                    if (counter >= 2) {
                        p->flags.bits.low = 0;
                        choose = 1;
                    } else p->flags.bits.low = (u8)(counter + 1);
                }
            } else p->flags.bits.low = 0;
            if (choose) {
                out[i] = rare[Ov008_Rand() % nr];
                break;
            }
        case 0:
        case 1:
        case 2:
            do {
                out[i] = normal[Ov008_Rand() % nn];
                for (j = 0; j < i; j++) {
                    if (out[i] == out[j]) break;
                }
                if (j == i) retry = 0;
            } while (retry);
            if (func_0202bacc(out[i])) specials++;
            break;
        }
    }
    data_ov008_021b2cc4.mode = mode;
}





