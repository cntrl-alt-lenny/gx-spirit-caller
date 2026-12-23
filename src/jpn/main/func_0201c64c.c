extern char *GetSystemWork(void);
extern void func_02013a30(void);
/* This caller consumes the thunk return and passes fewer arguments than its C definition. */
extern int func_020189f8();
extern void func_02018b00(int value);
extern int func_020193f8(int id);
extern unsigned int func_020195b8(void);
extern int func_02019630(void);
extern void func_02019648(int value);
extern int func_0201967c(int n);
extern int func_020196a4(void);
extern int func_0201bb64(void);
extern int func_0201bbfc(int flags, int sub);
extern void func_0201bd9c(char *self);
extern void func_0201bf74(void);
extern void func_0201c168(void);
extern void func_0201c254(char *self);
/* The original caller passes an ID although the current C callee ignores it. */
extern int func_0201c444(int id);
extern void func_0201c50c(void);
extern void func_0201c560(int id);
extern void func_0201c5f8(int a);
extern void func_ov000_021b12cc(char *data);
extern char data_020c5cb0[];
extern char data_02104e6c[];
#define W(o) (*(unsigned int *)(s + o))
typedef struct { unsigned int id:8; unsigned int rest:24; } Id;
#define ID (((Id *)(s + 0x824))->id)
char *func_0201c64c(void) {
    char *s = GetSystemWork();
    int saved;
    W(0x8e8) &= ~0x80000;
    W(0x8e8) &= ~0x100000;
    switch (W(0x918)) {
    case 3:
        if (W(0x820) & 0x10000) func_0201bbfc(0x10000, 1);
        W(0x814) = 0;
        W(0x918) = 0;
        W(0x820) = 0;
        break;
    case 4:
        if (W(0x820) & 0x8000) {
            func_0201bbfc(0x8000, 1);
            W(0x918) = 0;
            W(0x820) = 0;
        } else if (W(0x820) & 0x20000) {
            func_0201bbfc(0x20000, 1);
            W(0x918) = 3;
            W(0x820) = 0x10000;
        }
        W(0x814) = 0;
        break;
    case 1:
        if (*(int *)(data_02104e6c + 0x938) == 1) {
            W(0x918) = 2;
            W(0x814) = 1;
        } else {
            W(0x814) = 0;
            W(0x918) = 0;
            func_02019648(0);
        }
        W(0x810) = 0;
        break;
    case 2:
        saved = func_020195b8();
        func_0201c444(ID);
        func_0201c560(ID);
        func_0201c50c();
        func_0201c5f8(ID);
        func_0201c254(s + 0x810);
        W(0x814) = 0;
        W(0x918) = 0;
        W(0x820) = 0;
        if (func_020193f8(ID)) W(0x8e8) |= 0x100000;
        else W(0x8e8) |= 0x80000;
        func_02019648(0);
        if (saved == 1 && func_020196a4()) func_02018b00(7);
        break;
    default:
        func_02013a30();
        if (W(0x820) == 0 && W(0x818) == 0) func_0201bd9c(s + 0x810);
        W(0x828) &= ~0x2000000;
        if (W(0x818) != 0) {
            func_0201c168();
            W(0x820) = 0;
            W(0x818) = 0;
            W(0x828) |= 0x2000000;
            func_02019648(0);
        } else {
            saved = func_020189f8();
            if (func_0201967c(saved) && func_02019630() != 0x65) {
                func_0201bf74();
            } else if (W(0x820) & 0x2000) {
                func_0201bb64();
                W(0x820) = 0;
            } else if (W(0x820) & 0x4000) {
                func_0201bbfc(0x4000, 0);
                W(0x820) = 0;
            } else if (W(0x820) & 0x8000) {
                func_0201bbfc(0x8000, 0);
            } else if (W(0x820) & 0x10000) {
                func_0201bbfc(0x10000, 0);
            } else if (W(0x820) & 0x20000) {
                func_0201bbfc(0x20000, 0);
            } else {
                W(0x820) = 0;
                W(0x818) = 0;
                func_ov000_021b12cc(data_020c5cb0);
            }
            if (func_020193f8(saved)) W(0x8e8) |= 0x100000;
            else W(0x8e8) |= 0x80000;
            func_02019648(0);
        }
        W(0x81c) &= ~0xf;
        W(0x828) &= ~0x1000000;
        break;
    }
    return s + 0x810;
}

