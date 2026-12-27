#include "../game/ov002_command.h"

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
typedef struct {
    char pad[8];
    int mode;
} Mode;

extern Flags data_ov002_022cd888;
extern Ov002Command data_ov002_022ce878[];
extern Mode data_ov002_022cd65c;
extern int Ov002_IsScreenCommandBusy(int screen);
extern void Ov002_CopyDuelBytes(int destination, int source, int size);
extern int Ov002_RunReceivedCommand(void);
extern void Ov002_DispatchCommand(void);
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);
extern void Ov002_QueueStoredCommands(int allCommands);

/* Shift the pending entries down once. A linked command also waits for a reply. */
int Ov002_RunCommandQueue(void) {
    u32 i;
    if (Ov002_IsScreenCommandBusy(0)) {
        return 1;
    }
    if (data_ov002_022cf08c.linked && data_ov002_022cd888.flags.received) {
        return Ov002_RunReceivedCommand();
    }
    switch (data_ov002_022cf08c.commandState) {
    case 0:
        if (COMMAND_QUEUE.count == 0) {
            return 0;
        }
        Ov002_CopyDuelBytes(
                (int)&COMMAND_QUEUE.current, (int)data_ov002_022ce878, sizeof(Ov002Command));
        COMMAND_QUEUE.count--;
        for (i = 0; i < COMMAND_QUEUE.count; i++) {
            Ov002_CopyDuelBytes((int)&data_ov002_022ce878[i], (int)&data_ov002_022ce878[i + 1],
                    sizeof(Ov002Command));
        }
        data_ov002_022cd888.flags.ready = 1;
        COMMAND_QUEUE.active = 1;
        if (data_ov002_022cf08c.linked) {
            Ov002_SendLinkMessage(7, -1, &COMMAND_QUEUE.current, sizeof(Ov002Command));
            data_ov002_022cd888.flags.ready = 0;
        }
        COMMAND_QUEUE.step = 0;
        COMMAND_QUEUE.scratch = 0;
        data_ov002_022cf08c.commandState++;
    /* fall through */
    case 1:
        Ov002_DispatchCommand();
        if (COMMAND_QUEUE.active) {
            return 1;
        }
        data_ov002_022cf08c.commandState++;
    /* fall through */
    case 2:
        if (!data_ov002_022cd888.flags.ready) {
            return 1;
        }
        data_ov002_022cf08c.commandState = 0;
        if (COMMAND_QUEUE.count) {
            return 1;
        }
        if (data_ov002_022cd65c.mode == 3 && COMMAND_QUEUE.active == 0) {
            Ov002_QueueStoredCommands(0);
            return 1;
        }
        return 0;
    }
    return 0;
}
