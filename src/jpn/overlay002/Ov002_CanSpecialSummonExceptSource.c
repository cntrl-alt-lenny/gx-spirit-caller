#include "game/ov002_areas.h"
#include "game/card_ids.h"

/* named as in ov002_effect_cards.h and ov002_decision_cards.h, which clash with card_ids.h */
enum {
    JAM_BREEDING_MACHINE = 0x13ff,
    JOWGEN_THE_SPIRITUALIST = 0x147f,
    JUDGMENT_OF_PHARAOH = 0x1679
};

#include "../game/ov002_chain.h"
extern char gOv002_Duel_PlayerFlags[];
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* Whether nothing forbids `player` to Special Summon.
 * The first five card tests are left out for the card `sourceId` itself. The later ones are not. */
int Ov002_CanSpecialSummonExceptSource(int player, int sourceId) {
    if (EFFECTS.blockSpecialSummon != 0) {
        return 0;
    }
    /* bit 22 of the flags of the player's effect slot */
    if ((*(unsigned int *)(gOv002_Duel_PlayerFlags + (player & 1) * (int)sizeof(Ov002Player)) >> 22) & 1) {
        return 0;
    }

    if (sourceId != JAM_BREEDING_MACHINE) {
        if (Ov002_CountActiveCardsOf(player, JAM_BREEDING_MACHINE, -1) != 0) {
            return 0;
        }
    }
    if (sourceId != SCAPEGOAT) {
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, SCAPEGOAT) != 0) {
            return 0;
        }
    }
    if (sourceId != DARK_MAGIC_CURTAIN) {
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DARK_MAGIC_CURTAIN) != 0) {
            return 0;
        }
    }
    if (sourceId != STRAY_LAMBS) {
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, STRAY_LAMBS) != 0) {
            return 0;
        }
    }
    if (sourceId != 0x1973) {
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1973) != 0) {
            return 0;
        }
    }

    if (Ov002_CountActiveCards(JOWGEN_THE_SPIRITUALIST) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(THE_LAST_WARRIOR_FROM_ANOTHER_PLANET) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x1ae1) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(1 - player, 0x1ae8, -1) != 0) {
        return 0;
    }
    if (Ov002_SlotHasCurrentTurnEffect(player, PLAYER_EFFECTS, NON_AGGRESSION_AREA) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 1) != 0) {
        return 0;
    }

    return Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1a29) == 0;
}
