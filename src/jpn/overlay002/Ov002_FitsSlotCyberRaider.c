#include "../game/ov002_effect_steps.h"

extern int Ov002_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player,
        int targetSlot);
extern int Ov002_CanRetargetEquip(int player, int slot, int targetPlayer, int targetSlot);
extern int Ov002_FitsSlotCardAttachedToMonster(Ov002Effect *unusedEffect, int player, int slot);

/* A back row card attached to a monster. When targets[2] holds 2, it must also be able to move
 * from that monster to the effect's own slot. */
int Ov002_FitsSlotCyberRaider(Ov002Effect *effect, int player, int slot) {
    int monsterPlayer;
    int monsterSlot;
    Ov002Slot *monster;

    if (slot < FIRST_BACK_ROW || slot >= FIELD_SLOT) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (effect->targets[2] == 2) {
        for (monsterPlayer = 0; monsterPlayer < 2; monsterPlayer++) {
            monster = DUEL.players[monsterPlayer & 1].slots;
            for (monsterSlot = 0; monsterSlot <= LAST_MONSTER_SLOT; monsterSlot++, monster++) {
                if (monster->card.id != 0) {
                    if (Ov002_HasAttachmentFromSlot(player, slot, monsterPlayer, monsterSlot) != 0) {
                        if (monsterPlayer == effect->player && (int)effect->slot == monsterSlot) {
                        } else {
                            if (Ov002_CanRetargetEquip(player, slot, effect->player,
                                    effect->slot) != 0) {
                                return 1;
                            }
                        }
                        return 0;
                    }
                }
            }
        }
    } else {
        return Ov002_FitsSlotCardAttachedToMonster(effect, player, slot);
    }
    return 0;
}
