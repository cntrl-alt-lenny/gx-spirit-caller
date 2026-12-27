#include "../game/ov002_turn.h"

enum { TRIBE_INFECTING_VIRUS = 0x161c };

extern int Ov002_AskForMonsterType(int text, int typeMask);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_AiChooseMonsterType(int player, int effectId);

int Ov002_RunMonsterTypeRequest(int player, int effectId) {
    int types;
    int side, slot;
    if (DUEL.requestState == 0) {
        types = -1;
        if (effectId == TRIBE_INFECTING_VIRUS) {
            types = 0;
            for (side = 0; side < 2; side++) {
                for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                    if (SLOT(side, slot).card.id != 0 && SLOT(side, slot).faceUp != 0) {
                        types |= 1 << Ov002_GetSlotType(side, slot);
                    }
                }
            }
        }
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = Ov002_AiChooseMonsterType(player, effectId);
        } else {
            Ov002_AskForMonsterType(0xf1, types);
        }
        DUEL.requestState++;
        return 0;
    }
    DUEL.replyValues[0] = DUEL.dialogResult;
    return 1;
}
