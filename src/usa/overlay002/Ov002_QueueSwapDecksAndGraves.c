#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern int Card_GetFrame(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern void Ov002_QueueDeckShuffle(int player);
void Ov002_QueueSwapDecksAndGraves(void) {
    int i;
    int j;
    for(i=0; i<2; i++) {
        u32 n;
        Ov002CardWord *p;
        int base;
        Ov002Player *s;
        int side = (data_ov002_022cf08c.turnPlayer ^ i) & 1;
        s = &data_ov002_022cf08c.players[side];
        n = 0;
        if (n < s->graveCount) {
        p = s->grave;
        base = side | 0x1c;
        do {
            if (Card_GetFrame(p->id) == 3) {
                Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, (u16)(base |
                        (u16)((p->player + (p->index << 1)) << 6)), (u16)(side | 0x58), 0);
            }
        n++; p++;
        } while (n < s->graveCount);
        }
    }
    for(j=0; j<2; j++) {
        Ov002CardWord *p;
        int base;
        Ov002Player *s;
        int side;
        u32 n;
        side = data_ov002_022cf08c.turnPlayer ^ j;
        s = &data_ov002_022cf08c.players[side & 1];
        n = 0;
        if (n < s->deckCount) {
        p = s->deck;
        base = (side & 1) | 0x1a;
        do {
            if (p->id == 0x12a1 && Ov002_SlotHasEffectValue(side, PLAYER_EFFECTS, 0x12a1,
                    p->player + (p->index << 1))) {
                Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, (u16)(base |
                        (u16)((p->player + (p->index << 1)) << 6)), (u16)(((1-side) & 1) | 0x5a),
                        0);
            }
        n++; p++;
        } while (n < s->deckCount);
        }
    }
    Ov002_QueueCommand(DUEL_CMD_SWAP_DECKS_AND_GRAVES, 0, 0, 0);
    Ov002_QueueDeckShuffle(data_ov002_022cf08c.turnPlayer);
    Ov002_QueueDeckShuffle(1-data_ov002_022cf08c.turnPlayer);
}
