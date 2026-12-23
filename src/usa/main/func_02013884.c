typedef unsigned short u16;
typedef struct {
    unsigned int n0, n1, n2;
    u16 a0[0x50];
    u16 a1[0xf];
    u16 a2[0x1f];
} Out;
typedef struct {
    unsigned int pad0;
    unsigned int mode:3;
    unsigned int rest:29;
    char pad8[0xaf8];
    unsigned char saved;
} State;
extern State data_02104e6c;
extern Out data_02105988;
extern char data_020c58e4[];
extern char data_0210596d[];
extern int func_0202ada4(int a0);
extern void func_0202adc8(int arg0);
extern void func_0202c01c(int unused0);
extern int func_02011b68(Out *out, int id);
extern char *func_0202c06c(int id);
extern char *func_020aad04(char *dst, const char *src);
extern void func_0202ba40(int arg0, int arg1);
extern void func_0202c158(void);
extern void func_0202aeec(void);
void func_02013884(void) {
    int buffer[15];
    unsigned int i;
    Out *out;
    func_0202ada4((int)buffer);
    func_0202adc8(data_02104e6c.mode);
    func_0202c01c(data_02104e6c.mode);
    func_02011b68(&data_02105988, (int)data_020c58e4);
    func_020aad04(data_0210596d, func_0202c06c(0x29));
    out = &data_02105988;
    data_02104e6c.saved = data_02104e6c.mode;
    for (i = 0; i < out->n0; i++) {
        func_0202ba40(out->a0[i], 1);
    }
    func_0202c158();
    func_0202aeec();
}

