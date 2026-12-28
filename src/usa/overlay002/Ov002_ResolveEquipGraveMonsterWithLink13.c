#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer,
        int slot, int faceUp, int battlePosition);
extern void Ov002_QueueLinkSlots(int player, u16 source, u16 target, int kind);

/* Puts the target from the player's graveyard into the back row, linked to the effect's card. */
int Ov002_ResolveEquipGraveMonsterWithLink13(Ov002Effect *effect) {
    Ov002CardWord *card = &SLOT(effect->player, effect->slot).card;
    int copy, graveIndex, freeSlot;

    if (effect->copy != COPY_AT(card)) {
        return 0;
    }
    if (SLOT(effect->player, effect->slot).faceUp == 0) {
        return 0;
    }
    if (effect->choiceCount != 0) {
        copy = Ov002_GetTargetCopy(effect, 0);
        graveIndex = Ov002_FindInGrave(effect->player, copy);
        freeSlot = Ov002_FindFreeSpellZone(effect->player);
        if (freeSlot < 0) {
            return 0;
        }
        if (graveIndex < 0) {
            return 0;
        }
        Ov002_QueueMoveCopyToSlot(effect->player, GRAVE, copy, effect->player, freeSlot, 1, 0);
        Ov002_QueueLinkSlots(effect->player, (u16)((u8)effect->player | ((u8)freeSlot << 8)),
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), CAPTURE_LINK);
    }
    return 0;
}
