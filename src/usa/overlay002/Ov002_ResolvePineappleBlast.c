#include "../game/ov002_chain.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_request.h"
#include "../game/ov002_target_monster.h"

int Ov002_ResolvePineappleBlast(Ov002Effect *effect) {
    int count = Ov002_CountMonsters(1 - effect->player);
    if (count <= Ov002_CountMonsters(effect->player)) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case 0x80:
        return 0x7f;
    case 0x7f:
        if (Ov002_CountSlotsWhere(effect,
                (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingMonsters) == 0) {
            return 0;
        }
        Ov002_RequestChooseEffectTarget(1 - effect->player, effect->id, 0);
        return 0x7e;
    case 0x7e: {
        int target = DUEL.replyValues[0];
        Ov002_DestroySlot(effect, target & 0xff, (target >> 8) & 0xff);
        return 0x7f;
    }
    default:
        return 0;
    }
}
