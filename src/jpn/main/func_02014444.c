typedef unsigned long long u64;
extern char *GetSystemWork(void);
/* The existing void forwarder leaves a result in r0, tested by this caller. */
extern int func_02013980(void);
extern unsigned int func_0201b7a0(void *obj);
extern unsigned int func_02019198(void);
extern int func_02019630(void);
extern void func_0201b6c8(int arg);
extern void func_02018a04(unsigned int value);
extern void func_0202adc8(int arg0);
extern void func_0201a100(int value);
extern void func_0202aeec(void);
extern void func_0201b774(void);
extern void func_02018a30(void);
extern void func_0200a250(int a0);
struct Rng { u64 state, mult, add; };
extern struct Rng data_02102b84;
struct Table { unsigned char a[3]; };
extern struct Table data_020b58a8;
extern char data_02104e6c[];
struct Mode { unsigned int b:3; };
struct Bit0 { unsigned int b:1; };
struct Bit1 { unsigned int pad:1; unsigned int b:1; };
void func_02014444(int *o) {
    char *sw = GetSystemWork();
    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 1:
        if (func_02013980() != 2) return;
        if (func_0201b7a0(o) != 8) return;
        if ((int)func_02019198() < 6) return;
        o[2] = 0x70100;
        *(unsigned int *)(sw + 0x900) |= 0x1000000;
        func_0201b6c8(13);
        func_02018a04(19);
        return;
    case 2:
        if (func_02019630() != 0x72) return;
        if (((struct Bit1 *)(sw + 0x8e0))->b == 0) {
            struct Table table = data_020b58a8;
            unsigned int value;
            unsigned int mode;
            data_02102b84.state = data_02102b84.mult * data_02102b84.state + data_02102b84.add;
            mode = ((struct Mode *)(data_02104e6c + 4))->b;
            value = table.a[(u64)(unsigned int)(data_02102b84.state >> 32) * 3 >> 32];
            func_0202adc8(mode);
            func_0201a100(value);
            func_0202aeec();
            *(unsigned int *)(sw + 0x8e8) = (*(unsigned int *)(sw + 0x8e8) & ~0xff) | value;
        }
        o[2] = 0x70200;
        func_0201b774();
        *(unsigned int *)(sw + 0x900) &= ~0x1000000;
        func_02018a30();
        return;
    case 3:
        if (func_0201b7a0(o) != 4) return;
        o[2] = 0x70300;
        func_0201b774();
        if (((struct Bit1 *)(sw + 0x8e0))->b != 0) return;
        func_0200a250(3);
        return;
    }
}






