#include "../game/ov002_duel.h"

typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;

extern unsigned int Card_GetType(int id);
extern int func_ov002_021b2fcc(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_PassesAttackRestrictions(int, int, int);
extern int Ov002_GetSlotController(int, int, int);
extern int Ov002_CanChangeControl(int, int, int);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_GetSlotAttack(int a, int b);
extern int func_ov002_021e8928(void *self, int player, int idx);

int func_ov002_02280ce4(Card021c1e44 *self, int player, int exclude, int fallback) {
    int best = -1;
    int max = -1;
    int i;
    int score;

    for (i = 0; i < 5; i++) {
        if (i == exclude) continue;
        if (!data_ov002_022cf08c.players[player & 1].slots[i].card.id) continue;
        if (!data_ov002_022cf08c.players[player & 1].slots[i].active) continue;
        if (!func_ov002_021e8928(self, player, i)) continue;
        score = Ov002_GetSlotAttack(player, i);
        if (player != Ov002_GetSlotController(player, i, 1)) continue;
        if (!Ov002_PassesAttackRestrictions(player, i, 1)) continue;
        switch (self->f0) {
        case 0x165d:
            score -= 1000;
            if (score < 1000) score = -1;
            break;
        case 0x1661:
        case 0x1318:
            score -= 500;
            if (score < 1500) score = -1;
            break;
        case 0x1841:
            score = 0x10000 - score;
            break;
        case 0x1322:
            if (!Ov002_CanChangeControl(player, i, self->f0)) score = -1;
            break;
        case 0x143a:
            if (Ov002_GetSlotCardId(player, i) != 0x1439) score = -1;
            score += 1000;
            break;
        }
        if (func_ov002_021c1d64(self, player, i)) score = -1;
        switch (Ov002_GetSlotCardId(player, i)) {
        case 0xff8:
        case 0x112d:
            if (self->f0 == 0x1238) return i;
            break;
        case 0x1193:
        case 0x186b:
        case 0x186c:
            score += 500;
            break;
        case 0x13c3:
            switch (self->f0) {
            case 0x150c: break;
            case 0x1514: score += 500; break;
            default: score = -1; break;
            }
            break;
        case 0x1596:
            score = -1;
            break;
        }
        if (Card_GetType(self->f0) != 0x17) {
            if (func_ov002_021b2fcc(player, i, 0x1660)) score = -1;
        }
        if (max < score) {
            max = score;
            best = i;
        }
    }
    if (fallback && best == -1) {
        for (i = 0; i < 5; i++) {
            if (i == exclude) continue;
            if (!data_ov002_022cf08c.players[player & 1].slots[i].card.id) continue;
            if (!data_ov002_022cf08c.players[player & 1].slots[i].active) continue;
            if (func_ov002_021e8928(self, player, i)) return i;
        }
    }
    return best;
}
