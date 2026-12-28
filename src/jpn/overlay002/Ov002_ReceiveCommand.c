#include "../game/ov002_command.h"

extern struct {
    u32 control;
    Ov002Command command;
    u16 stateWord;                  /* only the low byte is command state */
} gOv002_LinkState;

extern struct {
    char pad0[0x300];
    u32 flags;
} gOv002_LinkBuffer;

extern Ov002Command gOv002_ReceivedCommand;
extern void Ov002_StoreCommandStub(Ov002Command *entry);

enum { LINK_COMMAND_RECEIVED = 4 };

/* Link message 7 starts a new command on the receiving console. */
void Ov002_ReceiveCommand(u16 command, u16 a, u16 b, u16 c) {
    gOv002_LinkState.command.p = command;
    gOv002_LinkState.command.a = a;
    gOv002_LinkState.command.b = b;
    gOv002_LinkState.command.c = c;
    gOv002_LinkBuffer.flags |= LINK_COMMAND_RECEIVED;
    gOv002_LinkState.stateWord &= ~0xff;
    Ov002_StoreCommandStub(&gOv002_ReceivedCommand);
}
