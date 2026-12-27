#include "ov002_core.h"

struct Self022013d4 {
    u16 f0;
    u16 b0 : 1;
};

extern int Card_IsMonster(int id);

int Ov002_CanActivateWithAnyMonsterInHand(struct Self022013d4 *self, int unused1) {
    int player = self->b0 & 1;
    int row = player * 0x868;
    unsigned int count = *(unsigned int *)(data_ov002_022cf178 + row);
    unsigned int i;

    for (i = 0; i < count; i++) {
        struct Ov002Slot *entry = (struct Ov002Slot *)(data_ov002_022cf16c + row + 0x120 + i * 4);
        if (Card_IsMonster(entry->id) != 0) {
            return 1;
        }
        player = self->b0 & 1;
        row = player * 0x868;
        count = *(unsigned int *)(data_ov002_022cf16c + row + 0xc);
    }
    return 0;
}
