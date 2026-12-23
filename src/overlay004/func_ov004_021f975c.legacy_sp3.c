#include "ov004_wifi.h"

typedef struct {
    unsigned short x;
    unsigned short y;
} Ov004Pos;

extern unsigned char data_ov004_022098dc[][5];
extern unsigned char data_ov004_022098ec[][5];
extern Ov004Pos data_ov004_022098fc[];

void func_ov004_021f975c(int type) {
    int i;

    data_ov004_02293c3c = func_ov004_021ff97c(0x1c, 4);
    for (i = 0; i < 5; i++) {
        data_ov004_02293c3c->sprites[i] = func_ov004_021fe7a8(1, data_ov004_022098dc[type][i], 1);
        func_ov004_021fe1b0(data_ov004_02293c3c->sprites[i], -1, 0);
        func_ov004_021fe224(data_ov004_02293c3c->sprites[i], -1, -0x2a, data_ov004_022098fc[i].y);
        func_ov004_021fe330(data_ov004_02293c3c->sprites[i], -1, 0, data_ov004_022098ec[type][i]);
    }
    data_ov004_02293c3c->task = func_ov004_02200b60(0, func_ov004_021f9678, 0, 0x78);
    func_ov004_021f8d20(type);
    func_ov004_021f8be8(0xd);
}
