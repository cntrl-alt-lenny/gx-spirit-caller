#include "../game/ov002_effect_steps.h"

/* ov002_decision_cards.h has this, but it cannot be included with ov002_effect_steps.h. */
enum { THE_PUPPET_MAGIC_OF_DARK_RULER = 0x14c1 };

extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CanCompleteLevelSumFromSlots(int a, int b);
extern int Card_IsDestinyHero(int id);

/* An own, not immune monster. The Puppet Magic of Dark Ruler also needs the other monsters'
 * levels to make up targets[2] with this one. Dreadmaster excludes face-up Destiny Heroes. */
int Ov002_FitsSlotOwnLevelSumOrGroupExclusion(Ov002Effect *effect, int player, int slot) {
    Ov002CardWord *card;
    u16 id;

    if (player != effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }

    card = &DUEL.players[player & 1].slots[slot].card;
    if (card->id == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }

    id = effect->id;
    switch (id) {
        case THE_PUPPET_MAGIC_OF_DARK_RULER: {
            int level;
            int i;
            int count = 0;
            Ov002Slot *other;

            level = Ov002_GetSlotLevel(player, slot);
            if (level == 0) {
                return 0;
            }

            other = DUEL.players[player & 1].slots;
            for (i = 0; i <= LAST_MONSTER_SLOT; i++, other++) {
                if (slot == i) {
                    continue;
                }
                if (other->card.id != 0) {
                    u16 otherLevel = (u16)Ov002_GetSlotLevel(player, i);
                    /* The levels go past the next place to write, which stays as it is. */
                    EFFECTS.extraTargets[((u32)EFFECTS.nextExtraTarget + count) % 128] = otherLevel;
                    count++;
                }
            }

            return Ov002_CanCompleteLevelSumFromSlots(count - 1, effect->targets[2] - level);
        }
        case DESTINY_HERO_DREADMASTER: {
            u16 faceUp = DUEL.players[player & 1].slots[slot].active;
            if (faceUp != 0) {
                return Card_IsDestinyHero(Ov002_GetSlotCardId(player, slot)) == 0 ? 1 : 0;
            }
            return 1;
        }
        default:
            return 1;
    }
}
