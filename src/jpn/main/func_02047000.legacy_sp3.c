struct State {
    char pad0[0x24];
    int state;
    char pad1[6];
    unsigned short text[26];
    char pad2[6];
    void *field68;
    int field6c;
    int field70;
    int field74;
};
extern struct State *data_0219da0c;
extern int func_02045230(void);
extern int func_020455d0(void);
extern int func_0204591c(unsigned short *arr);
extern void func_0204664c(int arg);
extern void func_02048040(int a, int b);
extern void func_020538f8(void *a);
extern void func_02094398();
extern void func_020943b0();

int func_02047000(unsigned short *text, int unused, int a, int b)
{
    unsigned int len;
    if (text == 0) return 0;
    if (func_02045230() != 0 || data_0219da0c->state != 0) return 0;
    data_0219da0c->field70 = a;
    data_0219da0c->field74 = b;
    if (text == 0 || *text == 0) {
        len = 0;
    } else {
        func_02094398(0, data_0219da0c->text, 0x34);
        if ((unsigned int)func_0204591c(text) > 25) len = 25;
        else len = func_0204591c(text);
        func_020943b0(text, data_0219da0c->text, len * 2);
    }
    data_0219da0c->text[len] = 0;
    if (func_020455d0() != 4) {
        func_02048040(2, -60010);
        return 1;
    }
    func_0204664c(1);
    func_020538f8(data_0219da0c->field68);
    return 1;
}
