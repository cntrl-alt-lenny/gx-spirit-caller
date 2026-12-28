#include "../game/ov002_chain.h"

typedef struct {
    u32 val : 13;
    u32 rest : 19;
    u32 pad[4];
} Slot;

typedef struct {
    u32 hdr[12];
    Slot slot[1];
} SideA;

typedef struct {
    u16 v;
    u16 pad[9];
} SlotB;

typedef struct {
    SlotB slot[1];
} SideB;

extern char gOv002_Duel_SlotActive[];
extern int Ov002_GetSlotSpellCounterCount(int player, int slot);

int Ov002_IsOwnSpellCounterSource(Ov002Effect *effect, int side, int idx) {
    char *a;
    char *b;

    if (effect->player != side) {
        return 0;
    }
    a = (char *)&gOv002_Duel + (side & 1) * 0x868;
    if (((SideA *)a)->slot[idx].val == 0) {
        return 0;
    }
    b = gOv002_Duel_SlotActive + (side & 1) * 0x868;
    if (((SideB *)b)->slot[idx].v == 0) {
        return 0;
    }
    return Ov002_GetSlotSpellCounterCount(side, idx) != 0;
}
