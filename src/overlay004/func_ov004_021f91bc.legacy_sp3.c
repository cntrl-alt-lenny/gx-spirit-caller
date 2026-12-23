typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 x;
    u16 y;
} Pos;

typedef struct {
    void *sprites[5];
} Panel;

extern Panel *data_ov004_02293c3c;
extern u8 data_ov004_022098dc[][5];
extern u8 data_ov004_022098ec[][5];
extern Pos data_ov004_022098fc[];
extern void *func_ov004_021fe478(void *sprite, int index);
extern void func_ov004_021fe828(int screen, int index, void *dest);
extern void func_ov004_021fe1b0(void *sprite, int index, int priority);
extern void func_ov004_021fe224(void *sprite, int index, int x, int y);
extern void func_ov004_021fe330(void *sprite, int index, int mode, int palette);
extern void func_ov004_021f8d20(int page);

void func_ov004_021f91bc(int page) {
    int i;

    for (i = 0; i < 5; i += 2) {
        func_ov004_021fe828(1, data_ov004_022098dc[page][i], func_ov004_021fe478(data_ov004_02293c3c->sprites[i], 0));
        func_ov004_021fe1b0(data_ov004_02293c3c->sprites[i], -1, 0);
        func_ov004_021fe224(data_ov004_02293c3c->sprites[i], -1, data_ov004_022098fc[i].x, data_ov004_022098fc[i].y);
        func_ov004_021fe330(data_ov004_02293c3c->sprites[i], -1, 0, data_ov004_022098ec[page][i]);
    }
    func_ov004_021f8d20(page);
}
