#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_request.h"

int Ov002_ResolveNeedleWall(Ov002Effect *effect)
{
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f: {
        u32 roll = DUEL.replyValues[0];
        if (roll == 6) {
            return 0x80;
        }
        Ov002_DestroySlot(effect, 1 - effect->player, roll - 1);
        return 0;
    }
    }
    return 0;
}
