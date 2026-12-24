#include "game/ov002_duel.h"

extern int Ov002_QueuePlaceSpellOrTrap(int a, int b, int c);
extern void func_ov002_021e3354(u32 packed, int index, void *q);
extern void func_ov002_021e311c(u32 packed, int index);
extern unsigned int Card_GetType(int id);
extern void Ov002_QueueSetPlayerFlag(int arg0, int arg1, int arg2);

void func_ov002_022583b4(int a, int b, void *q)
{
    if (data_ov002_022cf16c.actionState == 0) {
        data_ov002_022cf16c.actionSlot = Ov002_QueuePlaceSpellOrTrap(data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedIndex, a);
        (data_ov002_022cf16c.actionState)++;
        return;
    }
    if (a != 0) {
        if (b != 0) {
            func_ov002_021e3354(((data_ov002_022cf16c.selectedPlayer << 31) & 0x80000000) | ((data_ov002_022cf16c.actionSlot << 16) & 0x1f0000) | (data_ov002_022cf16c.selectedId & 0xffff), data_ov002_022cf16c.selectedCopy & 0xffff, q);
        } else {
            func_ov002_021e311c(((data_ov002_022cf16c.selectedPlayer << 31) & 0x80000000) | ((data_ov002_022cf16c.actionSlot << 16) & 0x1f0000) | (data_ov002_022cf16c.selectedId & 0xffff), data_ov002_022cf16c.selectedCopy & 0xffff);
        }
        if (Card_GetType(data_ov002_022cf16c.selectedId) == 0x16) {
            Ov002_QueueSetPlayerFlag(data_ov002_022cf16c.selectedPlayer, 0x1a, 1);
        }
    }
    data_ov002_022cf16c.selectionDone = 0;
}
