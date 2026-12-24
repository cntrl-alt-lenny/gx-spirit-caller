#include "../game/ov002_duel.h"

typedef union {
    u32 words[6];
    struct { u16 id; u16 side:1; u16 index:5; u16 pad:6; u16 kind:2; u16 rest:2; u16 low:6; u16 tag:9; u16 high:1; u16 tail[9]; } b;
} Card;

extern int Ov002_CanFlipSummon(int a, int b);
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_CountSpellsAndTrapsWithFilters(int, int, int, int);
extern int Ov002_CountFittingSlotsOf(int a, int b);
extern int Card_GetFlipKind(int);
int func_ov002_02298988(int player, int index) {
    int id;
    if (Ov002_CanFlipSummon(player, index) != 0) {
        id = Ov002_GetSlotCardId(player, index);
        switch (id) {
        case 0x1533: case 0x16fa: case 0x19f1:
            return 1;
        case 0x11f5:
            return data_ov002_022cf08c.players[player & 1].handCount <= 5;
        case 0xffa: case 0x1086: case 0x119b: case 0x11c3:
        case 0x1200: case 0x1227: case 0x13ab: case 0x13b0: case 0x1413:
        case 0x152a: case 0x152b: case 0x152e: case 0x16ba: case 0x179a:
        case 0x17e0: case 0x186e: case 0x1877: case 0x18ba: case 0x18bb: {
            Ov002Slot *slot = data_ov002_022cf08c.players[player & 1].slots;
            Card card = {0};
            card.b.id = id;
            card.b.side = (u16)player;
            card.b.index = (u16)index;
            card.b.tag = (u16)(slot[index].card.index * 2 + slot[index].card.player);
            card.b.kind = 1;
            if (Ov002_CountFittingSlotsOf((int)&card, 1-player) == 0) return 0;
            break;
        }
        case 0x11f0:
            if (Ov002_CountSpellsAndTrapsWithFilters(1-player, 0, 1, 1) < 2) return 0;
            break;
        }
        return Card_GetFlipKind(id);
    }
    return 0;
}
