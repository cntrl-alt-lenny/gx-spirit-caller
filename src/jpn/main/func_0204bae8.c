#include "../game/match_record.h"

extern int func_02052974(int kind, int id, int data, int size);
extern long long OS_GetTick(void);

typedef struct {
    unsigned char pad0[0xd];
    unsigned char count;
    unsigned char pad1[0x19a];
    unsigned short value;
    unsigned char pad2[0x2e];
    int timeLo;
    int timeHi;
    unsigned char pad3[0xe8];
    unsigned char ids[256];
} State;

void func_0204bae8(int id, int kind) {
    unsigned char data[8];
    unsigned char i;
    State *p;
    long long time;
    switch (kind) {
    case 2:
        if (id == DwcMatch_GetWork()->unk2c8[DwcMatch_GetWork()->count]) data[0] = 1; else data[0] = 0;
        for (i = 1; i <= DwcMatch_GetWork()->count; i++) {
            if (id == DwcMatch_GetWork()->unk2c8[i]) {
                data[1] = i;
                data[2] = id;
                break;
            }
        }
        break;
    case 3:
        data[0] = DwcMatch_GetWork()->unk1a8;
        data[1] = DwcMatch_GetWork()->unk1a8 >> 8;
        break;
    }
    func_02052974(kind, id, (int)data, 4);
    p = (State *)DwcMatch_GetWork();
    time = OS_GetTick();
    p->timeLo = (int)time;
    p->timeHi = (int)(time >> 32);
}
