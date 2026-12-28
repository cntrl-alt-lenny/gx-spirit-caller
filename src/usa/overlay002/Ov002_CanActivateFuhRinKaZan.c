#include "../game/ov002_chain.h"

extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_FitsSlotDestroyOpposingMonsters(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyOpposingSpellTraps(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);

int Ov002_CanActivateFuhRinKaZan(Ov002Effect *effect) {
    if (!Ov002_CountFaceUpMonstersOfAttribute(effect->player, 3) &&
            !Ov002_CountFaceUpMonstersOfAttribute(1 - effect->player, 3)) {
        return 0;
    }
    if (!Ov002_CountFaceUpMonstersOfAttribute(effect->player, 4) &&
            !Ov002_CountFaceUpMonstersOfAttribute(1 - effect->player, 4)) {
        return 0;
    }
    if (!Ov002_CountFaceUpMonstersOfAttribute(effect->player, 5) &&
            !Ov002_CountFaceUpMonstersOfAttribute(1 - effect->player, 5)) {
        return 0;
    }
    if (!Ov002_CountFaceUpMonstersOfAttribute(effect->player, 6) &&
            !Ov002_CountFaceUpMonstersOfAttribute(1 - effect->player, 6)) {
        return 0;
    }
    if (Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingMonsters)) {
        return 1;
    }
    if (Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingSpellTraps)) {
        return 1;
    }
    {
        int player = effect->player;
        int other = 1 - player;

        if (DUEL.players[other & 1].handCount) {
            return 1;
        }
        if (DUEL.players[player & 1].deckCount >= 2) {
            if (DUEL.phase == 0 || Ov002_CountActiveCardsOf(other, 0x178b, -1) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
