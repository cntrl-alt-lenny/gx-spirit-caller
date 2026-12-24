#include "../game/ov002_duel.h"

extern void Ov002_SetPlayerFlag(int a, int b, int c);
extern void Ov002_QueueCommand(unsigned short a, unsigned short b, unsigned short c, unsigned short d);

void Ov002_QueueSetPlayerFlag(int arg0, int arg1, int arg2) {
    if (arg2 != ((data_ov002_022cf08c.players[arg0 & 1].slots[11].flags >> arg1) & 1)) {
        Ov002_SetPlayerFlag(arg0, arg1, arg2);
        Ov002_QueueCommand((unsigned short)((arg0 != 0 ? 0x8000 : 0) | 0x22), arg1, arg2, 0);
    }
}
