#include "../game/ov002_event_detail.h"
#include "../game/ov002_duel.h"

struct Obj { u16 a, b; u16 pad:6; u16 kind:9; u16 rest:1; u16 c; u16 flag; };
struct State { u8 pad[0x5d4]; u32 count; u8 gap[4]; u8 tags[1]; };

extern struct State gOv002_Chain;
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
int Ov002_FitsSlotChainDisappearance(struct Obj *obj, int side, int state) {
    u32 i;
    if (gOv002_Duel.players[side & 1].slots[state].card.id == 0) return 0;
    if (state >= 5) return 0;
    if (gOv002_Duel.players[side & 1].slots[state].active == 0) return 0;
    if (Ov002_GetSlotAttack(side, state) > 1000) return 0;
    if (obj->flag == 0) {
        for (i = 0; i < gOv002_Chain.count; i++) {
            switch (gOv002_Chain.tags[i]) { case 6: case 7: case 8:
                if (side == gOv002_Chain_EventDetails[i].player && state == gOv002_Chain_EventDetails[i].slot) return 1;
            }
        }
    } else {
        return Ov002_SlotHasEffectValue(side, state, 0x1518, obj->kind);
    }
    return 0;
}
