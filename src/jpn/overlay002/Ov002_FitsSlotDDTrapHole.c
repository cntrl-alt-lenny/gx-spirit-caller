#include "../game/ov002_duel.h"

struct self_t { unsigned short id; unsigned short b0:1; unsigned short rest:15; unsigned short f4; unsigned short f6; };
struct Event { unsigned int pad:9; unsigned int player:1; unsigned int idx:4; unsigned int flag:1; unsigned int blocked:1; unsigned int other:1; unsigned int rest:15; };

extern char data_ov002_022ce1a8[];
extern struct Event data_ov002_022ce7a4[];
extern int func_ov002_021c1e10(struct self_t *card, int side, int slot);
extern int Ov002_FitsSlotTargetableOwnMonster(struct self_t *effect, int player, int slot);
typedef int (*Callback02257888)(struct self_t *self, int player, int idx);
extern int Ov002_CountSlotsWhereExcept(void *effect, Callback02257888 test, int exceptLocation);
int Ov002_FitsSlotDDTrapHole(struct self_t *self, int player, int idx) {
    unsigned int i;
    unsigned char *p;
    struct Event *event;
    unsigned int count;
    if (((unsigned int)self->f6 << 16 >> 24) == 0) {
        if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
        if (idx >= 5) return 0;
        if (data_ov002_022cf08c.players[player & 1].slots[idx].active != 0) return 0;
        if (data_ov002_022cf08c.players[player & 1].slots[idx].value == 0) return 0;
        if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
        p = (unsigned char *)data_ov002_022ce1a8;
        i = 0;
        count = *(unsigned int *)(p + 0x5d4);
        if (i < count) {

        event = data_ov002_022ce7a4;
        do {
            if ((unsigned char)(p[0x5dc] + 0xf8) <= 1) {
                if (player == event->player && idx == event->idx) {
                    if (1 - self->b0 == (player ^ event->other) && event->blocked == 0 && event->flag != 0) {
                        unsigned short packed = (unsigned char)player | ((unsigned char)idx << 8);
                        return Ov002_CountSlotsWhereExcept(self, Ov002_FitsSlotTargetableOwnMonster, packed) > 0;
                    }
                }
            }
            i++; p++; event++;
        } while (i < count);
        }
    } else {
        return Ov002_FitsSlotTargetableOwnMonster(self, player, idx);
    }
    return 0;
}
