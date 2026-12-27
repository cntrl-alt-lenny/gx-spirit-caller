#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side:1;
    u16 pad:5;
    u16 type:6;
    u16 state:2;
    u16 flip:1;
    u16 rest:1;
    u32 padding[4];
    u32 unused:9;
    u32 owner:1;
    u32 slot:4;
    u32 extra:18;
} Entry;
extern int IsValue12D3Or147E(int card);
extern int func_ov002_021b8718(Entry *a);

int Ov002_CanActivateRoyalOppression(Entry *a, Entry *b) {
    if (b) {
        if (!IsValue12D3Or147E(b->id) && func_ov002_021b8718(b)) {
            if (data_ov002_022cf08c.players[(a->side ^ a->flip) & 1].lifePoints > 800)
                return 2;
        }
    } else {
        switch (a->type) {
        case 31:
        case 32:
            return 0;
        case 33: {
            unsigned int owner = a->owner;

            unsigned int slot = a->slot;
            if (data_ov002_022cf08c.players[owner & 1].slots[slot].card.id) {
                if (data_ov002_022cf08c.players[(a->side ^ a->flip) & 1].lifePoints > 800)
                    return 2;
            }
            return 0;
        }
    }
    }
    return a->state != 3;
}
