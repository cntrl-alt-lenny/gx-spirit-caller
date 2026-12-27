#include "ov002_core.h"

struct Ov002SlotFull {
    unsigned int id : 13;
    unsigned int bit13 : 1;
    unsigned int mid8 : 8;
    unsigned int hi8 : 8;
    unsigned int top2 : 2;
};

extern char data_ov002_022cd34c[];
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);

int Ov002_ResolveRocketWarrior(struct Ov002Self *self) {
    int f4 = *(int *)(gOv002_Battle + 4);
    int bank = (f4 & 1) * 0x868;
    int f0 = *(int *)(gOv002_Battle + 0);
    int idx = *(int *)(gOv002_Battle + 0x20);
    char *row = data_ov002_022cf08c + bank;
    struct Ov002SlotFull *slot = (struct Ov002SlotFull *)(row + 0x30 + idx * 0x14);

    if (*(int *)(data_ov002_022cd34c + (1 - f0) * 0x38) == slot->hi8 * 2 + slot->bit13) {
        if (*(unsigned short *)(data_ov002_022cf0c4 + bank + idx * 20) != 0) {
            Ov002_QueueAddSlotEffect(f4, idx, self->f0, 2, 0);
        }
    }
    return 0;
}
