#include "../game/ov002_ai.h"
#include "game/ov002_core.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_GetFlipKind(int id);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_AiWeighBattlePosition(int player, int attack, int defense);
extern int Ov002_AiFindPreferredTribute(int player, int forSummon);
extern int Ov002_GetSlotBaseAttack(int player, int slot);

int Ov002_AiChooseSlotPosition(int player, int slot) {
    int stats[AI_STAT_WORDS];
    int id = Ov002_GetSlotCardId(player, slot);
    int i, opponentOnly, tribute, position;

    if (!((DUEL.players[player & 1].slots[slot].flags >> 6) & 1)) {
        switch (id) {
        case BLAST_SPHERE:
        case 0x1370:
        case ANCIENT_LAMP:
        case ADHESIVE_EXPLOSIVE:
        case 0x19d2:
            if (DUEL.players[player & 1].slots[slot].faceUp == 0) {
                return AI_DEFENCE_POSITION;
            }
            break;
        case REFLECT_BOUNDER:
        case LITTLE_WINGUARD:
        case 0x1439:
        case 0x14af:
        case 0x1621:
        case METAL_FIEND_TOKEN:
        case THE_UNHAPPY_GIRL:
        case 0x18c3:
        case 0x1a07:
        case BLACK_STEGO:
            return AI_ATTACK_POSITION;
        case 0x1813:
        case TRICKY_TOKEN:
        case PHANTASM_TOKEN:
            return AI_DEFENCE_POSITION;
        case SLATE_WARRIOR:
            if (DUEL.players[player & 1].slots[slot].faceUp == 0) {
                return AI_ATTACK_POSITION;
            }
            break;
        case INJECTION_FAIRY_LILY:
            if (DUEL.players[player & 1].lifePoints > 2000) {
                return AI_ATTACK_POSITION;
            }
            break;
        case DANCING_FAIRY:
            if (DUEL.players[player & 1].slots[slot].faceUp != 0 && Ov002_CountMonsters(1 -
                    player) == 0 && Ov002_CountMonsters(player) > 1) {
                return AI_DEFENCE_POSITION;
            }
            break;
        case JOWGEN_THE_SPIRITUALIST:
            if (DUEL.players[player & 1].slots[slot].faceUp == 0) {
                opponentOnly = 0;
                for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                    if (DUEL.players[(1 - player) & 1].slots[i].card.id && ((DUEL.players[(1 -
                            player) & 1].slots[i].flags >> 4) & 1)) {
                        opponentOnly = 1;
                    }
                }
                if (opponentOnly) {
                    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                        if (DUEL.players[player & 1].slots[i].card.id && ((DUEL.players[player &
                                1].slots[i].flags >> 4) & 1)) {
                            opponentOnly = 0;
                        }
                    }
                    if (opponentOnly) {
                        return AI_ATTACK_POSITION;
                    }
                }
            }
            break;
        case MYSTICAL_BEAST_SERKET:
            if (Ov002_CountFaceUpCardsOf(player, CATHEDRAL_OF_NOBLES) == 0) {
                return AI_DEFENCE_POSITION;
            }
            break;
        case 0x19a8:
            if (Ov002_CountMonsters(1 - player) == 0) {
                return AI_ATTACK_POSITION;
            }
            break;
        case BATTERYMAN_C:
            if (Ov002_CountFaceUpMonstersOfType(player, 7) != 0) {
                return AI_ATTACK_POSITION;
            }
            break;
        case 0x1855:
            tribute = Ov002_AiFindPreferredTribute(player, 0);
            if (tribute >= 0 && Ov002_GetSlotBaseAttack(tribute & 0xff, ((u16)tribute >> 8) &
                    0xff) >= 1000) {
                return AI_ATTACK_POSITION;
            }
            break;
        case AITSU:
        case KOITSU:
        case SOITSU:
        case DOITSU:
            if (DUEL.fieldSpell == THE_SANCTUARY_IN_THE_SKY) {
                return AI_ATTACK_POSITION;
            }
            break;
        }
        if (Card_GetFlipKind(id) != 0 && DUEL.players[player & 1].slots[slot].faceUp == 0) {
            return AI_DEFENCE_POSITION;
        }
    }
    if (DUEL.players[player & 1].slots[slot].faceUp != 0) {
        Ov002_ComputeCardStats(player, slot, (Ov002CardStats *)stats);
    } else {
        /* Reveal only while computing this monster's stats. */
        DUEL.players[player & 1].slots[slot].faceUp = 1;
        Ov002_ComputeCardStats(player, slot, (Ov002CardStats *)stats);
        DUEL.players[player & 1].slots[slot].faceUp = 0;
    }
    position = Ov002_AiWeighBattlePosition(player, stats[AI_STAT_ATTACK], stats[AI_STAT_DEFENCE]);
    if (position == AI_UNDECIDED) {
        return AI_UNDECIDED;
    }
    return position;
}
