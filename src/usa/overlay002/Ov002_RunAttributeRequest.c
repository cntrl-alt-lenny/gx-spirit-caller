#include "../game/ov002_turn.h"

extern unsigned int Ov002_AiChooseAttributes(int player, int effectId, int options);
extern void Ov002_AskForAttribute(int text, int low, int high);

int Ov002_RunAttributeRequest(int player, int effectId, int options) {
    u16 packed = options;
    int low = options & 0xff;
    int high = (packed >> 8) & 0xff;
    int firstAttribute;
    u32 mask;

    switch (DUEL.requestState) {
    case 0:
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = Ov002_AiChooseAttributes(player, effectId, options);
        } else {
            Ov002_AskForAttribute(0xf2, low, high);
        }
        DUEL.requestState++;
        return 0;
    case 1:
        mask = DUEL.dialogResult;
        firstAttribute = 1;
        if (!(mask & 2)) {
            do {
                firstAttribute++;
            } while (!(mask & (1 << firstAttribute)));
        }
        DUEL.replyValues[0] = mask;
        DUEL.replyValues[1] = firstAttribute;
        return 1;
    default:
        return 1;
    }
}
