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
extern Control data_ov002_022cdb88;
extern State data_ov002_022cdb94;
extern u32 data_ov002_022cdb8c;
extern Flags data_ov002_022cd888;
extern void Ov002_CopyDuelBytes(int destination, int source, int size);
extern void Ov002_DispatchCommand(void);
extern void Ov002_SendShortLinkMessage(int message, int first, int second, int third);

/* Acknowledge message 7 only after its handler finishes. */
int Ov002_RunReceivedCommand(void) {
    switch (data_ov002_022cdb88.state.state) {
    case 0:
        Ov002_CopyDuelBytes(
                (int)&COMMAND_QUEUE.current, (int)&data_ov002_022cdb8c, sizeof(Ov002Command));
        COMMAND_QUEUE.active = 1;
        COMMAND_QUEUE.step = 0;
        data_ov002_022cdb94.state++;
    /* fall through */
    case 1:
        Ov002_DispatchCommand();
        if (COMMAND_QUEUE.active != 0) {
            return 1;
        }
        data_ov002_022cdb94.state++;
    /* fall through */
    case 2:
        Ov002_SendShortLinkMessage(8, 0, 0, 0);
        data_ov002_022cd888.flags &= ~4;
        return 1;
    }
    return 1;
}
