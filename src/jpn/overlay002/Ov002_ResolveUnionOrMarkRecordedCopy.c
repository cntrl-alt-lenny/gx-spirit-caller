#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_resolve_summon.h"

/* Option 2 tributed the Union monster and recorded the copy it was equipped to, see
 * Ov002_StartChooseEffectAndPayCost. That monster gets the effect if it is still face-up. */
int Ov002_ResolveUnionOrMarkRecordedCopy(Ov002Effect *effect, Ov002Effect *previous) {
    int location;
    u32 slot;
    int player;

    switch (effect->targets[2]) {
    case 2:
        location = Ov002_FindCard(effect->targets[3]);
        slot = ((u16)location >> 8) & 0xff;
        if (slot <= LAST_MONSTER_SLOT) {
            player = location & 0xff;
            if (SLOT(player, slot).faceUp != 0) {
                Ov002_QueueAddSlotEffect(player, slot, effect->id, 2, 0);
            }
        }
        return 0;
    default:
        return Ov002_ResolveUnionEquipOrSummon(effect, previous);
    }
}
