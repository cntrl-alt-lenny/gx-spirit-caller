#include "../game/ov002_turn.h"

enum { SELECT_MAIN = 2, SELECT_ATTACKER };

extern int Ov002_GetActiveSelectionKind(void);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CanFinishAttacking(int player);
extern int Ov002_CanLeaveBattleForEndPhase(int player);

int Ov002_GetPhaseChoiceMask(void) {
    int phases = 0;
    int kind = Ov002_GetActiveSelectionKind();

    switch (kind) {
    case SELECT_MAIN:
        if (Ov002_CanStillEnterBattlePhase(DUEL_INFO.localPlayer) != 0) {
            phases |= 1 << BATTLE_PHASE;
        }
        if (Ov002_CanFinishAttacking(DUEL_INFO.localPlayer) != 0) {
            phases |= 1 << END_PHASE;
        }
        break;
    case SELECT_ATTACKER:
        if (Ov002_CanFinishAttacking(DUEL_INFO.localPlayer) != 0) {
            phases |= 1 << MAIN_PHASE_2;
            if (Ov002_CanLeaveBattleForEndPhase(DUEL_INFO.localPlayer) != 0) {
                phases |= 1 << END_PHASE;
            }
        }
        break;
    }
    return phases;
}
