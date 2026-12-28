#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueReorderDeckCardFromList(int arg0);

int Ov002_ResolveReorderDeckTop(Ov002Effect *effect) {
    int n = 0;

    switch (effect->id) {
    case BIG_EYE:
        n = 5;
        break;
    case PIGEONHOLING_BOOKS_OF_SPELL:
        n = 3;
        break;
    case FRUITS_OF_KOZAKYS_STUDIES:
        n = 3;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.players[effect->player & 1].deckCount == 0) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_REORDER);
        return 0x7f;
    case 0x7f:
        if (n >= 0x20) {
            n = 0x20;
        }
        Ov002_OpenCardList(effect->player, n + 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        Ov002_QueueReorderDeckCardFromList(effect->player);
        return 0;
    }
    return 0;
}
