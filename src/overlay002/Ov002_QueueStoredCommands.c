#include "game/ov002_command.h"

extern int func_ov002_0229cd54(void);
extern Ov002Command *func_ov002_0229cd44(void);
extern void Ov002_AppendStoredCommand(int command, int, int, int);
extern void func_ov002_0229cd4c(void);

void Ov002_QueueStoredCommands(int allCommands) {
    Ov002Command *command;

    if (func_ov002_0229cd54()) {
        return;
    }
    do {
        command = func_ov002_0229cd44();
        Ov002_AppendStoredCommand(command->p, command->a, command->b, command->c);
        func_ov002_0229cd4c();
        if (allCommands == 0) {
            return;
        }
    } while (func_ov002_0229cd54() == 0);
}
