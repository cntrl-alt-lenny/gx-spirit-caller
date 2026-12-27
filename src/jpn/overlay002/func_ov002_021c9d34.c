#include "game/ov002_areas.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern char data_ov002_022cf1a8[];

int func_ov002_021c9d34(int arg0) {
    if (((*(unsigned int *)(data_ov002_022cf1a8 + (arg0 & 1) * 0x868) >> 21) & 1) != 0)
        return 0;
    if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x12d2) != 0) return 0;
    if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x12de) != 0) return 0;
    if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x1710) != 0) return 0;
    if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x1973) != 0) return 0;
    if (Ov002_CountActiveCardsOf(arg0, 0x13ff, -1) != 0) return 0;
    if (Ov002_CountActiveCards(0x12b1) != 0) return 0;
    if (Ov002_SlotHasCurrentTurnEffect(arg0, PLAYER_EFFECTS, 0x15ad) != 0) return 0;
    if (Ov002_SlotHasEffectValue(arg0, PLAYER_EFFECTS, 0x1679, 1) != 0) return 0;
    if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x1578) != 0) return 0;
    if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x1a92) != 0) return 0;
    if (Ov002_SlotHasEffect(arg0, PLAYER_EFFECTS, 0x1436) != 0) return 0;
    return Ov002_CountActiveCardsOf(arg0, 0x1972, -1) == 0;
}
