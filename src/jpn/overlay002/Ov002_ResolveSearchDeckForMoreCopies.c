#include "../game/ov002_effect_steps.h"

extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_FindInDeckById(int player, int id);
extern int Ov002_AddDeckCardToHand(int, void *);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestShowOtherDeck(int player);

int Ov002_ResolveSearchDeckForMoreCopies(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (effect->id == T_A_D_P_O_L_E) {
            EFFECTS.targetIndex = 9;
        } else {
            EFFECTS.targetIndex = 2;
        }
        return 0x7f;
    case 0x7f: {
        int idx = Ov002_FindInDeckById(effect->player, effect->id);
        if (idx >= 0) {
            int player = effect->player;
            if (Ov002_AddDeckCardToHand(player, &DUEL.players[player & 1].deck[idx])) {
                EFFECTS.targetIndex--;
                return EFFECTS.targetIndex > 0 ? 0x7e : 0x64;
            }
        }
        Ov002_ShowPrompt(effect->player, MSG_NOTHING_TO_ADD);
        return 0x6f;
    }
    case 0x7e:
        if (Ov002_ListCards(effect->player, effect->id, 0) <= 0) {
            return 0x64;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
            return 0x7d;
        }
        Ov002_AskYesNoAboutCard(MSG_ADD_ANOTHER, effect->copy);
        return 0x7d;
    case 0x7d:
        return DUEL.dialogResult != 0 ? 0x7f : 0x64;
    case 0x6f:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
