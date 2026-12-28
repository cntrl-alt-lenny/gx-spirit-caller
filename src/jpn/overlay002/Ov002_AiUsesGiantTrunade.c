#include "../game/ov002_ai.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_turn.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_FindFaceUpSpellOrTrap(int player, int cardId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountSpellsAndTraps(int player);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);
extern int Ov002_AiSumMonsterAttack(int viewer, int player);

/* Use it with an own face-up Premature Burial. Before the battle phase, with monsters against back row
 * cards, the total attack decides: it must be 4000 ahead, with no priority card that is face up or has
 * slot flag 8 set among the opposing monsters.
 * Otherwise use it with a Call of the Haunted that is linked to nothing, to Sangan or to Witch. */
int Ov002_AiUsesGiantTrunade(Ov002Effect *effect) {
    int i, location, player, ownAttack;
    Ov002Slot *slot;

    if (Ov002_FindFaceUpSpellOrTrap(effect->player, PREMATURE_BURIAL) >= 0) {
        return 1;
    }
    if ((u32)TURN.phase < BATTLE_PHASE && Ov002_CountMonsters(effect->player) != 0 &&
            Ov002_CountSpellsAndTraps(1 - effect->player) > 0) {
        for (i = 0; i < MONSTER_SLOTS; i++) {
            slot = &CURSOR_SLOT(ROW_BYTES(1 - effect->player) + SLOT_OFFSET(i));
            /* Flag 8 lets the computer look at a face-down card. */
            if (slot->card.id != 0 && (slot->faceUp != 0 || ((slot->flags >> 8) & 1))) {
                if (Ov002_AiIsPriorityCard(slot->card.id, 0) != 0) {
                    return 0;
                }
            }
        }
        player = effect->player;
        ownAttack = Ov002_AiSumMonsterAttack(player, player);
        return ownAttack - Ov002_AiSumMonsterAttack(player, 1 - player) >= 4000;
    }
    location = Ov002_FindFaceUpSpellOrTrap(effect->player, CALL_OF_THE_HAUNTED);
    if (location >= 0) {
        location = Ov002_GetEquippedSlot(effect->player, location);
        if (location == NO_LINK) {
            return 1;
        }
        slot = &SLOT((u8)location, (u8)(location >> 8));
        switch (slot->card.id) {
        case SANGAN:
        case WITCH_OF_THE_BLACK_FOREST:
            return 1;
        }
    }
    return 0;
}
