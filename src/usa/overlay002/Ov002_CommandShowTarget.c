#include "../game/ov002_command.h"

typedef struct {
    unsigned short player : 1, kind : 4, copy : 9, type : 2;
} Record;
typedef struct {
    unsigned char pad[0x494];
    volatile int index;
} History;

extern History gOv002_Chain;
extern unsigned short gOv002_ExtraTargets[];
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindInRemoved(unsigned int player, unsigned int copy);
extern int Ov002_FindInHand(unsigned int player, unsigned int copy);
extern void Ov002_MoveGraveCopyToEnd(int player, int copy);
extern void Ov002_MoveRemovedCopyToEnd(int player, unsigned short copy);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandShowTarget(void) {
    int player = COMMAND_PLAYER;
    int area = COMMAND.a;
    int copy = COMMAND.b;
    int ordinal = COMMAND.c;
    Record rec;
    int handIndex;

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == GRAVE) {
            if (Ov002_FindInGrave(player, copy) != DUEL.players[player & 1].graveCount - 1) {
                Ov002_MoveGraveCopyToEnd(player, (unsigned short)copy);
                Ov002_StartScreenCommand(0x16, player, area, copy);
            }
        }
        if (area == REMOVED) {
            if (Ov002_FindInRemoved(player, copy) != DUEL.players[player & 1].removedCount - 1) {
                Ov002_MoveRemovedCopyToEnd(player, (unsigned short)copy);
                Ov002_StartScreenCommand(0x16, player, area, copy);
            }
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        if (ordinal >= 6) {
            rec.player = (unsigned short)player;
            rec.kind = (unsigned short)area;
            rec.copy = (unsigned short)copy;
            rec.type = DUEL.records[rec.copy].count;
            gOv002_ExtraTargets[gOv002_Chain.index] = *(unsigned short *)&rec;
            gOv002_Chain.index = (gOv002_Chain.index + 1) & 0x7f;
        }
        if (area != HAND) {
            handIndex = 0;
        } else {
            handIndex = Ov002_FindInHand(player, copy);
        }
        Ov002_StartScreenCommand(0x17, player,
                (unsigned short)((unsigned char)area | ((unsigned char)handIndex << 8)),
                area == DECK ? 1 : 0);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x17) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
