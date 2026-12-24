/* func_ov002_021d2930: handle the command that marks a card on the field as set or turned over, and tell
 * the player about it when it is theirs. */
#include "../game/ov002_duel.h"

struct State { u16 flags, slot, mode, extra; char pad[0x804]; int active, step; };
extern struct State data_ov002_022ce870;
extern int data_ov002_022cd65c[];    /* [1]: the player this console belongs to */
extern int func_0202e2a4(int id);
extern void func_ov002_021b0b24(int self, int arg1);
extern void func_ov002_021b0b54(int id);
extern void func_ov002_021c9aa0(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_0229acd0(int, int, int, int);

void func_ov002_021d2930(void) {
    int player = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    int slot = data_ov002_022ce870.slot;
    int side;
    int mode = data_ov002_022ce870.mode;
    int extra = data_ov002_022ce870.extra;
    Ov002CardWord *card = &data_ov002_022cf08c.players[player & 1].slots[slot].card;

    side = player;
    if ((mode & 1) && (mode & 4)) {
        switch (card->id) {
        case 0x1578:
        case 0x1670:
        case 0x1671:
        case 0x1672:
        case 0x1a92:
            side = 1 - player;
            break;
        }
    }
    if (mode & 1) {
        card->marked = 1;
        if (side == data_ov002_022cd65c[1]) {
            data_ov002_022cf08c.records[card->index * 2 + card->player].known = 1;
            func_ov002_021b0b54(card->id);
        }
    }
    if (mode & 4) {
        data_ov002_022cf08c.players[player & 1].slots[slot].flags |= 0x40010;
        if (side == data_ov002_022cd65c[1]) {
            func_ov002_021b0b24(0x19, 1);
            if (data_ov002_022cf08c.players[player & 1].slots[slot].active == 0)
                func_ov002_021b0b24(0x1c, 1);
            if (func_0202e2a4(card->id))
                func_ov002_021b0b24(0x17, 1);
        }
    } else {
        if (mode & 1) {
            if (side == data_ov002_022cd65c[1])
                func_ov002_021b0b24(0x16, 1);
            data_ov002_022cf08c.players[player & 1].slots[slot].flags |= 0x20000;
        } else {
            if (side == data_ov002_022cd65c[1])
                func_ov002_021b0b24(0x15, 1);
            data_ov002_022cf08c.players[player & 1].slots[slot].flags |= 0x10000;
        }
        if (side == data_ov002_022cd65c[1] && extra)
            func_ov002_021b0b24(0x18, 1);
    }
    func_ov002_021c9aa0(player, slot, 2, 0);
    func_ov002_0229acd0(0x24, 0, 0, 0);
    data_ov002_022ce870.active = 0;
}
