typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Rec {
    u8 n;
    u8 pad1;
    u16 h2;
    int f4;
} Rec;

extern void func_02089308(void);
extern Rec *func_020890b0(int i);
extern void func_02087ef8(int i, int v);
extern void func_02087ee0(int i, int v);
extern int func_02087e4c(int i, int a, int b);

int func_0208a4fc(int arg)
{
    int i;
    Rec *r;
    int j;
    func_02089308();
    for (i = 0; i < 0x20; i++) {
        r = func_020890b0(i);
        if (r != 0) {
            func_02087ef8(i, r->n);
            func_02087ee0(i, r->h2);
            if (r->f4 != 0 && arg != 0) {
                for (j = 0; j < r->n; j++) {
                    if (func_02087e4c(i, arg, r->f4) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
