extern char data_ov004_0220b2a0[];
typedef struct { char pad[0xba4]; int value; int value2; char pad2[0x20]; unsigned char a; unsigned char b; } State;
extern State data_02103fcc;
extern char data_02104bb4[];
extern char data_02104b9a[];
extern char data_ov004_02291388[];
extern int func_0201cb84(int, void *);
extern void func_02094688(const void *, void *, unsigned int);
extern char *func_020aad04(char *, const char *);
extern int func_02007218(void);
extern void func_ov004_021d8be4(void *rec);
int func_ov004_021cd844(void) {
    unsigned short packet[256];
    char *b = data_ov004_0220b2a0;
    if (func_0201cb84(2, packet) == 0) return 0;
    switch (packet[0]) {
    case 0:
        func_02094688(packet + 1, b + 0x3cd4, 0x54);
        data_02103fcc.value = *(unsigned short *)(b + 0x3d14);
        data_02103fcc.b = *(unsigned char *)(b + 0x3ce4);
        data_02103fcc.value2 = *(int *)(b + 0x3d18);
        func_020aad04(data_02104bb4, b + 0x3ce5);
        *(int *)(b + 0x3ce0) = func_02007218();
        *(int *)(data_ov004_0220b2a0 + 0x74) = 1;
        break;
    case 1:
        if (*(int *)(data_ov004_0220b2a0 + 0x44) != 0) {
            *(int *)(data_ov004_0220b2a0 + 0x78) = packet[1];
            data_02103fcc.value = packet[2];
        } else {
            func_02094688(packet + 1, b + 0x3cd4, 0x54);
            data_02103fcc.value = *(unsigned short *)(b + 0x3d14);
            data_02103fcc.a = *(unsigned char *)(b + 0x3ce4);
            data_02103fcc.value2 = *(int *)(b + 0x3d18);
            func_020aad04(data_02104b9a, b + 0x3ce5);
            *(int *)(b + 0x3ce0) = func_02007218();
            *(int *)(b + 0x3cd0) = 1;
            *(int *)(data_ov004_0220b2a0 + 0x78) = 1;
        }
        func_ov004_021d8be4(data_ov004_02291388);
        break;
    case 0x13:
        *(int *)(data_ov004_0220b2a0 + 0x78) = 2;
        break;
    }
    return 1;
}


