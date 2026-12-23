extern int func_02034734(void);
extern int func_020347c0(void);
extern void *func_02005d90(int, int);
extern void func_020943b0(int unused0, int unused1, int unused2);
extern void func_ov003_021cd2e4(void *, int);
extern void func_ov003_021cd6a0(void *);
extern void func_ov003_021ce3a8(void *);
extern void func_ov003_021ceae8(void *);

typedef struct { unsigned int attr01; unsigned short attr2; } Sprite;
int func_ov003_021cbca4(void *s) {
    int attr2;
    Sprite sprite;
    if (func_02034734() != 0) {
        attr2 = func_020347c0();
        sprite.attr01 = 0x40f02000;
        sprite.attr2 = (attr2 << 1) | 0x800;
        func_020943b0((int)&sprite, (int)func_02005d90(1, 0), 6);
    }
    func_ov003_021cd2e4(s, 0);
    func_ov003_021cd2e4(s, 1);
    func_ov003_021cd6a0(s);
    func_ov003_021ce3a8(s);
    if (func_02034734() == 2) {
        func_ov003_021ceae8(s);
    }
    return 1;
}





