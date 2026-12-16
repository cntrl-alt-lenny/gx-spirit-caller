extern void *func_0201d030(void);
extern void func_0201d07c(void);
extern void func_0201d134(void);
extern void func_02020d00(void *src, int flag);
extern int func_02037208(int a0, int r1, int r2, int r3);
extern char *func_020aadf8(char *dst, const char *src);
extern char data_ov004_0220b500[];
typedef struct { unsigned char pad[0xa3c]; unsigned char flag:3; unsigned char rest:5; unsigned char pad2[0x27]; int value; } Input;
extern char data_02104f4c[];
typedef struct { char pad[0xbcc]; signed char value; } Output;
extern Output data_021040ac;
extern char data_02104c7a[];
extern char data_02105989[];
void func_ov004_021cc014(void) {
    struct { int type; int value; unsigned char flag; char name[23]; } request;

    char *b = data_ov004_0220b500;
    if ((int)func_0201d030() == 4) {
        func_0201d07c();
        *(int *)(b + 0x54) = 1;
    } else {
        request.type = 6;
        data_021040ac.value = ((Input *)data_02104f4c)->flag;
        request.flag = data_021040ac.value;
        func_020aadf8(data_02104c7a, data_02105989);
        func_020aadf8(request.name, data_02104c7a);
        request.value = ((Input *)data_02104f4c)->value;
        func_02020d00(&request, 1);
        func_0201d134();
        *(int *)(b + 0x74) = 0;
        *(int *)(b + 0x7c) = 0;
        *(int *)(b + 0x78) = 0;
        *(int *)(b + 0x54) = 2;
    }

    func_02037208(0x3a, -1, 0, 1);
}
