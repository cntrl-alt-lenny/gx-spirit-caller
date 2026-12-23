#include "../game/ov002_duel.h"

typedef struct {
    unsigned short bit0:1;
    unsigned short pad:5;
    unsigned short tag:6;
    unsigned short rest:4;
} Flags;
typedef struct {
    unsigned short pad:6;
    unsigned short value:9;
    unsigned short rest:1;
} Value;
typedef struct { unsigned short id; Flags flags; Value value; } Self;

/* This call passes a side bit in r0, despite the callee defining it as void *. */
extern int func_ov002_02253600(unsigned int side, int arg1, int arg2);
int func_ov002_02207f4c(Self *self, int unused1) {
    u32 i;
    if (self->flags.tag != 0x23) {
        i = 0;
        if (i < data_ov002_022cf08c.players[self->flags.bit0 & 1U].handCount) do {
            Ov002CardWord *entry = &data_ov002_022cf08c.players[self->flags.bit0 & 1].hand[i];
            u32 value = entry->index * 2 + entry->player;
            if (value != self->value.value) {
                if (func_ov002_02253600(self->flags.bit0, self->id, i) != 0) return 1;
            }
        } while (++i < data_ov002_022cf08c.players[self->flags.bit0 & 1].handCount);
        return 0;
    }
    return 1;
}
