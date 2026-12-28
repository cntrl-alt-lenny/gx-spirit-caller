#include "../game/ov002_duel.h"

struct ce288 { char _a[1448]; int state; int cnt; };
struct arg { unsigned short a; unsigned short b0 : 1; unsigned short b1 : 15; };

extern struct ce288 gOv002_Chain;

extern unsigned Ov002_Random(unsigned int upperBound);
extern void Ov002_SendDeckCardsToGraveOrRemoveById(int player, int id, int all, int flag);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveSuccessProbability0(struct arg *p) {
    unsigned r;
    switch (gOv002_Chain.state) {
    case 0x80:
        Ov002_BeginEventGroup();
        gOv002_Chain.cnt = 0;
        return 0x7f;
    case 0x7f:
        if (gOv002_Chain.cnt++ >= 2) return 0x7e;
        r = Ov002_Random(gOv002_Duel.players[(1 - p->b0) & 1].extraCount);
        {
            int i = 1 - p->b0;
            Ov002_SendDeckCardsToGraveOrRemoveById(i, gOv002_Duel.players[i & 1].extra[r].id, 0, 1);
        }
        return 0x7f;
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
