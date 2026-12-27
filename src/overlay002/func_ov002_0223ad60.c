#include "game/ov002_command_ids.h"

typedef struct { unsigned short f0; unsigned short flag0:1; unsigned short field:5; unsigned short :10; } Card021c1e44;
extern int func_ov002_021c1e44(Card021c1e44 *a0, int a1, int a2);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a1, unsigned short a2,
        unsigned short a3);
extern int Ov002_ResolveAddDeckChoiceToHand(Card021c1e44 *effect, int a1);
extern unsigned char data_ov002_022ce288[];
extern int gOv002_Battle[];
extern unsigned char data_ov002_022cf1a4[];
extern unsigned char data_ov002_022d016c[];
int func_ov002_0223ad60(Card021c1e44 *a0, int a1)
{
    if (*(int *)(data_ov002_022ce288 + 0x5a8) == 0x80) {
        int player = gOv002_Battle[0];
        int index = gOv002_Battle[7];
        int side = player & 1;
        if (*(unsigned short *)(data_ov002_022cf1a4 + side * 0x868 + index * 0x14) != 0 && func_ov002_021c1e44(a0, player, index) == 0) {
        if (*(int *)(data_ov002_022ce288 + 0x5ac) == 0) {
            unsigned int flags = *(unsigned int *)(data_ov002_022d016c + 0xd0);
            if (flags & 1) return 0;
            if (!((flags >> 1) & 1)) return 0;
            Ov002_QueueCommand((unsigned short)((gOv002_Battle[0] ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_NEGATE_ATTACK), (unsigned short)gOv002_Battle[7], 0, 0);
            *(int *)(data_ov002_022ce288 + 0x5ac) = 1;
            return 0x80;
        }
        } else return 0;
    }
    return Ov002_ResolveAddDeckChoiceToHand(a0, a1);
}

