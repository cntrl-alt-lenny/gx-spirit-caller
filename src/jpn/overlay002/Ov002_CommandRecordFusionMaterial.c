#include "../game/ov002_command.h"

typedef union {
    unsigned int raw;
    struct {
        unsigned int id : 13;
        unsigned int bit13 : 1;
        unsigned int bit14 : 1;
        unsigned int mode : 2;
        unsigned int rest : 5;
        unsigned int hi : 8;
        unsigned int top : 2;
    } b;
} Packed;

extern Packed gOv002_CardListCards[];
extern struct {
    unsigned short id : 13;
    unsigned short rest : 3;
    u16 other;
} gOv002_DuelCardRecords[];
extern char gOv002_Duel_GraveCount[];
extern void *Ov002_GetCardWordByCopy(int copy);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_FindInGrave(int player, int copy);
extern void Ov002_MoveGraveCopyToEnd(int player, int copy);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);
static inline int pack(u16 hi, u16 lo) {
    return lo | (hi << 16);
}

/* Area 16 marks copies in the grave or removed pile without displaying a move. */
void Ov002_CommandRecordFusionMaterial(void) {
    int player = COMMAND_PLAYER;
    int state = COMMAND_QUEUE.step;
    int area = COMMAND.a;
    int materialIndex = COMMAND.b;
    int copy = COMMAND.c;

    switch (state) {
    case 0: {
        Packed *p = Ov002_GetCardWordByCopy(copy);
        if (p) {
            gOv002_CardListCards[materialIndex] = *p;
        } else {
            Packed v = {0};
            v.b.id = gOv002_DuelCardRecords[copy].id;
            v.b.bit13 = copy;
            v.b.hi = copy >> 1;
            gOv002_CardListCards[materialIndex] = v;
        }
    }
        if (area == 0x10) {
            int pos = ((int)(u16)Ov002_FindCard(copy) >> 8) & 0xff;
            if ((unsigned int)(pos - GRAVE) <= 1) {
                Packed *p = Ov002_GetCardWordByCopy(copy);
                p->b.mode = 1;
            }
            COMMAND_QUEUE.active = 0;
            return;
        }
        COMMAND_QUEUE.step++;
        if (area == GRAVE) {
            if (*(int *)(gOv002_Duel_GraveCount + (player & 1) * (int)sizeof(Ov002Player)) - 1 !=
                    Ov002_FindInGrave(player, copy)) {
                Ov002_MoveGraveCopyToEnd(player, (u16)copy);
                Ov002_StartScreenCommand(0x16, player, area, copy);
                return;
            }
        }
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        Ov002_StartScreenCommand(0x2d, player, area, pack(materialIndex, copy));
        COMMAND_QUEUE.step++;
        return;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x2d) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
