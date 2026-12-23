typedef struct {
    unsigned int a;
    unsigned int b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8 : 8; unsigned int : 24; };
    unsigned char _pad20[4];
    struct { unsigned int : 17; unsigned int mid4 : 4; unsigned int : 11; };
} state_t;
extern state_t data_02102bb0;
extern void func_02001cec(state_t *p, int a, int b);
extern void func_0200506c(int a0, char *a1, int a2, int a3, int a4, int a5);
extern int func_02005488(char *text, int size);
extern char *func_0202c06c(int id);
extern char *func_0208de24(void);
extern void func_02094410(int value, void *dest, int size);

void func_ov017_021b758c(char *self) {
    int x;
    int width;
    char *text;
    func_02094410(0, func_0208de24() + 0xdc0, 0x500);
    x = 0;
    func_02001cec(&data_02102bb0, 0x14, 2);
    width = 0x90 - func_02005488(func_0202c06c(*(int *)(self + 0x1d4) + 0x76c), 0xc);
    if (width >= 0x14) {
        x += 0x14;
    } else {
        x += width;
        x -= 2;
    }
    text = func_0202c06c(*(int *)(self + 0x1d4) + 0x76c);
    func_0200506c((int)&data_02102bb0, text, (int)(func_0208de24() + 0xdc0), x + 6, 1, 0xc);
}


