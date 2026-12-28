#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "game/card_ids.h"
#include "game/ov002_effect_cards.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern char gOv002_Duel_PlayerFlags[];

/* No if bit 21 of the player-effect flags is set or one of these card effects forbids it. */
int Ov002_IsNormalSummonAllowed(int player) {
    if (((*(unsigned int *)(gOv002_Duel_PlayerFlags + (player & 1) * sizeof(Ov002Player)) >> 21) &
            1) != 0)
        return 0;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, SCAPEGOAT) != 0) return 0;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DARK_MAGIC_CURTAIN) != 0) return 0;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, STRAY_LAMBS) != 0) return 0;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1973) != 0) return 0;
    if (Ov002_CountActiveCardsOf(player, JAM_BREEDING_MACHINE, -1) != 0) return 0;
    if (Ov002_CountActiveCards(THE_LAST_WARRIOR_FROM_ANOTHER_PLANET) != 0) return 0;
    if (Ov002_SlotHasCurrentTurnEffect(player, PLAYER_EFFECTS, NON_AGGRESSION_AREA) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 1) != 0) return 0;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, LAVA_GOLEM) != 0) return 0;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1a92) != 0) return 0;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1436) != 0) return 0;
    return Ov002_CountActiveCardsOf(player, 0x1972, -1) == 0;
}
