#include "../game/ov002_command.h"

extern void Ov002_AdvanceStoredCommandStub(void);

void Ov002_QueueStoredCommands(int allCommands) {
    Ov002Command *command;

    if (Ov002_IsAtEndOfStoredCommandsStub()) {
        return;
    }
    do {
        command = Ov002_GetStoredCommandStub();
        Ov002_AppendStoredCommand(command->p, command->a, command->b, command->c);
        Ov002_AdvanceStoredCommandStub();
        if (allCommands == 0) {
            return;
        }
    } while (Ov002_IsAtEndOfStoredCommandsStub() == 0);
}
