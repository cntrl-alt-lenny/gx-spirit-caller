#include "../game/ov002_duel_info.h"
#include "../game/ov002_command.h"
#include "../game/ov002_queue.h"

extern void Ov002_StoreCommandStub(Ov002Command *entry); /* Empty in EUR. */

void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c) {
    if (gOv002_DuelInfo.playerType[0] == 3) {
        return;
    }
    if (COMMAND_QUEUE.count >= DUEL_QUEUE_CAPACITY) {
        return;
    }

    COMMAND_QUEUE.entries[COMMAND_QUEUE.count].p = command;
    COMMAND_QUEUE.entries[COMMAND_QUEUE.count].a = a;
    COMMAND_QUEUE.entries[COMMAND_QUEUE.count].b = b;
    COMMAND_QUEUE.entries[COMMAND_QUEUE.count].c = c;
    Ov002_StoreCommandStub(&COMMAND_QUEUE.entries[COMMAND_QUEUE.count]);
    COMMAND_QUEUE.count++;
}
