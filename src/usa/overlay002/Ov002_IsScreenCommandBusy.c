extern int func_ov002_022a1760(int *p);
extern int func_ov002_022a3808(int *p);
extern int func_ov002_022a6b88(char *self);
extern int func_ov002_022a6be0(char *self);
extern int func_ov002_022b37cc(void *arg0);
extern char data_ov002_022d1330[];
extern char data_ov002_022d1a9c[];
extern unsigned short data_ov002_022d19bc;
extern int data_ov002_022d10dc[];
extern char data_ov002_022d1a18[];
extern int data_ov002_022d1320[];

int Ov002_IsScreenCommandBusy(int arg) {
    switch (arg) {
    case 0: case 18: case 21: case 25:
        return func_ov002_022a6be0(data_ov002_022d1330);
    case 16:
        return func_ov002_022a6be0(data_ov002_022d1330) || *(int *)(data_ov002_022d1a9c + 0xc54) == 0x15;
    case 3:
        return data_ov002_022d19bc;
    case 49: case 50:
        return func_ov002_022a1760(data_ov002_022d10dc);
    case 13: case 14:
        return func_ov002_022b37cc(data_ov002_022d1a18);
    case 4: case 5:
        return func_ov002_022a3808(data_ov002_022d1320) || func_ov002_022b37cc(data_ov002_022d1a18);
    case 1:
        return func_ov002_022a3808(data_ov002_022d1320) || *(int *)(data_ov002_022d1a9c + 0xc54) == 0x1a;
    case 2:
        return func_ov002_022b37cc(data_ov002_022d1a18) || *(int *)(data_ov002_022d1a9c + 0xc54) == 0x1b;
    case 32:
        return func_ov002_022a3808(data_ov002_022d1320) || *(int *)(data_ov002_022d1a9c + 0xc54) == 5;
    case 29:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0xa;
    case 30:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 3;
    case 28:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 4;
    case 34:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 6;
    case 33:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 8;
    case 31:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 9;
    case 26:
        return func_ov002_022a6be0(data_ov002_022d1330) || *(int *)(data_ov002_022d1a9c + 0xc54) == 0xb;
    case 24:
        return func_ov002_022a6be0(data_ov002_022d1330) || *(int *)(data_ov002_022d1a9c + 0xc54) == 0xc;
    case 35:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0xe;
    case 37:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0xd;
    case 19:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0x14;
    case 39:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0x16;
    case 12:
        return func_ov002_022a3808(data_ov002_022d1320) || *(int *)(data_ov002_022d1a9c + 0xc54) == 2;
    case 51: case 52:
        return func_ov002_022a3808(data_ov002_022d1320) || *(int *)(data_ov002_022d1a9c + 0xc54) == 1;
    case 53:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0x10;
    case 48: case 61:
        return func_ov002_022a3808(data_ov002_022d1320);
    case 55:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0x18;
    case 56:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0x17;
    case 57:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0x19;
    case 58:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0x11;
    case 59:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0x12;
    case 60:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0x13;
    case 6:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 0xf;
    case 47:
        return func_ov002_022a3808(data_ov002_022d1320) || func_ov002_022a6b88(data_ov002_022d1330);
    case 42: case 45:
        return *(int *)(data_ov002_022d1a9c + 0xc54) == 7;
    default:
        return func_ov002_022a6b88(data_ov002_022d1330);
    }
}
