#include "../game/ov002_ai.h"
#include "../game/ov002_battle.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetSlotAttack(int, int);
extern void Ov002_AiGetMonsterStats(int player, int slot, int stats);

extern char data_ov002_022cf0c2[];

int Ov002_AiScorePatricianTarget(int player, int slotIndex) {
    int stats[AI_STAT_WORDS];
    int attackerAttack = Ov002_GetSlotAttack(BATTLE.player, BATTLE.slot);
    int playerOffset, slotOffset;

    Ov002_AiGetMonsterStats(player, slotIndex, (int)stats);
    slotOffset = slotIndex * (int)sizeof(Ov002Slot);
    playerOffset = (player & 1) * (int)sizeof(Ov002Player);
    if (*(unsigned short *)(slotOffset + ((int)data_ov002_022cf0c2 + playerOffset)) != 0) {
        int row = (int)&DUEL + playerOffset;
        Ov002Slot *slot = (Ov002Slot *)(row + slotOffset + 0x30);
        int margin = stats[AI_STAT_DEFENCE] + 1 - attackerAttack;
        int extra = slot->card.id != PATRICIAN_OF_DARKNESS;
        if (margin > 0) {
            margin = 0;
        }
        return extra + (margin + 1);
    }
    return (stats[AI_STAT_ATTACK] - attackerAttack) * 2;
}
