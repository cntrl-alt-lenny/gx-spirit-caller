#include "../game/ov002_duel.h"

extern int Ov002_FindInGrave(int player, int id);
extern int Card_IsFusion(int unused0);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_02244efc(int a, unsigned int b);

int Ov002_QueueMoveCopyGraveToDeck(int player, int id, int flag) {
    int type;
    if (Ov002_FindInGrave(player, id) >= 0) {
        type = Card_IsFusion(data_ov002_022cf08c.records[id].id) ? 12 : 13;
        Ov002_QueueCommand(0x3f,
            ((id & 0x3ff) << 6) | ((player & 1) | 0x1c),
            (player & 1) | ((type & 0x1f) << 1) | ((flag == 0) << 6), 0);
        func_ov002_02244efc(0x24, 0);
        return 1;
    }
    return 0;
}
