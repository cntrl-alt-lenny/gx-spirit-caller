#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer,
        int slot, int faceUp, int battlePosition);
extern void Ov002_QueueLinkSlots(int player, u16 source, u16 target, int kind);

int Ov002_ResolveEquipGraveTargetToSelf(Ov002Effect *effect) {
    unsigned int side = effect->player;
    unsigned int idx = effect->slot;
    unsigned int copy = effect->copy;
    Ov002Slot *p = &SLOT(side, idx);
    int targetCopy, graveIndex, dest;
    Ov002Effect equip;
    int *words;

    if (copy != COPY(p->card)) {
        return 0;
    }
    if (SLOT(side, idx).faceUp == 0) {
        return 0;
    }
    targetCopy = Ov002_GetTargetCopy(effect, 0);
    graveIndex = Ov002_FindInGrave(effect->player, targetCopy);
    dest = Ov002_FindFreeSpellZone(effect->player);
    words = (int *)&equip;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    if (dest < 0) {
        return 0;
    }
    if (graveIndex < 0) {
        return 0;
    }
    equip.player = effect->player;
    equip.slot = HAND;
    equip.category = 0;
    equip.id = DUEL.players[effect->player & 1].grave[graveIndex].id;
    equip.copy = (u16)targetCopy;
    if (Ov002_MeetsEquipRules(&equip, effect->player, effect->slot) == 1) {
        Ov002_QueueMoveCopyToSlot(effect->player, GRAVE, targetCopy, effect->player, dest, 1, 0);
        Ov002_QueueLinkSlots(effect->player, (u16)((u8)effect->player | ((u8)dest << 8)),
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), 10);
    }
    return 0;
}
