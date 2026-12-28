#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_HasAttackOption(int player, int slot, int mode); /* Has a legal attack. */
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountFaceUpMonstersLinkedToId(int player, int sourceId);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);

/* Whether to allow backing out when choosing a new attack target. */
int Ov002_CanDeclineAttackReplay(int player, int slot) {
    int opponent;

    if (Ov002_HasAttackOption(player, slot, 0) == 0) {
        return 1;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, AMAZONESS_ARCHERS) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, STAUNCH_DEFENDER) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x1443) != 0) {
        return 0;
    }
    if (Ov002_IsCardActiveAt(player, slot, BERSERK_GORILLA) != 0) {
        return 0;
    }
    if (Ov002_IsCardActiveAt(player, slot, ULTIMATE_TYRANNO) != 0) {
        if (DUEL.players[player & 1].slots[slot].counter != 0) {
            return 0;
        }
    }
    if (Ov002_SlotHasEffectKind(player, slot, BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING, 4) != 0) {
        return 0;
    }

    opponent = 1 - player;
    if (Ov002_SlotHasEffect(opponent, PLAYER_EFFECTS, EARTHBOUND_SPIRITS_INVITATION) != 0) {
        return 0;
    }
    if (Ov002_CountEffectiveSlotLinksById(player, slot, TOON_DEFENSE) != 0) {
        return 0;
    }
    if (Ov002_CountEffectiveSlotLinksById(player, slot, ASTRAL_BARRIER) != 0) {
        return 0;
    }
    if (Ov002_CountFaceUpMonstersLinkedToId(opponent, RING_OF_MAGNETISM) != 0) {
        if (Ov002_IsUnaffectedBySpell(player, slot, 1) == 0) {
            return 0;
        }
    }
    return 1;
}
