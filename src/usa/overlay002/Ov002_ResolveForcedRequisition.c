#include "../game/ov002_duel.h"

struct Input {
    unsigned short value;
    unsigned short side : 1;
    unsigned short field : 5;
    unsigned short rest : 10;
};
extern unsigned char data_ov002_022ce1a8[];

extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);
int Ov002_ResolveForcedRequisition(struct Input *p) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        Ov002_QueueSetSlotFlag(p->side, p->field, 5, 0);
        return 0x7f;
    case 0x7f: {
        unsigned int limit;
        unsigned int value;
        int other;
        other = 1 - p->side;

        limit = data_ov002_022cf08c.players[other & 1].handCount;
        value = data_ov002_022cf08c.players[p->side & 1].slots[p->field].counter + 1;

        Ov002_RequestDiscard(other, value < limit ? value : limit, 0, 1);
        return 0;
    }
    default: return 0;
    }
}
