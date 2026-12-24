#include "../game/ov002_duel.h"

extern unsigned char data_ov002_022ce870[];

extern void Ov002_WriteSlotFlag(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
void Ov002_CommandClearSlotFlagOne(void) {
    int f = (*(unsigned short *)data_ov002_022ce870 & 0x8000) ? 1 : 0;
    int i = (unsigned char)*(unsigned short *)(data_ov002_022ce870 + 2);
    Ov002Slot *p = &data_ov002_022cf08c.players[f & 1].slots[i];
    if (p->card.id != 0) {
        p->serial = ++data_ov002_022cf08c.serial;
        Ov002_WriteSlotFlag(f, i, 1, 0);
        func_ov002_0229acd0(0x24, 0, 0, 0);
    }
    *(int *)(data_ov002_022ce870 + 0x80c) = 0;
}
