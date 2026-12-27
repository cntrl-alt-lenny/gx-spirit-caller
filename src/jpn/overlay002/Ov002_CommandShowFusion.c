#include "../game/ov002_command.h"
#include "game/card_ids.h"

typedef struct {
    char _a[4];
    int localPlayer;
} G73c;

typedef union {
    int raw;
    Ov002CardWord bits;
} PackedVal;

extern G73c data_ov002_022cd65c;
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);
extern PackedVal *Ov002_GetListCard(int index);
extern void Ov002_AppendCopyEffect(int copy, int kindAndParameter, int pair, int value);
extern void Ov002_AddToDuelRecord(int id, int amount);

void Ov002_CommandShowFusion(void) {
    int player = COMMAND_PLAYER;
    int state = COMMAND_QUEUE.step;
    int cardId = COMMAND.a;
    int fusionCopy = COMMAND.b;
    int materialCount = COMMAND.c;

    switch (state) {
    case 0:
        goto state_0;
    case 1:
        goto state_1;
    default:
        goto state_default;
    }

state_0:
    Ov002_StartScreenCommand(0x41, player, cardId, 0);
    COMMAND_QUEUE.step = COMMAND_QUEUE.step + 1;
    return;

state_1: {
    int i;
    if (Ov002_IsScreenCommandBusy(0x41) != 0) {
        return;
    }
    Ov002_StartScreenCommand(0x35, player, fusionCopy, materialCount);
    for (i = 0; i < materialCount; i++) {
        PackedVal *p1 = Ov002_GetListCard(i);
        PackedVal *p2 = Ov002_GetListCard(i);
        int materialCopy = (int)p2->bits.index * 2 + p1->bits.player;
        Ov002_AppendCopyEffect(fusionCopy, 3, POLYMERIZATION, materialCopy);
    }
    COMMAND_QUEUE.step = COMMAND_QUEUE.step + 1;
    return;
}

state_default:
    if (Ov002_IsScreenCommandBusy(0x35) != 0) {
        return;
    }
    if (player == data_ov002_022cd65c.localPlayer) {
        Ov002_AddToDuelRecord(0x23, 1);
    }
    COMMAND_QUEUE.active = 0;
}
