#include "game/ov002_turn.h"
#include "game/ov002_effects.h"
#include "game/card_ids.h"
#include "game/ov002_chain.h"
#include "game/ov002_leave_field.h"
#include "game/ov002_queue.h"
#include "game/ov002_recheck.h"
#include "game/ov002_slot_effects.h"
#include "game/ov002_slot_stats.h"

extern unsigned int Card_GetIcon(int id);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

/* Trap monsters share the Embodiment of Apophis key for a back row reservation. */
int Ov002_RecheckTrapMonsterZones(void) {
    int pass, player, slot, id, reservation, backSlot;
    Ov002CardWord *card;
    char *cursor;

    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        cursor = ROW_BYTES(player);
        card = &CURSOR_SLOT(cursor).card;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            id = card->id;
            if (Ov002_IsTrapMonster(player, slot)) {
                reservation = Ov002_GetSlotEffectValue(player, slot, EFFECT_KEY_TRAP_MONSTER_RESERVATION);
                if ((u8)reservation == player) {
                    Ov002Effect effect = {0};
                    backSlot = (u8)((u16)reservation >> 8);
                    effect.copy = (u16)(COPY_AT(card));
                    effect.player = (u16)player;
                    effect.slot = (u16)slot;
                    effect.id = id;
                    effect.category = 1;
                    if (backSlot < 0 || SLOT(player, backSlot).card.id) {
                        Ov002_DestroySlot(&effect, player, slot);
                        return 1;
                    }
                    if (CURSOR_SLOT(cursor).faceUp == 0) {
                        Ov002_MoveSlotByEffect(&effect, player, slot, player, backSlot);
                        Ov002_QueueSetSlotFlag(player, backSlot, 20, 1);
                        return 1;
                    }
                    if ((CURSOR_SLOT(cursor).flags >> SLOT_EFFECTS_DISABLED_BIT) & 1) {
                        if (Card_GetIcon(id) == 4) {
                            Ov002_MoveSlotByEffect(&effect, player, slot, player, backSlot);
                        } else {
                            Ov002_SendSlotToGraveBySourceCardId(player, slot, 0, 0);
                        }
                        return 1;
                    }
                } else {
                    Ov002_QueueRemoveSlotEffect(player, slot, EFFECT_KEY_TRAP_MONSTER_RESERVATION, 1);
                    Ov002_QueueAddSlotEffect(player, slot, EFFECT_KEY_TRAP_MONSTER_RESERVATION, 5,
                            (u16)((u8)player | ((u8)(Ov002_FindFreeSpellZone(player) < 0
                                                                ? 0
                                                                : Ov002_FindFreeSpellZone(player))
                                                       << 8)));
                }
            }
            card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot));
            cursor += sizeof(Ov002Slot);
        }
    }
    return 0;
}
