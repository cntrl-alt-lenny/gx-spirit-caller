#include "game/ov002_duel.h"

struct State {
    unsigned char pad[0x484];
    int active;
    int pad488;
    unsigned short *card;
};
extern struct State data_ov002_022ce288;

extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8c0(int id);
extern int func_ov002_02257b48(void *p, void *q);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224ff28(int player) {
    unsigned char indices[80];
    void *previous;
    int i;
    int id;
    int count;
    Ov002CardWord *row;
    Ov002Player *base;
    count = 0;
    if (data_ov002_022ce288.active != 0)
        previous = (char *)data_ov002_022ce288.card - 0x18;
    else
        previous = 0;
    i = 0;
    if (data_ov002_022cf16c.players[player & 1].graveCount > i) {
        row = data_ov002_022cf16c.players[player & 1].grave;
        base = &data_ov002_022cf16c.players[player & 1];
        do {
            id = row[i].id;
            if (func_0202b878(id) == 0x17 && func_0202b8c0(id) == 0) {
                *data_ov002_022ce288.card = id;
                if (func_ov002_02257b48(data_ov002_022ce288.card, previous) != 0) {
                    indices[count++] = i;
                }
            }
            i++;
        } while (i < base->graveCount);
    }
    for (i = 0; i < count; i++) {
        func_ov002_02253458(player, 14, indices[i]);
    }
    *data_ov002_022ce288.card = 0x1935;
}
