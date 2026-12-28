#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_chain.h"

extern unsigned int Card_GetIcon(int id);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_IsTrapMonster(int player, int slot);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, u16 v);
extern int Ov002_MoveSlotByEffect(Ov002Effect *effect, int player, int slot, int otherPlayer,
        int kind);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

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
                reservation = Ov002_GetSlotEffectValue(player, slot, EMBODIMENT_OF_APOPHIS);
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
                    if ((CURSOR_SLOT(cursor).flags >> 6) & 1) {
                        if (Card_GetIcon(id) == 4) {
                            Ov002_MoveSlotByEffect(&effect, player, slot, player, backSlot);
                        } else {
                            Ov002_SendSlotToGraveByCardId(player, slot, 0, 0);
                        }
                        return 1;
                    }
                } else {
                    Ov002_QueueRemoveSlotEffect(player, slot, EMBODIMENT_OF_APOPHIS, 1);
                    Ov002_QueueAddSlotEffect(player, slot, EMBODIMENT_OF_APOPHIS, 5,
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
