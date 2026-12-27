#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_FindFaceUpSpellOrTrap(int, int);
extern int Ov002_CountMonsters(int);
extern int Ov002_CountSpellsAndTraps(int);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int func_ov002_02281494(int id, int excludeConditional);
extern int Ov002_AiSumMonsterAttack(int viewer, int player);

int Ov002_AiUsesGiantTrunade(Ov002Effect *effect) {
    int i, location, player, score;
    Ov002Slot *slot;

    if (Ov002_FindFaceUpSpellOrTrap(effect->player, PREMATURE_BURIAL) >= 0) {
        return 1;
    }
    if ((u32)TURN.phase < BATTLE_PHASE && Ov002_CountMonsters(effect->player) != 0 &&
            Ov002_CountSpellsAndTraps(1 -
            effect->player) > 0) {
        for (i = 0; i < MONSTER_SLOTS; i++) {
            slot = (Ov002Slot *)((char *)&DUEL + ((1 - effect->player) & 1) *
                    (int)sizeof(Ov002Player) + i * (int)sizeof(Ov002Slot) + 0x30);
            if (slot->card.id != 0 && (slot->faceUp != 0 || ((slot->flags >> 8) & 1))) {
                if (func_ov002_02281494(slot->card.id, 0) != 0) {
                    return 0;
                }
            }
        }
        player = effect->player;
        score = Ov002_AiSumMonsterAttack(player, player);
        return score - Ov002_AiSumMonsterAttack(player, 1 - player) >= 4000;
    }
    location = Ov002_FindFaceUpSpellOrTrap(effect->player, CALL_OF_THE_HAUNTED);
    if (location >= 0) {
        location = Ov002_GetEquippedSlot(effect->player, location);
        if (location == 0xffff) {
            return 1;
        }
        slot = &((Ov002Player *)&DUEL)[(unsigned char)location &
                1].slots[(unsigned char)(location >> 8)];
        switch (slot->card.id) {
        case SANGAN:
        case WITCH_OF_THE_BLACK_FOREST:
            return 1;
        }
    }
    return 0;
}
