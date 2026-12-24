#include "../game/ov002_duel.h"

extern void Ov002_UnlinkViserDesOnControlChange(int arg0, int arg1);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_TriggerControlChangeEffects(int arg0, int arg1);
void Ov002_QueueMoveSlot(unsigned short arg0, unsigned short arg1) {
    int a = arg0 & 0xff;
    int b = (arg0 >> 8) & 0xff;
    int c = arg1 & 0xff;
    int d = (arg1 >> 8) & 0xff;
    if (data_ov002_022cf08c.players[a & 1].slots[b].card.id == 0) return;
    if (data_ov002_022cf08c.players[c & 1].slots[d].card.id != 0) return;
    Ov002_UnlinkViserDesOnControlChange(arg0, arg1);
    Ov002_QueueCommand((unsigned short)((a ? 0x8000 : 0) | 0x3d), arg0, arg1, 0);
    Ov002_TriggerControlChangeEffects(arg0, arg1);
}
