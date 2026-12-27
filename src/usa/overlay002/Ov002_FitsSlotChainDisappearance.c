#include "../game/ov002_duel.h"

struct Obj { u16 a, b; u16 pad:6; u16 kind:9; u16 rest:1; u16 c; u16 flag; };
struct Entry { u32 pad:9; u32 owner:1; u32 state:4; u32 rest:18; };
struct State { u8 pad[0x5d4]; u32 count; u8 gap[4]; u8 tags[1]; };

extern struct State data_ov002_022ce1a8;
extern struct Entry data_ov002_022ce7a4[];
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
int Ov002_FitsSlotChainDisappearance(struct Obj *obj, int side, int state) {
    u32 i;
    if (data_ov002_022cf08c.players[side & 1].slots[state].card.id == 0) return 0;
    if (state >= 5) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[state].active == 0) return 0;
    if (Ov002_GetSlotAttack(side, state) > 1000) return 0;
    if (obj->flag == 0) {
        for (i = 0; i < data_ov002_022ce1a8.count; i++) {
            switch (data_ov002_022ce1a8.tags[i]) { case 6: case 7: case 8:
                if (side == data_ov002_022ce7a4[i].owner && state == data_ov002_022ce7a4[i].state) return 1;
            }
        }
    } else {
        return Ov002_SlotHasEffectValue(side, state, 0x1518, obj->kind);
    }
    return 0;
}
