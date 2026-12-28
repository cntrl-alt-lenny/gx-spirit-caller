#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

enum { SOUL_EXCHANGE = 0x13eb, MAKIU = 0x1475, D_D_BORDERLINE = 0x16d4 };

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountInGraveByType(int player, int type);

int Ov002_IsBattlePhaseAllowed(int player) {
    if (TURN.turnCount == 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, SOUL_EXCHANGE) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, MAKIU) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, THUNDER_OF_RULER) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x173F) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(0, D_D_BORDERLINE, -1) != 0 &&
            Ov002_CountInGraveByType(0, CARD_TYPE_SPELL) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(1, D_D_BORDERLINE, -1) != 0 &&
            Ov002_CountInGraveByType(1, CARD_TYPE_SPELL) == 0) {
        return 0;
    }
    return 1;
}
