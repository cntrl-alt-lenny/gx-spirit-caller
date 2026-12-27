#include "../game/ov002_command.h"

extern int data_ov002_022cd65c[];
extern void func_ov002_0229cc30(void *entry); /* Empty in EUR. */

void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c) {
    if (data_ov002_022cd65c[2] == 3) {
        return;
    }
    if (COMMAND_QUEUE.count >= DUEL_QUEUE_CAPACITY) {
        return;
    }

    COMMAND_QUEUE.entries[COMMAND_QUEUE.count].p = command;
    COMMAND_QUEUE.entries[COMMAND_QUEUE.count].a = a;
    COMMAND_QUEUE.entries[COMMAND_QUEUE.count].b = b;
    COMMAND_QUEUE.entries[COMMAND_QUEUE.count].c = c;
    func_ov002_0229cc30(&COMMAND_QUEUE.entries[COMMAND_QUEUE.count]);
    COMMAND_QUEUE.count++;
}
