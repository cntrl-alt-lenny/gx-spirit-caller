#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Ov002SelfBitKind {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short _pad1 : 5;
    unsigned short kind : 6;
    unsigned short _pad2 : 4;
};

struct Ov002F14Id {
    unsigned int id9 : 9;
};

extern char gOv002_Battle[];
extern char data_ov002_022cd34c[];

extern int Ov002_FindCard(int copy);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Card_GetAttack(int id);
extern int Ov002_DealEffectDamage(void *card, int side, int amount);

int Ov002_ResolveDealRecordedAttackDamage(struct Ov002SelfBitKind *self) {
    int result;
    int rec;

    if (self->kind != 0x16) {
        goto end;
    }

    {
        int match;
        if (*(int *)(gOv002_Battle + 0x38)
            == ((struct Ov002F14Id *)((char *)self + 0x14))->id9) {
            match = 1;
        } else {
            match = 0;
        }
        rec = *(int *)(data_ov002_022cd34c + match * 0x38);
        result = Ov002_FindCard(rec);
    }

    {
        unsigned short u = (unsigned short)result;
        unsigned int byte1 = (unsigned char)(u >> 8);
        int r0;

        if (byte1 <= 4) {
            r0 = Ov002_GetSlotAttack((unsigned char)result, byte1);
        } else {
            Ov002CardRecord *slot = &data_ov002_022cf08c.records[rec];
            r0 = Card_GetAttack(slot->id);
        }
        Ov002_DealEffectDamage(self, 1 - self->b0, r0);
    }

end:
    return 0;
}
