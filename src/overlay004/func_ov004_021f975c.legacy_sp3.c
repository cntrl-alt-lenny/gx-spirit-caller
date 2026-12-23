typedef struct {
    void *obj[5];
    int unk14;
} Ov004Menu;

typedef struct {
    unsigned short x;
    unsigned short y;
} Ov004Pos;

extern Ov004Menu *data_ov004_02293c3c;
extern unsigned char data_ov004_022098dc[][5];
extern unsigned char data_ov004_022098ec[][5];
extern Ov004Pos data_ov004_022098fc[];

extern void *func_ov004_021ff97c(unsigned long size, int align);
extern void *func_ov004_021fe7a8(int a, int b, int c);
extern void func_ov004_021fe1b0(void *obj, int index, int prio);
extern void func_ov004_021fe224(void *obj, int index, int x, int y);
extern void func_ov004_021fe330(void *obj, int index, int a, int b);
extern void func_ov004_021f9678(void);
extern int func_ov004_02200b60(int a, void (*func)(void), int c, int d);
extern void func_ov004_021f8d20(int a);
extern void func_ov004_021f8be8(int a);

void func_ov004_021f975c(int type) {
    int i;

    data_ov004_02293c3c = func_ov004_021ff97c(0x1c, 4);
    for (i = 0; i < 5; i++) {
        data_ov004_02293c3c->obj[i] = func_ov004_021fe7a8(1, data_ov004_022098dc[type][i], 1);
        func_ov004_021fe1b0(data_ov004_02293c3c->obj[i], -1, 0);
        func_ov004_021fe224(data_ov004_02293c3c->obj[i], -1, -0x2a, data_ov004_022098fc[i].y);
        func_ov004_021fe330(data_ov004_02293c3c->obj[i], -1, 0, data_ov004_022098ec[type][i]);
    }
    data_ov004_02293c3c->unk14 = func_ov004_02200b60(0, func_ov004_021f9678, 0, 0x78);
    func_ov004_021f8d20(type);
    func_ov004_021f8be8(0xd);
}
