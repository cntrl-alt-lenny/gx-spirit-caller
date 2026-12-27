#include "ov002_core.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern char data_ov002_022cf288[];

int func_ov002_021c9fc4(int arg0) {
    if (((*(unsigned int *)(data_ov002_022cf288 + ((arg0 & 1) * 0x868)) >> 0x15) & 1) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(arg0, 0xB, 0x12D2) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(arg0, 0xB, 0x12DE) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(arg0, 0xB, 0x1710) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(arg0, 0xB, 0x1973) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(arg0, 0x13FF, -1) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x12B1) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffectValue(arg0, 0xB, 0x1679, 1) == 0) {
        return 1;
    }
    return 0;
}
