#include "../game/ov002_turn.h"
#include "../game/ov002_command.h"
#include "../game/ov002_duel_link.h"

extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);

/* Acknowledge message 7 only after its handler finishes. */
int Ov002_RunReceivedCommand(void) {
    switch (gOv002_LinkState.first.commandStep) {
    case 0:
        Ov002_CopyDuelBytes(&COMMAND_QUEUE.current, &gOv002_ReceivedCommand, sizeof(Ov002Command));
        COMMAND_QUEUE.active = 1;
        COMMAND_QUEUE.step = 0;
        gOv002_LinkHandlerStep.commandStep++;
    /* fall through */
    case 1:
        Ov002_DispatchCommand();
        if (COMMAND_QUEUE.active != 0) {
            return 1;
        }
        gOv002_LinkHandlerStep.commandStep++;
    /* fall through */
    case 2:
        Ov002_SendShortLinkMessage(8, 0, 0, 0);
        gOv002_LinkBuffer.flags &= ~4;
        return 1;
    }
    return 1;
}
