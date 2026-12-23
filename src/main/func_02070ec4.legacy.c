/* func_02070ec4: self->f28 = func_0207103c(); self->f8 = 1;
 * old = OS_DisableIrq(); self->f4 = 1; func_02091a8c(0, 1);
 * OS_RestoreIrq(old). r0 = self. */

typedef int OSIntrMode;

typedef struct Self {
    char _pad04[0x4];
    int           f4;       /* +0x4  (str) */
    unsigned char f8;       /* +0x8  (strb = 1) */
    char _pad28[0x28 - 0x9];
    int           f28;      /* +0x28 (str = call result) */
} Self;

extern OSIntrMode OS_DisableIrq(void);
extern OSIntrMode OS_RestoreIrq(OSIntrMode old);
extern int  func_0207103c(void);
extern void func_02091a8c(int a, int b);

void func_02070ec4(Self *self) {
    OSIntrMode old;
    self->f28 = func_0207103c();
    self->f8 = 1;
    old = OS_DisableIrq();
    self->f4 = 1;
    func_02091a8c(0, 1);
    OS_RestoreIrq(old);
}
