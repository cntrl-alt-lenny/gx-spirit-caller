struct FlagBits { unsigned char value:3; };
extern char data_02104e6c[];
extern char data_021058a9[];
extern char data_ov004_0220b2a0[];
extern char data_02103fcc[];
extern void *func_02032638(void);
struct Obj_02033654;
extern int func_02033604(struct Obj_02033654 *p);
extern int func_02049610(int a, int b);
extern char *func_020aad04(char *dst, const char *src);
extern void func_ov004_021c9cac(int x);
extern int func_ov004_021c9cbc(void);
extern void func_ov004_021d7b14(int arg0);
extern int func_ov004_021d7b68(void);
static inline int take_flag(char *p) {
    int result;
    if (*(int *)(p + 0x38) != 0) {
        *(int *)(p + 0x38) = 0;
        result = 1;
    } else result = 0;
    return result;
}
static inline void state(char *p, int v) {
    *(int *)(p + 0x30) = v;
    *(int *)(p + 0x38) = 1;
    *(int *)(p + 0x3c) = 0;
}
void func_ov004_021d4ac8(void *rec) {
    char *p = rec;
    char *b;
    struct { unsigned char flag; char text[23]; int value; } msg;
    if (take_flag(p)) {
        msg.flag = ((struct FlagBits *)(data_02104e6c + 0xa3c))->value;
        func_020aad04(msg.text, data_021058a9);
        msg.value = *(int *)(data_02104e6c + 0xa64);
        func_02049610((int)&msg, 0x1c);
        if (*(int *)(data_ov004_0220b2a0 + 0x48) == 0) {
            state(p, 0x1d);
            return;
        }
        if (func_ov004_021c9cbc() != 0) {
            state(p, 0x21);
            return;
        }
        if (*(int *)(data_02103fcc + 0xbac) >= 0) {
            state(p, 0x20);
            return;
        }
        func_ov004_021d7b14(1);
    }
    if (func_ov004_021d7b68() == 0) return;
    b = data_ov004_0220b2a0;
    if (*(int *)(b + 0x88) == 1) state(p, 0x1b);
    if (*(int *)(b + 0x88) == 2) {
        if (func_02033604(func_02032638()) > 0) {
            state(p, 0x1d);
            func_ov004_021c9cac(0);
        } else state(p, 0x19);
    } else if (*(int *)(b + 0x88) == 3) state(p, 0x25);
    if (*(int *)(b + 0x88) < 0) state(p, 0x24);
}


