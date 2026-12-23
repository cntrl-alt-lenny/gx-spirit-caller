typedef struct {
    char p0[0xb88];
    int b88;
    char pb8c[0x14];
    int ba0;
    char pba4[0xc];
    int bb0;
    int bb4;
    char pbb8[4];
    int bbc[2];
    int bc4[2];
    char pbcc[0x70];
    int c3c;
    char pc40[8];
    int c48;
} State;
typedef struct { char p0[0xa3c]; unsigned char a3c : 3; } Save;
typedef struct { char pad[0xc94]; int c94; } Config;
typedef struct { char pad[0x78]; int f78; } Link;

extern int data_0219b2dc;
extern State data_021040ac;
extern int data_02104cec[];
extern char data_02104c7a[][0x1a];
extern Save data_02104f4c;
extern unsigned char data_02104c78[];
extern char data_02105989[];
extern unsigned char data_02105a4c[];
extern int func_02046ac4(void);
extern int func_02046ae0(void);
extern char *func_020aadf8(char *dst, const char *src);
extern void func_02012454(int index, unsigned char *src);
extern int func_ov004_021d62b8(int value);
extern void func_ov004_021d3a58(int *p, int a1, int a2);

extern struct {
    Link head;
    char pad3000[0x3000 - sizeof(Link)];
    Config menu;
} data_ov004_0220b500;

void func_ov004_021d53c0(void *selfv) {
    char *self = (char *)selfv;
    int flag;
    if (*(int *)(self + 0x38) != 0) {
        *(int *)(self + 0x38) = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        int me;
        data_0219b2dc = 1;
        me = func_02046ac4() ? 1 : 0;
        data_021040ac.c3c = me;
        data_02104cec[me] = 0;
        data_02104cec[1 - me] = 2;
        data_021040ac.ba0 = 0;
        data_021040ac.b88 = data_ov004_0220b500.menu.c94;
        data_021040ac.bb0 = 1;
        data_021040ac.bb4 = data_021040ac.b88 == 0 ? -1 : 0x23280;
        data_021040ac.bc4[0] = 0;
        data_021040ac.bc4[1] = 0;
        data_021040ac.bbc[0] = 0;
        data_021040ac.bbc[1] = 0;
        data_021040ac.c48 = 2;
        data_02104c78[me] = data_02104f4c.a3c;
        func_020aadf8(data_02104c7a[me], data_02105989);
        func_02012454(me, data_02105a4c);
        if (func_02046ac4() != 0) {
            func_ov004_021d62b8(0);
        }
    }
    if (func_02046ae0() < 2) {
        *(int *)(self + 0x30) = 0x27;
        *(int *)(self + 0x38) = 1;
        *(int *)(self + 0x3c) = 0;
        return;
    }
    if (data_ov004_0220b500.head.f78 == 0) return;
    func_ov004_021d3a58((int *)self, 0x25, 0x78);
}
