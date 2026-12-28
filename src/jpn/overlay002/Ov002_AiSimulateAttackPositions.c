#include "../game/ov002_prediction.h"

extern int Card_GetFlipKind(int id);
extern int Ov002_CanChangeBattlePosition(int player, int slot);
extern int Ov002_CanPlayerFlipSummon(int player);

void Ov002_AiSimulateAttackPositions(int player) {
    int i;
    unsigned int id;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        id = DUEL.players[player & 1].slots[i].card.id;
        if (id == 0) {
            continue;
        }
        if (DUEL.players[player & 1].slots[i].faceUp == 0) {
            if (Ov002_CanPlayerFlipSummon(player) == 0) {
                continue;
            }
        }
        if (DUEL.players[player & 1].slots[i].faceUp == 0) {
            if (Card_GetFlipKind(id) != 0) {
                continue;
            }
        }
        if (DUEL.players[player & 1].slots[i].battlePosition == 0) {
            continue;
        }
        if (Ov002_CanChangeBattlePosition(player, i) != 0) {
            DUEL.players[player & 1].slots[i].battlePosition = 0;
            DUEL.players[player & 1].slots[i].faceUp = 1;
        }
    }
}
