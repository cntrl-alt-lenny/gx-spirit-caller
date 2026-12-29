#include "../game/ov002_duel_info.h"
#include "../game/ov002_command.h"
#include "../game/ov002_duel_link.h"
#include "../game/ov002_screen.h"

typedef struct {
    u32 low : 2;
    u32 received : 1;
    u32 ready : 1;
    u32 rest : 28;
} Bits;
typedef struct {
    char pad[0x300];
    Bits flags;
} Flags;

extern Flags gOv002_LinkBuffer;
extern Ov002Command gOv002_CommandQueue_Entries[];
extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);

/* Shift the pending entries down once. A linked command also waits for a reply. */
int Ov002_RunCommandQueue(void) {
    u32 i;
    if (Ov002_IsScreenCommandBusy(0)) {
        return 1;
    }
    if (gOv002_Duel.linked && gOv002_LinkBuffer.flags.received) {
        return Ov002_RunReceivedCommand();
    }
    switch (gOv002_Duel.commandState) {
    case 0:
        if (COMMAND_QUEUE.count == 0) {
            return 0;
        }
        Ov002_CopyDuelBytes(&COMMAND_QUEUE.current, gOv002_CommandQueue_Entries, sizeof(Ov002Command));
        COMMAND_QUEUE.count--;
        for (i = 0; i < COMMAND_QUEUE.count; i++) {
            Ov002_CopyDuelBytes(&gOv002_CommandQueue_Entries[i], &gOv002_CommandQueue_Entries[i + 1],
                    sizeof(Ov002Command));
        }
        gOv002_LinkBuffer.flags.ready = 1;
        COMMAND_QUEUE.active = 1;
        if (gOv002_Duel.linked) {
            Ov002_SendLinkMessage(7, -1, &COMMAND_QUEUE.current, sizeof(Ov002Command));
            gOv002_LinkBuffer.flags.ready = 0;
        }
        COMMAND_QUEUE.step = 0;
        COMMAND_QUEUE.scratch = 0;
        gOv002_Duel.commandState++;
    /* fall through */
    case 1:
        Ov002_DispatchCommand();
        if (COMMAND_QUEUE.active) {
            return 1;
        }
        gOv002_Duel.commandState++;
    /* fall through */
    case 2:
        if (!gOv002_LinkBuffer.flags.ready) {
            return 1;
        }
        gOv002_Duel.commandState = 0;
        if (COMMAND_QUEUE.count) {
            return 1;
        }
        if (gOv002_DuelInfo.playerType[0] == 3 && COMMAND_QUEUE.active == 0) {
            Ov002_QueueStoredCommands(0);
            return 1;
        }
        return 0;
    }
    return 0;
}
