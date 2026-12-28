#include "../game/ov002_duel.h"

struct Ov002Obj {
    unsigned short f0;
    struct {
        unsigned short side : 1;
        unsigned short rest : 15;
    } f2;
    unsigned short pad4[4];
    unsigned short fc;
};

struct Ov002State {
    char pad[0x5b4];
    int step;
};

extern struct Ov002State gOv002_Chain;

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_DiscardHandCardAsCost(int side, int arg);

int Ov002_StartSerialSpell(struct Ov002Obj *a, struct Ov002Obj *b) {
    int side;
    switch (gOv002_Chain.step) {
    case 0:
        Ov002_BeginEventGroup();
        gOv002_Chain.step++;
        return 0;
    case 1:
        side = a->f2.side;
        if (gOv002_Duel.players[side & 1].handCount != 0) {
            Ov002_DiscardHandCardAsCost(side, 0);
            return 0;
        }
        Ov002_EndEventGroup();
        if (b->f0 == 0x14e0) {
            a->fc = b->fc;
        }
        gOv002_Chain.step++;
        return 0;
    default:
        return 1;
    }
}
