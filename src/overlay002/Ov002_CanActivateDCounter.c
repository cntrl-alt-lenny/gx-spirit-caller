#include "ov002_core.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsDestinyHero(int id);
struct F6Bits5 { u16 pad:6; u16 field6:6; u16 rest:4; };

int Ov002_CanActivateDCounter(void *self) {
    struct F6Bits5 *bits = (struct F6Bits5 *)((char *)self + 2);
    if (bits->field6 != 0x12) goto done;
    {
        int selfbit0 = ((struct Ov002Self *)self)->b0;
        int cd4 = *(int *)(gOv002_Battle + 0x4);
        int cd20 = *(int *)(gOv002_Battle + 0x20);
        if (cd4 != selfbit0) goto done;
        if (*(int *)(gOv002_Battle + 0x8) != 0) goto done;
        if (Card_IsDestinyHero(Ov002_GetSlotCardId(cd4, cd20)) == 0) goto done;
        {
            u16 val = *(u16 *)((char *)data_ov002_022cf1a4 + (cd4 & 1) * 0x868 + cd20 * 20);
            if (val != 0) return 1;
        }
    }
done:
    return 0;
}
