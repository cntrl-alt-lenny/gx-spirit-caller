#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_leave_field.h"

/* Requests destruction of the face-up monsters opposite the target whose DEF is not above the
 * target's ATK. */
int Ov002_ResolveMakiu(Ov002Effect *effect) {
    int target;
    int player, slot, attack, i, slotMask;
    Ov002Slot *card;
    char *cursor;
    int bit, other;

    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    }
    if (Ov002_IsTargetStillThere(effect, 0, &target)) {
        player = (u8)target;
        slot = (u8)((u16)target >> 8);
        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            attack = Ov002_GetSlotAttack(player, slot);
            other = 1 - player;
            slotMask = 0;
            cursor = ROW_BYTES(other);
            card = &CURSOR_SLOT(cursor);
            bit = other * 16;
            for (i = 0; i < MONSTER_SLOTS; i++, card++, cursor += sizeof(Ov002Slot), bit++) {
                if (card->card.id && CURSOR_SLOT(cursor).faceUp) {
                    if (Ov002_GetSlotDefense(other, i) <= attack) {
                        slotMask |= 1 << bit;
                    }
                }
            }
            Ov002_DestroySlots(effect, slotMask);
        }
    }
    return 0;
}
