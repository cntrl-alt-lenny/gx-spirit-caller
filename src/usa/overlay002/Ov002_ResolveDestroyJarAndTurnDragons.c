#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

enum { TYPE_DRAGON = 1 };

extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);

/* Destroys every face-up Dragon Capture Jar. If there was one, destroyed or not, face-up Dragons
 * in defence position then change to attack, except those unaffected by this card. */
int Ov002_ResolveDestroyJarAndTurnDragons(Ov002Effect *effect) {
    int mask, side, slot, shift;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        mask = 0;
        for (side = 0, shift = 0; side < 2; side++, shift += 16) {
            slot = FIRST_BACK_ROW;
            for (; slot < FIELD_SLOT; slot++) {
                if (SLOT(side, slot).card.id == DRAGON_CAPTURE_JAR && SLOT(side, slot).faceUp) {
                    mask |= 1 << (slot + shift);
                }
            }
        }
        Ov002_DestroySlots(effect, mask);
        return mask ? 0x7f : 1;
    case 0x7f: {
        int i;
        Ov002Slot *entry;
        char *cursor;
        int player, monsterSlot;

        for (i = 0; i < 2; i++) {
            player = DUEL.turnPlayer ^ i;
            entry = DUEL.players[player & 1].slots;
            cursor = ROW_BYTES(player);
            for (monsterSlot = 0; monsterSlot < MONSTER_SLOTS; monsterSlot++) {
                if (entry->card.id && CURSOR_SLOT(cursor).faceUp &&
                        CURSOR_SLOT(cursor).battlePosition &&
                        Ov002_GetSlotType(player, monsterSlot) == TYPE_DRAGON) {
                    Ov002_TryChangePosition(effect, player, monsterSlot, 0, 0);
                }
                entry++;
                cursor += sizeof(Ov002Slot);
            }
        }
        return 1;
    }
    }
    return 0;
}
