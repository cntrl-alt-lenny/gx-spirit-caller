#include "../game/ov003_core.h"

int Ov003_RunJanken(Janken *janken) {
    switch (janken->state) {
    case JANKEN_WIPE_IN:
        if (Ov003_WipeIn(janken)) {
            janken->state = JANKEN_PLAY;
        }
        break;
    case JANKEN_PLAY:
        if (Ov003_ReceiveMessage() == 0) {
            janken->state = JANKEN_WIPE_OUT;
        }
        if (Ov003_PlayJanken(janken)) {
            janken->state = JANKEN_WIPE_OUT;
        }
        break;
    case JANKEN_WIPE_OUT:
        if (Ov003_WipeOut(janken)) {
            return 1;
        }
        break;
    }
    return 0;
}
