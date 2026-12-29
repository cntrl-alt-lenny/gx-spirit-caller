#include "../game/ov002_ai.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon.h"

extern int Card_GetFlipKind(int id);

int Ov002_AiShouldResetFlipMonster(Ov002Effect *effect) {
    int i;

    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (Card_GetFlipKind(DUEL.players[effect->player & 1].slots[i].card.id) != 0 &&
                DUEL.players[effect->player & 1].slots[i].faceUp != 0) {
            if (DUEL.turnPlayer == effect->player && (unsigned)DUEL.phase <= 2) {
                if (Ov002_CanChangeBattlePosition(effect->player, i) != 0) {
                    return 1;
                }
            }
            if (Ov002_GetSlotAttack(effect->player, i) <= 1000) {
                return 1;
            }
        }
    }
    return 0;
}
