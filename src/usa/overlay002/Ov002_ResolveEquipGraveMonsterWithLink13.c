#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer,
        int slot, int faceUp, int battlePosition);
extern void Ov002_QueueLinkSlots(int flag, int, int, int mode);

int Ov002_ResolveEquipGraveMonsterWithLink13(Ov002Effect *effect) {
    Ov002CardWord *slot = &SLOT(effect->player, effect->slot).card;
    int copy, found, dest;

    if (effect->copy != COPY_AT(slot)) {
        return 0;
    }
    if (SLOT(effect->player, effect->slot).faceUp == 0) {
        return 0;
    }
    if (effect->unk7 != 0) {
        copy = Ov002_GetTargetCopy(effect, 0);
        found = Ov002_FindInGrave(effect->player, copy);
        dest = Ov002_FindFreeSpellZone(effect->player);
        if (dest < 0) {
            return 0;
        }
        if (found < 0) {
            return 0;
        }
        Ov002_QueueMoveCopyToSlot(effect->player, GRAVE, copy, effect->player, dest, 1, 0);
        Ov002_QueueLinkSlots(effect->player, (u16)((u8)effect->player | ((u8)dest << 8)),
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), 13);
    }
    return 0;
}
