#include "../game/ov002_duel.h"

struct Maxima { int v[5][2]; };
extern struct Maxima data_ov002_022be074;
extern const int data_ov002_022be060[5];

extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_IsUnaffectedByTrap(int a, int b, int c);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_QueueChangePosition(int player, int idx, int active, int limit, int self, int other);
extern void Ov002_QueueShowActiveCardEffects(int a, int b);
extern void func_ov002_021e2ae4(void);
extern void func_ov002_021e2b6c(void);
int func_ov002_0225406c(void)
{
    struct Maxima maxima = data_ov002_022be074;
    int chosen[2][5];
    int result = 0;
    int count = 0;
    unsigned int kind;
    int player, slot, side, best, id, value, valid, n;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            u32 f = data_ov002_022cf08c.players[player & 1].slots[slot].flags;
            int a = (f >> 6) & 1;
            int b = ((f >> 1) | (f >> 2)) & 1;
            int h = data_ov002_022cf08c.players[player & 1].slots[slot].active;
            int r = h & ~a;
            if (r & ~b) {
                if (Ov002_GetSlotCardId(player, slot) == 0x1704) {
                    count++;
                    maxima.v[4][player] = maxima.v[4][player] > data_ov002_022cf08c.players[player & 1].slots[slot].serial ? maxima.v[4][player] : data_ov002_022cf08c.players[player & 1].slots[slot].serial;
                }
            }
        }
        for (slot = 5; slot < 10; slot++) {
            u32 f = data_ov002_022cf08c.players[player & 1].slots[slot].flags;
            int a = (f >> 6) & 1;
            int b = ((f >> 1) | (f >> 2)) & 1;
            int h = data_ov002_022cf08c.players[player & 1].slots[slot].active;
            int r = h & ~a;
            if (r & ~b) {
                for (kind = 0; kind < 4; kind++) {
                    if (data_ov002_022be060[kind] == Ov002_GetSlotCardId(player, slot)) {
                        count++;
                        maxima.v[kind][player] = maxima.v[kind][player] > data_ov002_022cf08c.players[player & 1].slots[slot].serial ? maxima.v[kind][player] : data_ov002_022cf08c.players[player & 1].slots[slot].serial;
                    }
                }
            }
        }
    }
    if (count == 0) return 0;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id != 0 && data_ov002_022cf08c.players[player & 1].slots[slot].active != 0 && !((data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 1 | data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 2) & 1)) {
                chosen[player][slot] = 0;
                best = -1;
                for (kind = 0; kind < 5; kind++) {
                    id = data_ov002_022be060[kind];
                    for (side = 0; side < 2; side++) {
                        value = maxima.v[kind][side];
                        if (value > best) {
                            valid = 0;
                            switch (id) {
                            case 0x15fb:
                                valid = Ov002_IsUnaffectedByTrap(player, slot, player != side) == 0;
                                break;
                            case 0x10ef:
                                valid = Ov002_IsUnaffectedByTrap(player, slot, player != side) == 0 && Ov002_GetSlotType(player, slot) == 1;
                                break;
                            case 0x17a6:
                                valid = Ov002_IsUnaffectedBySpell(player, slot, player != side) == 0 && Ov002_GetSlotLevel(player, slot) >= 4;
                                break;
                            case 0x197b:
                                valid = Ov002_IsUnaffectedByTrap(player, slot, player != side) == 0 && Ov002_GetSlotLevel(player, slot) <= 3;
                                break;
                            case 0x1704:
                                valid = Ov002_IsUnaffectedByTrap(player, slot, player != side) == 0 && player != side && Ov002_GetSlotType(player, slot) == 10;
                                break;
                            }
                            if (valid) { best = value; chosen[player][slot] = id; }
                        }
                    }
                }
            }
        }
    }
    for (kind = 0; kind < 5; kind++) {
        if (maxima.v[kind][0] >= 0 || maxima.v[kind][1] >= 0) {
            n = 0;
            for (side = 0; side < 2; side++) {
                player = data_ov002_022cf08c.turnPlayer ^ side;
                for (slot = 0; slot <= 4; slot++) {
                    if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id != 0 && data_ov002_022cf08c.players[player & 1].slots[slot].active != 0 && data_ov002_022be060[kind] == chosen[player][slot]) {
                        valid = 0;
                        switch (data_ov002_022be060[kind]) {
                        case 0x10ef: case 0x17a6: valid = data_ov002_022cf08c.players[player & 1].slots[slot].value == 0; break;
                        case 0x1704: case 0x15fb: case 0x197b: valid = data_ov002_022cf08c.players[player & 1].slots[slot].value; break;
                        }
                        if (valid) {
                            if (n++ == 0) Ov002_QueueShowActiveCardEffects(-1, data_ov002_022be060[kind]);
                            func_ov002_021e2ae4();
                            Ov002_QueueChangePosition(player, slot, 0, 0, data_ov002_022be060[kind], maxima.v[kind][1-player] >= 0);
                            func_ov002_021e2b6c();
                            result = 1;
                        }
                    }
                }
            }
        }
    }
    return result;
}
