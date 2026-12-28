#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

enum { LIST_MASK = 2 };

extern u32 Ov002_CountCardsInArea(unsigned int side, int kind);

int Ov002_GetAreaViewMask(int player, int area) {
    if (Ov002_CountCardsInArea(player, area) != 0) {
        switch (area) {
        case DECK:
            if (TURN.duelKind == PUZZLE_DUEL) {
                return LIST_MASK;
            }
            break;
        case EXTRA_DECK:
            if (TURN.duelKind == PUZZLE_DUEL) {
                return LIST_MASK;
            }
            if (player == DUEL_INFO.localPlayer) {
                return LIST_MASK;
            }
            break;
        case GRAVE:
        case REMOVED:
            return LIST_MASK;
        }
    }
    return 0;
}
