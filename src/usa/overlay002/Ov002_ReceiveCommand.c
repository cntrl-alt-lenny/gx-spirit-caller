#include "../game/ov002_turn.h"
#include "../game/ov002_command.h"

extern void Ov002_StoreCommandStub(Ov002Command *entry);

enum { LINK_COMMAND_RECEIVED = 4 };

/* Link message 7 starts a new command on the receiving console. */
void Ov002_ReceiveCommand(u16 command, u16 a, u16 b, u16 c) {
    gOv002_LinkState.command.p = command;
    gOv002_LinkState.command.a = a;
    gOv002_LinkState.command.b = b;
    gOv002_LinkState.command.c = c;
    gOv002_LinkBuffer.flags |= LINK_COMMAND_RECEIVED;
    gOv002_LinkState.first.commandStep = 0;
    Ov002_StoreCommandStub(&gOv002_ReceivedCommand);
}
