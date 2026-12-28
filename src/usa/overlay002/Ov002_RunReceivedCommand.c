#include "../game/ov002_command.h"

typedef struct {
    u16 state : 8;
    u16 other : 8;
} State;
typedef struct {
    char pad[12];
    State state;
} Control;
typedef struct {
    char pad[0x300];
    u32 flags;
} Flags;
extern Control gOv002_LinkState;
extern State gOv002_LinkHandlerStep;
extern u32 gOv002_ReceivedCommand;
extern Flags gOv002_LinkBuffer;
extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);
extern void Ov002_DispatchCommand(void);
extern void Ov002_SendShortLinkMessage(int message, int first, int second, int third);

/* Acknowledge message 7 only after its handler finishes. */
int Ov002_RunReceivedCommand(void) {
    switch (gOv002_LinkState.state.state) {
    case 0:
        Ov002_CopyDuelBytes(&COMMAND_QUEUE.current, &gOv002_ReceivedCommand, sizeof(Ov002Command));
        COMMAND_QUEUE.active = 1;
        COMMAND_QUEUE.step = 0;
        gOv002_LinkHandlerStep.state++;
    /* fall through */
    case 1:
        Ov002_DispatchCommand();
        if (COMMAND_QUEUE.active != 0) {
            return 1;
        }
        gOv002_LinkHandlerStep.state++;
    /* fall through */
    case 2:
        Ov002_SendShortLinkMessage(8, 0, 0, 0);
        gOv002_LinkBuffer.flags &= ~4;
        return 1;
    }
    return 1;
}
