#include "../game/ov002_duel.h"

struct F_bits {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F_Self {
    unsigned short f0;
    struct F_bits f2;
};
struct ce288 {
    char pad[0x5a8];
    int state;
};

extern struct ce288 data_ov002_022ce1a8;

extern int Ov002_CanActivateEffect(struct F_Self *effect, int context);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
extern int Ov002_ReturnSlotToHand(struct F_Self *self, int a, int b);

int Ov002_ResolveSpiritsInvitation(struct F_Self *self, int unused) {
    unsigned short v;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CanActivateEffect(self, unused) != 0)
            return 0x7f;
        return 0;
    case 0x7f:
        Ov002_RequestChooseEffectTarget(1 - self->f2.bit0, self->f0, 0);
        return 0x7e;
    case 0x7e: {
        v = data_ov002_022cf08c.replyValues[0];
        Ov002_ReturnSlotToHand(self, v & 0xff, (v >> 8) & 0xff);
        return 0;
    }
    }
    return 0;
}
