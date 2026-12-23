extern void *func_0201cfdc(void);
extern void func_0201d028(void);
extern void func_0201d0e0(void);
extern void func_02020cac(void *src, int flag);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern char *func_020aad04(char *dst, const char *src);
extern char data_ov004_0220b2a0[];
typedef struct { unsigned char pad[0xa3c]; unsigned char flag:3; unsigned char rest:5; unsigned char pad2[0x27]; int value; } Input;
extern char data_02104e6c[];
typedef struct { char pad[0xbcc]; signed char value; } Output;
extern Output data_02103fcc;
extern char data_02104b9a[];
extern char data_021058a9[];
void func_ov004_021cbf34(void) {
    struct { int type; int value; unsigned char flag; char name[23]; } request;

    char *b = data_ov004_0220b2a0;
    if ((int)func_0201cfdc() == 4) {
        func_0201d028();
        *(int *)(b + 0x54) = 1;
    } else {
        request.type = 6;
        data_02103fcc.value = ((Input *)data_02104e6c)->flag;
        request.flag = data_02103fcc.value;
        func_020aad04(data_02104b9a, data_021058a9);
        func_020aad04(request.name, data_02104b9a);
        request.value = ((Input *)data_02104e6c)->value;
        func_02020cac(&request, 1);
        func_0201d0e0();
        *(int *)(b + 0x74) = 0;
        *(int *)(b + 0x7c) = 0;
        *(int *)(b + 0x78) = 0;
        *(int *)(b + 0x54) = 2;
    }

    func_020371b8(0x3a, -1, 0, 1);
}
