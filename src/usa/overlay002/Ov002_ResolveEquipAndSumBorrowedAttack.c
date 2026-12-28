#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

extern int Ov002_ResolveEquipTarget(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_GetSlotAttack(int player, int slot);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);

/* Tries to equip, then in any case stores on this slot the summed ATK, at most 65535, of the
 * face-up monsters that the player controls but the other player owns. */
int Ov002_ResolveEquipAndSumBorrowedAttack(Ov002Effect *effect, Ov002Effect *context) {
    int i;
    int offset;
    int total;
    total = 0;
    Ov002_ResolveEquipTarget(effect, context);
    i = total;
    offset = i;
    do {
        char *base = (char *)&DUEL + (effect->player & 1) * (int)sizeof(Ov002Player);
        Ov002CardWord *card = (Ov002CardWord *)(base + 0x30 + offset);
        if (card->id != 0 && CURSOR_SLOT(base + offset).faceUp != 0 &&
                effect->player != card->player) {
            total += Ov002_GetSlotAttack(effect->player, i);
        }
        i++;
        offset += sizeof(Ov002Slot);
    } while (i <= LAST_MONSTER_SLOT);
    if (total > 0xffff) {
        total = 0xffff;
    }
    Ov002_QueueSetSlotCounter(effect->player, effect->slot, total);
    return 0;
}
