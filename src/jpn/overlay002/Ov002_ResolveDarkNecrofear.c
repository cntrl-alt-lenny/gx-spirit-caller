#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindFreeSpellZone(int player);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer,
        int slot, int faceUp, int battlePosition);
extern void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget); /* kind 10 */
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern void Ov002_RequestChangeControl(int player, int slot);

/* Moves this card from the Graveyard to a back-row zone, links it to the opposing face-up target
 * and asks for control of that monster if nothing prevents it. */
int Ov002_ResolveDarkNecrofear(Ov002Effect *effect) {
    int targetPlayer, targetSlot, zone;
    int target;

    if (Ov002_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    if (Ov002_FindFreeSpellZone(effect->player) == -1) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        target = Ov002_GetTargetSlot(effect, 0);
        targetPlayer = (u8)target;
        targetSlot = (u8)((u16)target >> 8);
        if (targetPlayer != effect->player && SLOT(targetPlayer, targetSlot).card.id != 0 &&
                SLOT(targetPlayer, targetSlot).faceUp != 0) {
            zone = Ov002_FindFreeSpellZone(effect->player);
            Ov002_QueueMoveCopyToSlot(effect->player, GRAVE, effect->copy, effect->player, zone, 1,
                    0);
            Ov002_QueueEquipLink(effect->player, (u16)((u8)effect->player | ((u8)zone << 8)),
                    (u16)((u8)targetPlayer | ((u8)targetSlot << 8)));
            if (targetPlayer != effect->player &&
                    Ov002_IsUnaffectedBySpell(targetPlayer, targetSlot,
                            targetPlayer != effect->player) == 0 &&
                    Ov002_CanChangeControl(targetPlayer, targetSlot, effect->id) != 0) {
                Ov002_RequestChangeControl(targetPlayer, targetSlot);
            }
        }
    }
    return 0;
}
