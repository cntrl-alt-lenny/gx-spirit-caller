extern char *GetSystemWork(void);
extern void func_02013a64(void);
/* This caller consumes the thunk return and passes fewer arguments than its C definition. */
extern int func_02018a2c();
extern void func_02018b34(int value);
extern int func_0201942c(int id);
extern unsigned int func_020195ec(void);
extern int func_02019664(void);
extern void func_0201967c(int value);
extern int func_020196b0(int n);
extern int func_020196d8(void);
extern int func_0201bba4(void);
extern int func_0201bc3c(int flags, int sub);
extern void func_0201bddc(char *self);
extern void func_0201bfb4(void);
extern void func_0201c1bc(void);
extern void func_0201c2a8(char *self);
/* The original caller passes an ID although the current C callee ignores it. */
extern int func_0201c498(int id);
extern void func_0201c560(void);
extern void func_0201c5b4(int id);
extern void func_0201c64c(int a);
/* Destination decoded from the unrelocated branch in the original. */
extern void func_ov000_021b13b8(char *data);
extern char data_020c5d90[];
extern char data_02104f4c[];
#define W(o) (*(unsigned int *)(s + o))
typedef struct { unsigned int id:8; unsigned int rest:24; } Id;
#define ID (((Id *)(s + 0x824))->id)
char *func_0201c6a0(void) {
    char *s = GetSystemWork();
    int saved;
    W(0x8e8) &= ~0x80000;
    W(0x8e8) &= ~0x100000;
    switch (W(0x918)) {
    case 3:
        if (W(0x820) & 0x10000) func_0201bc3c(0x10000, 1);
        W(0x814) = 0;
        W(0x918) = 0;
        W(0x820) = 0;
        break;
    case 4:
        if (W(0x820) & 0x8000) {
            func_0201bc3c(0x8000, 1);
            W(0x918) = 0;
            W(0x820) = 0;
        } else if (W(0x820) & 0x20000) {
            func_0201bc3c(0x20000, 1);
            W(0x918) = 3;
            W(0x820) = 0x10000;
        }
        W(0x814) = 0;
        break;
    case 1:
        if (*(int *)(data_02104f4c + 0x938) == 1) {
            W(0x918) = 2;
            W(0x814) = 1;
        } else {
            W(0x814) = 0;
            W(0x918) = 0;
            func_0201967c(0);
        }
        W(0x810) = 0;
        break;
    case 2:
        saved = func_020195ec();
        func_0201c498(ID);
        func_0201c5b4(ID);
        func_0201c560();
        func_0201c64c(ID);
        func_0201c2a8(s + 0x810);
        W(0x814) = 0;
        W(0x918) = 0;
        W(0x820) = 0;
        if (func_0201942c(ID)) W(0x8e8) |= 0x100000;
        else W(0x8e8) |= 0x80000;
        func_0201967c(0);
        if (saved == 1 && func_020196d8()) func_02018b34(7);
        break;
    default:
        func_02013a64();
        if (W(0x820) == 0 && W(0x818) == 0) func_0201bddc(s + 0x810);
        W(0x828) &= ~0x2000000;
        if (W(0x818) != 0) {
            func_0201c1bc();
            W(0x820) = 0;
            W(0x818) = 0;
            W(0x828) |= 0x2000000;
            func_0201967c(0);
        } else {
            saved = func_02018a2c();
            if (func_020196b0(saved) && func_02019664() != 0x65) {
                func_0201bfb4();
            } else if (W(0x820) & 0x2000) {
                func_0201bba4();
                W(0x820) = 0;
            } else if (W(0x820) & 0x4000) {
                func_0201bc3c(0x4000, 0);
                W(0x820) = 0;
            } else if (W(0x820) & 0x8000) {
                func_0201bc3c(0x8000, 0);
            } else if (W(0x820) & 0x10000) {
                func_0201bc3c(0x10000, 0);
            } else if (W(0x820) & 0x20000) {
                func_0201bc3c(0x20000, 0);
            } else {
                W(0x820) = 0;
                W(0x818) = 0;
                func_ov000_021b13b8(data_020c5d90);
            }
            if (func_0201942c(saved)) W(0x8e8) |= 0x100000;
            else W(0x8e8) |= 0x80000;
            func_0201967c(0);
        }
        W(0x81c) &= ~0xf;
        W(0x828) &= ~0x1000000;
        break;
    }
    return s + 0x810;
}

