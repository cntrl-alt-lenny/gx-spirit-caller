/* Ov002_ResolveSpatialCollapse: switch on data_ov002_022ce288.f_5a8 (state 0x78-0x80).
 * Body order follows ADDRESS order per C-44, not ascending case value:
 * case 0x80 first (.L_48), then 0x7f (.L_5c), 0x7e (.L_9c), 0x7d (.L_104),
 * 0x78 (.L_124), then 0x79-0x7c share the default body (.L_148).
 */
#include "game/ov002_duel.h"

typedef struct {
    unsigned short f_0;
    unsigned short f_2;
} Self;

struct CE288 {
    char pad[0x5a8];
    int f_5a8;
    int f_5ac;
};

extern struct CE288 data_ov002_022ce288;

extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void Ov002_RequestCardPrompt(int player, unsigned short effectId);
extern void Ov002_RequestChooseEffectTarget(int player, unsigned short effectId,
        unsigned short value);
extern int Ov002_SendSlotToGrave(Self *self, int a, int b);
extern int Ov002_FitsSlotOtherOwnAffectedCard(void *self, int player, int slot);

int Ov002_ResolveSpatialCollapse(Self *self) {
    int state = data_ov002_022ce288.f_5a8;
    int f5ac = data_ov002_022ce288.f_5ac;

    switch (state) {
    case 0x80: {
        data_ov002_022ce288.f_5ac = data_ov002_022cf16c.turnPlayer;
        return 0x7f;
    }
    case 0x7f: {
        int r = Ov002_CountFieldCardsIncludingBattle(f5ac);
        if (r <= 5) return 0x78;
        r = Ov002_CountSlotsWhere(self, Ov002_FitsSlotOtherOwnAffectedCard);
        if (r == 0) return 0x78;
        Ov002_RequestCardPrompt(f5ac, self->f_0);
        return 0x7e;
    }
    case 0x7e: {
        int r;
        unsigned short packed;
        r = Ov002_CountFieldCardsIncludingBattle(f5ac);
        if (r <= 5) return 0x78;
        r = Ov002_CountSlotsWhere(self, Ov002_FitsSlotOtherOwnAffectedCard);
        if (r == 0) return 0x78;
        packed = (unsigned char)(((unsigned)(self->f_2 << 0x1f) >> 0x1f)) |
                 ((unsigned char)(((unsigned)(self->f_2 << 0x1a) >> 0x1b)) << 8);
        Ov002_RequestChooseEffectTarget(f5ac, self->f_0, packed);
        return 0x7d;
    }
    case 0x7d: {
        unsigned short v = data_ov002_022cf16c.replyValues[0];
        int b = (v >> 8) & 0xff;
        Ov002_SendSlotToGrave(self, f5ac, b);
        return 0x7e;
    }
    case 0x78:
        if (f5ac != data_ov002_022cf16c.turnPlayer) {
            return 0;
        }
        data_ov002_022ce288.f_5ac = f5ac ^ 1;
        return 0x7f;
    case 0x79:
    case 0x7a:
    case 0x7b:
    case 0x7c:
    default:
        return 0;
    }
}
