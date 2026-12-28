#include "../game/ov002_command.h"

extern int func_ov002_0229cc44(void);
extern Ov002Command *Ov002_GetStoredCommandStub(void);
extern void Ov002_AppendStoredCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov002_0229cc3c(void);

void Ov002_QueueStoredCommands(int allCommands) {
    Ov002Command *command;

    if (func_ov002_0229cc44()) {
        return;
    }
    do {
        command = Ov002_GetStoredCommandStub();
        Ov002_AppendStoredCommand(command->p, command->a, command->b, command->c);
        func_ov002_0229cc3c();
        if (allCommands == 0) {
            return;
        }
    } while (func_ov002_0229cc44() == 0);
}
