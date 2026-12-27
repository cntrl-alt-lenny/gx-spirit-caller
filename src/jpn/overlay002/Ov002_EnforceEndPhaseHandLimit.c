#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern char data_ov002_022cf098[]; /* First player's hand count. */
enum { INFINITE_CARDS = 0x1401, HIEROGLYPH_LITHOGRAPH = 0x159f, ENERVATING_MIST = 0x1800 };

extern int Ov002_CountActiveCards(int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_RequestHandLimitDiscard(int player, int excess);

int Ov002_EnforceEndPhaseHandLimit(int turnPlayer) {
    if (Ov002_CountActiveCards(INFINITE_CARDS) != 0) {
        goto done;
    }

    {
        int limit = 6;
        if (Ov002_SlotHasEffect(turnPlayer, PLAYER_EFFECTS, HIEROGLYPH_LITHOGRAPH) != 0) {
            limit = 7;
        }

        if (Ov002_CountActiveCardsOf(1 - turnPlayer, ENERVATING_MIST, -1) != 0) {
            limit = 5;
        }

        int playerOffset = (turnPlayer & 1) * sizeof(Ov002Player);
        u32 count = *(u32 *)(data_ov002_022cf098 + playerOffset);
        if (count <= (u32)limit) {
            goto done;
        }

        Ov002_RequestHandLimitDiscard(turnPlayer, count - limit);
        return 0;
    }
done:
    return 1;
}
