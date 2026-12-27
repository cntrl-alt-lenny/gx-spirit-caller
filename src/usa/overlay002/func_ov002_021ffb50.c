#include "../game/ov002_duel.h"

struct node {
    u16 code;
    u16 bit0:1;
    u16 index:5;
    u16 pad:8;
    u16 bit14:1;
    u16 rest:1;
    char pad4[4];
    u16 arr8[5];
    u16 f18;
};

extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern unsigned int Card_GetType(int id);
extern int Ov002_CanPlaySetSlotById(int side, int slot, int id);
int func_ov002_021ffb50(struct node *self, struct node *other) {
    int pair;
    int player, index;
    u16 id;
    int i;
    if (other == 0) return 0;
    if ((other->bit0 ^ other->bit14) == self->bit0) return 0;
    switch (other->code) {
    case 0xffa: case 0x1086: case 0x12e6: case 0x132d:
    case 0x134c: case 0x134d: case 0x1364: case 0x16b8: {
        pair = Ov002_GetTargetSlot(other, 0);
        player = (u8)pair;
        index = (u8)((u16)pair >> 8);
        id = data_ov002_022cf08c.players[player & 1].slots[index].card.id;
        if (id == 0) return 0;
        if (player == self->bit0 && index == self->index) return 0;
        return Card_GetType(id) == 0x17;
    }
    case 0x149b: {
        pair = Ov002_GetTargetSlot(other, 0);
        player = (u8)pair;
        index = (u8)((u16)pair >> 8);
        id = data_ov002_022cf08c.players[player & 1].slots[index].card.id;
        if (id == 0) return 0;
        if (player == self->bit0 && index == self->index) return 0;
        if (Card_GetType(id) == 0x17) return 1;
        Ov002_CanPlaySetSlotById(player, index, id);
        return 0;
    }
    case 0x11f0: {

        for (i = 0; i < 2; i++) {
            pair = Ov002_GetTargetSlot(other, i);
            player = (u8)pair;
            index = (u8)((u16)pair >> 8);
            id = data_ov002_022cf08c.players[player & 1].slots[index].card.id;
            if (id != 0 && !(player == self->bit0 && index == self->index)) {
                if (Card_GetType(id) == 0x17) return 1;
            }
        }
        return 0;
    }
    case 0x1246: case 0x131b: case 0x131c: case 0x1321: {

        for (i = 5; i < 10; i++) {
            id = data_ov002_022cf08c.players[self->bit0 & 1].slots[i].card.id;
            if (id != 0 && i != self->index) {
                if (Card_GetType(id) == 0x17) return 1;
            }
        }
        return 0;
    }
    }
    return 0;
}
